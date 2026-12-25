#include "Graph.h"
#include "Utils.h"
#include <iostream>
#include <queue>
#include <stack>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <functional>
using namespace std;
using namespace chrono;

// ============================================================
//  Constructor
// ============================================================
Graph::Graph() : nextId(1) {}


// ============================================================
//  Basic Operations
// ============================================================

int Graph::addSuspect(const string& name, int age, const string& record,
                       RiskLevel risk, const string& nationality, const string& location) {
    int id = nextId++;
    suspects[id] = Suspect(id, name, age, record, risk, nationality, location);
    adjList[id]  = {}; // start with an empty adjacency list for this node
    return id;
}

bool Graph::addRelationship(int fromId, int toId, int weight,
                             const string& type, const string& date) {
    if (!suspectExists(fromId) || !suspectExists(toId)) return false;
    if (fromId == toId) return false; // no self-loops

    // Update if it already exists rather than adding a duplicate
    for (auto& rel : adjList[fromId]) {
        if (rel.toId == toId) {
            rel.weight = weight;
            rel.type   = type;
            rel.date   = date;
            return true;
        }
    }

    adjList[fromId].emplace_back(toId, weight, type, date);
    return true;
}

bool Graph::suspectExists(int id) const {
    return suspects.count(id) > 0;
}

Suspect Graph::getSuspect(int id) const {
    return suspects.at(id);
}

void Graph::updateSuspect(int id, const Suspect& updated) {
    if (suspectExists(id)) suspects[id] = updated;
}

bool Graph::removeSuspect(int id) {
    if (!suspectExists(id)) return false;
    suspects.erase(id);
    adjList.erase(id);

    // Also remove any edges that point TO this suspect
    for (auto& [sid, rels] : adjList) {
        rels.erase(
            remove_if(rels.begin(), rels.end(),
                      [id](const Relationship& r) { return r.toId == id; }),
            rels.end()
        );
    }
    return true;
}

int Graph::getSuspectCount() const {
    return (int)suspects.size();
}

int Graph::getRelationshipCount() const {
    int total = 0;
    for (auto& [id, rels] : adjList) total += (int)rels.size();
    return total;
}

unordered_map<int, Suspect> Graph::getAllSuspects() const {
    return suspects;
}

unordered_map<int, vector<Relationship>> Graph::getAdjList() const {
    return adjList;
}


// ============================================================
//  BFS — Shortest path by number of hops
//  Good for answering: "How many people separate A from B?"
//
//  Time:  O(V + E)
//  Space: O(V)  — for the visited map and parent map
// ============================================================
vector<int> Graph::BFS(int startId, int targetId) {
    if (!suspectExists(startId) || !suspectExists(targetId)) return {};

    unordered_map<int, bool> visited;
    unordered_map<int, int>  parent;  // lets us reconstruct the path afterwards
    queue<int> q;

    q.push(startId);
    visited[startId] = true;
    parent[startId]  = -1;

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        if (curr == targetId) {
            // Walk backwards through parent map to reconstruct the path
            vector<int> path;
            for (int node = targetId; node != -1; node = parent[node])
                path.push_back(node);
            reverse(path.begin(), path.end());
            return path;
        }

        for (const auto& rel : adjList[curr]) {
            if (!visited[rel.toId]) {
                visited[rel.toId] = true;
                parent[rel.toId]  = curr;
                q.push(rel.toId);
            }
        }
    }

    return {}; // no connection found
}


