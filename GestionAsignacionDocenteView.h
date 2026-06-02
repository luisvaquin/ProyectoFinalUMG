#pragma once
#include "../ProyectoFinalUMG/AsignacionDocenteDAO.h"
#include "../ProyectoFinalUMG/CatedraticoDAO.h"
#include "../ProyectoFinalUMG/SeccionDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <mysql.h>
#include <msclr/marshal_cppstd.h>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class OpcionCatedraticoDocente
	{
	public:
		int Id;
		String^ Texto;

		virtual String^ ToString() override
		{
			return Texto;
		}
	};

	public ref class OpcionSeccionDocente
	{
	public:
		int Id;
		String^ Texto;

		virtual String^ ToString() override
		{
			return Texto;
		}
	};

	public ref class GestionAsignacionDocenteView : public System::Windows::Forms::Form
	{
	public:
		GestionAsignacionDocenteView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Asignacion Docente";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarCatedraticos();
			cargarSecciones();
		}

	protected:
		~GestionAsignacionDocenteView()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		dbConexion* db;
		String^ correoUsuario;
		String^ rolUsuario;
		System::ComponentModel::Container^ components;

		System::Windows::Forms::Label^ lblTitulo;
		System::Windows::Forms::Label^ lblUsuario;
		System::Windows::Forms::Label^ lblCatedratico;
		System::Windows::Forms::Label^ lblSeccion;
		System::Windows::Forms::Label^ lblEstado;
		System::Windows::Forms::ComboBox^ cmbCatedratico;
		System::Windows::Forms::ComboBox^ cmbSeccion;
		System::Windows::Forms::ComboBox^ cmbEstado;
		System::Windows::Forms::Button^ btnGuardarAsignacion;

		void cargarCatedraticos()
		{
			cmbCatedratico->Items->Clear();

			if (db == nullptr) {
				return;
			}

			CatedraticoDAO catedraticoDAO(*db);
			std::vector<Catedratico> catedraticos = catedraticoDAO.obtenerTodos();

			for (size_t i = 0; i < catedraticos.size(); i++) {
				OpcionCatedraticoDocente^ opcion = gcnew OpcionCatedraticoDocente();
				opcion->Id = catedraticos[i].idCatedratico;
				opcion->Texto = gcnew String((catedraticos[i].nombre + " " + catedraticos[i].apellido + " (" + catedraticos[i].correo + ")").c_str());
				cmbCatedratico->Items->Add(opcion);
			}

			cmbCatedratico->SelectedIndex = -1;
		}

		void cargarSecciones()
		{
			cmbSeccion->Items->Clear();

			if (db == nullptr) {
				return;
			}

			MYSQL* conexion = db->obtenerConexion();
			if (conexion == nullptr) {
				return;
			}

			std::string consulta =
				"SELECT s.idSeccion, f.nombre, ca.nombre, cu.nombre, s.codigo, s.ciclo, s.semestre "
				"FROM Seccion s "
				"INNER JOIN Curso cu ON s.idCurso = cu.idCurso "
				"INNER JOIN Carrera ca ON cu.idCarrera = ca.idCarrera "
				"INNER JOIN Facultad f ON ca.idFacultad = f.idFacultad "
				"ORDER BY f.nombre, ca.nombre, cu.nombre, s.codigo";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				return;
			}

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				OpcionSeccionDocente^ opcion = gcnew OpcionSeccionDocente();
				opcion->Id = fila[0] ? atoi(fila[0]) : 0;
				opcion->Texto =
					"Fac: " + gcnew String(fila[1] ? fila[1] : "") +
					" | Carr: " + gcnew String(fila[2] ? fila[2] : "") +
					" | Curso: " + gcnew String(fila[3] ? fila[3] : "") +
					" | Sec: " + gcnew String(fila[4] ? fila[4] : "") +
					" | Ciclo: " + gcnew String(fila[5] ? fila[5] : "") +
					" | Sem: " + gcnew String(fila[6] ? fila[6] : "") +
					" | ID " + opcion->Id.ToString();
				cmbSeccion->Items->Add(opcion);
			}

			mysql_free_result(resultado);

			cmbSeccion->SelectedIndex = -1;
		}

		void limpiarFormulario()
		{
			cmbCatedratico->SelectedIndex = -1;
			cmbSeccion->SelectedIndex = -1;
			cmbEstado->SelectedIndex = -1;
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblCatedratico = (gcnew System::Windows::Forms::Label());
			this->lblSeccion = (gcnew System::Windows::Forms::Label());
			this->lblEstado = (gcnew System::Windows::Forms::Label());
			this->cmbCatedratico = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSeccion = (gcnew System::Windows::Forms::ComboBox());
			this->cmbEstado = (gcnew System::Windows::Forms::ComboBox());
			this->btnGuardarAsignacion = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(198, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Asignacion Docente";
			// 
			// lblUsuario
			// 
			this->lblUsuario->AutoSize = true;
			this->lblUsuario->Location = System::Drawing::Point(32, 70);
			this->lblUsuario->Name = L"lblUsuario";
			this->lblUsuario->Size = System::Drawing::Size(46, 13);
			this->lblUsuario->TabIndex = 1;
			this->lblUsuario->Text = L"Usuario:";
			// 
			// lblCatedratico
			// 
			this->lblCatedratico->AutoSize = true;
			this->lblCatedratico->Location = System::Drawing::Point(35, 120);
			this->lblCatedratico->Name = L"lblCatedratico";
			this->lblCatedratico->Size = System::Drawing::Size(65, 13);
			this->lblCatedratico->TabIndex = 2;
			this->lblCatedratico->Text = L"Catedratico:";
			// 
			// lblSeccion
			// 
			this->lblSeccion->AutoSize = true;
			this->lblSeccion->Location = System::Drawing::Point(35, 175);
			this->lblSeccion->Name = L"lblSeccion";
			this->lblSeccion->Size = System::Drawing::Size(49, 13);
			this->lblSeccion->TabIndex = 3;
			this->lblSeccion->Text = L"Seccion:";
			// 
			// lblEstado
			// 
			this->lblEstado->AutoSize = true;
			this->lblEstado->Location = System::Drawing::Point(35, 230);
			this->lblEstado->Name = L"lblEstado";
			this->lblEstado->Size = System::Drawing::Size(43, 13);
			this->lblEstado->TabIndex = 4;
			this->lblEstado->Text = L"Estado:";
			// 
			// cmbCatedratico
			// 
			this->cmbCatedratico->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCatedratico->FormattingEnabled = true;
			this->cmbCatedratico->Location = System::Drawing::Point(35, 140);
			this->cmbCatedratico->Name = L"cmbCatedratico";
			this->cmbCatedratico->Size = System::Drawing::Size(440, 21);
			this->cmbCatedratico->TabIndex = 5;
			// 
			// cmbSeccion
			// 
			this->cmbSeccion->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSeccion->FormattingEnabled = true;
			this->cmbSeccion->Location = System::Drawing::Point(35, 195);
			this->cmbSeccion->Name = L"cmbSeccion";
			this->cmbSeccion->Size = System::Drawing::Size(580, 21);
			this->cmbSeccion->TabIndex = 6;
			// 
			// cmbEstado
			// 
			this->cmbEstado->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEstado->FormattingEnabled = true;
			this->cmbEstado->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"ACTIVO", L"INACTIVO" });
			this->cmbEstado->Location = System::Drawing::Point(35, 250);
			this->cmbEstado->Name = L"cmbEstado";
			this->cmbEstado->Size = System::Drawing::Size(180, 21);
			this->cmbEstado->TabIndex = 7;
			// 
			// btnGuardarAsignacion
			// 
			this->btnGuardarAsignacion->Location = System::Drawing::Point(35, 295);
			this->btnGuardarAsignacion->Name = L"btnGuardarAsignacion";
			this->btnGuardarAsignacion->Size = System::Drawing::Size(165, 32);
			this->btnGuardarAsignacion->TabIndex = 8;
			this->btnGuardarAsignacion->Text = L"Guardar Asignacion";
			this->btnGuardarAsignacion->UseVisualStyleBackColor = true;
			this->btnGuardarAsignacion->Click += gcnew System::EventHandler(this, &GestionAsignacionDocenteView::btnGuardarAsignacion_Click);
			// 
			// GestionAsignacionDocenteView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(670, 355);
			this->Controls->Add(this->btnGuardarAsignacion);
			this->Controls->Add(this->cmbEstado);
			this->Controls->Add(this->cmbSeccion);
			this->Controls->Add(this->cmbCatedratico);
			this->Controls->Add(this->lblEstado);
			this->Controls->Add(this->lblSeccion);
			this->Controls->Add(this->lblCatedratico);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"GestionAsignacionDocenteView";
			this->Text = L"Gestion Asignacion Docente";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void btnGuardarAsignacion_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbCatedratico->SelectedIndex == -1 ||
			cmbSeccion->SelectedIndex == -1 ||
			cmbEstado->SelectedIndex == -1) {
			MessageBox::Show("Completa todos los campos de la asignacion.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			OpcionCatedraticoDocente^ opcionCatedratico = dynamic_cast<OpcionCatedraticoDocente^>(cmbCatedratico->SelectedItem);
			OpcionSeccionDocente^ opcionSeccion = dynamic_cast<OpcionSeccionDocente^>(cmbSeccion->SelectedItem);

			if (opcionCatedratico == nullptr || opcionSeccion == nullptr) {
				MessageBox::Show("Selecciona un catedratico y una seccion validos.");
				return;
			}

			int idCatedratico = opcionCatedratico->Id;
			int idSeccion = opcionSeccion->Id;
			std::string estado = msclr::interop::marshal_as<std::string>(cmbEstado->SelectedItem->ToString());

			AsignacionDocenteDAO asignacionDAO(*db);

			if (asignacionDAO.insertar(idCatedratico, idSeccion, estado)) {
				MessageBox::Show("Asignacion docente guardada correctamente.");
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar la asignacion docente.");
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar asignacion docente: " + ex->Message);
		}
	}
	};
}
