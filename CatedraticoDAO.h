#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Catedratico.h"

class CatedraticoDAO {
private:
    dbConexion& db;

public:
    CatedraticoDAO(dbConexion& conexion);
    bool obtenerPorCorreo(string correo, Catedratico& catedraticoEncontrado);
    bool insertar(Catedratico catedratico);
};