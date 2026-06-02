#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "NotaActividad.h"
#include <vector>
#include <string>

struct DetalleNotaActividadEstudiante {
    std::string nombreCurso;
    std::string codigoSeccion;
    std::string nombreActividad;
    std::string tipoActividad;
    std::string unidad;
    double notaObtenida = 0.0;
    std::string observacion;
};

struct DetalleActividadPendienteEstudiante {
    std::string nombreCurso;
    std::string codigoSeccion;
    std::string nombreActividad;
    std::string tipoActividad;
    std::string unidad;
    std::string fechaEntrega;
};

class NotaActividadDAO {
private:
    dbConexion& db;
    bool recalcularNotaFinal(int idAsignacionEstudiante);

public:
    NotaActividadDAO(dbConexion& conexion);
    std::vector<NotaActividad> obtenerTodas();
    std::vector<DetalleNotaActividadEstudiante> obtenerPorCarnet(const std::string& carnet);
    std::vector<DetalleActividadPendienteEstudiante> obtenerPendientesPorCarnet(const std::string& carnet);
    bool insertar(NotaActividad notaActividad);
};
