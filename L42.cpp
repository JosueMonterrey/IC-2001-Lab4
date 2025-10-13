#include <bits/stdc++.h>

using namespace std;

int main() {
    priority_queue<int, vector<int>, greater<int>> heapMayores;
    priority_queue<int> heapMenores;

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
                if (heapMayores.empty() || nota > heapMayores.top())
                    heapMayores.push(nota);
                else
                    heapMenores.push(nota);

                // si hay más elementos mayores
                // quitar la raiz de los mayores y pasarla al lado de los menores
                if (heapMayores.size() > heapMenores.size() + 1) {
                    heapMenores.push(heapMayores.top());
                    heapMayores.pop();
                }
                
                // si hay más elementos menores
                // quitar la raiz de los menores y pasarla al lado de los mayores
                else if (heapMayores.size() + 1 < heapMenores.size()) {
                    heapMayores.push(heapMenores.top());
                    heapMenores.pop();
                }
            }
        }

        // consultar mediana
        else if (operacion == 2) {
            
            // si hay una cantidad par de notas calcular el promedio
            if (heapMayores.size() == heapMenores.size())
                cout << (float)(heapMayores.top() + heapMenores.top()) / 2 << "\n";
            
            // si hay más elementos mayores
            else if (heapMayores.size() > heapMenores.size())
                cout << heapMayores.top() << "\n";
            
            // si hay más elementos menores
            else
                cout << heapMenores.top() << "\n";
        }
    }
}
