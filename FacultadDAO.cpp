#include "FacultadDAO.h"
#include <mysql.h>
#include <string>
#include <iostream>

using namespace std;

FacultadDAO::FacultadDAO(dbConexion& conexion) : db(conexion) {
}

vector<Facultad> FacultadDAO::obtenerTodas() {
    vector<Facultad> facultades;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return facultades;
    }

    string consulta =
        "SELECT idFacultad, nombre "
        "FROM Facultad";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener facultades: " << mysql_error(conexion) << endl;
        return facultades;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de facultades." << endl;
        return facultades;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Facultad facultad;
        facultad.idFacultad = fila[0] ? atoi(fila[0]) : 0;
        facultad.nombre = fila[1] ? fila[1] : "";

        facultades.push_back(facultad);
    }

    mysql_free_result(resultado);
    return facultades;
}

bool FacultadDAO::insertar(Facultad facultad) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Facultad (nombre) VALUES ('" + facultad.nombre + "')";

    cout << "Consulta facultad: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar facultad: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}