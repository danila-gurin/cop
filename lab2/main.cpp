#include <Bridges.h>
#include <DataSource.h>
#include <data_src/Shakespeare.h>
#include <string>
#include <vector>
#include <iostream>

using namespace bridges;
using namespace bridges::dataset;
using namespace std;


void wordFrequency(const string& text) {
    unordered_map<string, int> word_count;
    istringstream stream(text);
    string word;

    // Count word frequencies
    while (stream >> word) {
        // Remove punctuation from the word
        word.erase(remove_if(word.begin(), word.end(), ::ispunct), word.end());
        // Convert to lowercase
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        // Count the word
        if (!word.empty()) {
            word_count[word]++;
        }
    }

    // Copy map to vector for sorting
    vector<pair<string, int>> word_vec(word_count.begin(), word_count.end());

    // Sort vector by frequency (descending) and alphabetically for ties
    sort(word_vec.begin(), word_vec.end(),
              [](const pair<string, int>& a, const pair<string, int>& b) {
                  if (a.second != b.second) {
                      return a.second > b.second; // Higher frequency first
                  }
                  return a.first < b.first; // Alphabetically for equal frequencies
              });

    // Print the sorted frequency of each word
    for (const auto& pair : word_vec) {
        cout << pair.first << ": " << pair.second << "\n";
    }
}

int main() {
    // Initialize BRIDGES with your credentials
    Bridges bridges(1, "dgurin", "607387249817");

    // Set up data source for Shakespeare
    DataSource ds;
    vector<Shakespeare> shakespeare_data;

    try {
        // Fetch all Shakespeare's works
        shakespeare_data = ds.getShakespeareData();

        // Specify the title of the work you want
        string target_title = "Sonnet 18"; 

        // Find and print the full text of the specified work
        bool found = false;
        for (const auto& work : shakespeare_data) {
            if (work.getTitle() == target_title) {
                cout << "Title: " << work.getTitle() << "\n";
                cout << "Type: " << work.getType() << "\n";
                cout << "Full Text:\n" << work.getText() << "\n";

                // analyze the text for sorted word frequency
                wordFrequency(work.getText());

                found = true;
                break; // Stop after finding the work
            }
        }




        if (!found) {
            cerr << "Error: Work titled '" << target_title << "' not found.\n";
            return 1;
        }
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}