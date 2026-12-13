#include "console_menu.h"

#include <iomanip>

#include "loader.h"
#include "ranking.h"

namespace {
const char* const RULE = "  ----------------------------------------------------\n";
const char* const RESET = "\033[0m";
}  // namespace

std::string ConsoleMenu::paint(Relation relation, const std::string& text) const {
    if (!useColor_) {
        return text;
    }
    return RelationInfo::ansiCode(relation) + text + RESET;
}

std::string ConsoleMenu::label(Relation relation) const {
    std::string text = RelationInfo::name(relation);
    text += " (";
    text += RelationInfo::colorName(relation);
    text += ")";
    return paint(relation, text);
}

void ConsoleMenu::printHeading(const std::string& title) {
    out_ << '\n' << RULE << "  " << title << '\n' << RULE;
}

void ConsoleMenu::printTableHeader() {
    out_ << "  " << std::left << std::setw(6) << "ID" << std::setw(20) << "Name"
         << std::setw(18) << "Interest" << std::right << std::setw(6) << "Score"
         << '\n' << RULE;
}

void ConsoleMenu::printRow(const Record& r) {
    out_ << "  " << std::left << std::setw(6) << r.id << std::setw(20) << r.name
         << std::setw(18) << r.interest << std::right << std::setw(6) << r.score << '\n';
}

void ConsoleMenu::printMenu() {
    printHeading("SOCIAL NETWORK");
    out_ << "  Links: " << label(Relation::Friend) << "  " << label(Relation::Family)
         << "  " << label(Relation::Colleague) << "\n\n"
         << "  1  List everyone\n"
            "  2  Find a person and their connections\n"
            "  3  Who is reachable from a person\n"
            "  4  Shortest path between two people\n"
            "  5  Activity ranking\n"
            "  0  Exit\n";
}

