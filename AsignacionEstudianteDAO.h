#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "CursoAsignado.h"
#include <vector>

class AsignacionEstudianteDAO {
private:
    dbConexion& db;

public:
    AsignacionEstudianteDAO(dbConexion& conexion);
    std::vector<CursoAsignado> obtenerCursosPorCarnet(const std::string& carnet);
};