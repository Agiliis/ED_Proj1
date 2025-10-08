#ifndef OPERACAO
#define OPERACAO

#include <string>
#include <unordered_map>
#include <utility>
using namespace std;

struct Operacao {
    int* num1;
    int* num2;
    short tipo;
    short prioridade;
};

const string ops_possiveis = "-+/*";
extern unordered_map<char, pair<short, short>> op_map;

#endif