// ============================================================
//  DFS — Deep trace through connection chain
//  Explores as deep as possible before backtracking.
//  Finds A path but not necessarily the shortest one.
//
//  Time:  O(V + E)
//  Space: O(V)  — recursion stack depth
// ============================================================
vector<int> Graph::DFS(int startId, int targetId) {
    if (!suspectExists(startId) || !suspectExists(targetId)) return {};

    unordered_map<int, bool> visited;
    vector<int> path;
    vector<int> result;

    // Using a lambda so we can capture path and result by reference
    function<bool(int)> dfsHelper = [&](int curr) -> bool {
        visited[curr] = true;
        path.push_back(curr);

        if (curr == targetId) {
            result = path;
            return true;
        }

        for (const auto& rel : adjList[curr]) {
            if (!visited[rel.toId]) {
                if (dfsHelper(rel.toId)) return true;
            }
        }

        path.pop_back(); // backtrack
        return false;
    };

    dfsHelper(startId);
    return result;
}


// ============================================================
//  Dijkstra — Shortest weighted path
//  We invert edge weight: cost = 11 - weight
//  So stronger connections (weight=10) cost only 1 to traverse,
//  while weak connections (weight=1) cost 10.
//  This finds the path through the STRONGEST connections.
//
//  Time:  O((V + E) log V)  — using a min-heap
//  Space: O(V)
// ============================================================
unordered_map<int, int> Graph::dijkstra(int startId) {
    unordered_map<int, int> dist;
    for (auto& [id, s] : suspects) dist[id] = INT_MAX;
    dist[startId] = 0;

    // min-heap stores {distance, nodeId}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.push({0, startId});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue; // stale entry — skip it

        for (const auto& rel : adjList[u]) {
            int cost    = 11 - rel.weight; // invert: stronger = cheaper
            int newDist = dist[u] + cost;

            if (newDist < dist[rel.toId]) {
                dist[rel.toId] = newDist;
                pq.push({newDist, rel.toId});
            }
        }
    }

    return dist;
}


// ============================================================
//  Kosaraju's Algorithm — Strongly Connected Components (SCCs)
//  Two suspects are in the same SCC if you can reach each from
//  the other. That means a tight-knit group = a criminal gang.
//
//  Step 1: Run DFS on original graph, record finish times
//  Step 2: Build the reverse graph (flip all edges)
//  Step 3: Run DFS on reverse graph in reverse finish order
//  Each DFS tree in step 3 is one SCC.
//
//  Time:  O(V + E)
//  Space: O(V + E)  — for the reverse graph
// ============================================================
void Graph::dfsForward(int v, unordered_map<int, bool>& visited, vector<int>& order) {
    visited[v] = true;
    for (const auto& rel : adjList[v]) {
        if (!visited[rel.toId] && suspectExists(rel.toId))
            dfsForward(rel.toId, visited, order);
    }
    order.push_back(v); // add AFTER exploring neighbors (post-order)
}

void Graph::dfsReverse(int v, unordered_map<int, vector<int>>& revAdj,
                        unordered_map<int, bool>& visited, vector<int>& component) {
    visited[v] = true;
    component.push_back(v);
    for (int neighbor : revAdj[v]) {
        if (!visited[neighbor])
            dfsReverse(neighbor, revAdj, visited, component);
    }
}

vector<vector<int>> Graph::findSCC() {
    // Pass 1: DFS on original graph, fill finish-order
    unordered_map<int, bool> visited;
    vector<int> order;
    for (auto& [id, s] : suspects)
        if (!visited[id])
            dfsForward(id, visited, order);

    // Build reverse graph (transpose)
    unordered_map<int, vector<int>> revAdj;
    for (auto& [id, rels] : adjList)
        for (const auto& rel : rels)
            revAdj[rel.toId].push_back(id);

    // Pass 2: DFS on reverse graph in reverse finish order
    unordered_map<int, bool> visited2;
    vector<vector<int>> sccs;

    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int v = order[i];
        if (!visited2[v]) {
            vector<int> component;
            dfsReverse(v, revAdj, visited2, component);
            if (component.size() > 1) // only report gangs, not isolated suspects
                sccs.push_back(component);
        }
    }

    return sccs;
}


