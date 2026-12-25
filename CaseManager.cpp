#include "CaseManager.h"
#include "Utils.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Try to include filesystem — C++17 required
#if __has_include(<filesystem>)
    #include <filesystem>
    namespace fs = std::filesystem;
    #define HAS_FILESYSTEM 1
#else
    #define HAS_FILESYSTEM 0
#endif

using namespace std;

CaseManager::CaseManager(const string& dir) : casesDir(dir) {
#if HAS_FILESYSTEM
    fs::create_directories(dir);
#else
    // Fallback for older compilers — just try system mkdir
    system(("mkdir -p " + dir).c_str());
#endif
}

// ---- Save ----
// Writes all suspects and relationships to a .crimenet file.
// Format is pipe-delimited so it's easy to read and debug manually.
bool CaseManager::saveCase(const Graph& graph, const string& caseName) {
    string path = casesDir + caseName + ".crimenet";
    ofstream file(path);

    if (!file.is_open()) {
        return false;
    }

    auto suspects = graph.getAllSuspects();
    auto adjList  = graph.getAdjList();

    // Write suspect section
    file << "SUSPECTS " << suspects.size() << "\n";
    for (auto& [id, s] : suspects) {
        file << id           << "|"
             << s.name       << "|"
             << s.age        << "|"
             << s.criminalRecord << "|"
             << (int)s.riskLevel << "|"
             << s.nationality    << "|"
             << s.lastKnownLocation << "\n";
    }

    // Write relationship section
    int totalRels = graph.getRelationshipCount();
    file << "RELATIONSHIPS " << totalRels << "\n";
    for (auto& [fromId, rels] : adjList) {
        for (const auto& rel : rels) {
            file << fromId    << "|"
                 << rel.toId  << "|"
                 << rel.weight << "|"
                 << rel.type  << "|"
                 << rel.date  << "\n";
        }
    }

    file.close();
    return true;
}

// ---- Load ----
// Reads suspects first, then relationships.
// We need an ID mapping because re-added suspects get new IDs.
bool CaseManager::loadCase(Graph& graph, const string& caseName) {
    string path = casesDir + caseName + ".crimenet";
    ifstream file(path);

    if (!file.is_open()) return false;

    graph.clear();

    string line;
    unordered_map<int, int> idMap; // file_id -> newly assigned id

    // --- Read suspects ---
    if (!getline(file, line)) return false;

    int suspectCount = 0;
    try { suspectCount = stoi(line.substr(9)); }
    catch (...) { return false; }

    for (int i = 0; i < suspectCount; i++) {
        if (!getline(file, line)) break;

        stringstream ss(line);
        vector<string> parts;
        string token;
        while (getline(ss, token, '|')) parts.push_back(token);
        if (parts.size() < 7) continue;

        int       fileId     = stoi(parts[0]);
        string    name       = parts[1];
        int       age        = stoi(parts[2]);
        string    record     = parts[3];
        RiskLevel risk       = (RiskLevel)stoi(parts[4]);
        string    nationality = parts[5];
        string    location   = parts[6];

        int newId = graph.addSuspect(name, age, record, risk, nationality, location);
        idMap[fileId] = newId;
    }

    // --- Read relationships ---
    if (!getline(file, line)) return true; // suspects loaded, just no relationships

    int relCount = 0;
    try { relCount = stoi(line.substr(14)); }
    catch (...) { return true; }

    for (int i = 0; i < relCount; i++) {
        if (!getline(file, line)) break;

        stringstream ss(line);
        vector<string> parts;
        string token;
        while (getline(ss, token, '|')) parts.push_back(token);
        if (parts.size() < 5) continue;

        int fromId = idMap.count(stoi(parts[0])) ? idMap[stoi(parts[0])] : -1;
        int toId   = idMap.count(stoi(parts[1])) ? idMap[stoi(parts[1])] : -1;
        if (fromId == -1 || toId == -1) continue;

        int    weight = stoi(parts[2]);
        string type   = parts[3];
        string date   = parts[4];

        graph.addRelationship(fromId, toId, weight, type, date);
    }

    file.close();
    return true;
}

// ---- List saved cases ----
void CaseManager::listSavedCases() {
    printHeader("SAVED INVESTIGATION CASES");

#if HAS_FILESYSTEM
    if (!fs::exists(casesDir)) {
        printWarning("No cases directory found.");
        return;
    }

    bool found = false;
    for (const auto& entry : fs::directory_iterator(casesDir)) {
        if (entry.path().extension() == ".crimenet") {
            cout << Color::GREEN << "  → " << Color::RESET
                 << entry.path().stem().string() << "\n";
            found = true;
        }
    }
    if (!found) printWarning("No saved cases found.");
#else
    printInfo("Filesystem listing not available on this compiler.");
    printInfo("Try loading by typing the case name directly.");
#endif
}
