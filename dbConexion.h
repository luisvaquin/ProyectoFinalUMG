#pragma once
#include <mysql.h>
#include <string>

class dbConexion {
private:
    MYSQL* conectar;

public:
    dbConexion();
    bool conectarBD();
    MYSQL* obtenerConexion();
    void cerrarConexion();
};