#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <clocale>
#include <ctime>
using namespace std;
clock_t start = clock();

int mx_pr = 0;

void sieve(int N, vector<int> &min_div, vector<int> &primes) {
    for (int i = 2; i <= N; ++i) {
        if (min_div[i] == 0) {
            min_div[i] = i;
            primes.push_back(i);
        }

        for (auto p : primes) {
            if (p > min_div[i] || i * p > N) break;
            min_div[i * p] = p;
        }
    }
}

set<int> factorization(int n, vector<int> &min_div) {
    set<int> factors;
    while (n > 1) {
        factors.insert(min_div[n]);
        n /= min_div[n];
    }
    return factors;
}

bool Kuhn(int v, vector<set<int> > &G, vector<bool> &marks, unordered_map<int, int> &matchs, vector<int> &res) {
    if (marks[v]) return false;
    marks[v] = true;
    for (auto u: G[v]) {
        if (matchs.count(u) == 0 || Kuhn(matchs[u], G, marks, matchs, res)) {
            matchs[u] = v;
            res[v] = u;
            return true;
        }
    }
    return false;
}

void grimm(int l, int r, vector<int> &min_div) {
    clock_t s_time = clock();
    int s = r - l - 1;
    vector<set<int> > G;
    for (int i = 0; i < s; ++i) {
        set<int> cur_set = factorization(l + i + 1, min_div);
        G.push_back(cur_set);
    }
    unordered_map<int, int> matchs;
    vector<int> res(s, -1);
    for (int i = 0; i < s; ++i) {
        vector<bool> marks(s, false);
        Kuhn(i, G, marks, matchs, res);
    }
    if (count(res.begin(), res.end(), -1) > 0) {
        cout << "\n\n\nNO UNIQUE DIVIDERS WERE FOUND!!!\n\n\n";
    }
    else if (mx_pr < s){
        mx_pr = s;
        cout << "LEFT PRIME = " << l << "\tRIGHT PRIME = " << r << "\tCOUNT = " << s << endl;
        clock_t cur_time = clock();
        cout << "Done\t" << (double) (cur_time - s_time) / CLOCKS_PER_SEC << endl;
    }
}

int main() {
    int N = 1000000000;
    vector<int> min_div(N + 1);
    vector<int> primes;
    sieve(N, min_div, primes);
    clock_t cur_time = clock();
    cout << (double) (cur_time - start) / CLOCKS_PER_SEC << " seconds have passed since launch.\n";
    for (int i = 0; i < primes.size() - 1; ++i) {
        grimm(primes[i], primes[i + 1], min_div);
    }
    cur_time = clock();
    cout << (double) (cur_time - start) / CLOCKS_PER_SEC << " seconds have passed since launch.\n";
}
