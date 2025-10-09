#include <iostream>
#include <string>
#include <map>

#include "operacao.h"
#include "fila_de_prioridade.h"

#define dbg(x) cerr<<#x<<" = "<<x<<"\n";
#define PARENTESE_FAT 10

using namespace std;

bool is_expressao_fbf(string exp);

int main(){

    // Inicializacao dos identificadores (tipos) e prioridades de cada operacao 
    map<char, pair<short, short>> op_map;
    for(short i = 0; i < ops_possiveis.size(); i++) {
        op_map[ops_possiveis[i]] = {i, i - i%2};
    }

    while(1) {
        string expressao;
        FilaDePrioridade operacoes;
        map<int*, int*> ptr_num_map;

        cout << "Calculadora PMDAS\n\n";
        cout << "> ";
        cin >> expressao;

        // checa se a expressao eh valida (formula bem formulada)
        if(!is_expressao_fbf(expressao)) {
            cout << "Expressao invalida!\n" << endl;
            continue;
        }

        int* n1 = new int; 
        int* n2 = new int;
        int num = 0;

        Operacao* op_ant = new Operacao; 
        op_ant->num2 = new int;

        int parentese_prioridade_fat = 1;

        for(int i = 0; i < expressao.size(); i++) {
            char token = expressao[i];
            
            if(token == '(') {
                parentese_prioridade_fat *= PARENTESE_FAT;
                continue;
            }

            if(token == ')') {
                parentese_prioridade_fat /= PARENTESE_FAT;
                continue;
            }

            // se o caractere nao for uma operacao
            if(ops_possiveis.find(token) == string::npos) {
                num = 10*num + token-48;
                continue;
            }

            // A referencia do num2 de uma operacao
            // deve ser a mesma do num1 da operacao seguinte

            n1 = n2;
            n2 = new int;

            Operacao op{n1, n2, op_map[token].first, op_map[token].second + parentese_prioridade_fat};
            operacoes.push(op);

            *op.num1 = num;
            *op_ant->num2 = num;

            op_ant = &op;
            num = 0;
        }
        *op_ant->num2 = num;

        int ans;
        while(!operacoes.empty()) {
            Operacao op = operacoes.top();
            operacoes.pop();

            // Conecto 
            // (a referencia do num1 da operacao atual ao do num2 da operacao anterior)
            if(ptr_num_map.count(op.num1)) 
                op.num1 = ptr_num_map[op.num1];
            ptr_num_map[op.num2] = op.num1;

            // Calculo
            // (o valor da operacao)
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

            // Assimilo
            // (o resultado da operacao nos seus dois nums dependentes)
            *op.num1 = *op.num2 = ans;
            op.num2 = op.num1;

        }

        cout << "Resposta: " << ans << "\n" << endl;

        operacoes.clear();
        ptr_num_map.clear();
    }

    return 0;
}

bool is_num(char c) { return 0 <= c-48 && c-48 <= 9; }

bool is_expressao_fbf(string exp) {
    bool is_fbf = true;
    
    int parenteses_cnt = 0;

    for(int i = 0; i < exp.size(); i++) {
        char token = exp[i];

        if(token == '(') {
            // invalido: 2()
            if(is_num(exp[i-1]) || exp[i+1] == ')') return false;

            parenteses_cnt++;
        }

        if(token == ')') {
            // invalido: ()2
            if(exp[i-1] == '(' || is_num(exp[i+1])) return false;

            parenteses_cnt--;
            if(parenteses_cnt < 0) return false;
        }

        // se o caractere for uma operacao
        if(ops_possiveis.find(token) != string::npos) {
            bool ok =   0 < i && i < exp.size()-1 &&
                        (is_num(exp[i-1]) || exp[i-1] == ')') && 
                        (is_num(exp[i+1]) || exp[i+1] == '(');

            if(!ok) return false;
        }
    }

    if(parenteses_cnt > 0) return false;

    return true;
}