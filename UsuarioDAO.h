#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Usuario.h"

class UsuarioDAO {
private:
    dbConexion& db;

public:
    UsuarioDAO(dbConexion& conexion);
    bool login(string correo, string password, Usuario& usuarioEncontrado);
};