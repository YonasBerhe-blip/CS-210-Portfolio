#ifndef ITEMTRACKER_H
#define ITEMTRACKER_H

#include <string>
#include <map>

using namespace std;

/**
 * ItemTracker class manages reading grocery purchase logs,
 * tallying item frequencies using a map, writing a backup file,
 * and displaying frequency reports or text-based histograms.
 */
class ItemTracker {
private:
    // Stores each grocery item name mapped to its purchase count
    map<string, int> itemFrequencies;

    // Helper method to normalize item names for case-insensitive lookups
    string ToTitleCase(const string& input) const;

public:
    // Constructor initializes the tracker and loads data automatically
    ItemTracker(const string& inputFileName, const string& backupFileName);

    // Reads the input text file and populates itemFrequencies
    bool LoadDataFromFile(const string& fileName);

    // Writes accumulated item frequencies to frequency.dat
    bool SaveBackupFile(const string& fileName) const;

    // Menu Option 1: Returns the frequency of a specific item
    int GetItemFrequency(const string& itemName) const;

    // Menu Option 2: Prints every item along with its numeric count
    void PrintAllFrequencies() const;

    // Menu Option 3: Prints a text-based asterisk histogram of item frequencies
    void PrintHistogram() const;
};

#endif // ITEMTRACKER_H
