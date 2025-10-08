#include <bits/stdc++.h>

using namespace std;

class SegmentTree {
    private:
    vector<int> seg;
    vector<int> lazy;
    int size;

    int potencia2MasCercana(int n) {
        return 2 * exp2(ceil(log2(n))) - 1;
    }

    void sumarRangoAux(int nodo, int inicio, int fin, int l, int r, int v) {
        // Si estamos completamente fuera de rango no hay que sumar
        if (inicio > r || fin < l) return;

        // si hay valores acumulados de lazy propagation
        if (lazy[nodo]) {
            seg[nodo] += lazy[nodo] * (fin - inicio + 1);   // calcular lo que sumarían todos los elementos de este rango

            // si no estamos en una hoja propagar el acumulado a los hijos
            if (inicio != fin) {
                lazy[nodo * 2 + 1] += lazy[nodo];
                lazy[nodo * 2 + 2] += lazy[nodo];
            }

            // ya que pasamos el valor a los hijos podemos reiniciar en este nodo
            lazy[nodo] = 0;
        }

        // Si el rango actual está completamente contenido por [l, r]
        // Se puede hacer lazy propagation.
        if (inicio >= l && fin <= r) {
            seg[nodo] += v * (fin - inicio + 1);    // calcular lo que sumarían todos los elementos de este rango

            // si no estamos en una hoja
            if (inicio != fin) {
                lazy[nodo * 2 + 1] += v;
                lazy[nodo * 2 + 2] += v;
            }

            return;
        }

        // seguir recoriendo el arbol por ambos hijos
        int medio = (inicio + fin) / 2;
        sumarRangoAux(nodo * 2 + 1, inicio, medio, l, r, v);
        sumarRangoAux(nodo * 2 + 2, medio + 1, fin, l, r, v);
        seg[nodo] = seg[nodo * 2 + 1] + seg[nodo * 2 + 2];
    }

    int getSumaRangoAux(int nodo, int inicio, int fin, int l, int r) {
        
        // Si estamos completamente fuera de rango no hay que sumar
        if (inicio > r || fin < l) return 0;

        // si hay valores acumulados de lazy propagation hay que actualizar el nodo y propagar a los hijios
        if (lazy[nodo]) {
            seg[nodo] += lazy[nodo] * (fin - inicio + 1);   // calcular lo que sumarían todos los elementos de este rango

            // si no estamos en una hoja propagar el acumulado a los hijos
            if (inicio != fin) {
                lazy[nodo * 2 + 1] += lazy[nodo];
                lazy[nodo * 2 + 2] += lazy[nodo];
            }

            // ya que pasamos el valor a los hijos podemos reiniciar en este nodo
            lazy[nodo] = 0;
        }

        // estamos completamente dentro del rango buscado
        if (l >= inicio && r <= fin) return seg[nodo];

        // el rango buscado interseca con ambos lados del arbol y hay que buscar en ambos hijos
        int medio = (inicio + fin) / 2;
        return getSumaRangoAux(nodo * 2 + 1, inicio, medio, l, medio)
                + getSumaRangoAux(nodo * 2 + 2,  medio + 1, fin, medio + 1, r);
    }

    public:
    SegmentTree(int n) :
                seg(vector<int>(potencia2MasCercana(n))),
                lazy(vector<int>(seg.size())),
                size(n) {}

    void sumarRango(int l, int r, int v) {
        sumarRangoAux(0, 0, size - 1, l, r, v);
    }

    int getSumaRango(int l, int r) {
        return getSumaRangoAux(0, 0, size - 1, l, r);
    }
};

int main() {
    int N, Q, l, r, v;
    cin >> N >> Q;

    SegmentTree segmentTree(N);

    while (Q--) {
        int idInstruccion;
        cin >> idInstruccion;
        
        // repartir slices
        if (idInstruccion == 1) {
            cin >> l >> r >> v;
            segmentTree.sumarRango(l - 1, r - 1, v);      // el programa trabaja en 0-based pero los casos de prueba empiezan en 1
        }
        // consultar
        else if (idInstruccion == 2) {
            cin >> l >> r;
            cout << segmentTree.getSumaRango(l - 1, r - 1) << "\n";     // el programa trabaja en 0-based pero los casos de prueba empiezan en 1
        }
    }
}