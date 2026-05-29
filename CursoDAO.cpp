#include "CursoDAO.h"
#include <mysql.h>
#include <string>
#include <iostream>

using namespace std;

CursoDAO::CursoDAO(dbConexion& conexion) : db(conexion) {
}

vector<Curso> CursoDAO::obtenerTodos() {
    vector<Curso> cursos;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return cursos;
    }

    string consulta =
        "SELECT idCurso, idCarrera, nombre, creditos "
        "FROM Curso";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener cursos: " << mysql_error(conexion) << endl;
        return cursos;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de cursos." << endl;
        return cursos;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        Curso curso;
        curso.idCurso = fila[0] ? atoi(fila[0]) : 0;
        curso.idCarrera = fila[1] ? atoi(fila[1]) : 0;
        curso.nombre = fila[2] ? fila[2] : "";
        curso.creditos = fila[3] ? atoi(fila[3]) : 0;

        cursos.push_back(curso);
    }

    mysql_free_result(resultado);
    return cursos;
}

bool CursoDAO::insertar(Curso curso) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consulta =
        "INSERT INTO Curso (idCarrera, nombre, creditos) VALUES (" +
        to_string(curso.idCarrera) + ", '" +
        curso.nombre + "', " +
        to_string(curso.creditos) + ")";

    cout << "Consulta curso: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar curso: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}