#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int quantidadeComandos;
    cin >> quantidadeComandos;

    deque<long long> fila;   // deque permite percorrer (comando P)
    string saida;            // acumula a saída para imprimir de uma vez

    while (quantidadeComandos--) {
        char comando;
        cin >> comando;

        if (comando == 'I') {                  // insere no fim
            long long valor;
            cin >> valor;
            fila.push_back(valor);
        } else if (comando == 'R') {           // remove da frente
            if (fila.empty()) saida += "-1\n";
            else {
                saida += to_string(fila.front()) + "\n";
                fila.pop_front();
            }
        } else if (comando == 'F') {           // mostra a frente
            saida += (fila.empty() ? "-1" : to_string(fila.front())) + "\n";
        } else if (comando == 'B') {           // mostra o fim
            saida += (fila.empty() ? "-1" : to_string(fila.back())) + "\n";
        } else if (comando == 'S') {           // tamanho
            saida += to_string(fila.size()) + "\n";
        } else if (comando == 'C') {           // limpa
            fila.clear();
        } else if (comando == 'P') {           // imprime todos os elementos
            for (size_t posicao = 0; posicao < fila.size(); posicao++) {
                if (posicao > 0) saida += ' ';
                saida += to_string(fila[posicao]);
            }
            saida += '\n';
        }
    }
    cout << saida;
    return 0;
}
