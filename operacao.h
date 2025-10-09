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
    int prioridade;
};
const string ops_possiveis = "-+/*";

// mapeia os tipos e prioridades de cada operacao possivel dentro de ops_possiveis
extern map<char, pair<short, short>> op_map;

#endif