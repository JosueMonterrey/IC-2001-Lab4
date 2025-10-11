#include <bits/stdc++.h>

using namespace std;

struct Fenwick2D {
    vector<vector<int>> bit;
    int n, m;

    Fenwick2D(int n, int m) : n(n), m(m), bit(n, vector<int>(m)) { }

    int get(int x, int y) {
        int s = 0;
        for (int i = x; i > 0; i &= i - 1)
            for (int j = y; j > 0; j &= j - 1)
                s += bit[i - 1][j - 1];
        
        return s;
    }

    void add(int x, int y, int v) {
        for (int i = x; i < n; i |= i + 1)
            for (int j = y; j < m; j |= j + 1)
                bit[i][j] += v;
    }
};

int main() {
    int N, Q;
    cin >> N >> Q;
    
    Fenwick2D fenwick2D(N + 2, 5002);

    int original[N + 1];

    int elo;
    for (int i = 1; i <= N; ++i) {
        cin >> elo;
        original[i] = elo;
        fenwick2D.add(i, elo, 1);
    }

    char ope;
    int i, nvo;
    while (Q--) {
        cin >> ope >> i;

        if (ope == 'U') {
            cin >> nvo;
            fenwick2D.add(i, original[i], -1);
            original[i] = nvo;
            fenwick2D.add(i, original[i], 1);
        }
        else if (ope == 'Q') {
            int totalAntes = fenwick2D.get(i, 5002);
            int menoresOIguales = fenwick2D.get(i, original[i]);
            int mayores = totalAntes - menoresOIguales;
            cout << mayores << "\n";
        }
    }
}