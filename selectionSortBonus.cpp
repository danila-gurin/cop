#include <iostream>
#include <string>
#include <vector>
#include <omp.h>
using namespace std;

// Function to perform parallel Selection Sort
void parallelSelectionSort(vector<string>& hashtags, vector<int>& frequencies, int n) {
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        // Parallelize the inner loop to find the maximum frequency
        #pragma omp parallel
        {
            int localMaxIndex = maxIndex;
            #pragma omp for
            for (int j = i + 1; j < n; j++) {
                if (frequencies[j] > frequencies[localMaxIndex]) {
                    localMaxIndex = j;
                }
            }
            // Critical section to update the global maxIndex
            #pragma omp critical
            {
                if (frequencies[localMaxIndex] > frequencies[maxIndex]) {
                    maxIndex = localMaxIndex;
                }
            }
        }
        // Swap frequencies and hashtags
        if (maxIndex != i) {
            swap(frequencies[i], frequencies[maxIndex]);
            swap(hashtags[i], hashtags[maxIndex]);
        }
    }
}

int main() {
    int n = 0;
    cout << "Enter the number of hashtags you want to use: ";
    cin >> n;

    if (n <= 0) {
        cout << "Number of hashtags must be positive." << endl;
        return 1;
    }
    vector<string> hashtags(n);
    vector<int> frequencies(n);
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

    parallelSelectionSort(hashtags, frequencies, n);

    cout << "Hashtags and their frequencies after sorting: ";
    for (int i = 0; i < n; i++) {
        cout << "#" << hashtags[i] << ": " << frequencies[i];
        if (i < n - 1) cout << ", ";

    }
    
    cout << endl;





 
    return 0;
}