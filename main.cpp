#include <algorithm>
#include <iostream>
#include <bitset>
#include <list>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

#define dbg(x) cerr<<#x<<" = "<<x<<"\n";
#define all(x) begin(x), end(x)

const string ops_possiveis = "+=*/";
unordered_map<char, short> op_map = {
    {'-', 0}, 
    {'+', 1}, 
    {'/', 2}, 
    {'*', 3}    
};


struct Operacao {
    int* num1;
    int* num2;
    short tipo;
};

struct Node {
    Operacao op;
    Node* nxt;
};

class FilaDePrioridade {
private:
    Node* head = NULL;

public:
    void push(Operacao op) {
        Node* node = new Node;
        node->op = op;
        
        if(empty()) {
            head = node;
            head->nxt = NULL;
            return;
        }

        Node* curr = new Node;
        curr->nxt = head;

        while(curr->nxt != NULL && node->op.tipo <= curr->nxt->op.tipo) 
            curr = curr->nxt;

        if(curr->nxt == head) head = node;

        node->nxt = curr->nxt;
        curr->nxt = node;
        
    }

    void pop() {
        if(empty()) return;
        
        if(head->nxt == NULL) {
            head = NULL;
            return;
        }

        head = head->nxt;
    }

    Operacao top() {
        return head->op;
    }

    bool empty() {
        return head == NULL;
    }

    void clear() {
        head = NULL;
    }
};

int main(){

    while(1) {
        string expressao;
        FilaDePrioridade operacoes;
        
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

            Operacao op{n1, n2, op_map[token]};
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

            // dbg(op.tipo)
            // dbg(*op.num1) dbg(*op.num2)
            // dbg(op.num1) dbg(op.num2)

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

            *op.num1 = *op.num2 = ans;
        }

        cout << "Resposta: " + to_string(ans) + "\n" << endl;

        operacoes.clear();
    }

    return 0;
}