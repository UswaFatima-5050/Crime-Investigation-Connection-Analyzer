#pragma once
#include <string>
using namespace std;

// Risk levels go from low to critical - pretty self explanatory
enum RiskLevel { LOW = 0, MEDIUM = 1, HIGH = 2, CRITICAL = 3 };

// Each person in our investigation database
struct Suspect {
    int    id;
    string name;
    int    age;
    string criminalRecord;
    RiskLevel riskLevel;
    string nationality;
    string lastKnownLocation;

    Suspect() : id(-1), age(0), riskLevel(LOW) {}

    Suspect(int id, string name, int age, string record,
            RiskLevel risk, string nationality, string location)
        : id(id), name(name), age(age), criminalRecord(record),
          riskLevel(risk), nationality(nationality), lastKnownLocation(location) {}

    string getRiskString() const {
        if (riskLevel == CRITICAL) return "CRITICAL";
        if (riskLevel == HIGH)     return "HIGH";
        if (riskLevel == MEDIUM)   return "MEDIUM";
        return "LOW";
    }

    // Convert string back to enum (used when loading from file)
    static RiskLevel riskFromString(const string& s) {
        if (s == "CRITICAL") return CRITICAL;
        if (s == "HIGH")     return HIGH;
        if (s == "MEDIUM")   return MEDIUM;
        return LOW;
    }
};

// A directed edge between two suspects
struct Relationship {
    int    toId;
    int    weight;   // connection strength: 1 (barely connected) to 10 (very close)
    string type;     // CALL, MEETING, TRANSACTION, or ASSOCIATE
    string date;     // when this connection was first observed

    Relationship(int toId, int weight, string type, string date)
        : toId(toId), weight(weight), type(type), date(date) {}
};