// Reads one line and converts it; false on end of input or a non-number.
bool ConsoleMenu::ask(const std::string& prompt, int& value) {
    out_ << "  " << prompt << ": " << std::flush;
    std::string line;
    if (!std::getline(in_, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (!Loader::parseNumber(line, value)) {
        out_ << "  Please enter a whole number.\n";
        return false;
    }
    return true;
}

const Record* ConsoleMenu::askPerson(const std::string& prompt) {
    int id = 0;
    if (!ask(prompt, id)) {
        return nullptr;
    }
    const Record* person = network_.find(id);
    if (person == nullptr) {
        out_ << "  No person has ID " << id << ".\n";
    }
    return person;
}

bool ConsoleMenu::askRelation(Relation& relation) {
    out_ << "  0 All  1 " << label(Relation::Friend) << "  2 " << label(Relation::Family)
         << "  3 " << label(Relation::Colleague) << '\n';
    int choice = 0;
    if (!ask("Follow which links", choice)) {
        return false;
    }
    if (choice > RelationInfo::COUNT) {
        out_ << "  Unknown option.\n";
        return false;
    }
    relation = choice == 0 ? Relation::Any : static_cast<Relation>(choice - 1);
    return true;
}

const Record** ConsoleMenu::bySlot() const {
    const Record** table = new const Record*[network_.records().size()];
    for (const RecordList::Node* n = network_.records().head(); n != nullptr; n = n->next) {
        table[n->record.slot] = &n->record;
    }
    return table;
}

void ConsoleMenu::showAll() {
    printHeading("All people (" + std::to_string(network_.records().size()) + ")");
    printTableHeader();
    for (const RecordList::Node* n = network_.records().head(); n != nullptr; n = n->next) {
        printRow(n->record);
    }
}

void ConsoleMenu::showPerson(const Record& person) {
    printHeading("Person " + std::to_string(person.id));
    printTableHeader();
    printRow(person);
    out_ << "\n  Hash bucket : " << network_.index().bucketOf(person.id)
         << "\n  Connections : " << network_.graph()->degree(person.slot) << '\n';

    const Record** people = bySlot();
    for (const Graph::Edge* e = network_.graph()->neighbours(person.slot); e != nullptr;
         e = e->next) {
        const Record& other = *people[e->to];
        out_ << "    " << other.id << "  " << std::left << std::setw(12) << other.name
             << std::right << label(e->relation) << '\n';
    }
    delete[] people;
}

void ConsoleMenu::showReachable(const Record& start, Relation filter) {
    int count = network_.records().size();
    int* order = new int[count];
    int* dist = new int[count];
    int* parent = new int[count];
    const Record** people = bySlot();
    const Graph& graph = *network_.graph();

    int visited = graph.bfs(start.slot, order, dist, parent, filter);

    std::string title = "Reachable from " + start.name;
    if (filter != Relation::Any) {
        title += std::string(" through ") + RelationInfo::name(filter) + " links";
    }
    printHeading(title);
    for (int i = 1; i < visited; ++i) {
        const Record& r = *people[order[i]];
        // The link BFS used to reach this person.
        Relation via = graph.findEdge(parent[order[i]], order[i])->relation;
        out_ << "  " << dist[order[i]] << " hop(s)  " << r.id << "  " << std::left
             << std::setw(12) << r.name << std::right << "via " << label(via) << '\n';
    }
    out_ << RULE << "  " << visited - 1 << " of " << count - 1
         << " other people are reachable.\n";

    graph.dfs(start.slot, order, filter);
    out_ << "\n  DFS visiting order:";
    for (int i = 0; i < visited; ++i) {
        out_ << (i % 10 == 0 ? "\n    " : " ") << people[order[i]]->id;
    }
    out_ << '\n';

    delete[] people;
    delete[] parent;
    delete[] dist;
    delete[] order;
}

void ConsoleMenu::showPath(const Record& from, const Record& to) {
    int count = network_.records().size();
    int* order = new int[count];
    int* dist = new int[count];
    int* parent = new int[count];
    int* path = new int[count];
    const Record** people = bySlot();
    const Graph& graph = *network_.graph();

    graph.bfs(from.slot, order, dist, parent);

    printHeading("Shortest path: " + from.name + " to " + to.name);
    if (dist[to.slot] == -1) {
        out_ << "  No path: they are in different groups.\n";
    } else {
        int length = 0;
        for (int v = to.slot; v != -1; v = parent[v]) {
            path[length++] = v;  // collected backwards, from target to start
        }
        for (int i = length - 1; i >= 0; --i) {
            out_ << "  " << people[path[i]]->id << "  " << people[path[i]]->name << '\n';
            if (i > 0) {
                out_ << "       | " << label(graph.findEdge(path[i], path[i - 1])->relation)
                     << '\n';
            }
        }
        out_ << RULE << "  " << dist[to.slot] << " hop(s).\n";
    }

    delete[] people;
    delete[] path;
    delete[] parent;
    delete[] dist;
    delete[] order;
}

void ConsoleMenu::showRanking(int limit) {
    Ranking ranking(network_.records());
    if (limit > ranking.size()) {
        limit = ranking.size();
    }
    printHeading("Top " + std::to_string(limit) + " by activity score");
    printTableHeader();
    for (int i = 0; i < limit; ++i) {
        printRow(ranking.at(i));
    }
}

void ConsoleMenu::run() {
    while (in_) {
        printMenu();
        int choice = 0;
        if (!ask("Choice", choice)) {
            continue;
        }
        if (choice == 0) {
            break;
        }
        if (choice == 1) {
            showAll();
        } else if (choice == 2) {
            if (const Record* p = askPerson("Person ID")) {
                showPerson(*p);
            }
        } else if (choice == 3) {
            const Record* p = askPerson("Start ID");
            Relation filter = Relation::Any;
            if (p != nullptr && askRelation(filter)) {
                showReachable(*p, filter);
            }
        } else if (choice == 4) {
            const Record* from = askPerson("From ID");
            const Record* to = from ? askPerson("To ID") : nullptr;
            if (to != nullptr) {
                showPath(*from, *to);
            }
        } else if (choice == 5) {
            int limit = 0;
            if (ask("How many", limit)) {
                showRanking(limit);
            }
        } else {
            out_ << "  Unknown option.\n";
        }
    }
    out_ << "\n  Goodbye.\n";
}
