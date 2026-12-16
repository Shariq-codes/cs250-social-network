# Viva study guide

The viva asks you to explain or change your code live. For your component: read it, close it, rewrite it from memory, then run `./build.ps1 test`.

## Who explains what (three members)

- Member 1: record_list, loader, network (Component 1 and load validation).
- Member 2: hash_index, ranking, benchmark (Components 2 and 4, timing comparison).
- Member 3: graph, relation, console_menu, data files, tests (Component 3, dataset, testing).

Everyone should still be able to say how their part connects to the other two.

## Big picture (everyone)

main.cpp -> Loader::loadRecords -> Network::addRecord -> RecordList::append + HashIndex::insert -> Loader::loadEdges -> Graph::addEdge -> ConsoleMenu::run.

`::` is the scope resolution operator: `void Graph::addEdge(...)` in a .cpp file defines the function declared inside `class Graph` in the header.
The list owns the records. Everything else points at them or uses their slot number.

## Component 1: record_list.cpp

- Why a tail pointer? Without it, append walks the whole list: Θ(n) instead of Θ(1).
- Why is copying deleted? Two lists would share nodes and delete them twice.
- Why save `next` before `delete head_`? The node's memory is gone after delete.
- Practise: add `bool remove(int id)`. Think about head, tail, and the hash index and graph that still refer to the record.

## Component 2: hash_index.cpp

- What is a collision? Two IDs with the same id % bucketCount. Show it with 1 and 12 when there are 11 buckets.
- How is it handled? Each bucket is a linked list; find compares IDs along it.
- Why `new Entry*[n]()`? The parentheses set every pointer to nullptr.
- Why grow at 0.75? To keep chains short, so lookup stays Θ(1) on average.
- Why can't growth just copy the buckets? The bucket number depends on bucketCount.
- Practise: change the load limit to 0.5; print the longest chain.

## Component 3: graph.cpp

- Where is the queue? `order[]`, with `front` and `back`.
- Where is the visited set? In BFS, `dist[v] == -1`; in DFS, `visited[]`.
- Why no infinite loop on cycles? A visited vertex is never added again.
- Why does BFS find shortest paths? It visits all vertices at distance d before d + 1.
- Why is the path printed backwards-then-reversed? parent[] points from the target towards the start.
- Practise: print only people within 2 hops; write DFS with your own stack.

## Component 4: ranking.cpp

- Why pointers? Moving a pointer is cheap and the store stays in its original order.
- Why is it stable? On a tie the left item is taken first.
- Why Θ(n) extra space? The buffer used while merging.
- Practise: rank by name; rank by score ascending; add an interest filter.

## Relations: relation.cpp

- Where is the color decided? One table; the enum value is the index.
- How does a filtered search work? Graph::matches skips edges of other types.
- Practise: add a fourth relation (enum, table, parse, COUNT, menu).

## Loader: loader.cpp

- Why records before edges? An edge can only be validated once every ID is known.
- What does splitFields reject? Too few fields, too many, or an empty one.
