#include <iostream>
#include <vector>
using namespace std;

int extendedGCD(int a, int b, int& x, int& y) {
    if (b == 0) {
        x= 1;
        y= 0;
        return a;
    }
    int x1, y1;
    int gcd = extendedGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd;
}

int modInverse(int e, int phiN) {
    int x, y;
    int gcd = extendedGCD(e, phiN, x, y);
    if (gcd != 1) {
        return -1; // Inverse doesn't exist
    } else {
        return (x % phiN + phiN) % phiN; // Ensure positive result
    }
}

bool isPrime(int n) {
    if (n <= 1) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {    
    int p, q, e;
    do {
        cout << "Enter a small prime number p: ";
        cin >> p; 
    } while (!isPrime(p));

     do {
        cout << "Enter a small prime number q: ";
        cin >> q; 
    } while (!isPrime(q));

    int N = p*q;
    int phiN = (p - 1) * (q - 1);
    int gcd;

    do {
        cout << "enter a valid exponent e (1 < e < " << phiN << ", comprime to " << phiN << "): ";
        cin >> e;
        
        extendedGCD(e, phiN, gcd, gcd);
        if (e <= 1 || e >= phiN || extendedGCD(e, phiN, gcd, gcd) != 1) {
            cout << "e must be betweeen 1 and " << phiN << " and coprime to " << phiN << ". Please try again." << endl;
        }
    } while (e <= 1 || e >= phiN || extendedGCD(e, phiN, gcd, gcd) != 1);

    int d = modInverse(e, phiN);
    if (d == -1) {
        cout << "No modular inverse exists for e = " << e << " and phiN = " << phiN << endl;
        return 1;
    }   

    cout << "N = " << N << endl;
    cout << "phiN = " << phiN << endl;
    cout << "Private exponent d = " << d << endl;


    long long verification = (static_cast<long long>(d) * e) % phiN;
    cout << "Verification: (d * e) mod phiN = " << verification << endl;
    if (verification == 1) {
        cout << "Verification successful: d * e mod phiN = 1" << endl;
    } else {
        cout << "Verification failed: d * e mod phiN != 1" << endl;
    }  

    return 0;
}