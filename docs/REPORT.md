# Design Report: Social Network Explorer

CS-250 Data Structures & Algorithms, BSAI-2K25-A, Fall 2026, SEECS, NUST
Instructor: Mr. Saud Kamran

## Team

| Name | Reg. No. | Role | Main code |
|---|---|---|---|
| ________ | ________ | Storage, validation | RecordList, Loader, Network |
| ________ | ________ | Hash lookup, smart feature | HashIndex, Ranking, timing comparison |
| ________ | ________ | Graph, data, testing and integration | Graph, RelationInfo, ConsoleMenu, dataset, tests |

The handout's five roles are shared among three members. The first member takes Storage and the validation half of role 2. The second takes the hash-index half of role 2 and the Smart feature. The third takes Graph and data, and Test and integration.

## 1. Domain and dataset

We model a social network (domain A): records are people, edges are undirected, unweighted relationships of three types: Friend (green), Family (red) and Colleague (blue). The program loads two CSV files, indexes the people, answers reachability and shortest-path queries, and prints an activity ranking (track B).

The dataset is made up: 24 people and 26 relationships (10 Friend, 9 Family, 7 Colleague), small enough to check by hand. It has one large group of 16 that contains cycles, a group of 5, a pair, and one person with no friends, so both "reachable" and "not reachable" cases can be shown.

## 2. Design

One record is stored exactly once, in the linked list. The hash index holds pointers to those records, the graph identifies each person by the record's position (slot) in the list, and the ranking sorts an array of pointers. No component keeps its own copy of the data.

Each edge stores its relation type as metadata, and a RelationInfo class maps the type to its name and color. BFS and DFS can follow every link or one type only. Colors appear when the output is a terminal; the color name is always printed too.

Each module is a class declared in its own header in include/ and defined in src/ with the scope resolution operator: RecordList, HashIndex, Graph, Ranking, RelationInfo, Network, Loader and ConsoleMenu. Record is a plain shared struct.

Loading reads all records first, then edges. Rejected lines are reported with their line number, and loading continues.

## 3. Components, complexity and trade-offs

n is the number of people, V the number of vertices (V = n), E the number of relationships.

| Component | Operation | Complexity | Why |
|---|---|---|---|
| Linked list | append | Θ(1) | A tail pointer is kept |
| Linked list | find by ID | Ω(1) best, Θ(n) worst and average | Nodes are checked one by one |
| Linked list | traverse | Θ(n) | Each node once |
| Hash table | find | Θ(1) average, O(n) worst | Load factor stays at or below 0.75; worst case is all IDs in one chain |
| Hash table | insert | Θ(1) amortised average | The table doubles occasionally, which costs Θ(n) that one time |
| Graph | add edge (u, v) | O(deg u + deg v) | Checks for a repeat and appends at the tail |
| Graph | BFS | O(V + E) | Each vertex is queued once and each adjacency list read once |
| Graph | DFS | O(V + E) | The visited array stops revisits, also in cycles |
| Merge sort | build ranking | Θ(n log n) in all cases | log n levels of halving, Θ(n) merging per level |

Space: list Θ(n), hash table Θ(n + buckets), graph Θ(V + E), ranking Θ(n) extra.

### 3.1 Linked list (alternative: dynamic array)

We gain constant-time append with no copying, and record addresses that never change, which lets the hash index store plain pointers. We give up random access and memory locality, and each record costs an extra pointer and its own allocation. A dynamic array would traverse faster, but resizing it would move records and invalidate those pointers.

### 3.2 Hash table, separate chaining (alternative: open addressing)

Chaining keeps working when the table is crowded and growth only relinks existing entries. We give up locality and pay one allocation per entry. Open addressing is more compact and cache friendly but needs a lower load factor and, if deletion is added, tombstones. The hash is ID modulo bucket count: simple and good for sequential IDs, but IDs that differ by a multiple of the bucket count collide. A balanced tree would give O(log n) worst case and sorted order at the price of slower average lookups.

