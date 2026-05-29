#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Carrera.h"
#include <vector>

class CarreraDAO {
private:
    dbConexion& db;

public:
    CarreraDAO(dbConexion& conexion);
    std::vector<Carrera> obtenerTodas();
    bool insertar(Carrera carrera);
};