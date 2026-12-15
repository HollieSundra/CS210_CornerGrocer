#ifndef GROCERYTRACKER_H
#define GROCERYTRACKER_H

#include <iostream>
#include <string>
#include <map>

using namespace std;

class GroceryTracker {
public:
    // Reads grocery purchases from the input file.
    bool LoadData(const string& fileName);

    // Returns the purchase frequency of a specific item.
    int GetItemFrequency(const string& itemName) const;

    // Display all items and their purchase frequencies.
    void PrintFrequencies() const;

    // Displays purchase frequencies as a histogram.
    void PrintHistogram() const;

    // Creates a backup file containing item frequencies.
    bool SaveBackup(const string& fileName) const;

private:
    // Stores each grocery item and its purchase count.
    map<string, int> itemFrequencies;

    // Converts a string to lowercase for item searches.
    string ToLowerCase(string text) const;

};

#endif