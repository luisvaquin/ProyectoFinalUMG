#pragma once
#include <string>

using namespace std;

struct Usuario {
    int idUsuario = 0;
    string correo;
    string password;
    string rol;
};