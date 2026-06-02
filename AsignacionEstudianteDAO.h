#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "CursoAsignado.h"
#include <vector>
#include <string>

class AsignacionEstudianteDAO {
private:
    dbConexion& db;

public:
    AsignacionEstudianteDAO(dbConexion& conexion);
    std::vector<CursoAsignado> obtenerCursosPorCarnet(const std::string& carnet);
    bool insertar(const std::string& carnetEstudiante, int idSeccion, double notaFinal, const std::string& estado);
};