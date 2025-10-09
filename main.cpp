#include <algorithm>
#include <iostream>
#include <bitset>
#include <list>
#include <string>
#include <map>
#include <vector>
#include "operacao.h"
#include "fila_de_prioridade.h"
using namespace std;

#define dbg(x) cerr<<#x<<" = "<<x<<"\n";
#define all(x) begin(x), end(x)

map<int*, int*> ptr_num_map;

int main(){

    map<char, pair<short, short>> op_map;
    for(short i = 0; i < ops_possiveis.size(); i++) {
        op_map[ops_possiveis[i]] = {i, i - i%2};
    }

    while(1) {
        string expressao;
        FilaDePrioridade operacoes;
        list<Operacao> seq_operacoes;
        
        cout << "Calculadora PMDAS\n\n";
        cout << "> ";
        cin >> expressao;

        int* n1; int* n2 = new int;
        int num = 0;
        Operacao* op_ant = new Operacao; op_ant->num2 = new int;

        for(int i = 0; i < expressao.size(); i++) {
            char token = expressao[i];
            
            if(ops_possiveis.find(token) == string::npos) {
                num = 10*num + token-48;
                continue;
            }

            // dbg(num)

            n1 = n2;
            n2 = new int;

            Operacao op{n1, n2, op_map[token].first, op_map[token].second};
            operacoes.push(op);
            seq_operacoes.push_back(op);

            *op.num1 = num;
            *op_ant->num2 = num;

            op_ant = &op;
            num = 0;
        }
        *op_ant->num2 = num;

        int ans;
        int** ptr_ant_num1 = new int*; 
        int** ptr_ant_num2 = new int*;
        *ptr_ant_num1 = NULL, *ptr_ant_num2 = NULL;

        while(!operacoes.empty()) {
            Operacao op = operacoes.top();
            operacoes.pop();

            dbg(op.tipo)
            dbg(op.num1) dbg(op.num2)
            dbg(*op.num1) dbg(*op.num2)

            // Conecto
            if(ptr_num_map.count(op.num1)) 
                op.num1 = ptr_num_map[op.num1];
            ptr_num_map[op.num2] = op.num1;

            // Calculo
            switch(op.tipo) {
            case 0:
                ans = *op.num1 - *op.num2;
                break;
            case 1:
                ans = *op.num1 + *op.num2;
                break;
            case 2:
                ans = *op.num1 / *op.num2;
                break;
            case 3:
                ans = *op.num1 * *op.num2;
                break;
            }

            dbg(op.num1) dbg(op.num2)

            // Assimilo
            *op.num1 = *op.num2 = ans;
            op.num2 = op.num1;

            dbg(ans)
            dbg(op.num1) dbg(op.num2)
        }

        cout << "Resposta: " + to_string(ans) + "\n" << endl;

        operacoes.clear();
        ptr_num_map.clear();
    }

    return 0;
}