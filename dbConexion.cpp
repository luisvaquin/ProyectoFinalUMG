#include "dbConexion.h"
#include <iostream>

using namespace std;

dbConexion::dbConexion() {
    conectar = nullptr;
}

bool dbConexion::conectarBD() {
    conectar = mysql_init(0);

    conectar = mysql_real_connect(
        conectar,
        "localhost",
        "root",
        "admin",
        "controlcursosumg",
        3306,
        NULL,
        0
    );

    if (conectar) {
        cout << "Conexion exitosa papi" << endl;
        return true;
    }
    else {
        cout << "Conexion fallida papu" << endl;
        return false;
    }
}

MYSQL* dbConexion::obtenerConexion() {
    return conectar;
}

void dbConexion::cerrarConexion() {
    if (conectar != nullptr) {
        mysql_close(conectar);
        conectar = nullptr;
    }
}