// ============================================================
//  Cycle Detection — Find criminal rings
//  Uses DFS with a "recursion stack" (nodes currently in the
//  active DFS path). If we hit a node already in the stack,
//  we found a cycle = a closed criminal loop.
//
//  Time:  O(V + E)
//  Space: O(V)
// ============================================================
bool Graph::dfsCycle(int v, unordered_map<int, bool>& visited,
                      unordered_map<int, bool>& recStack, vector<int>& cyclePath) {
    visited[v]  = true;
    recStack[v] = true;
    cyclePath.push_back(v);

    for (const auto& rel : adjList[v]) {
        if (!visited[rel.toId]) {
            if (dfsCycle(rel.toId, visited, recStack, cyclePath)) return true;
        } else if (recStack[rel.toId]) {
            cyclePath.push_back(rel.toId); // mark where the cycle closes
            return true;
        }
    }

    recStack[v] = false;
    cyclePath.pop_back(); // backtrack
    return false;
}

bool Graph::detectCycle(vector<int>& cyclePath) {
    unordered_map<int, bool> visited;
    unordered_map<int, bool> recStack;

    for (auto& [id, s] : suspects)
        if (!visited[id])
            if (dfsCycle(id, visited, recStack, cyclePath))
                return true;

    return false;
}


// ============================================================
//  Kingpin Detection — Highest degree centrality
//  We count both in-degree and out-degree for each suspect.
//  The one with the most total connections is the "center"
//  of the network — likely the leader or coordinator.
//
//  Time:  O(V + E)
//  Space: O(V)
// ============================================================
int Graph::findKingpin() {
    unordered_map<int, int> degree;
    for (auto& [id, s] : suspects) degree[id] = 0;

    for (auto& [id, rels] : adjList) {
        degree[id] += (int)rels.size(); // out-degree
        for (const auto& rel : rels)
            degree[rel.toId]++;         // in-degree
    }

    int kingpin = -1, maxDeg = -1;
    for (auto& [id, deg] : degree) {
        if (deg > maxDeg) {
            maxDeg  = deg;
            kingpin = id;
        }
    }
    return kingpin;
}


// ============================================================
//  Risk Assessment
//  Each suspect starts with a base score from their risk level.
//  We then add bonus points for being connected to high-risk
//  suspects — connection to dangerous people raises your score.
// ============================================================
void Graph::riskAssessment() {
    printHeader("RISK ASSESSMENT REPORT");

    if (suspects.empty()) {
        printWarning("No suspects in the database.");
        return;
    }

    // Base score = riskLevel * 10
    unordered_map<int, int> score;
    for (auto& [id, s] : suspects)
        score[id] = (int)s.riskLevel * 10;

    // Each outgoing connection to a high-risk person bumps your score
    for (auto& [id, rels] : adjList)
        for (const auto& rel : rels)
            score[id] += (int)suspects[rel.toId].riskLevel * rel.weight;

    // Sort by score (descending) so the most dangerous is first
    vector<pair<int,int>> sorted(score.begin(), score.end());
    sort(sorted.begin(), sorted.end(),
         [](const pair<int,int>& a, const pair<int,int>& b) {
             return a.second > b.second;
         });

    cout << Color::BOLD << left
         << setw(5)  << "Rank"
         << setw(22) << "Name"
         << setw(12) << "Base Risk"
         << setw(10) << "Score"
         << "Location\n" << Color::RESET;
    printSeparator();

    int rank = 1;
    for (auto& [id, sc] : sorted) {
        Suspect& s = suspects[id];
        cout << left
             << setw(5)  << rank++
             << setw(22) << s.name
             << getRiskColor(s.getRiskString())
             << setw(12) << s.getRiskString()
             << Color::RESET
             << setw(10) << sc
             << s.lastKnownLocation << "\n";
    }
    cout << "\n";
}


