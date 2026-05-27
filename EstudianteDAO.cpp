#include "EstudianteDAO.h"
#include <mysql.h>
#include <string>
#include <cstdlib>
#include <iostream>

using namespace std;

EstudianteDAO::EstudianteDAO(dbConexion& conexion) : db(conexion) {
}

bool EstudianteDAO::obtenerPorCorreo(string correo, Estudiante& estudianteEncontrado) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "SELECT carnet, idUsuario, nombre, apellido, correo, telefono "
        "FROM Estudiante "
        "WHERE correo = '" + correo + "' "
        "LIMIT 1";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL en obtenerPorCorreo: " << mysql_error(conexion) << endl;
        return false;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado." << endl;
        return false;
    }

    MYSQL_ROW fila = mysql_fetch_row(resultado);

    if (fila != nullptr) {
        estudianteEncontrado.carnet = fila[0] ? fila[0] : "";
        estudianteEncontrado.idUsuario = fila[1] ? atoi(fila[1]) : 0;
        estudianteEncontrado.nombre = fila[2] ? fila[2] : "";
        estudianteEncontrado.apellido = fila[3] ? fila[3] : "";
        estudianteEncontrado.correo = fila[4] ? fila[4] : "";
        estudianteEncontrado.telefono = fila[5] ? fila[5] : "";

        mysql_free_result(resultado);
        return true;
    }

    mysql_free_result(resultado);
    return false;
}

bool EstudianteDAO::insertar(Estudiante estudiante) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Estudiante (carnet, idUsuario, nombre, apellido, correo, telefono) VALUES ('" +
        estudiante.carnet + "', " +
        to_string(estudiante.idUsuario) + ", '" +
        estudiante.nombre + "', '" +
        estudiante.apellido + "', '" +
        estudiante.correo + "', '" +
        estudiante.telefono + "')";

    cout << "Consulta estudiante: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar estudiante: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}