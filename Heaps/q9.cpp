#include <bits/stdc++.h>
using namespace std;

int main() {
    // pair<int, int> p;
    // p.first = 3;
    // p.second = 7;
    
    priority_queue<pair<int, string>> pq;

    while (true) {
        cout << "Digite: (1) limpar agenda, (2) inserir tarefa, (3) próxima tarefa, (outro dígito) sair do programa.\n";

        int opcao; cin >> opcao;

        if (opcao == 1) { // limpar
            while (!pq.empty()) pq.pop();
        } else if (opcao == 2) { // inserir
            cout << "Digite a descrição da tarefa: ";
            string desc; cin >> desc;

            cout << "Digite a prioridade da tarefa: ";
            int prioridade; cin >> prioridade;

            pq.push(make_pair(prioridade, desc));
        } else if (opcao == 3) { // proxima tarefa
            if (!pq.empty()) {
                pair<int, string> tarefa = pq.top();
                pq.pop();

                cout << "Tarefa: " << tarefa.second << endl;
                cout << "Prioridade: " << tarefa.first << endl;
            }
        } else {
            break;
        }
    }

    cout << '\n';

    return 0;
}