// ============================================================
//  ASCII Network Map
//  Prints each suspect and their outgoing connections in a
//  tree-style format. Color indicates connection strength.
// ============================================================
void Graph::printNetworkMap() {
    printHeader("CRIMINAL NETWORK MAP");

    if (suspects.empty()) {
        printWarning("No suspects in the system.");
        return;
    }

    for (auto& [id, s] : suspects) {
        // Print suspect node with their risk color
        cout << getRiskColor(s.getRiskString())
             << "[" << id << "] " << s.name
             << Color::RESET
             << Color::CYAN << " (" << s.getRiskString() << ")" << Color::RESET;

        if (adjList[id].empty()) {
            cout << Color::MAGENTA << " — no outgoing connections\n" << Color::RESET;
        } else {
            cout << "\n";
            size_t count = adjList[id].size();
            for (size_t i = 0; i < count; i++) {
                const auto& rel = adjList[id][i];
                bool   isLast = (i == count - 1);
                string prefix = isLast ? "    └──" : "    ├──";

                // Color the weight: green=weak, yellow=moderate, red=strong
                string wColor = (rel.weight >= 7) ? Color::RED :
                                (rel.weight >= 4) ? Color::YELLOW : Color::GREEN;

                cout << Color::CYAN << prefix << Color::RESET
                     << " [" << rel.type << " | Strength: "
                     << wColor << rel.weight << "/10" << Color::RESET
                     << "] ──► "
                     << Color::BOLD << suspects[rel.toId].name << Color::RESET
                     << " (" << rel.date << ")\n";
            }
        }
        cout << "\n";
    }
}


// ============================================================
//  Performance Comparison — BFS vs DFS
//  Times both algorithms on the same source/target pair and
//  prints an analysis of path length and execution time.
// ============================================================
void Graph::performanceComparison(int startId, int targetId) {
    printHeader("PERFORMANCE COMPARISON: BFS vs DFS");

    if (!suspectExists(startId) || !suspectExists(targetId)) {
        printError("One or both suspects not found.");
        return;
    }

    // -- Time BFS --
    auto t1 = high_resolution_clock::now();
    vector<int> bfsPath = BFS(startId, targetId);
    auto t2 = high_resolution_clock::now();
    double bfsTime = (double)duration_cast<nanoseconds>(t2 - t1).count();

    // -- Time DFS --
    t1 = high_resolution_clock::now();
    vector<int> dfsPath = DFS(startId, targetId);
    t2 = high_resolution_clock::now();
    double dfsTime = (double)duration_cast<nanoseconds>(t2 - t1).count();

    // -- Print results table --
    cout << Color::BOLD << left
         << setw(14) << "Algorithm"
         << setw(16) << "Path Length"
         << "Time (ns)\n" << Color::RESET;
    printSeparator();

    cout << Color::GREEN << setw(14) << "BFS" << Color::RESET
         << setw(16) << (bfsPath.empty() ? "No path" : to_string((int)bfsPath.size()-1) + " hops")
         << fixed << setprecision(0) << bfsTime << " ns\n";

    cout << Color::YELLOW << setw(14) << "DFS" << Color::RESET
         << setw(16) << (dfsPath.empty() ? "No path" : to_string((int)dfsPath.size()-1) + " hops")
         << dfsTime << " ns\n\n";

    // -- Educational analysis --
    cout << Color::BOLD << "Analysis:\n" << Color::RESET;

    if (!bfsPath.empty())
        cout << "  → BFS found the SHORTEST path: "
             << bfsPath.size()-1 << " hop(s)\n";

    if (!dfsPath.empty())
        cout << "  → DFS found a path of "
             << dfsPath.size()-1 << " hop(s) — not necessarily shortest\n";

    cout << "\n  → BFS explores level by level, guaranteeing shortest hop count\n";
    cout << "  → DFS dives deep first, useful for exhaustive chain tracing\n";
    cout << "  → Both run in O(V+E) time and O(V) space\n";
    cout << "  → For weighted shortest paths, use Dijkstra (option 11)\n";
}