### 3.3 Graph with adjacency lists (alternative: adjacency matrix)

Lists use Θ(V + E) space and visit only real neighbours, which suits a sparse friendship network. Testing whether two people are friends costs O(deg) instead of the matrix's Θ(1), while the matrix would need Θ(V²) space. BFS gives fewest-hop paths because edges are unweighted. DFS is recursive, which is short and readable but could overflow the call stack on a very long chain.

### 3.4 Merge-sort ranking (alternative: heap or AVL leaderboard)

Merge sort is stable and Θ(n log n) even in the worst case, but needs Θ(n) extra memory and re-sorts everything on each request. A heap would give the top k in O(n + k log n), and an AVL tree would keep the order up to date with O(log n) updates. Since our data does not change while the program runs, sorting on demand is adequate. Ties are broken by smaller ID so the output is always the same.

## 4. Timing comparison: hash lookup vs linear scan

Average time per successful lookup of pseudo-random IDs, compiled with -O2 on one Windows 11 machine. Hash: 1,000,000 lookups per size. Scan: 2,000 lookups per size.

| Records | Hash (ns) | Linear scan (ns) |
|---|---|---|
| 1,000 | 15.3 | 3,417 |
| 5,000 | 22.0 | 27,594 |
| 10,000 | 23.7 | 63,302 |
| 50,000 | 36.8 | 358,363 |
| 100,000 | 52.9 | 977,814 |

The results agree with the analysis in shape, with a caveat. Over a 100 times increase in size, hash time grew about 3.5 times, far below linear but not perfectly flat. Scan time grew about 286 times, more than the 100 times that Θ(n) predicts. We believe both effects come from CPU cache misses as the data outgrows the caches, but we did not measure that. A second run gave similar figures.

## 5. Testing summary

31 tests, all passing on Windows with g++ 14.2.0. Each component has its own test file, and one suite can be run alone.

- Unit tests: linked list 3, hash table 3, graph 5, ranking 3, relation types 3, loader 3, network 2.
- Required edge cases (test_edge_cases.cpp): empty dataset, single record, duplicate ID, missing ID, forced collision (IDs 1 and 12 in an 11-bucket table).
- Integration (test_integration.cpp): loads the real dataset, checks the hash table against the list for all 24 records, compares BFS from person 101 (all links, and each relation type) and from 103 (Colleague) with hand-worked values, and checks the top five of the ranking and the tie between 102 and 109.

Build: -Wall -Wextra -pedantic with no warnings, and UBSan in trap mode. Leaks are checked by a counter on new and delete inside the test program.

On Linux (GitHub Actions) the same code builds and passes under AddressSanitizer, LeakSanitizer and UndefinedBehaviorSanitizer, and a scripted run of the menu options reports no errors.

## 6. What does not work / known limitations

- The menu in console_menu.cpp has no tests that check its output. It is only run once under the sanitizers to look for memory errors.
- Data is read at start-up; there is no adding, editing or deleting from the menu, and nothing is saved.
- The third column of the edges file holds the relation type, where the handout shows an optional weight.
- A pair of people can have only one relation type.
- Fields cannot contain commas, and a CSV saved with a byte-order mark will have its first line rejected.
- Recursive DFS could overflow the stack on a very large chain-shaped graph.
- Dijkstra, DP and the other optional bonus features were not attempted.

## 7. Attribution and use of AI tools

The source code, tests, sample data, hand-worked expected values and the draft of this report were **generated by an AI assistant (Claude, by Anthropic)** at the team's request. This goes beyond the syntax, boilerplate and debugging help permitted in section 11 of the handout.

No lab code was reused.

## 8. Individual contributions

Each of the three members writes their own paragraph, describing only work they actually did.

- Member 1, storage and validation: ________
- Member 2, hash lookup and smart feature: ________
- Member 3, graph, data, testing and integration: ________
