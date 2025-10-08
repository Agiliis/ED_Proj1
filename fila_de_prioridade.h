#ifndef FILA_DE_PRIORIDADE
#define FILA_DE_PRIORIDADE

#include "operacao.h"

struct Node {
    Operacao op;
    Node* nxt;
};

class FilaDePrioridade {
private:
    Node* head = NULL;

public:
    void push(Operacao &op);
    void pop();

    Operacao top() { return head->op; }
    bool empty() { return head == NULL; }
    void clear() { head = NULL; }
};

#endif