// ============================================================
//  Bellman-Ford — Shortest weighted path with negative-cycle detection
//
//  Like Dijkstra but works even when edges have negative weights.
//  We relax ALL edges (V-1) times. If a further relaxation is
//  still possible on the V-th pass, a negative-weight cycle exists.
//
//  In our context:  cost = 11 − weight  (stronger link = cheaper)
//  A "negative cycle" here means a loop whose combined weight > 10
//  (all edges weight=10 → cost=1, so a 2-node cycle costs 2 total —
//   negative cycles can't occur with our inversion, but we still
//   demonstrate the detection step for educational completeness).
//
//  Time:  O(V × E)           — slower than Dijkstra's O((V+E) log V)
//  Space: O(V)               — distance array
// ============================================================
unordered_map<int, int> Graph::bellmanFord(int startId, bool& hasNegativeCycle) {
    hasNegativeCycle = false;

    unordered_map<int, int> dist;
    for (auto& [id, s] : suspects) dist[id] = INT_MAX;
    dist[startId] = 0;

    int V = (int)suspects.size();

    // Relax all edges V-1 times
    for (int iter = 0; iter < V - 1; iter++) {
        bool updated = false;
        for (auto& [u, rels] : adjList) {
            if (dist[u] == INT_MAX) continue;
            for (const auto& rel : rels) {
                int cost    = 11 - rel.weight;
                int newDist = dist[u] + cost;
                if (newDist < dist[rel.toId]) {
                    dist[rel.toId] = newDist;
                    updated = true;
                }
            }
        }
        if (!updated) break; // early exit if no changes
    }

    // V-th pass: check for negative-weight cycles
    for (auto& [u, rels] : adjList) {
        if (dist[u] == INT_MAX) continue;
        for (const auto& rel : rels) {
            int cost = 11 - rel.weight;
            if (dist[u] + cost < dist[rel.toId]) {
                hasNegativeCycle = true;
                return {};
            }
        }
    }

    return dist;
}


// ============================================================
//  Dijkstra vs Bellman-Ford Comparison
//  Runs both algorithms from the same source and compares:
//    - Distance results (should be identical)
//    - Execution time
//    - Algorithm characteristics
// ============================================================
void Graph::dijkstraBellmanComparison(int startId) {
    printHeader("ALGORITHM COMPARISON: DIJKSTRA vs BELLMAN-FORD");

    if (!suspectExists(startId)) {
        printError("Suspect not found.");
        return;
    }

    Suspect start = getSuspect(startId);
    cout << Color::CYAN << "  Source: " << Color::BOLD << start.name
         << Color::RESET << "\n\n";

    // --- Time Dijkstra ---
    auto t1 = high_resolution_clock::now();
    auto dijkDist = dijkstra(startId);
    auto t2 = high_resolution_clock::now();
    double dijkTime = (double)duration_cast<nanoseconds>(t2 - t1).count();

    // --- Time Bellman-Ford ---
    bool negCycle = false;
    t1 = high_resolution_clock::now();
    auto bfDist = bellmanFord(startId, negCycle);
    t2 = high_resolution_clock::now();
    double bfTime = (double)duration_cast<nanoseconds>(t2 - t1).count();

    // --- Header row ---
    cout << Color::BOLD << left
         << setw(22) << "Suspect"
         << setw(14) << "Dijkstra Cost"
         << setw(14) << "B-F Cost"
         << "Match?\n" << Color::RESET;
    printSeparator();

    for (auto& [id, s] : suspects) {
        if (id == startId) continue;
        int dDist = dijkDist.count(id) ? dijkDist[id] : INT_MAX;
        int bDist = (!negCycle && bfDist.count(id)) ? bfDist[id] : INT_MAX;

        string dStr = (dDist == INT_MAX) ? "UNREACHABLE" : to_string(dDist);
        string bStr = negCycle          ? "NEG CYCLE"   :
                      (bDist == INT_MAX) ? "UNREACHABLE" : to_string(bDist);
        string match = (dDist == bDist) ? Color::GREEN + "YES" + Color::RESET
                                        : Color::RED   + "NO"  + Color::RESET;

        cout << left
             << setw(22) << s.name
             << Color::CYAN  << setw(14) << dStr << Color::RESET
             << Color::YELLOW << setw(14) << bStr << Color::RESET
             << match << "\n";
    }

    cout << "\n";
    printSeparator();

    cout << Color::BOLD << "\nTiming Results:\n" << Color::RESET;
    cout << Color::GREEN  << "  Dijkstra     : " << Color::RESET
         << fixed << setprecision(0) << dijkTime << " ns\n";
    cout << Color::YELLOW << "  Bellman-Ford : " << Color::RESET
         << bfTime << " ns\n\n";

    if (negCycle)
        printWarning("Negative-weight cycle detected by Bellman-Ford!");

    cout << Color::BOLD << "Analysis:\n" << Color::RESET;
    cout << "  Dijkstra     — Time: O((V+E) log V)  Space: O(V)  Uses a min-heap\n";
    cout << "  Bellman-Ford — Time: O(V x E)         Space: O(V)  Relaxes all edges\n\n";
    cout << "  Dijkstra is faster for non-negative weights (our case).\n";
    cout << "  Bellman-Ford is safer: detects negative-weight cycles and\n";
    cout << "  handles graphs where Dijkstra might give wrong results.\n";
    cout << "  Both produce identical results on this network.\n";
}



