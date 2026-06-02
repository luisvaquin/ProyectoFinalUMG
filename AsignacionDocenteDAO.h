#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "SeccionAsignadaDocente.h"
#include <vector>
#include <string>

class AsignacionDocenteDAO {
private:
    dbConexion& db;

public:
    AsignacionDocenteDAO(dbConexion& conexion);
    std::vector<SeccionAsignadaDocente> obtenerSeccionesPorCatedratico(int idCatedratico);
    bool insertar(int idCatedratico, int idSeccion, std::string estado);
};