/*
 * ============================================================
 *  CrimeNet — Criminal Network Investigation System
 *  DSA Semester Project | Graph Algorithms
 * ============================================================
 *
 *  Data Structures : Weighted Directed Graph (Adjacency List)
 *  Algorithms      : BFS, DFS, Dijkstra, Kosaraju SCC,
 *                    Cycle Detection, Degree Centrality
 *
 *  Compile:
 *    g++ -std=c++17 main.cpp Graph.cpp CaseManager.cpp -o crimenet
 *
 *  Run:
 *    ./crimenet
 *    (Try option 17 first to load the demo case)
 * ============================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "Graph.h"
#include "Utils.h"
#include "CaseManager.h"
using namespace std;

// Global instances — fine for a project this size
Graph       investigation;
CaseManager caseManager;

// ============================================================
//  Banner
// ============================================================
void displayBanner() {
    cout << Color::RED << Color::BOLD << R"(
  ██████╗██████╗ ██╗███╗   ███╗███████╗███╗   ██╗███████╗████████╗
 ██╔════╝██╔══██╗██║████╗ ████║██╔════╝████╗  ██║██╔════╝╚══██╔══╝
 ██║     ██████╔╝██║██╔████╔██║█████╗  ██╔██╗ ██║█████╗     ██║
 ██║     ██╔══██╗██║██║╚██╔╝██║██╔══╝  ██║╚██╗██║██╔══╝     ██║
 ╚██████╗██║  ██║██║██║ ╚═╝ ██║███████╗██║ ╚████║███████╗   ██║
  ╚═════╝╚═╝  ╚═╝╚═╝╚═╝     ╚═╝╚══════╝╚═╝  ╚═══╝╚══════╝   ╚═╝
)" << Color::RESET;
    cout << Color::CYAN  << "         Criminal Network Investigation System\n";
    cout << Color::YELLOW << "         Advanced Graph-Based Analysis Platform\n" << Color::RESET;
    cout << "\n";
}

// ============================================================
//  Main Menu
// ============================================================
void showMenu() {
    cout << Color::CYAN << Color::BOLD;
    cout << "\n╔══════════════════════════════════════════════╗\n";
    cout << "║       INVESTIGATION CONTROL PANEL            ║\n";
    cout << "╠══════════════════════════════════════════════╣\n";
    cout << "║  SUSPECT MANAGEMENT                          ║\n";
    cout << "║   [1]  Add Suspect                           ║\n";
    cout << "║   [2]  View All Suspects                     ║\n";
    cout << "║   [3]  Update Suspect Profile                ║\n";
    cout << "║   [4]  Remove Suspect                        ║\n";
    cout << "╠══════════════════════════════════════════════╣\n";
    cout << "║  NETWORK MANAGEMENT                          ║\n";
    cout << "║   [5]  Add Relationship Between Suspects     ║\n";
    cout << "║   [6]  View Network Map (ASCII Visual)       ║\n";
    cout << "╠══════════════════════════════════════════════╣\n";
    cout << "║  INVESTIGATION TOOLS                         ║\n";
    cout << "║   [7]  Find Connection Path  (BFS)           ║\n";
    cout << "║   [8]  Trace Connection Chain (DFS)          ║\n";
    cout << "║   [9]  Detect Criminal Rings (Cycle Det.)    ║\n";
    cout << "║  [10]  Find Criminal Gangs   (SCC)           ║\n";
    cout << "║  [11]  Shortest Path — Dijkstra              ║\n";
    cout << "║  [12]  Identify Kingpin (Centrality)         ║\n";
    cout << "║  [13]  Risk Assessment Report                ║\n";
    cout << "║  [14]  BFS vs DFS Performance Comparison     ║\n";
    cout << "║  [19]  Bellman-Ford vs Dijkstra Comparison   ║\n";
    cout << "║  [20]  Complexity Reference (All Algorithms) ║\n";
    cout << "╠══════════════════════════════════════════════╣\n";
    cout << "║  CASE MANAGEMENT                             ║\n";
    cout << "║  [15]  Save Current Case                     ║\n";
    cout << "║  [16]  Load Saved Case                       ║\n";
    cout << "║  [17]  Load Demo Case (Operation Blackswan)  ║\n";
    cout << "║  [18]  Case Statistics                       ║\n";
    cout << "╠══════════════════════════════════════════════╣\n";
    cout << "║   [0]  Exit                                  ║\n";
    cout << "╚══════════════════════════════════════════════╝\n"
         << Color::RESET;
    cout << Color::YELLOW << "\n  Enter choice: " << Color::RESET;
}

// ============================================================
//  Suspect Management
// ============================================================
void addSuspect() {
    printHeader("ADD NEW SUSPECT");

    string name, record, nationality, location;
    int age, riskChoice;

    cout << "  Full Name            : "; cin.ignore(); getline(cin, name);
    cout << "  Age                  : "; cin >> age;
    cin.ignore();
    cout << "  Criminal Record      : "; getline(cin, record);
    cout << "  Nationality          : "; getline(cin, nationality);
    cout << "  Last Known Location  : "; getline(cin, location);
    cout << "  Risk Level\n";
    cout << "    0 = LOW  1 = MEDIUM  2 = HIGH  3 = CRITICAL\n";
    cout << "  Choice: "; cin >> riskChoice;

    if (riskChoice < 0 || riskChoice > 3) riskChoice = 0;

    int id = investigation.addSuspect(name, age, record,
                                       (RiskLevel)riskChoice,
                                       nationality, location);
    printSuccess("Suspect added. Assigned ID: " + to_string(id));
}

void viewAllSuspects() {
    printHeader("SUSPECT DATABASE");

    auto suspects = investigation.getAllSuspects();
    if (suspects.empty()) {
        printWarning("No suspects in the database.");
        return;
    }

    cout << Color::BOLD << left
         << setw(5)  << "ID"
         << setw(22) << "Name"
         << setw(5)  << "Age"
         << setw(12) << "Risk"
         << setw(16) << "Location"
         << "Criminal Record\n" << Color::RESET;
    printSeparator();

    for (auto& [id, s] : suspects) {
        cout << left
             << setw(5)  << id
             << setw(22) << s.name
             << setw(5)  << s.age
             << getRiskColor(s.getRiskString())
             << setw(12) << s.getRiskString()
             << Color::RESET
             << setw(16) << s.lastKnownLocation
             << s.criminalRecord << "\n";
    }
    cout << "\n";
}

void updateSuspect() {
    printHeader("UPDATE SUSPECT PROFILE");
    viewAllSuspects();

    int id;
    cout << "Enter Suspect ID to update: "; cin >> id;

    if (!investigation.suspectExists(id)) {
        printError("Suspect not found.");
        return;
    }

    Suspect s = investigation.getSuspect(id);
    cout << "\n  Leave blank to keep the current value.\n\n";
    string input;
    cin.ignore();

    cout << "  Name [" << s.name << "]: ";
    getline(cin, input);
    if (!input.empty()) s.name = input;

    cout << "  Criminal Record [" << s.criminalRecord << "]: ";
    getline(cin, input);
    if (!input.empty()) s.criminalRecord = input;

    cout << "  Location [" << s.lastKnownLocation << "]: ";
    getline(cin, input);
    if (!input.empty()) s.lastKnownLocation = input;

    cout << "  Risk (0-3) [" << (int)s.riskLevel << "]: ";
    getline(cin, input);
    if (!input.empty()) s.riskLevel = (RiskLevel)stoi(input);

    investigation.updateSuspect(id, s);
    printSuccess("Profile updated.");
}

void removeSuspect() {
    viewAllSuspects();
    int id;
    cout << "Enter Suspect ID to remove: "; cin >> id;
    if (investigation.removeSuspect(id))
        printSuccess("Suspect and all associated relationships removed.");
    else
        printError("Suspect not found.");
}

// ============================================================
//  Relationship Management
// ============================================================
void addRelationship() {
    printHeader("ADD RELATIONSHIP");

    if (investigation.getSuspectCount() < 2) {
        printError("Need at least 2 suspects. Add more first.");
        return;
    }

    viewAllSuspects();

    int fromId, toId, weight, typeChoice;
    cout << "From Suspect ID : "; cin >> fromId;
    cout << "To Suspect ID   : "; cin >> toId;

    if (!investigation.suspectExists(fromId) || !investigation.suspectExists(toId)) {
        printError("One or both IDs are invalid.");
        return;
    }

    cout << "Connection Strength (1-10): "; cin >> weight;
    weight = max(1, min(10, weight));

    cout << "Relationship Type:\n";
    cout << "  [1] CALL\n  [2] MEETING\n  [3] TRANSACTION\n  [4] ASSOCIATE\n";
    cout << "Choice: "; cin >> typeChoice;

    string type;
    switch (typeChoice) {
        case 1:  type = "CALL";        break;
        case 2:  type = "MEETING";     break;
        case 3:  type = "TRANSACTION"; break;
        default: type = "ASSOCIATE";   break;
    }

    string date;
    cin.ignore();
    cout << "Date (YYYY-MM-DD): "; getline(cin, date);

    if (investigation.addRelationship(fromId, toId, weight, type, date)) {
        Suspect from = investigation.getSuspect(fromId);
        Suspect to   = investigation.getSuspect(toId);
        printSuccess(from.name + " --[" + type + "]--> " + to.name + " added.");
    } else {
        printError("Failed to add relationship.");
    }
}

// ============================================================
//  Investigation Tools
// ============================================================
void findConnection() {
    printHeader("FIND CONNECTION — BFS");
    viewAllSuspects();

    int fromId, toId;
    cout << "From Suspect ID: "; cin >> fromId;
    cout << "To Suspect ID  : "; cin >> toId;

    vector<int> path = investigation.BFS(fromId, toId);

    if (path.empty()) {
        printWarning("No connection found between these suspects.");
        return;
    }

    printSuccess("Connection found — " + to_string(path.size()-1) + " degree(s) of separation");
    cout << "\n";

    for (size_t i = 0; i < path.size(); i++) {
        Suspect s = investigation.getSuspect(path[i]);
        cout << getRiskColor(s.getRiskString())
             << "[" << s.name << "]" << Color::RESET;
        if (i < path.size()-1) cout << Color::CYAN << " ──► " << Color::RESET;
    }
    cout << "\n\n";
    cout << Color::YELLOW << "Degrees of separation: " << path.size()-1 << Color::RESET << "\n";
}

void traceChain() {
    printHeader("TRACE CONNECTION CHAIN — DFS");
    viewAllSuspects();

    int fromId, toId;
    cout << "From Suspect ID: "; cin >> fromId;
    cout << "To Suspect ID  : "; cin >> toId;

    vector<int> path = investigation.DFS(fromId, toId);

    if (path.empty()) {
        printWarning("No connection chain found.");
        return;
    }

    printSuccess("Chain traced via DFS:");
    cout << "\n";
    for (size_t i = 0; i < path.size(); i++) {
        Suspect s = investigation.getSuspect(path[i]);
        cout << "  " << i+1 << ".  "
             << getRiskColor(s.getRiskString())
             << s.name << Color::RESET
             << "  (" << s.getRiskString() << " | " << s.lastKnownLocation << ")\n";
    }
}

void detectRings() {
    printHeader("DETECT CRIMINAL RINGS — CYCLE DETECTION");

    vector<int> cycle;
    bool found = investigation.detectCycle(cycle);

    if (!found) {
        printSuccess("No criminal rings detected in this network.");
        return;
    }

    printWarning("CRIMINAL RING DETECTED!");
    cout << "\n" << Color::RED << "  Ring members:\n" << Color::RESET;

    for (size_t i = 0; i < cycle.size(); i++) {
        if (!investigation.suspectExists(cycle[i])) continue;
        Suspect s = investigation.getSuspect(cycle[i]);
        cout << Color::RED << "  [" << s.name << "]" << Color::RESET;
        if (i < cycle.size()-1) cout << Color::CYAN << " ──► " << Color::RESET;
    }
    cout << "\n\n";
    printInfo("These suspects form a closed network — mutual protection group.");
}

void findGangs() {
    printHeader("CRIMINAL GANGS — STRONGLY CONNECTED COMPONENTS");

    vector<vector<int>> sccs = investigation.findSCC();

    if (sccs.empty()) {
        printInfo("No strongly connected sub-networks found.");
        printInfo("(No pair of suspects can reach each other mutually.)");
        return;
    }

    cout << Color::BOLD << "Found " << sccs.size()
         << " criminal gang(s):\n\n" << Color::RESET;

    for (size_t i = 0; i < sccs.size(); i++) {
        cout << Color::RED << Color::BOLD
             << "  Gang #" << i+1 << Color::RESET
             << " (" << sccs[i].size() << " members):\n";
        for (int id : sccs[i]) {
            Suspect s = investigation.getSuspect(id);
            cout << "    • " << getRiskColor(s.getRiskString())
                 << s.name << Color::RESET
                 << " [" << s.getRiskString() << "] — " << s.lastKnownLocation << "\n";
        }
        cout << "\n";
    }
}

void shortestPath() {
    printHeader("SHORTEST INVESTIGATION PATH — DIJKSTRA");
    viewAllSuspects();

    int startId;
    cout << "Start from Suspect ID: "; cin >> startId;

    if (!investigation.suspectExists(startId)) {
        printError("Suspect not found.");
        return;
    }

    auto distances = investigation.dijkstra(startId);
    Suspect start  = investigation.getSuspect(startId);

    cout << "\n" << Color::BOLD
         << "Investigation paths from " << start.name << ":\n\n" << Color::RESET;

    cout << Color::BOLD << left
         << setw(22) << "Suspect"
         << setw(14) << "Cost"
         << "Risk Level\n" << Color::RESET;
    printSeparator();

    for (auto& [id, dist] : distances) {
        if (id == startId) continue;
        Suspect s       = investigation.getSuspect(id);
        string distStr  = (dist == INT_MAX) ? "UNREACHABLE" : to_string(dist);
        string distColor = (dist == INT_MAX) ? Color::MAGENTA : Color::WHITE;

        cout << left
             << setw(22) << s.name
             << distColor << setw(14) << distStr << Color::RESET
             << getRiskColor(s.getRiskString())
             << s.getRiskString() << Color::RESET << "\n";
    }
    cout << "\n";
    printInfo("Lower cost = stronger connection path to that suspect.");
}

void identifyKingpin() {
    printHeader("KINGPIN IDENTIFICATION — CENTRALITY ANALYSIS");

    int kingpinId = investigation.findKingpin();

    if (kingpinId == -1) {
        printWarning("No suspects in database.");
        return;
    }

    Suspect k = investigation.getSuspect(kingpinId);

    cout << Color::RED << Color::BOLD << "\n  ★  KINGPIN IDENTIFIED  ★\n\n" << Color::RESET;
    cout << "  Name              :  " << Color::BOLD << k.name      << Color::RESET << "\n";
    cout << "  ID                :  " << k.id                                        << "\n";
    cout << "  Age               :  " << k.age                                       << "\n";
    cout << "  Risk Level        :  " << getRiskColor(k.getRiskString())
                                       << k.getRiskString() << Color::RESET          << "\n";
    cout << "  Nationality       :  " << k.nationality                               << "\n";
    cout << "  Last Location     :  " << k.lastKnownLocation                        << "\n";
    cout << "  Criminal Record   :  " << k.criminalRecord                           << "\n\n";

    cout << Color::YELLOW
         << "  This suspect has the highest combined degree (in + out)\n"
         << "  in the network, making them the likely central coordinator.\n"
         << Color::RESET;
}

void performanceCompare() {
    if (investigation.getSuspectCount() < 2) {
        printError("Load a case first (option 17) before running comparison.");
        return;
    }
    viewAllSuspects();

    int a, b;
    cout << "Compare BFS vs DFS from ID: "; cin >> a;
    cout << "To ID                     : "; cin >> b;
    investigation.performanceComparison(a, b);
}

// ============================================================
//  Case Management
// ============================================================
void saveCase() {
    string name;
    cin.ignore();
    cout << "Case name to save (no spaces): "; getline(cin, name);
    if (name.empty()) { printError("Name cannot be empty."); return; }

    if (caseManager.saveCase(investigation, name))
        printSuccess("Saved as: cases/" + name + ".crimenet");
    else
        printError("Could not save. Check write permissions.");
}

void loadCase() {
    caseManager.listSavedCases();
    string name;
    cin.ignore();
    cout << "Case name to load: "; getline(cin, name);
    if (name.empty()) { printError("Name cannot be empty."); return; }

    if (caseManager.loadCase(investigation, name))
        printSuccess("Case loaded: " + name +
                     " (" + to_string(investigation.getSuspectCount()) + " suspects, " +
                     to_string(investigation.getRelationshipCount()) + " relationships)");
    else
        printError("Case not found or file is corrupted.");
}

void caseStatistics() {
    printHeader("CASE STATISTICS");

    auto suspects = investigation.getAllSuspects();

    int low = 0, med = 0, high = 0, crit = 0;
    for (auto& [id, s] : suspects) {
        switch (s.riskLevel) {
            case LOW:      low++;  break;
            case MEDIUM:   med++;  break;
            case HIGH:     high++; break;
            case CRITICAL: crit++; break;
        }
    }

    cout << "  Total Suspects     : " << investigation.getSuspectCount()      << "\n";
    cout << "  Total Connections  : " << investigation.getRelationshipCount() << "\n\n";

    cout << Color::GREEN   << "  LOW risk      : " << Color::RESET << low      << "\n";
    cout << Color::YELLOW  << "  MEDIUM risk   : " << Color::RESET << med      << "\n";
    cout << Color::RED     << "  HIGH risk     : " << Color::RESET << high     << "\n";
    cout << Color::BG_RED  << Color::WHITE
         << "  CRITICAL risk : " << Color::RESET << crit << "\n\n";
}

// ============================================================
//  Entry Point
// ============================================================
int main() {
    displayBanner();
    printInfo("Welcome to CrimeNet — Criminal Network Investigation System");
    printInfo("Try option [17] to load the demo case and explore features.\n");

    int choice;

    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            printError("Please enter a number.");
            continue;
        }

        cout << "\n";

        switch (choice) {
            case 0:
                cout << Color::CYAN << "\n  Investigation closed. Stay safe.\n\n" << Color::RESET;
                return 0;

            // Suspect management
            case 1:  addSuspect();    break;
            case 2:  viewAllSuspects(); break;
            case 3:  updateSuspect(); break;
            case 4:  removeSuspect(); break;

            // Network management
            case 5:  addRelationship();          break;
            case 6:  investigation.printNetworkMap(); break;

            // Investigation tools
            case 7:  findConnection();           break;
            case 8:  traceChain();               break;
            case 9:  detectRings();              break;
            case 10: findGangs();                break;
            case 11: shortestPath();             break;
            case 12: identifyKingpin();          break;
            case 13: investigation.riskAssessment();   break;
            case 14: performanceCompare();       break;

            // Case management
            case 15: saveCase(); break;
            case 16: loadCase(); break;
            case 17:
                investigation.loadSampleCase();
                printSuccess("Demo case loaded: Operation Blackswan");
                printInfo("8 suspects, 11 relationships — ready for investigation.");
                break;
            case 18: caseStatistics(); break;

            case 19: {
                if (investigation.getSuspectCount() < 2) {
                    printError("Load a case first (option 17).");
                    break;
                }
                viewAllSuspects();
                int src;
                cout << "Start from Suspect ID: "; cin >> src;
                investigation.dijkstraBellmanComparison(src);
                break;
            }

            case 20: {
                printHeader("ALGORITHM COMPLEXITY REFERENCE");
                cout << Color::BOLD << left
                     << setw(28) << "Algorithm"
                     << setw(22) << "Time Complexity"
                     << setw(16) << "Space"
                     << "Use Case\n" << Color::RESET;
                printSeparator();
                auto row = [](const string& algo, const string& time,
                              const string& space, const string& use) {
                    cout << left << setw(28) << algo
                         << Color::CYAN  << setw(22) << time  << Color::RESET
                         << Color::GREEN << setw(16) << space << Color::RESET
                         << use << "\n";
                };
                row("BFS",              "O(V + E)",         "O(V)", "Shortest hops between suspects");
                row("DFS",              "O(V + E)",         "O(V)", "Deep connection chain tracing");
                row("Dijkstra",         "O((V+E) log V)",   "O(V)", "Shortest weighted path");
                row("Bellman-Ford",     "O(V x E)",         "O(V)", "Weighted path + cycle detect");
                row("Cycle Detection",  "O(V + E)",         "O(V)", "Find criminal rings");
                row("Kosaraju SCC",     "O(V + E)",         "O(V+E)","Criminal gang clusters");
                row("Degree Centrality","O(V + E)",         "O(V)", "Identify kingpin");
                row("Risk Assessment",  "O(V + E)",         "O(V)", "Score all suspects");
                cout << "\n";
                cout << Color::YELLOW << "  V = number of suspects, E = number of relationships\n" << Color::RESET;
                cout << Color::BLUE   << "  Data Structure: Weighted Directed Graph (Adjacency List)\n" << Color::RESET;
                cout << "  Adjacency List Space: O(V + E)\n";
                break;
            }

            default:
                printError("Invalid option. Please choose 0-20.");
        }

        waitForEnter();
    }

    return 0;
}
