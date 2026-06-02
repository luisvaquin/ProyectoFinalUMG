#pragma once
#include <string>

using namespace std;

struct CursoAsignado {
    string nombreCurso;
    string nombreCatedratico;
    string codigoSeccion;
    string ciclo;
    string semestre;
    double notaFinal = 0.0;
    string estado;
};
