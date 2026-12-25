#pragma once
#include "Graph.h"
#include <string>
using namespace std;

/*
 * CaseManager.h
 *
 * Handles saving and loading investigation cases to disk.
 * Files use a simple pipe-delimited format (.crimenet extension)
 * so they're human-readable and easy to debug.
 *
 * File format:
 *   SUSPECTS <count>
 *   id|name|age|record|riskLevel|nationality|location
 *   ...
 *   RELATIONSHIPS <count>
 *   fromId|toId|weight|type|date
 *   ...
 */
class CaseManager {
private:
    string casesDir;

public:
    explicit CaseManager(const string& dir = "cases/");

    bool saveCase(const Graph& graph, const string& caseName);
    bool loadCase(Graph& graph, const string& caseName);
    void listSavedCases();
};
