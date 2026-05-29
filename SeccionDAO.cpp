#include "SeccionDAO.h"
#include <mysql.h>
#include <string>
#include <iostream>

using namespace std;

SeccionDAO::SeccionDAO(dbConexion& conexion) : db(conexion) {
}

vector<Seccion> SeccionDAO::obtenerTodas() {
    vector<Seccion> secciones;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return secciones;
    }

    string consulta =
        "SELECT idSeccion, idCurso, codigo, ciclo, semestre, cupoMaximo "
        "FROM Seccion";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener secciones: " << mysql_error(conexion) << endl;
        return secciones;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de secciones." << endl;
        return secciones;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Seccion seccion;
        seccion.idSeccion = fila[0] ? atoi(fila[0]) : 0;
        seccion.idCurso = fila[1] ? atoi(fila[1]) : 0;
        seccion.codigo = fila[2] ? fila[2] : "";
        seccion.ciclo = fila[3] ? fila[3] : "";
        seccion.semestre = fila[4] ? fila[4] : "";
        seccion.cupoMaximo = fila[5] ? atoi(fila[5]) : 0;

        secciones.push_back(seccion);
    }

    mysql_free_result(resultado);
    return secciones;
}

bool SeccionDAO::insertar(Seccion seccion) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Seccion (idCurso, codigo, ciclo, semestre, cupoMaximo) VALUES (" +
        to_string(seccion.idCurso) + ", '" +
        seccion.codigo + "', '" +
        seccion.ciclo + "', '" +
        seccion.semestre + "', " +
        to_string(seccion.cupoMaximo) + ")";

    cout << "Consulta seccion: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar seccion: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}