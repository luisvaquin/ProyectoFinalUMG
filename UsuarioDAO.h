#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "Usuario.h"
#include <vector>

class UsuarioDAO {
private:
    dbConexion& db;

public:
    UsuarioDAO(dbConexion& conexion);
    bool login(string correo, string password, Usuario& usuarioEncontrado);
    std::vector<Usuario> obtenerTodos();
    bool insertar(Usuario usuario);
};