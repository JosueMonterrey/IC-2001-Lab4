#include <bits/stdc++.h>

#define ll long long int

using namespace std;


class SegmentTree {
    private:
    int N;
    ll size;
    vector<ll> seg;
    ll rotaciones = 0;

    ll potencia2MasCercana(int n) {
        return exp2(ceil(log2(n)));
    }

    void inicializarSeg() {
        // C[i] = i | 0 <= i < N
        for (int i = 0; i < N; i++)
            seg[size + i - 1] = i;
    }

    void llenarSeg(int nodo = 0) {
        // estamos en una hoja porque sus hijos se salen del rango
        if (nodo * 2 + 1 >= size * 2 - 1) return;

        llenarSeg(nodo * 2 + 1);
        llenarSeg(nodo * 2 + 2);
        seg[nodo] = max(seg[nodo * 2 + 1], seg[nodo * 2 + 2]);
    }

    void updateAux(int nodo, int inicio, int fin, int target, int v) {

        // estamos en una hoja. esa hoja es el nodo target. hay que actualizarla
        if (inicio == fin) {
            seg[nodo] = v;
            return;
        }

        int medio = (inicio + fin) / 2;

        // el objetivo se encuentra por la rama izquierda
        if (target <= medio)
            updateAux(nodo * 2 + 1, inicio, medio, target, v);

        // el objetivo se encuentra por la rama derecha
        else
            updateAux(nodo * 2 + 2, medio + 1, fin, target, v);

        // actualizar nodo actual con el mayor valor entre sus dos hijos
        seg[nodo] = max(seg[nodo * 2 + 1], seg[nodo * 2 + 2]);
    }

    int queryAux(int nodo, int inicio, int fin, int l, int r) {
        
        // Si estamos completamente fuera de rango
        if (inicio > r || fin < l) return -1;

        // estamos completamente dentro del rango buscado
        if (inicio >= l && fin <= r) return seg[nodo];

        // el rango buscado interseca con ambos lados del arbol y hay que buscar en ambos hijos
        int medio = (inicio + fin) / 2;
        return max(
            queryAux(nodo * 2 + 1, inicio, medio, l, min(r, medio)),
            queryAux(nodo * 2 + 2,  medio + 1, fin, max(medio + 1, l), r)
        );
    }

    public:
    SegmentTree(int n) :
                size(potencia2MasCercana(n)),
                N(n),
                seg(vector<ll>(size * 2 - 1))
                {
                    inicializarSeg();
                    llenarSeg();
                }

    void rotar(ll r) {
        rotaciones += r % N;
    }

    void update(int target, int v) {
        updateAux(0, 0, size - 1, (target - rotaciones) % N, v);
    }

    int query(int l, int r) {
        // aplicar offset de rotaciones al rango de consulta
        l -= rotaciones;
        r -= rotaciones;

        // si los nuevos rangos se salen de los indices de la lista hay que separarlos en dos consultas
        if (l < 0) {
            int q1 = queryAux(0, 0, size - 1, 0, r % N);

            // ***el modulo no sirve aqui porque c++ usa otra definicion matematica de modulo????
            // entonces mejor solo le restamos el valor l a N. recordemos que l es negativo entonces se pone N + l
            int q2 = queryAux(0, 0, size - 1, N + l, N - 1);
            return max(q1, q2);
        }

        return queryAux(0, 0, size - 1, l, r);
    }
};


int main() {
    int N, Q;

    cin >> N >> Q;

    SegmentTree segmentTree(N);

    while (Q--) {
        char operacion;
        cin >> operacion;

        // realizar k rotaciones
        if (operacion == 'R') {
            ll k;
            cin >> k;
            segmentTree.rotar(k);
        }

        // actualizar valor en indice i por valor P
        else if (operacion == 'U') {
            int i, P;
            cin >> i >> P;
            segmentTree.update(i, P);
        }

        // consultar el maximo valor en el rango [i, j]
        else if (operacion == 'Q') {
            int I, J;
            cin >> I >> J;
            cout << segmentTree.query(I, J) << "\n";
        }
    }
}