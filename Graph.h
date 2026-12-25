#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <climits>
#include "Suspect.h"
using namespace std;

/*
 * Graph.h - Core data structure for the investigation network
 *
 * We use a weighted directed graph with an adjacency list.
 * Each node is a Suspect, each edge is a Relationship.
 * Direction matters: A->B means A has a known connection TO B.
 *
 * Algorithms implemented:
 *   - BFS  : shortest path (fewest hops) between two suspects
 *   - DFS  : deep trace through the network from one suspect
 *   - Dijkstra   : weighted shortest path (by connection strength)
 *   - Cycle Det  : finds criminal rings (back-edge detection)
 *   - Kosaraju   : Strongly Connected Components = tightly-knit gangs
 *   - Centrality : find the kingpin (highest degree node)
 */
class Graph {
private:
    unordered_map<int, Suspect>              suspects;
    unordered_map<int, vector<Relationship>> adjList;
    int nextId;

    // --- Private helpers for algorithms ---

    // Kosaraju Step 1: forward DFS, push to finish-order stack
    void dfsForward(int v,
                    unordered_map<int, bool>& visited,
                    vector<int>& order);

    // Kosaraju Step 2: reverse DFS to collect one SCC
    void dfsReverse(int v,
                    unordered_map<int, vector<int>>& revAdj,
                    unordered_map<int, bool>& visited,
                    vector<int>& component);

    // Cycle detection DFS with recursion stack tracking
    bool dfsCycle(int v,
                  unordered_map<int, bool>& visited,
                  unordered_map<int, bool>& recStack,
                  vector<int>& cyclePath);

public:
    Graph();

    // ---- Basic Operations ----
    int  addSuspect(const string& name, int age, const string& record,
                    RiskLevel risk, const string& nationality, const string& location);

    bool addRelationship(int fromId, int toId, int weight,
                         const string& type, const string& date);

    bool    suspectExists(int id) const;
    Suspect getSuspect(int id) const;
    void    updateSuspect(int id, const Suspect& updated);
    bool    removeSuspect(int id);
    int     getSuspectCount() const;
    int     getRelationshipCount() const;

    // Getters used by CaseManager for file I/O
    unordered_map<int, Suspect>              getAllSuspects() const;
    unordered_map<int, vector<Relationship>> getAdjList()    const;

    // ---- Algorithms ----

    // BFS: find shortest connection path (by number of hops)
    // Returns empty vector if no path exists
    vector<int> BFS(int startId, int targetId);

    // DFS: trace a connection chain from start to target
    // Returns empty vector if no path exists
    vector<int> DFS(int startId, int targetId);

    // Dijkstra: find shortest weighted path from one suspect to all others
    // Cost = 11 - weight (stronger connection = cheaper edge)
    unordered_map<int, int> dijkstra(int startId);

    // Kosaraju's: find Strongly Connected Components (criminal gangs)
    // Only returns components with more than 1 member
    vector<vector<int>> findSCC();

    // Cycle detection using DFS + recursion stack
    // Fills cyclePath with the cycle nodes if one is found
    bool detectCycle(vector<int>& cyclePath);

    // Find the suspect with the highest total degree (in + out)
    // That's the likely "kingpin" of the network
    int findKingpin();

    // Print risk scores based on connections to high-risk suspects
    void riskAssessment();

    // ASCII tree-style visualization of the adjacency list
    void printNetworkMap();

    // Time BFS and DFS side by side and explain the difference
    void performanceComparison(int startId, int targetId);

    // Bellman-Ford: shortest weighted path tolerating negative weights
    // Cost = 11 - weight, same as Dijkstra.
    // Returns empty map if a negative-weight cycle is detected.
    // Time:  O(V * E)
    // Space: O(V)
    unordered_map<int, int> bellmanFord(int startId, bool& hasNegativeCycle);

    // Compare Dijkstra vs Bellman-Ford on the same source
    void dijkstraBellmanComparison(int startId);

    // ---- Utility ----
    void clear();
    void loadSampleCase(); // pre-loads "Operation Blackswan" for demo
};
