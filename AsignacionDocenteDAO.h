#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "SeccionAsignadaDocente.h"
#include <vector>

class AsignacionDocenteDAO {
private:
    dbConexion& db;

public:
    AsignacionDocenteDAO(dbConexion& conexion);
    std::vector<SeccionAsignadaDocente> obtenerSeccionesPorCatedratico(int idCatedratico);
};