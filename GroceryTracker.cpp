#include "GroceryTracker.h"
#include <fstream>
#include <cctype>

// Reads the input file and counts each grocery item.
bool GroceryTracker::LoadData(const string& fileName) {
    ifstream inputFile(fileName);
    string itemName;

    // Check whether the input file opened successful.
    if (!inputFile.is_open()) {
        cerr << "Error: Unable to open " << fileName << endl;
        return false;
    }

    itemFrequencies.clear();

    // Increase the frequency each time an item is read.
    while (inputFile >> itemName) {
        itemFrequencies[itemName]++;
    }

    inputFile.close();
    return true;
}

// Converts text to lowercase fro case-insensitive searches.
string GroceryTracker::ToLowerCase(string text) const {
    for (char& character : text) {
        character = static_cast<char>(
            tolower(static_cast<unsigned char>(character))
        );
    }

    return text;
}

// Searches for an item and returns its purchase frequency.
int GroceryTracker::GetItemFrequency(
    const string& itemName) const {

        string searchItem = ToLowerCase(itemName);

        for (const auto& item : itemFrequencies) {
            if (ToLowerCase(item.first) == searchItem) {
                return item.second;
            }
        }

        // Return zero if the item was not found.
        return 0;
    }

    // Displays all grocery items and their frequencies.
    void GroceryTracker::PrintFrequencies() const {
        cout << "\nITEM PURCHASE FREQUENCIES" << endl;
        cout << "---------------------------" << endl;

        for (const auto& item : itemFrequencies) {
            cout << item.first << " " << item.second << endl;
        }
    }

    // Displays a histogram using asterisks.
    void GroceryTracker::PrintHistogram() const {
        cout << "\nITEM PURCHASE HISTOGRAM" << endl;
        cout << "-------------------------" << endl;

        for (const auto& item : itemFrequencies) {
            cout << item.first << " " << string(item.second, '*') << endl;
        }
    }

    // Saves the accumulated frequencies to a backup file.
    bool GroceryTracker::SaveBackup(
        const string& fileName) const {

            ofstream outputFile(fileName);

            // Check whether the backup file opened successfully.
            if (!outputFile.is_open()) {
                cerr << "Error: Unable to create " << fileName << endl;

                return false;
            }

            // Write each item and its frequency to the file.
            for (const auto& item : itemFrequencies) {
                outputFile << item.first << " " << item.second << endl;
            }

            outputFile.close();
            return !outputFile.fail();
        }