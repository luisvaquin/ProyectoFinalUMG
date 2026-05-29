#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Seccion.h"
#include <vector>

class SeccionDAO {
private:
    dbConexion& db;

public:
    SeccionDAO(dbConexion& conexion);
    std::vector<Seccion> obtenerTodas();
    bool insertar(Seccion seccion);
};