#include "NotaActividadDAO.h"
#include <mysql.h>
#include <string>
#include <iostream>

using namespace std;

NotaActividadDAO::NotaActividadDAO(dbConexion& conexion) : db(conexion) {
}

vector<NotaActividad> NotaActividadDAO::obtenerTodas() {
    vector<NotaActividad> notas;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return notas;
    }

    string consulta =
        "SELECT idNotaActividad, idAsignacionEstudiante, idActividad, notaObtenida, observacion "
        "FROM NotaActividad";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener notas de actividad: " << mysql_error(conexion) << endl;
        return notas;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de notas de actividad." << endl;
        return notas;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        NotaActividad nota;
        nota.idNotaActividad = fila[0] ? atoi(fila[0]) : 0;
        nota.idAsignacionEstudiante = fila[1] ? atoi(fila[1]) : 0;
        nota.idActividad = fila[2] ? atoi(fila[2]) : 0;
        nota.notaObtenida = fila[3] ? atof(fila[3]) : 0.0;
        nota.observacion = fila[4] ? fila[4] : "";

        notas.push_back(nota);
    }

    mysql_free_result(resultado);
    return notas;
}

vector<DetalleNotaActividadEstudiante> NotaActividadDAO::obtenerPorCarnet(const string& carnet) {
    vector<DetalleNotaActividadEstudiante> detalles;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return detalles;
    }

    string consulta =
        "SELECT c.nombre, s.codigo, a.nombre, a.tipo, a.unidad, na.notaObtenida, na.observacion "
        "FROM NotaActividad na "
        "INNER JOIN AsignacionEstudiante ae ON na.idAsignacionEstudiante = ae.idAsignacionEstudiante "
        "INNER JOIN Actividad a ON na.idActividad = a.idActividad "
        "INNER JOIN Seccion s ON ae.idSeccion = s.idSeccion "
        "INNER JOIN Curso c ON s.idCurso = c.idCurso "
        "WHERE ae.carnetEstudiante = '" + carnet + "' "
        "ORDER BY c.nombre, s.codigo, a.nombre";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener notas por carnet: " << mysql_error(conexion) << endl;
        return detalles;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de notas por carnet." << endl;
        return detalles;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        DetalleNotaActividadEstudiante detalle;
        detalle.nombreCurso = fila[0] ? fila[0] : "";
        detalle.codigoSeccion = fila[1] ? fila[1] : "";
        detalle.nombreActividad = fila[2] ? fila[2] : "";
        detalle.tipoActividad = fila[3] ? fila[3] : "";
        detalle.unidad = fila[4] ? fila[4] : "";
        detalle.notaObtenida = fila[5] ? atof(fila[5]) : 0.0;
        detalle.observacion = fila[6] ? fila[6] : "";
        detalles.push_back(detalle);
    }

    mysql_free_result(resultado);
    return detalles;
}

vector<DetalleActividadPendienteEstudiante> NotaActividadDAO::obtenerPendientesPorCarnet(const string& carnet) {
    vector<DetalleActividadPendienteEstudiante> detalles;
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return detalles;
    }

    string consulta =
        "SELECT c.nombre, s.codigo, a.nombre, a.tipo, a.unidad, a.fechaEntrega "
        "FROM AsignacionEstudiante ae "
        "INNER JOIN Seccion s ON ae.idSeccion = s.idSeccion "
        "INNER JOIN Curso c ON s.idCurso = c.idCurso "
        "INNER JOIN Actividad a ON s.idSeccion = a.idSeccion "
        "LEFT JOIN NotaActividad na "
        "ON na.idAsignacionEstudiante = ae.idAsignacionEstudiante AND na.idActividad = a.idActividad "
        "WHERE ae.carnetEstudiante = '" + carnet + "' "
        "AND na.idNotaActividad IS NULL "
        "ORDER BY a.fechaEntrega, c.nombre, a.nombre";

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al obtener actividades pendientes: " << mysql_error(conexion) << endl;
        return detalles;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado de actividades pendientes." << endl;
        return detalles;
    }

    MYSQL_ROW fila;
    while ((fila = mysql_fetch_row(resultado)) != nullptr) {
        DetalleActividadPendienteEstudiante detalle;
        detalle.nombreCurso = fila[0] ? fila[0] : "";
        detalle.codigoSeccion = fila[1] ? fila[1] : "";
        detalle.nombreActividad = fila[2] ? fila[2] : "";
        detalle.tipoActividad = fila[3] ? fila[3] : "";
        detalle.unidad = fila[4] ? fila[4] : "";
        detalle.fechaEntrega = fila[5] ? fila[5] : "";
        detalles.push_back(detalle);
    }

    mysql_free_result(resultado);
    return detalles;
}

