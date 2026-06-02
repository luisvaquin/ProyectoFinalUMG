#pragma once
#include <string>

using namespace std;

struct NotaActividad {
    int idNotaActividad = 0;
    int idAsignacionEstudiante = 0;
    int idActividad = 0;
    double notaObtenida = 0.0;
    string observacion;
};
