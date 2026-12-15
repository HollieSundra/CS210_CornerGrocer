#include <iostream>
#include <string>
#include <sstream>
#include "GroceryTracker.h"

using namespace std;

// Displays the main program menu.
void DisplayMenu() {
    cout << "\n=========================================" << endl;
    cout << "        CORNER GROCER ITEM TRACKER        " << endl;
    cout << "=========================================" << endl;
    cout << "1. Search for an item" << endl;
    cout << "2. Display all item frequencies" << endl;
    cout << "3. Display purchase histogram" << endl;
    cout << "4. Exit program" << endl;
    cout << "=========================================" << endl;
    cout << "Enter your selection (1-4): ";
}

int main() {
    GroceryTracker tracker;
    int menuChoice = 0;
    string itemName;
    string userInput;

    // Load the grocery purchase records.
    if (!tracker.LoadData( "CS210_Project_Three_Input_File.txt")) {
        return 1;
    }

    // Automatically create the backup file at startup.
    if (!tracker.SaveBackup("frequency.dat")) {
        cerr << "Error: Backup file could not be saved." << endl;

        return 1;
    }

    // Continue displaying the menu until the user exits.
    do {
        DisplayMenu();

        // Read and validate the entire menu selection.
        if (!getline(cin, userInput)) {
            break;
        }

        istringstream inputStream(userInput);
        char extraCharacter;

        if (!(inputStream >> menuChoice) || (inputStream >> extraCharacter) || menuChoice < 1 || menuChoice > 4) {

            cout << "\nInvalid selection. " << "Please enter a number from 1 to 4." << endl;

            menuChoice = 0;
            continue;
        }

        switch (menuChoice) {
            case 1:
                // Search for a specific grocery item.
                cout << "\nEnter the item to search for: ";

                if (!getline(cin, itemName)) {
                    return 0;
                }

                cout << itemName << " was purchased " << tracker.GetItemFrequency(itemName) << " time(s)." << endl;

                break;

            case 2:
                // Display all item purchase frequencies.
                tracker.PrintFrequencies();
                break;

            case 3:
                // Display the purchase histogram.
                tracker.PrintHistogram();
                break;

            case 4:
                // Exit the program.
                cout << "\nThank you for using the " << "Corner Grocer Item Tracker!" << endl;
                break;

        }
    }
    while (menuChoice != 4);

    return 0;
}