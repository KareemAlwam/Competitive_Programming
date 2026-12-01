#include <bits/stdc++.h>
using namespace std;

// b = number of bits. The array a must have size (1<<b).
// Both functions change a in place (copy it first if you need the original).
// Cost: b * 2^b operations.

// SUBMASK SUM: after this, a[m] = sum of old a[s] over all submasks s of m.
// Use it when the condition is "y is a submask of key", then read a[key].
void subs(vector<long long>& a, int b){
    for(int k = 0; k < b; k++)
        for(int m = 0; m < (1<<b); m++)
            if(m >> k & 1) a[m] += a[m ^ (1<<k)];
}

// SUPERMASK SUM: after this, a[m] = sum of old a[t] over all supermasks t of m.
// Use it when the condition is "y contains all bits of key", then read a[key].
void sups(vector<long long>& a, int b){
    for(int k = 0; k < b; k++)
        for(int m = 0; m < (1<<b); m++)
            if(!(m >> k & 1)) a[m] += a[m | (1<<k)];
}

int main(){
    int n; cin >> n;
    vector<int> list(n);
    for(int &x : list) cin >> x;

    // WHAT TO CHANGE PER PROBLEM:
    // b: smallest number so that every value < (1<<b).
    //    Values up to 1e6 -> b = 20. Values up to 2^k -> b = k.
    //    Keep b small: memory and time grow as 2^b (b = 20 is fine, b = 25 is too big).
    // long long vs int: use long long if sums can pass about 2e9.
    int b = 20;

    vector<long long> f(1<<b, 0);
    for(int x : list) f[x]++;       // f[v] = how many times v appears

    subs(f, b);                     // now f[key] = how many elements are submasks of key

    // Example question: for each x, count y in the list with (x & y) == 0.
    // key = complement of x = all b bits flipped.
    for(int x : list)
        cout << f[((1<<b) - 1) ^ x] << " ";
    cout << "\n";
}