void Graph::clear() {
    suspects.clear();
    adjList.clear();
    nextId = 1;
}

// Pre-loaded demo case: "Operation Blackswan"
// A fictional Pakistani criminal network with real-looking data
void Graph::loadSampleCase() {
    clear();

    int ali    = addSuspect("Ali Khan",       35, "Drug Trafficking, Extortion",  CRITICAL, "Pakistani", "Lahore");
    int hassan = addSuspect("Hassan Malik",   28, "Money Laundering",             HIGH,     "Pakistani", "Karachi");
    int tariq  = addSuspect("Tariq Bashir",   42, "Fraud, Forgery",               HIGH,     "Pakistani", "Islamabad");
    int zubair = addSuspect("Zubair Ahmed",   31, "Arms Dealing",                 CRITICAL, "Pakistani", "Peshawar");
    int nadia  = addSuspect("Nadia Hussain",  26, "Identity Theft",               MEDIUM,   "Pakistani", "Lahore");
    int imran  = addSuspect("Imran Shah",     38, "Cybercrime, Hacking",          HIGH,     "Pakistani", "Rawalpindi");
    int sana   = addSuspect("Sana Akhtar",    24, "No prior record",              LOW,      "Pakistani", "Lahore");
    int kamran = addSuspect("Kamran Qureshi", 45, "Robbery, Murder",              CRITICAL, "Pakistani", "Karachi");

    // Connections — note that some form cycles (criminal rings)
    addRelationship(ali,    hassan, 9, "TRANSACTION", "2024-01-15");
    addRelationship(ali,    zubair, 8, "MEETING",     "2024-02-20");
    addRelationship(hassan, tariq,  7, "CALL",        "2024-01-20");
    addRelationship(tariq,  nadia,  5, "ASSOCIATE",   "2024-03-10");
    addRelationship(nadia,  imran,  6, "CALL",        "2024-03-15");
    addRelationship(imran,  ali,    7, "MEETING",     "2024-04-01");  // cycle: imran->ali
    addRelationship(zubair, kamran, 9, "TRANSACTION", "2024-02-25");
    addRelationship(kamran, ali,    8, "MEETING",     "2024-03-05");  // cycle: kamran->ali
    addRelationship(sana,   nadia,  3, "ASSOCIATE",   "2024-04-10");
    addRelationship(tariq,  kamran, 6, "CALL",        "2024-01-30");
    addRelationship(hassan, imran,  5, "CALL",        "2024-02-10");
}
