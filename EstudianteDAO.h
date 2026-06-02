#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Estudiante.h"
#include <vector>

class EstudianteDAO {
private:
    dbConexion& db;

public:
    EstudianteDAO(dbConexion& conexion);
    bool obtenerPorCorreo(string correo, Estudiante& estudianteEncontrado);
    bool insertar(Estudiante estudiante);
    std::vector<Estudiante> obtenerTodos();
};
