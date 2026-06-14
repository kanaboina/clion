#include<iostream>
using namespace std;

int main() {
    int n = 100;
    vector<int> isPrime(n+1, 1);
    isprime[0] = isPrime[1] = 0;
    for(int i=2; i*i<=n; i++) {
        if(isPrime[i]) {
            for(int j=i*i; j<=n; j+=i) {
                isPrime[j] = 0;
            }
        }
    }

    int q = 5;
    int queries[] = {11, 12, 17, 19, 26};
    for(int qu: queries) {
        cout << qu << " is " << (isprime[qu] ? "Prime" : "Not Prime");
    }
    return 0;
}