=============================================================
  CrimeNet — Criminal Network Investigation System
  CMPE 212 | Final Term Project
  Group: Uswa Fatima, Hafsa Rauf, Maryam Haider
  UET Lahore — 2024/2025
=============================================================

FILES:
  main.cpp           — Entry point, menu (options 0-20)
  Graph.h/cpp        — All algorithms (BFS, DFS, Dijkstra,
                       Bellman-Ford, Cycle, SCC, Centrality)
  Suspect.h          — Suspect & Relationship structs
  CaseManager.h/cpp  — Save/Load .crimenet case files
  Utils.h            — Colors, display helpers
  crimenet_gui.html  — Interactive browser GUI
  CrimeNet_Documentation.pdf — Full project documentation

COMPILE (C++ CLI):
  g++ -std=c++17 main.cpp Graph.cpp CaseManager.cpp -o crimenet
  ./crimenet

GUI:
  Open crimenet_gui.html in any modern browser.
  No installation needed.

ALGORITHMS:
  BFS              O(V+E)        Shortest hop path
  DFS              O(V+E)        Deep chain trace
  Dijkstra         O((V+E)logV)  Weighted shortest path
  Bellman-Ford     O(VxE)        Weighted + neg. cycle detect
  Cycle Detection  O(V+E)        Criminal ring finding
  Kosaraju SCC     O(V+E)        Gang detection
  Degree Centrality O(V+E)       Kingpin identification

MENU OPTIONS:
  1-4    Suspect management (add/view/update/remove)
  5-6    Network management (add relationships, view map)
  7-8    BFS / DFS path finding
  9-10   Criminal rings / Gang detection (SCC)
  11     Dijkstra shortest path
  12     Kingpin identification
  13     Risk assessment report
  14     BFS vs DFS performance comparison
  15     Save case to file
  16     Load case from file
  17     Load demo case (Operation Blackswan)
  18     Case statistics
  19     Bellman-Ford vs Dijkstra comparison [NEW]
  20     Algorithm complexity reference [NEW]
=============================================================
