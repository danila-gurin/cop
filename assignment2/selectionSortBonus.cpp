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

    // prompt the user for the number of hashtags until a valid number is received
    cout << "Enter the number of hashtags you want to use: ";
    while (n == 0 || n < 0) {
        cout << "Please the enter a valid number of hashtags you want to use: ";
        cin >> n;
    }

    
    vector<string> hashtags(n);
    vector<int> frequencies(n);

    // prompt the user for hashtags and their frequencies
    for (int i = 0; i < n; i++) {
        cout << "Enter the hashtag: ";
        cin >> hashtags[i];
        cout << "Enter the frequency of #" << hashtags[i] << ": ";
        cin >> frequencies[i];
    }

    // display the pairs prior to sorting
    cout << "Hashtags and their frequencies before sorting: ";
    for (int i = 0; i < n; i++) {
        cout << "#" << hashtags[i] << ": " << frequencies[i];
        if (i < n - 1) cout << ", ";
    }
    cout << endl;

    // perform parallel selection sort
    parallelSelectionSort(hashtags, frequencies, n);


    // display the pairs after sorting
    cout << "Hashtags and their frequencies after sorting: ";
    for (int i = 0; i < n; i++) {
        cout << "#" << hashtags[i] << ": " << frequencies[i];
        if (i < n - 1) cout << ", ";

    }
    
    cout << endl;





 
    return 0;
}