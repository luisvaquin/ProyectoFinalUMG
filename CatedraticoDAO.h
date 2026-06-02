#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Catedratico.h"
#include <vector>

class CatedraticoDAO {
private:
    dbConexion& db;

public:
    CatedraticoDAO(dbConexion& conexion);
    bool obtenerPorCorreo(string correo, Catedratico& catedraticoEncontrado);
    bool insertar(Catedratico catedratico);
    std::vector<Catedratico> obtenerTodos();
};
