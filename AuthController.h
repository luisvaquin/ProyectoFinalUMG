#pragma once
#include "../ProyectoFinalUMG/UsuarioDAO.h"

class AuthController {
private:
    UsuarioDAO& usuarioDAO;

public:
    AuthController(UsuarioDAO& dao);
    bool iniciarSesion(string correo, string password, Usuario& usuarioAutenticado);
};