#include <bits/stdc++.h>

using namespace std;

class Heap {
    private:
    vector<int> heap;

    virtual bool relacion(int a, int b) {
        return a > b;
    }

    void comparar(int nodo, int padre) {
        if (relacion(heap[nodo], heap[padre])) {
            // si el padre es la raiz no podemos seguir subiendo
            if (padre != 0)
                comparar(nodo, (padre - 1) / 2);
            
            // swap
            heap[nodo] ^= heap[padre];
            heap[padre] ^= heap[nodo];
            heap[nodo] ^= heap[padre];
        }
    }

    void pushAux(int v, int nodo = 0) {
        // si v es más prioritario
        if (relacion(v, heap[nodo])) {

            // si no tiene hijos
            if (nodo * 2 + 1 >= heap.size()) {
                heap.push_back(heap[nodo]);
            }
            else {
                pushAux(heap[nodo], nodo * 2 + 1);
            }

            heap[nodo] = v;
            return;
        }

        // no tiene hijos
        if (nodo * 2 + 1 >= heap.size()) {
            heap.push_back(v);
            int nuevoNodo = heap.size() - 1;
            comparar(nuevoNodo, (nuevoNodo - 1) / 2);
        }
        else {
            pushAux(v, nodo * 2 + 1);
        }
    }

    void popAux(int nodo = 0) {
        int hijoIzq = nodo * 2 + 1;
        int hijoDer = nodo * 2 + 2;

        // si ya no podemos seguir bajando
        // empezando desde este nodo (el que quedó vacío despues de haber subido),
        // hay que mover todos los nodos en ese nivel 1 espacio a la izquierda y checkear su relacion con su padre /_(0 o 0)_/
        if (hijoIzq >= heap.size()) {
            int nodoShift = nodo;
            while (nodoShift + 1 < heap.size()) {
                heap[nodoShift] = heap[nodoShift + 1];
                nodoShift++;
            }

            // borrar el ultimo espacio en el vector del heap
            heap.erase(heap.end() - 1);
            return;
        }

        // ver cual de los dos hijos tiene prioridad
        int hijoPrioridad = relacion(heap[hijoIzq], heap[hijoDer])
                                ? hijoIzq
                                : hijoDer;


        heap[nodo] = heap[hijoPrioridad];  // el padre ahora tiene el valor del hijo prioridad
        heap[hijoPrioridad] = 0;

        // subir a los hijos recursivamente
        popAux(hijoPrioridad);
    }

    public:

    void push(int v) {
        // heap vacio
        if (heap.size() == 0)
            heap.push_back(v);
        else
            pushAux(v);
    }

    int pop() {
        int v = heap[0];
        popAux();
        return v;
    }

    bool isEmpty() {
        return heap.size() == 0;
    }

    int peak() {
        return isEmpty() ? -1 : heap[0];
    }

    int size() {
        return heap.size();
    }

};

class HeapInverso : public Heap {
    private:
    bool relacion(int a, int b) override {
        return a <= b;
    }
};

int main() {
    HeapInverso heapMayores;
    Heap heapMenores;

    int Q;
    cin >> Q;

    while (Q--) {
        int operacion;
        cin >> operacion;

        // recibir notas
        if (operacion == 1) {
            int k, nota;
            cin >> k;
            while (k--) {
                cin >> nota;

                // insertar la nota en el lado correspontiente
                if (heapMayores.isEmpty() || nota > heapMayores.peak())
                    heapMayores.push(nota);
                else
                    heapMenores.push(nota);

                // si hay más elementos mayores
                // quitar la raiz de los mayores y pasarla al lado de los menores
                if (heapMayores.size() > heapMenores.size() + 1)
                    heapMenores.push(heapMayores.pop());
                
                // si hay más elementos menores
                // quitar la raiz de los menores y pasarla al lado de los mayores
                else if (heapMayores.size() + 1 < heapMenores.size())
                    heapMayores.push(heapMenores.pop());
            }
        }

        // consultar mediana
        else if (operacion == 2) {
            
            // si hay una cantidad par de notas calcular el promedio
            if (heapMayores.size() == heapMenores.size())
                cout << (float)(heapMayores.peak() + heapMenores.peak()) / 2 << "\n";
            
            // si hay más elementos mayores
            else if (heapMayores.size() > heapMenores.size())
                cout << heapMayores.peak() << "\n";
            
            // si hay más elementos menores
            else
                cout << heapMenores.peak() << "\n";
        }
    }
}
