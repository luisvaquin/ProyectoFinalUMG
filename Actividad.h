#pragma once
#include <string>

using namespace std;

struct Actividad {
    int idActividad = 0;
    int idSeccion = 0;
    string nombre;
    string tipo;
    double ponderacion = 0.0;
    string fechaEntrega;
    string unidad;
};
