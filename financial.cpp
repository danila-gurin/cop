#include <iostream>
#include <vector>
using namespace std;

void TwoLargestSurges(vector<pair<string, double> > records) {
    vector<pair<string, vector<double> > > groupedRecords;
    for (int i = 0; i < records.size(); i++) {
        bool found = false;
        for (int j = 0; j < groupedRecords.size(); j++) {
            if (groupedRecords[j].first == records[i].first) {
                groupedRecords[j].second.push_back(records[i].second);
                found = true;
                break;
            }
        }
        if (!found) {
            pair<string, vector<double > > newRecord;
            newRecord.first = records[i].first;
            newRecord.second.push_back(records[i].second);
            groupedRecords.push_back(newRecord);
        }
    }
    
    for (int x = 0; x < groupedRecords.size(); x++) {
        double largestOne = -99999999999;
        double largestTwo = -99999999999;
        for (int y = 0; y < groupedRecords[x].second.size(); y++) {
            if (groupedRecords[x].second[y] > largestOne) {
                largestTwo = largestOne;
                largestOne = groupedRecords[x].second[y];
            } else if (groupedRecords[x].second[y] > largestTwo && groupedRecords[x].second[y] != largestOne) {
                largestTwo = groupedRecords[x].second[y];
            }
        }

        if (largestTwo == -99999999999) {
            cout << "\nDate: " << groupedRecords[x].first << "| Largest Surges: " << largestOne << " (Only one surge recorded)" << endl;
        } else {
            cout << "\nDate: " << groupedRecords[x].first << "| Largest Surges: " << largestOne << ", " << largestTwo << endl;

        }
    }

   
}

int main() {
    int n= 0;
    vector<pair<string, double> > records;
    vector<pair<double, double> > results;
    cout << "Enter the number of records: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        string name;
        double surge;
        cout << "Enter the date (YYYY-MM-DD): ";
        cin >> name;
        cout << "Enter price surge: ";
        cin >> surge;
        records.push_back(make_pair(name, surge));
    }

    TwoLargestSurges(records);
   



    return 0;
}