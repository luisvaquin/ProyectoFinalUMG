#pragma once
#include <string>

using namespace std;

struct Seccion {
    int idSeccion = 0;
    int idCurso = 0;
    string codigo;
    string ciclo;
    string semestre;
    int cupoMaximo = 0;
};