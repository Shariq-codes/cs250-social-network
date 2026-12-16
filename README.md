# CS-250 Semester Project: Social Network Explorer

Domain **A (social network)**, smart feature **track B (merge-sort ranking report)**.
C++17, hand-built structures, no STL containers, console only.

## Build and run

Windows (PowerShell, MSYS2 g++):

    ./build.ps1 run      # build and start
    ./build.ps1 test     # all tests
    ./build.ps1 test graph   # one suite: list, hash, graph, ranking, relation,
                             # loader, network, edge, integration
    ./build.ps1 bench    # hash vs linear-scan timing

If PowerShell blocks the script: `powershell -ExecutionPolicy Bypass -File build.ps1 run`

Linux (AddressSanitizer + UBSan):

    make all test
    make run

Other input files: `network <records.csv> <edges.csv>`. Run from the project folder.

## Layout

| Path | Contents |
|---|---|
| `include/`, `src/` | one class per module: header and source file |
| `src/relation.*` | the three relation types and their colors |
| `src/loader.*` | file reading and validation |
| `src/network.*` | joins store, index and graph |
| `src/console_menu.*` | console menu |
| `tests/test_*.cpp` | one test file per component, plus edge cases and integration |
| `bench/benchmark.cpp` | the single timing comparison |
| `data/` | dataset (24 people, 26 relationships) and deliberately bad files |
| `docs/` | design report and viva study guide |
| `docs/HIGH_LEVEL.md`, `docs/LOW_LEVEL.md` | graphs of how the classes connect |
| `docs/ITERATIONS.md` | step-by-step graphs of the searches and ranking |
| `.vscode/` | include path, run and test tasks for VS Code |

## Input format

Records: `id,name,interest,score`. ID is 1 to 999999999, score is 0 to 100.
Edges: `source_id,target_id,relation` (undirected).
Relation is `friend` (green), `family` (red) or `colleague` (blue).
Blank lines and lines starting with `#` are ignored. Fields cannot contain commas.

Rejected and reported: malformed line, duplicate ID, unknown ID, unknown relation, self-loop, repeated edge.

## Coding conventions

- Types `PascalCase`, functions and variables `camelCase`, members end with `_`.
- Files `snake_case`, header guards `FILE_H`.
- Each source file starts with a one-line description; no other comments.
- 4-space indent, braces on every block, lines up to about 90 columns.
- Whoever calls `new` owns the `delete`; owning classes disable copying.
- The shared record type is `struct Record` in `include/record.h`.
