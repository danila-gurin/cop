#include <iostream>
using namespace std;

int main() {
    int n = 0;
    while (n == 0 || n < 0) {
        cout << "Please the number of hashtags you want to use: ";
        cin >> n;
    }

    // Dynamically allocate arrays based on user input
    string* hashtags = new string[n];
    int* frequencies = new int[n];
    for (int i = 0; i < n; i++) {
        cout << "Enter the hashtag: ";
        cin >> hashtags[i];
        cout << "Enter the frequency of #" << hashtags[i] << ": ";
        cin >> frequencies[i];
    }

    cout << "Hashtags and their frequencies before sorting: ";
    for (int i = 0; i < n; i++) {
        cout << "#" << hashtags[i] << ": " << frequencies[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;

    // Selection Sort Algorithm
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (frequencies[j] > frequencies[maxIndex]) {
                maxIndex = j;
            }
        }
        // Swap the found maximum element with the current element
        swap(frequencies[i], frequencies[maxIndex]);
        swap(hashtags[i], hashtags[maxIndex]);
    }

    cout << "Hashtags and their frequencies after sorting: ";
    for (int i = 0; i < n; i++) {
        cout << "#" << hashtags[i] << ": " << frequencies[i];
        if (i < n - 1) cout << ", ";

    }
    
    cout << endl;

    // Free dynamically allocated memory
    delete[] hashtags;
    delete[] frequencies;

    return 0;   

}