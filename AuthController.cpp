#include "AuthController.h"

AuthController::AuthController(UsuarioDAO& dao) : usuarioDAO(dao) {
}

bool AuthController::iniciarSesion(string correo, string password, Usuario& usuarioAutenticado) {
    if (correo.empty() || password.empty()) {
        return false;
    }

    return usuarioDAO.login(correo, password, usuarioAutenticado);
}   