#include "ActividadDAO.h"
#include <mysql.h>
#include <string>
#include <iostream>

using namespace std;

ActividadDAO::ActividadDAO(dbConexion& conexion) : db(conexion) {
}

vector<Actividad> ActividadDAO::obtenerTodas() {
    vector<Actividad> actividades;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return actividades;
    }

    string consulta =
        "SELECT idActividad, idSeccion, nombre, tipo, ponderacion, fechaEntrega, unidad "
        "FROM Actividad";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener actividades: " << mysql_error(conexion) << endl;
        return actividades;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de actividades." << endl;
        return actividades;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Actividad actividad;
        actividad.idActividad = fila[0] ? atoi(fila[0]) : 0;
        actividad.idSeccion = fila[1] ? atoi(fila[1]) : 0;
        actividad.nombre = fila[2] ? fila[2] : "";
        actividad.tipo = fila[3] ? fila[3] : "";
        actividad.ponderacion = fila[4] ? atof(fila[4]) : 0.0;
        actividad.fechaEntrega = fila[5] ? fila[5] : "";
        actividad.unidad = fila[6] ? fila[6] : "";

        actividades.push_back(actividad);
    }

    mysql_free_result(resultado);
    return actividades;
}

vector<Actividad> ActividadDAO::obtenerPorSeccion(int idSeccion) {
    vector<Actividad> actividades;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return actividades;
    }

    string consulta =
        "SELECT idActividad, idSeccion, nombre, tipo, ponderacion, fechaEntrega, unidad "
        "FROM Actividad "
        "WHERE idSeccion = " + to_string(idSeccion);

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener actividades por seccion: " << mysql_error(conexion) << endl;
        return actividades;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de actividades por seccion." << endl;
        return actividades;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Actividad actividad;
        actividad.idActividad = fila[0] ? atoi(fila[0]) : 0;
        actividad.idSeccion = fila[1] ? atoi(fila[1]) : 0;
        actividad.nombre = fila[2] ? fila[2] : "";
        actividad.tipo = fila[3] ? fila[3] : "";
        actividad.ponderacion = fila[4] ? atof(fila[4]) : 0.0;
        actividad.fechaEntrega = fila[5] ? fila[5] : "";
        actividad.unidad = fila[6] ? fila[6] : "";

        actividades.push_back(actividad);
    }

    mysql_free_result(resultado);
    return actividades;
}

bool ActividadDAO::insertar(Actividad actividad) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Actividad (idSeccion, nombre, tipo, ponderacion, fechaEntrega, unidad) VALUES (" +
        to_string(actividad.idSeccion) + ", '" +
        actividad.nombre + "', '" +
        actividad.tipo + "', " +
        to_string(actividad.ponderacion) + ", '" +
        actividad.fechaEntrega + "', '" +
        actividad.unidad + "')";

    cout << "Consulta actividad: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar actividad: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}
