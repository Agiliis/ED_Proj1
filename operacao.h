#ifndef OPERACAO
#define OPERACAO

#include <string>
#include <map>
#include <utility>
using namespace std;

struct Operacao {
    int* num1;
    int* num2;
    short tipo;
    short prioridade;
};
const string ops_possiveis = "-+/*";

extern map<char, pair<short, short>> op_map;

#endif