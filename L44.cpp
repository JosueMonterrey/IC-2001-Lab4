#include <bits/stdc++.h>

#define ll long long
#define vll vector<ll>
#define vvll vector<vll>

using namespace std;

struct Fenwick2D {
    vvll bit;
    int n, m;

    Fenwick2D(int n, int m) : n(n), m(m), bit(n, vll(m, 0)) { }

    ll get(int x, int y) {
        ll s = 0;
        for (int i = x; i > 0; i &= i - 1)
            for (int j = y; j > 0; j &= j - 1)
                s += bit[i - 1][j - 1];
        return s;
    }

    void add(int x, int y, ll v) {
        for (int i = x; i < n; i |= i + 1)
            for (int j = y; j < m; j |= j + 1)
                bit[i][j] += v;
    }

    ll int query(int x1, int y1, int x2, int y2) {
        return get(x2, y2) - get(x1, y2) - get(x2, y1) + get(x1, y1);
    }
};

int main() {
    int N, M, Q;
    cin >> N >> M >> Q;

    Fenwick2D fenwick2D(N + 2, M + 2); // +2 para evitar problemas de índices
    vvll matriz(N + 1, vll(M + 1, 0));

    // crear la matriz inicial
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            cin >> matriz[i][j];

            fenwick2D.add(i, j, matriz[i][j]);
        }
    }

    string ope;
    while (Q--) {
        cin >> ope;

        // update
        if (ope == "UPD") {
            int i, j;
            ll ni;

            cin >> i >> j >> ni;

            // ajustar a 1-based
            i++;
            j++;

            // hay que propagar el cambio a todo el rango
            ll diff = ni - matriz[i][j];
            matriz[i][j] = ni;
            fenwick2D.add(i, j, diff);
        }

        // query
        else if (ope == "Q") {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;

            // ajustar a 1-based
            x1++;
            y1++;
            x2++;
            y2++;

            cout << fenwick2D.query(x1, y1, x2 + 1, y2 + 1) << "\n";
        }
    }
}