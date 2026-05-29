#include "CarreraDAO.h"
#include <mysql.h>
#include <string>
#include <iostream>

using namespace std;

CarreraDAO::CarreraDAO(dbConexion& conexion) : db(conexion) {
}

vector<Carrera> CarreraDAO::obtenerTodas() {
    vector<Carrera> carreras;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return carreras;
    }

    string consulta =
        "SELECT idCarrera, idFacultad, nombre "
        "FROM Carrera";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener carreras: " << mysql_error(conexion) << endl;
        return carreras;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de carreras." << endl;
        return carreras;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Carrera carrera;
        carrera.idCarrera = fila[0] ? atoi(fila[0]) : 0;
        carrera.idFacultad = fila[1] ? atoi(fila[1]) : 0;
        carrera.nombre = fila[2] ? fila[2] : "";

        carreras.push_back(carrera);
    }

    mysql_free_result(resultado);
    return carreras;
}

bool CarreraDAO::insertar(Carrera carrera) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Carrera (idFacultad, nombre) VALUES (" +
        to_string(carrera.idFacultad) + ", '" +
        carrera.nombre + "')";

    cout << "Consulta carrera: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar carrera: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}