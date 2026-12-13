#ifndef CONSOLE_MENU_H
#define CONSOLE_MENU_H

#include <istream>
#include <ostream>
#include <string>

#include "network.h"

// The text user interface. The network must already have its graph loaded.
class ConsoleMenu {
public:
    ConsoleMenu(const Network& network, std::istream& in, std::ostream& out, bool useColor)
        : network_(network), in_(in), out_(out), useColor_(useColor) {}

    void run();

private:
    void printMenu();
    void printHeading(const std::string& title);
    void printTableHeader();
    void printRow(const Record& record);
    std::string paint(Relation relation, const std::string& text) const;
    std::string label(Relation relation) const;  // e.g. "Friend (Green)", colored

    bool ask(const std::string& prompt, int& value);
    const Record* askPerson(const std::string& prompt);
    bool askRelation(Relation& relation);

    void showAll();
    void showPerson(const Record& person);
    void showReachable(const Record& start, Relation filter);
    void showPath(const Record& from, const Record& to);
    void showRanking(int limit);

    // Maps each graph slot back to its record. Caller must delete[].
    const Record** bySlot() const;

    const Network& network_;
    std::istream& in_;
    std::ostream& out_;
    bool useColor_;
};

#endif
