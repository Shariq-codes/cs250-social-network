# Low-level class connections

## Members and relationships

```mermaid
classDiagram
    class Record {
        +int id
        +string name
        +string interest
        +int score
        +int slot
    }
    class RecordList {
        -Node* head_
        -Node* tail_
        -int size_
        +append(Record) Record*
        +find(int id) Record*
    }
    class HashIndex {
        -Entry** buckets_
        -int bucketCount_
        +insert(Record*) bool
        +find(int id) Record*
        +bucketOf(int id) int
        -grow()
    }
    class Graph {
        -Edge** adjacency_
        -int vertexCount_
        +addEdge(u, v, Relation) bool
        +bfs(start, order, dist, parent, filter) int
        +dfs(start, order, filter) int
    }
    class Network {
        -RecordList records_
        -HashIndex index_
        -Graph* graph_
        +addRecord(Record) bool
        +resetGraph()
        +find(int id) Record*
    }
    class Loader {
        +loadRecords(istream) int
        +loadEdges(istream) int
        +parseNumber(string, int) bool
    }
    class Ranking {
        -Record** items_
        +at(int position) Record
        -mergeSort()
        -merge()
    }
    class ConsoleMenu {
        +run()
        -showReachable()
        -showPath()
        -showRanking()
    }
    class RelationInfo {
        +name(Relation) char*
        +colorName(Relation) char*
        +parse(string, Relation) bool
    }
    Network *-- RecordList : owns
    Network *-- HashIndex : owns
    Network *-- Graph : owns
    RecordList *-- Record : stores
    HashIndex o-- Record : points to
    Ranking o-- Record : points to
    Ranking ..> RecordList : reads
    Loader --> Network : fills
    Loader ..> RelationInfo : parse
    ConsoleMenu --> Network : queries
    ConsoleMenu ..> Ranking : creates
    ConsoleMenu ..> RelationInfo : labels
    Graph ..> RelationInfo : Relation type
```

## Function calls while loading

```mermaid
sequenceDiagram
    participant M as main
    participant L as Loader
    participant N as Network
    participant R as RecordList
    participant H as HashIndex
    participant G as Graph
    M->>L: loadRecords(file)
    loop every record line
        L->>N: addRecord(record)
        N->>H: find(id), reject duplicate
        N->>R: append(record)
        N->>H: insert(pointer)
    end
    M->>L: loadEdges(file)
    L->>N: resetGraph()
    loop every edge line
        L->>N: find(source), find(target)
        L->>G: addEdge(slotA, slotB, relation)
    end
```

## Function calls for one menu query

```mermaid
sequenceDiagram
    participant U as User
    participant C as ConsoleMenu
    participant N as Network
    participant G as Graph
    U->>C: option 3, start ID, link type
    C->>N: find(id)
    C->>G: bfs(slot, order, dist, parent, filter)
    G-->>C: visit order and hop counts
    C->>G: dfs(slot, order, filter)
    C-->>U: reachable people, colored by link type
```
