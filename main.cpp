#include <iostream>
#include <string>
#include <limits>
#include "ItemTracker.h"

using namespace std;

// Displays the main user menu for Corner Grocer
void DisplayMenu() {
    cout << "\n==========================================" << endl;
    cout << "       CORNER GROCER ITEM TRACKER" << endl;
    cout << "==========================================" << endl;
    cout << "1. Search for an individual item frequency" << endl;
    cout << "2. Display all item frequencies" << endl;
    cout << "3. Display item frequency histogram" << endl;
    cout << "4. Exit program" << endl;
    cout << "==========================================" << endl;
    cout << "Enter your choice (1-4): ";
}

// Validates that the user enters an integer between 1 and 4
int GetValidatedMenuChoice() {
    int choice;
    while (true) {
        if (cin >> choice && choice >= 1 && choice <= 4) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        } else {
            cout << "Invalid input. Please enter a number between 1 and 4: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";
    const string BACKUP_FILE = "frequency.dat";

    // Instantiate tracker; automatically reads input file and creates frequency.dat
    ItemTracker tracker(INPUT_FILE, BACKUP_FILE);

    int userChoice = 0;
    while (userChoice != 4) {
        DisplayMenu();
        userChoice = GetValidatedMenuChoice();

        if (userChoice == 1) {
            string targetItem;
            cout << "Enter the grocery item name to search: ";
            getline(cin, targetItem);

            int count = tracker.GetItemFrequency(targetItem);
            if (count > 0) {
                cout << targetItem << " was purchased " << count << " time(s)." << endl;
            } else {
                cout << targetItem << " was not found in today's records (0 purchases)." << endl;
            }
        } else if (userChoice == 2) {
            tracker.PrintAllFrequencies();
        } else if (userChoice == 3) {
            tracker.PrintHistogram();
        } else if (userChoice == 4) {
            cout << "Exiting Corner Grocer Item Tracker. Goodbye!" << endl;
        }
    }

    return 0;
}
