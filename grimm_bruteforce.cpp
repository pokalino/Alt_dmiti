#include <iostream>
#include <set>
#include <vector>
#include <unordered_set>
#include <clocale>
#include <ctime>
using namespace std;

set<int> factorization(int n) {
    set<int> factors;
    for (int i = 2; i * i <= n; ++i) {
        while (n % i == 0) {
            n /= i;
            factors.insert(i);
        }
    }
    if (n > 1) {
        factors.insert(n);
    }
    return factors;
}

bool isprime(int n) {
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

void permutations(const vector<set<int> > &sets, vector<int> &cur, int ind, vector<vector<int> > &res) {
    if (ind == sets.size()) {
        res.push_back(cur);
        return;
    }
    for (auto i: sets[ind]) {
        cur.push_back(i);
        permutations(sets, cur, ind + 1, res);
        cur.pop_back();
    }
}

bool allunique(vector<int> &v) {
    unordered_set<int> s;
    for (auto i: v) {
        if (s.count(i)) return false;
        s.insert(i);
    }
    return true;
}

void grimm(int l, int r) {
    cout << "LEFT PRIME = " << l << "\tRIGHT PRIME = " << r << endl;
    vector<set<int> > sets;
    for (int i = l + 1; i < r; ++i) {
        sets.push_back(factorization(i));
    }
    vector<vector<int> > res;
    vector<int> tmp;
    permutations(sets, tmp, 0, res);
    for (auto i: res) {
        if (allunique(i)) {
            cout << '\t';
            for (int j = l + 1; j < r; ++j) {
                cout << j << "\t";
            }
            cout << "\n\t";
            for (auto j: i) {
                cout << j << '\t';
            }
            cout << '\n';
            break;
        }
    }
}


int main() {
    clock_t start = clock();
    int l = -1, r = -1;
    for (int i = 2; i < 10000; ++i) {
        if (isprime(i)) {
            if (l == -1) l = i;
            else if (r == -1) r = i;
            else {
                l = r;
                r = i;
            }
            grimm(l, r);
            clock_t cur_time = clock();
            cout << (double)(cur_time - start) / CLOCKS_PER_SEC << " seconds have passed since launch.\n";
        }
    }
}
