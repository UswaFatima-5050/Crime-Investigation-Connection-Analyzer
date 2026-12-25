#pragma once
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ANSI escape codes for colored terminal output
// These make the console output look much more professional
namespace Color {
    const string RESET   = "\033[0m";
    const string RED     = "\033[31m";
    const string GREEN   = "\033[32m";
    const string YELLOW  = "\033[33m";
    const string BLUE    = "\033[34m";
    const string MAGENTA = "\033[35m";
    const string CYAN    = "\033[36m";
    const string WHITE   = "\033[37m";
    const string BOLD    = "\033[1m";
    const string BG_RED  = "\033[41m";
    const string BG_DARK = "\033[40m";
}

// ---- Display helpers ----

inline void printHeader(const string& title) {
    cout << "\n" << Color::CYAN << Color::BOLD;
    cout << "╔══════════════════════════════════════════════════╗\n";
    cout << "║  " << left << setw(48) << title << "║\n";
    cout << "╚══════════════════════════════════════════════════╝"
         << Color::RESET << "\n\n";
}

inline void printSuccess(const string& msg) {
    cout << Color::GREEN << "[✓] " << msg << Color::RESET << "\n";
}

inline void printError(const string& msg) {
    cout << Color::RED << "[✗] " << msg << Color::RESET << "\n";
}

inline void printWarning(const string& msg) {
    cout << Color::YELLOW << "[!] " << msg << Color::RESET << "\n";
}

inline void printInfo(const string& msg) {
    cout << Color::BLUE << "[i] " << msg << Color::RESET << "\n";
}

inline void printSeparator() {
    cout << Color::CYAN << string(52, '-') << Color::RESET << "\n";
}

// Returns the appropriate color string for a given risk level
inline string getRiskColor(const string& risk) {
    if (risk == "CRITICAL") return Color::BG_RED + Color::WHITE + Color::BOLD;
    if (risk == "HIGH")     return Color::RED + Color::BOLD;
    if (risk == "MEDIUM")   return Color::YELLOW;
    return Color::GREEN;
}

// Pause and wait for the user to press Enter before continuing
inline void waitForEnter() {
    cout << "\n" << Color::YELLOW << "Press Enter to continue..." << Color::RESET;
    cin.ignore();
    cin.get();
}
