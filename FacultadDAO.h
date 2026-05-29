#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Facultad.h"
#include <vector>

class FacultadDAO {
private:
    dbConexion& db;

public:
    FacultadDAO(dbConexion& conexion);
    std::vector<Facultad> obtenerTodas();
    bool insertar(Facultad facultad);
};