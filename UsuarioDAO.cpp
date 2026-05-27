#include "UsuarioDAO.h"
#include <mysql.h>
#include <string>
#include <cstdlib>
#include <iostream>

using namespace std;

UsuarioDAO::UsuarioDAO(dbConexion& conexion) : db(conexion) {
}

bool UsuarioDAO::login(string correo, string password, Usuario& usuarioEncontrado) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "SELECT idUsuario, correo, passwordHash, rol "
        "FROM Usuario "
        "WHERE correo = '" + correo + "' AND passwordHash = '" + password + "' "
        "LIMIT 1";

    cout << "Consulta: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL: " << mysql_error(conexion) << endl;
        return false;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado." << endl;
        return false;
    }

    MYSQL_ROW fila = mysql_fetch_row(resultado);

    if (fila != nullptr) {
        usuarioEncontrado.idUsuario = atoi(fila[0]);
        usuarioEncontrado.correo = fila[1];
        usuarioEncontrado.password = fila[2];
        usuarioEncontrado.rol = fila[3];

        mysql_free_result(resultado);
        return true;
    }

    cout << "No se encontro usuario con esas credenciales." << endl;
    mysql_free_result(resultado);
    return false;
}