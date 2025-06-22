#include <iostream>
#include <vector>
#include <limits>
using namespace std;

void TwoLargestSurges(vector<pair<string, double> > records) {
    // a vector to store all the prices surges that happened in a single day
    vector<pair<string, vector<double> > > groupedRecords;

    // go through each record and group them by date
    for (int i = 0; i < records.size(); i++) {
        bool found = false;
        for (int j = 0; j < groupedRecords.size(); j++) {
            if (groupedRecords[j].first == records[i].first) {
                groupedRecords[j].second.push_back(records[i].second);
                found = true;
                break;
            }
        }
        // if the date was not found in the groupedRecords, create a new entry
        if (!found) {
            pair<string, vector<double > > newRecord;
            newRecord.first = records[i].first;
            newRecord.second.push_back(records[i].second);
            groupedRecords.push_back(newRecord);
        }
    }
    

    // for each date, find the two largest surges
    for (int x = 0; x < groupedRecords.size(); x++) {
        // set starting values to big negative values
        double largestOne = -99999999999;
        double largestTwo = -99999999999;

        // iterate through the surges for that date and find the two largest
        for (int y = 0; y < groupedRecords[x].second.size(); y++) {
            // if current value larger than largestOne, update both largestOne and largestTwo
            if (groupedRecords[x].second[y] > largestOne) {
                largestTwo = largestOne;
                largestOne = groupedRecords[x].second[y];
            // if the current value is only greater than largestTwo, then update only that
            } else if (groupedRecords[x].second[y] > largestTwo && groupedRecords[x].second[y] != largestOne) {
                largestTwo = groupedRecords[x].second[y];
            }
        }
        // if only one surge is found, the print the first surge only. else, print both surges
        if (largestTwo == -99999999999) {
            cout << "\nDate: " << groupedRecords[x].first << "| Largest Surges: " << largestOne << " (Only one surge recorded)" << endl;
        } else {
            cout << "\nDate: " << groupedRecords[x].first << "| Largest Surges: " << largestOne << ", " << largestTwo << endl;

        }
    }

   
}

int main() {

    // declare necessary variables
    int n= 0;
    vector<pair<string, double> > records;

    // prompt for # of records 
    cout << "Enter the number of records: ";
    cin >> n;

    // prompt for each record
    for (int i = 0; i < n; i++) {
        string name;
        double surge;
        cout << "Enter the date (YYYY-MM-DD): ";
        cin >> name;
        cout << "Enter price surge: ";
        cin >> surge;
        records.push_back(make_pair(name, surge));
    }


    // call the function to find the two largest surges
    TwoLargestSurges(records);
   



    return 0;
}