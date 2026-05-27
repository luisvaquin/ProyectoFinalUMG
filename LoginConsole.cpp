#include "LoginConsole.h"
#include <iostream>
#include <string>

using namespace std;

LoginConsole::LoginConsole(AuthController& controller) : authController(controller) {
}

void LoginConsole::mostrar() {
    string correo;
    string password;
    Usuario usuarioAutenticado;

    cout << "==============================" << endl;
    cout << "   LOGIN CONSOLA UMG          " << endl;
    cout << "==============================" << endl;

    cout << "Correo: ";
    getline(cin, correo);

    cout << "Password: ";
    getline(cin, password);

    bool acceso = authController.iniciarSesion(correo, password, usuarioAutenticado);

    if (acceso) {
        cout << "\nBienvenido al sistema" << endl;
        cout << "Correo: " << usuarioAutenticado.correo << endl;
        cout << "Rol: " << usuarioAutenticado.rol << endl;
        cout << "Id: " << usuarioAutenticado.idUsuario << endl;
    }
    else {
        cout << "\nCredenciales incorrectas." << endl;
    }
}