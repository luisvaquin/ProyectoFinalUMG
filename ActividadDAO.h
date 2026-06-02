#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Actividad.h"
#include <vector>

class ActividadDAO {
private:
    dbConexion& db;

public:
    ActividadDAO(dbConexion& conexion);
    std::vector<Actividad> obtenerTodas();
    std::vector<Actividad> obtenerPorSeccion(int idSeccion);
    bool insertar(Actividad actividad);
};
