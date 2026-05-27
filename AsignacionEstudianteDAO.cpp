#include "AsignacionEstudianteDAO.h"
#include <mysql.h>
#include <cstdlib>

using namespace std;

AsignacionEstudianteDAO::AsignacionEstudianteDAO(dbConexion& conexion) : db(conexion) {
}

vector<CursoAsignado> AsignacionEstudianteDAO::obtenerCursosPorCarnet(const string& carnet) {
    vector<CursoAsignado> cursos;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        return cursos;
    }

    string consulta =
        "SELECT c.nombre, s.codigo, s.ciclo, s.semestre, ae.notaFinal, ae.estado "
        "FROM AsignacionEstudiante ae "
        "INNER JOIN Seccion s ON ae.idSeccion = s.idSeccion "
        "INNER JOIN Curso c ON s.idCurso = c.idCurso "
        "WHERE ae.carnetEstudiante = '" + carnet + "'";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        return cursos;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        return cursos;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        CursoAsignado curso;
        curso.nombreCurso = fila[0] ? fila[0] : "";
        curso.codigoSeccion = fila[1] ? fila[1] : "";
        curso.ciclo = fila[2] ? fila[2] : "";
        curso.semestre = fila[3] ? fila[3] : "";
        curso.notaFinal = fila[4] ? atof(fila[4]) : 0.0;
        curso.estado = fila[5] ? fila[5] : "";

        cursos.push_back(curso);
    }

    mysql_free_result(resultado);
    return cursos;
}