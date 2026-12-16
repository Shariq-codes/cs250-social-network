# The whole scenario, step by step

Generated from data/records.csv and data/edges.csv. Line colors: green Friend, red Family, blue Colleague. In the search graphs, yellow is found in this iteration and grey was found earlier.

## 1. Program flow

```mermaid
flowchart LR
    A["records.csv"] --> B["Linked list"] --> C["Hash index"]
    D["edges.csv"] --> E["Graph"]
    C --> E
    E --> F["BFS / DFS / shortest path"]
    B --> G["Merge-sort ranking"]
    F --> H["Console output"]
    G --> H
```

## 2. The full network (24 people, 26 links)

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n117["117 Qasim"]
    n118["118 Rida"]
    n119["119 Saad"]
    n120["120 Tania"]
    n121["121 Usman"]
    n122["122 Vaniya"]
    n123["123 Waleed"]
    n124["124 Zoya"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    n117 --- n118
    n117 --- n119
    n118 --- n120
    n119 --- n120
    n120 --- n121
    n122 --- n123
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    linkStyle 20 stroke:#c62828,stroke-width:2px
    linkStyle 21 stroke:#2e7d32,stroke-width:2px
    linkStyle 22 stroke:#1565c0,stroke-width:2px
    linkStyle 23 stroke:#2e7d32,stroke-width:2px
    linkStyle 24 stroke:#c62828,stroke-width:2px
    linkStyle 25 stroke:#1565c0,stroke-width:2px
```

## 3. BFS from 101, one graph per iteration

### Start: 0 hop(s), found 101

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n101 now
```

### Iteration 1: 1 hop(s), found 102, 103

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n102,n103 now
```

### Iteration 2: 2 hop(s), found 104, 105

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n104,n105 now
```

### Iteration 3: 3 hop(s), found 106, 107

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103,n104,n105 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n106,n107 now
```

### Iteration 4: 4 hop(s), found 108, 109

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103,n104,n105,n106,n107 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n108,n109 now
```

### Iteration 5: 5 hop(s), found 110, 111

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103,n104,n105,n106,n107,n108,n109 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n110,n111 now
```

### Iteration 6: 6 hop(s), found 112, 116

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103,n104,n105,n106,n107,n108,n109,n110,n111 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n112,n116 now
```

### Iteration 7: 7 hop(s), found 113, 115

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103,n104,n105,n106,n107,n108,n109,n110,n111,n112,n116 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n113,n115 now
```

### Iteration 8: 8 hop(s), found 114

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n102,n103,n104,n105,n106,n107,n108,n109,n110,n111,n112,n116,n113,n115 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n114 now
```

Result: 15 other people are reachable.

## 4. BFS from 101 through Family links only

### Start: found 101

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n101 now
```

### Iteration 1: found 103

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n103 now
```

### Iteration 2: found 104

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n103 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n104 now
```

### Iteration 3: found 106

```mermaid
graph LR
    n101["101 Ayaan"]
    n102["102 Bisma"]
    n103["103 Cyrus"]
    n104["104 Dania"]
    n105["105 Ehsan"]
    n106["106 Faiza"]
    n107["107 Ghazi"]
    n108["108 Hiba"]
    n109["109 Imran"]
    n110["110 Jannat"]
    n111["111 Kamil"]
    n112["112 Laiba"]
    n113["113 Moiz"]
    n114["114 Nimra"]
    n115["115 Omar"]
    n116["116 Parisa"]
    n101 --- n102
    n101 --- n103
    n102 --- n104
    n103 --- n104
    n103 --- n105
    n104 --- n106
    n105 --- n106
    n105 --- n107
    n106 --- n108
    n107 --- n109
    n108 --- n109
    n108 --- n110
    n109 --- n111
    n110 --- n112
    n111 --- n112
    n112 --- n113
    n113 --- n114
    n114 --- n115
    n115 --- n116
    n110 --- n116
    linkStyle 0 stroke:#2e7d32,stroke-width:2px
    linkStyle 1 stroke:#c62828,stroke-width:2px
    linkStyle 2 stroke:#2e7d32,stroke-width:2px
    linkStyle 3 stroke:#c62828,stroke-width:2px
    linkStyle 4 stroke:#1565c0,stroke-width:2px
    linkStyle 5 stroke:#c62828,stroke-width:2px
    linkStyle 6 stroke:#2e7d32,stroke-width:2px
    linkStyle 7 stroke:#1565c0,stroke-width:2px
    linkStyle 8 stroke:#2e7d32,stroke-width:2px
    linkStyle 9 stroke:#1565c0,stroke-width:2px
    linkStyle 10 stroke:#c62828,stroke-width:2px
    linkStyle 11 stroke:#2e7d32,stroke-width:2px
    linkStyle 12 stroke:#1565c0,stroke-width:2px
    linkStyle 13 stroke:#2e7d32,stroke-width:2px
    linkStyle 14 stroke:#c62828,stroke-width:2px
    linkStyle 15 stroke:#1565c0,stroke-width:2px
    linkStyle 16 stroke:#c62828,stroke-width:2px
    linkStyle 17 stroke:#2e7d32,stroke-width:2px
    linkStyle 18 stroke:#2e7d32,stroke-width:2px
    linkStyle 19 stroke:#c62828,stroke-width:2px
    classDef done fill:#bdbdbd,stroke:#424242,color:#000
    class n101,n103,n104 done
    classDef now fill:#ffd54f,stroke:#ff6f00,color:#000
    class n106 now
```

## 5. DFS from 101

Numbers show the visiting order.

```mermaid
graph TD
    n101["1. 101 Ayaan"]
    n102["2. 102 Bisma"]
    n104["3. 104 Dania"]
    n103["4. 103 Cyrus"]
    n105["5. 105 Ehsan"]
    n106["6. 106 Faiza"]
    n108["7. 108 Hiba"]
    n109["8. 109 Imran"]
    n107["9. 107 Ghazi"]
    n111["10. 111 Kamil"]
    n112["11. 112 Laiba"]
    n110["12. 110 Jannat"]
    n116["13. 116 Parisa"]
    n115["14. 115 Omar"]
    n114["15. 114 Nimra"]
    n113["16. 113 Moiz"]
    n101 --> n102
    n102 --> n104
    n104 --> n103
    n103 --> n105
    n105 --> n106
    n106 --> n108
    n108 --> n109
    n109 --> n107
    n109 --> n111
    n111 --> n112
    n112 --> n110
    n110 --> n116
    n116 --> n115
    n115 --> n114
    n114 --> n113
```

## 6. Merge-sort ranking, one row per merge level

Each cell is ID:score. Bars separate the sorted runs.

| Level | Runs |
|---|---|
| 1 | 101:88 \| 102:72 \| 103:91 \| 104:65 \| 105:79 \| 106:95 \| 107:58 \| 108:83 \| 109:72 \| 110:90 \| 111:47 \| 112:69 \| 113:81 \| 114:76 \| 115:62 \| 116:94 \| 117:55 \| 118:87 \| 119:73 \| 120:60 \| 121:84 \| 122:68 \| 123:77 \| 124:50 |
| 2 | 101:88 \| 103:91 102:72 \| 104:65 \| 106:95 105:79 \| 107:58 \| 108:83 109:72 \| 110:90 \| 112:69 111:47 \| 113:81 \| 114:76 115:62 \| 116:94 \| 118:87 117:55 \| 119:73 \| 121:84 120:60 \| 122:68 \| 123:77 124:50 |
| 3 | 103:91 101:88 102:72 \| 106:95 105:79 104:65 \| 108:83 109:72 107:58 \| 110:90 112:69 111:47 \| 113:81 114:76 115:62 \| 116:94 118:87 117:55 \| 121:84 119:73 120:60 \| 123:77 122:68 124:50 |
| 4 | 106:95 103:91 101:88 105:79 102:72 104:65 \| 110:90 108:83 109:72 112:69 107:58 111:47 \| 116:94 118:87 113:81 114:76 115:62 117:55 \| 121:84 123:77 119:73 122:68 120:60 124:50 |
| 5 | 106:95 103:91 110:90 101:88 108:83 105:79 102:72 109:72 112:69 104:65 107:58 111:47 \| 116:94 118:87 121:84 113:81 123:77 114:76 119:73 122:68 115:62 120:60 117:55 124:50 |
| 6 | 106:95 116:94 103:91 110:90 101:88 118:87 121:84 108:83 113:81 105:79 123:77 114:76 119:73 102:72 109:72 112:69 122:68 104:65 115:62 120:60 107:58 117:55 124:50 111:47 |

## 7. Forced hash collision (11 buckets)

IDs 1 and 12 both give remainder 1, so they share a chain.

```mermaid
flowchart LR
    B["bucket 1"] --> A["ID 12"] --> C["ID 1"] --> N["null"]
```
