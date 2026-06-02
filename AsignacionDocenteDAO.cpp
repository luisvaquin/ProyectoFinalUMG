#include "AsignacionDocenteDAO.h"
#include <mysql.h>
#include <string>
#include <cstdlib>
#include <iostream>

using namespace std;

AsignacionDocenteDAO::AsignacionDocenteDAO(dbConexion& conexion) : db(conexion) {
}

vector<SeccionAsignadaDocente> AsignacionDocenteDAO::obtenerSeccionesPorCatedratico(int idCatedratico) {
    vector<SeccionAsignadaDocente> secciones;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        return secciones;
    }

    string consulta =
        "SELECT c.nombre, s.codigo, s.ciclo, s.semestre, ad.estado "
        "FROM AsignacionDocente ad "
        "INNER JOIN Seccion s ON ad.idSeccion = s.idSeccion "
        "INNER JOIN Curso c ON s.idCurso = c.idCurso "
        "WHERE ad.idCatedratico = " + to_string(idCatedratico);

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        return secciones;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        return secciones;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        SeccionAsignadaDocente seccion;
        seccion.nombreCurso = fila[0] ? fila[0] : "";
        seccion.codigoSeccion = fila[1] ? fila[1] : "";
        seccion.ciclo = fila[2] ? fila[2] : "";
        seccion.semestre = fila[3] ? fila[3] : "";
        seccion.estado = fila[4] ? fila[4] : "";

        secciones.push_back(seccion);
    }

    mysql_free_result(resultado);
    return secciones;
}

bool AsignacionDocenteDAO::insertar(int idCatedratico, int idSeccion, string estado) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        return false;
    }

    string consulta =
        "INSERT INTO AsignacionDocente (idCatedratico, idSeccion, fechaAsignacion, estado) VALUES (" +
        to_string(idCatedratico) + ", " +
        to_string(idSeccion) + ", CURDATE(), '" +
        estado + "')";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar asignacion docente: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}
