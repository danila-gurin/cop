#include <iostream>
#include <vector>
using namespace std;

int extendedGCD(int a, int b, int& x, int& y) {
    int s= 0, oldS = 1;
    int t= 1, oldT= 0;
    int r= b, oldR = a;
    while (r != 0) {
        int q= oldR / r;
        int tempR = r;
        r = oldR - q * r;
        oldR = tempR;
        int tempS = s;
        s = oldS - q * s;
        oldS = tempS;
        int tempT = t;  
        t = oldT - q * t;
        oldT = tempT;
    }
    x= oldS;
    y= oldT;
    return oldR ; // gcd(a, b)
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
    int x, y;

    do {
        cout << "enter a valid exponent e (1 < e < " << phiN << ", coprime to " << phiN << "): ";
        cin >> e;
        
        extendedGCD(e, phiN, x, y);
       
    } while (e <= 1 || e >= phiN || extendedGCD(e, phiN, x, y) != 1);

    int d = modInverse(e, phiN);
  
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