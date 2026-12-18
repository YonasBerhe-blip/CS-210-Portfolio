#include "ItemTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>

using namespace std;

// Constructor loads the grocery log and immediately generates the backup file
ItemTracker::ItemTracker(const string& inputFileName, const string& backupFileName) {
    if (LoadDataFromFile(inputFileName)) {
        SaveBackupFile(backupFileName);
    }
}

// Converts a string to Title Case (e.g., "potatoes" -> "Potatoes") so lookups match file format
string ItemTracker::ToTitleCase(const string& input) const {
    if (input.empty()) {
        return "";
    }
    string formatted = input;
    formatted[0] = static_cast<char>(toupper(static_cast<unsigned char>(formatted[0])));
    for (size_t i = 1; i < formatted.length(); ++i) {
        formatted[i] = static_cast<char>(tolower(static_cast<unsigned char>(formatted[i])));
    }
    return formatted;
}

// Opens the input file and increments the frequency count for each grocery item
bool ItemTracker::LoadDataFromFile(const string& fileName) {
    ifstream inFile(fileName);
    if (!inFile.is_open()) {
        cerr << "Error: Could not open input file '" << fileName << "'." << endl;
        return false;
    }

    string currentItem;
    while (inFile >> currentItem) {
        string normalizedItem = ToTitleCase(currentItem);
        itemFrequencies[normalizedItem]++;
    }

    inFile.close();
    return true;
}

// Writes all item names and counts to frequency.dat without user intervention
bool ItemTracker::SaveBackupFile(const string& fileName) const {
    ofstream outFile(fileName);
    if (!outFile.is_open()) {
        cerr << "Error: Could not create backup file '" << fileName << "'." << endl;
        return false;
    }

    for (const auto& pair : itemFrequencies) {
        outFile << pair.first << " " << pair.second << endl;
    }

    outFile.close();
    return true;
}

// Searches the map for the requested item and returns its count (0 if not found)
int ItemTracker::GetItemFrequency(const string& itemName) const {
    string searchKey = ToTitleCase(itemName);
    auto it = itemFrequencies.find(searchKey);
    if (it != itemFrequencies.end()) {
        return it->second;
    }
    return 0;
}

// Displays all recorded items and their numeric frequencies
void ItemTracker::PrintAllFrequencies() const {
    cout << "\n--- Daily Item Purchase Frequencies ---" << endl;
    if (itemFrequencies.empty()) {
        cout << "No item data available." << endl;
        return;
    }

    for (const auto& pair : itemFrequencies) {
        cout << left << setw(16) << pair.first << " " << pair.second << endl;
    }
}

// Displays a visual histogram using asterisks to represent item purchase counts
void ItemTracker::PrintHistogram() const {
    cout << "\n--- Daily Item Purchase Histogram ---" << endl;
    if (itemFrequencies.empty()) {
        cout << "No item data available." << endl;
        return;
    }

    for (const auto& pair : itemFrequencies) {
        cout << left << setw(16) << pair.first << " ";
        for (int i = 0; i < pair.second; ++i) {
            cout << "*";
        }
        cout << endl;
    }
}
