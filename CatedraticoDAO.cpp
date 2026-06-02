#include "CatedraticoDAO.h"
#include <mysql.h>
#include <string>
#include <cstdlib>
#include <iostream>

using namespace std;

CatedraticoDAO::CatedraticoDAO(dbConexion& conexion) : db(conexion) {
}

bool CatedraticoDAO::obtenerPorCorreo(string correo, Catedratico& catedraticoEncontrado) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "SELECT idCatedratico, idUsuario, nombre, apellido, correo, especialidad "
        "FROM Catedratico "
        "WHERE correo = '" + correo + "' "
        "LIMIT 1";

    cout << "Consulta catedratico por correo: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL en obtenerPorCorreo catedratico: " << mysql_error(conexion) << endl;
        return false;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de catedratico." << endl;
        return false;
    }

    MYSQL_ROW fila = mysql_fetch_row(resultado);

    if (fila != nullptr) {
        catedraticoEncontrado.idCatedratico = fila[0] ? atoi(fila[0]) : 0;
        catedraticoEncontrado.idUsuario = fila[1] ? atoi(fila[1]) : 0;
        catedraticoEncontrado.nombre = fila[2] ? fila[2] : "";
        catedraticoEncontrado.apellido = fila[3] ? fila[3] : "";
        catedraticoEncontrado.correo = fila[4] ? fila[4] : "";
        catedraticoEncontrado.especialidad = fila[5] ? fila[5] : "";

        mysql_free_result(resultado);
        return true;
    }

    cout << "No se encontro catedratico con ese correo." << endl;
    mysql_free_result(resultado);
    return false;
}

bool CatedraticoDAO::insertar(Catedratico catedratico) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Catedratico (idUsuario, nombre, apellido, correo, especialidad) VALUES (" +
        to_string(catedratico.idUsuario) + ", '" +
        catedratico.nombre + "', '" +
        catedratico.apellido + "', '" +
        catedratico.correo + "', '" +
        catedratico.especialidad + "')";

    cout << "Consulta insertar catedratico: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar catedratico: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}

vector<Catedratico> CatedraticoDAO::obtenerTodos() {
    vector<Catedratico> catedraticos;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return catedraticos;
    }

    string consulta =
        "SELECT idCatedratico, idUsuario, nombre, apellido, correo, especialidad "
        "FROM Catedratico "
        "ORDER BY nombre, apellido";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener catedraticos: " << mysql_error(conexion) << endl;
        return catedraticos;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de catedraticos." << endl;
        return catedraticos;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Catedratico catedratico;
        catedratico.idCatedratico = fila[0] ? atoi(fila[0]) : 0;
        catedratico.idUsuario = fila[1] ? atoi(fila[1]) : 0;
        catedratico.nombre = fila[2] ? fila[2] : "";
        catedratico.apellido = fila[3] ? fila[3] : "";
        catedratico.correo = fila[4] ? fila[4] : "";
        catedratico.especialidad = fila[5] ? fila[5] : "";
        catedraticos.push_back(catedratico);
    }

    mysql_free_result(resultado);
    return catedraticos;
}