bool NotaActividadDAO::recalcularNotaFinal(int idAsignacionEstudiante) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consultaCalculo =
        "SELECT COALESCE(SUM((na.notaObtenida * a.ponderacion) / 100), 0), COUNT(*) "
        "FROM NotaActividad na "
        "INNER JOIN Actividad a ON na.idActividad = a.idActividad "
        "WHERE na.idAsignacionEstudiante = " + to_string(idAsignacionEstudiante);

    if (mysql_query(conexion, consultaCalculo.c_str()) != 0) {
        cout << "Error MySQL al calcular nota final: " << mysql_error(conexion) << endl;
        return false;
    }

    MYSQL_RES* resultado = mysql_store_result(conexion);
    if (resultado == nullptr) {
        cout << "No se pudo obtener resultado del calculo de nota final." << endl;
        return false;
    }

    MYSQL_ROW fila = mysql_fetch_row(resultado);
    double notaFinal = (fila != nullptr && fila[0] != nullptr) ? atof(fila[0]) : 0.0;
    int cantidadNotas = (fila != nullptr && fila[1] != nullptr) ? atoi(fila[1]) : 0;
    mysql_free_result(resultado);

    string estado = "ACTIVO";
    if (cantidadNotas > 0) {
        estado = (notaFinal >= 61.0) ? "APROBADO" : "REPROBADO";
    }

    string consultaUpdate =
        "UPDATE AsignacionEstudiante "
        "SET notaFinal = " + to_string(notaFinal) +
        ", estado = '" + estado + "'" +
        " WHERE idAsignacionEstudiante = " + to_string(idAsignacionEstudiante);

    if (mysql_query(conexion, consultaUpdate.c_str()) != 0) {
        cout << "Error MySQL al actualizar nota final: " << mysql_error(conexion) << endl;
        return false;
    }

    return true;
}

bool NotaActividadDAO::insertar(NotaActividad notaActividad) {
    MYSQL* conexion = db.obtenerConexion();

    if (conexion == nullptr) {
        cout << "La conexion es nula." << endl;
        return false;
    }

    string consultaExistente =
        "SELECT idNotaActividad "
        "FROM NotaActividad "
        "WHERE idAsignacionEstudiante = " + to_string(notaActividad.idAsignacionEstudiante) +
        " AND idActividad = " + to_string(notaActividad.idActividad) +
        " LIMIT 1";

    if (mysql_query(conexion, consultaExistente.c_str()) != 0) {
        cout << "Error MySQL al buscar nota existente: " << mysql_error(conexion) << endl;
        return false;
    }

    MYSQL_RES* resultadoExistente = mysql_store_result(conexion);
    if (resultadoExistente == nullptr) {
        cout << "No se pudo obtener resultado de la nota existente." << endl;
        return false;
    }

    MYSQL_ROW filaExistente = mysql_fetch_row(resultadoExistente);
    bool existeNota = filaExistente != nullptr;
    int idNotaExistente = existeNota && filaExistente[0] ? atoi(filaExistente[0]) : 0;
    mysql_free_result(resultadoExistente);

    string consulta;
    if (existeNota) {
        consulta =
            "UPDATE NotaActividad SET "
            "notaObtenida = " + to_string(notaActividad.notaObtenida) + ", "
            "observacion = '" + notaActividad.observacion + "' "
            "WHERE idNotaActividad = " + to_string(idNotaExistente);
    }
    else {
        consulta =
            "INSERT INTO NotaActividad (idAsignacionEstudiante, idActividad, notaObtenida, observacion) VALUES (" +
            to_string(notaActividad.idAsignacionEstudiante) + ", " +
            to_string(notaActividad.idActividad) + ", " +
            to_string(notaActividad.notaObtenida) + ", '" +
            notaActividad.observacion + "')";
    }

    cout << "Consulta nota actividad: " << consulta << endl;

    if (mysql_query(conexion, consulta.c_str()) != 0) {
        cout << "Error MySQL al insertar nota de actividad: " << mysql_error(conexion) << endl;
        return false;
    }

    return recalcularNotaFinal(notaActividad.idAsignacionEstudiante);
}
