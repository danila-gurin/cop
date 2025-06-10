#include <iostream>
#include <vector>
using namespace std;

vector<int> BinaryExponent(int e) {
    vector<int> K(32); // Assuming a maximum of 32 bits for the exponent
    int tmp = e;
    int i = 0;
    while (tmp > 0) {
        K[i] = tmp % 2;
        tmp = (tmp - K[i]) / 2;
        i++;
    }
    K.resize(i); // Resize to the actual number of bits used

    return K;
}

int ModularExponentiation(int M, vector<int> K, int N) {
    if (N == 1) {
        return 0; 
    }
    int result = 1;
    if (K.size() == 0) {
        return 1;
    }
    int A = M;
    if (K[0] == 1) {
        result = M;
    }
    for (int i = 1; i < K.size(); i++) {
      A = (A*A) % N;
      if (K[i] == 1) {
        result = (A * result ) % N;
      }
    }
    return result;
}

int main() {
    int M = -1, e = -1, N = -1;
    while (M < 0) {
         cout << "Enter a valid base M: ";
    cin >> M;
    }
    while (e < 0) {
        cout << "Enter a valid exponent e: ";
        cin >> e;
    }

    while (N <= 0) {
        cout << "Enter a valid modulus N: ";
        cin >> N;  
    }
    
   
    vector<int> K = BinaryExponent(e);
    int result = ModularExponentiation(M, K, N);

    cout << "The result of " << M << "^" << e << " mod " << N << " is: " << result << endl;
    return 0;
}