#include "fila_de_prioridade.h"

void FilaDePrioridade::push(Operacao &op) {
    Node* node = new Node;
    node->op = op;
    
    if(empty()) {
        head = node;
        head->nxt = NULL;
        return;
    }

    Node* curr = new Node;
    curr->nxt = head;

    while(curr->nxt != NULL && node->op.prioridade <= curr->nxt->op.prioridade) 
        curr = curr->nxt;

    if(curr->nxt == head) head = node;

    node->nxt = curr->nxt;
    curr->nxt = node;
}

void FilaDePrioridade::pop() {
    if(empty()) return;
    
    if(head->nxt == NULL) {
        head = NULL;
        return;
    }

    head = head->nxt;
}