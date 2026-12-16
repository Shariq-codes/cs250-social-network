# High-level class connections

Each arrow reads "uses", and its label says why.

```mermaid
flowchart TD
    Main["main"] -->|"loads the two CSV files"| Loader
    Main -->|"starts the user interface"| ConsoleMenu
    Loader -->|"adds each valid record and edge"| Network
    Loader -->|"turns text into a relation type"| RelationInfo
    ConsoleMenu -->|"reads data to answer queries"| Network
    ConsoleMenu -->|"sorts people for the ranking"| Ranking
    ConsoleMenu -->|"gets names and colors of links"| RelationInfo
    Network -->|"owns the records"| RecordList
    Network -->|"finds a record by ID quickly"| HashIndex
    Network -->|"stores who is connected to whom"| Graph
    Ranking -->|"reads the shared records"| RecordList
    HashIndex -->|"points at records, no copies"| Record
    RecordList -->|"holds one in each node"| Record
    Graph -->|"labels every edge"| RelationInfo
```
