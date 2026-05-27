#pragma once
#include "../ProyectoFinalUMG/AuthController.h"

class LoginConsole {
private:
    AuthController& authController;

public:
    LoginConsole(AuthController& controller);
    void mostrar();
};