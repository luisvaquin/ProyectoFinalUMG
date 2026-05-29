#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Curso.h"
#include <vector>

class CursoDAO {
private:
    dbConexion& db;

public:
    CursoDAO(dbConexion& conexion);
    std::vector<Curso> obtenerTodos();
    bool insertar(Curso curso);
};