#include "AsignacionEstudianteDAO.h"
#include <mysql.h>
#include <cstdlib>
#include <iostream>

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
        "SELECT c.nombre, "
        "COALESCE(CONCAT(cat.nombre, ' ', cat.apellido), 'Sin asignar'), "
        "s.codigo, s.ciclo, s.semestre, ae.notaFinal, ae.estado "
        "FROM AsignacionEstudiante ae "
        "INNER JOIN Seccion s ON ae.idSeccion = s.idSeccion "
        "INNER JOIN Curso c ON s.idCurso = c.idCurso "
        "LEFT JOIN AsignacionDocente ad ON s.idSeccion = ad.idSeccion "
        "LEFT JOIN Catedratico cat ON ad.idCatedratico = cat.idCatedratico "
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
        curso.nombreCatedratico = fila[1] ? fila[1] : "";
        curso.codigoSeccion = fila[2] ? fila[2] : "";
        curso.ciclo = fila[3] ? fila[3] : "";
        curso.semestre = fila[4] ? fila[4] : "";
        curso.notaFinal = fila[5] ? atof(fila[5]) : 0.0;
        curso.estado = fila[6] ? fila[6] : "";

        cursos.push_back(curso);
    }

    mysql_free_result(resultado);
    return cursos;
}

bool AsignacionEstudianteDAO::insertar(const string& carnetEstudiante, int idSeccion, double notaFinal, const string& estado) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        return false;
    }

    string consulta =
        "INSERT INTO AsignacionEstudiante (carnetEstudiante, idSeccion, fechaAsignacion, notaFinal, estado) VALUES ('" +
        carnetEstudiante + "', " +
        to_string(idSeccion) + ", CURDATE(), " +
        to_string(notaFinal) + ", '" +
        estado + "')";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar asignacion estudiante: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}
