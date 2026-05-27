#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Estudiante.h"

class EstudianteDAO {
private:
    dbConexion& db;

public:
    EstudianteDAO(dbConexion& conexion);
    bool obtenerPorCorreo(string correo, Estudiante& estudianteEncontrado);
    bool insertar(Estudiante estudiante);
};