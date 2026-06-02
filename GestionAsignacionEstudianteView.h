#pragma once
#include "../ProyectoFinalUMG/AsignacionEstudianteDAO.h"
#include "../ProyectoFinalUMG/EstudianteDAO.h"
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

	public ref class OpcionEstudianteAsignacion
	{
	public:
		String^ Carnet;
		String^ Texto;

		virtual String^ ToString() override
		{
			return Texto;
		}
	};

	public ref class OpcionSeccionEstudiante
	{
	public:
		int Id;
		String^ Texto;

		virtual String^ ToString() override
		{
			return Texto;
		}
	};

	public ref class GestionAsignacionEstudianteView : public System::Windows::Forms::Form
	{
	public:
		GestionAsignacionEstudianteView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Asignacion Estudiante";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarEstudiantes();
			cargarSecciones();
		}

	protected:
		~GestionAsignacionEstudianteView()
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
		System::Windows::Forms::Label^ lblEstudiante;
		System::Windows::Forms::Label^ lblSeccion;
		System::Windows::Forms::Label^ lblNotaFinal;
		System::Windows::Forms::Label^ lblEstado;
		System::Windows::Forms::ComboBox^ cmbEstudiante;
		System::Windows::Forms::ComboBox^ cmbSeccion;
		System::Windows::Forms::TextBox^ txtNotaFinal;
		System::Windows::Forms::ComboBox^ cmbEstado;
		System::Windows::Forms::Button^ btnGuardarAsignacion;

		std::string convertirAStdString(String^ texto)
		{
			if (texto == nullptr) {
				return "";
			}

			IntPtr ptr = System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(texto);
			try {
				const char* chars = static_cast<const char*>(ptr.ToPointer());
				return std::string(chars);
			}
			finally {
				System::Runtime::InteropServices::Marshal::FreeHGlobal(ptr);
			}
		}

		void cargarEstudiantes()
		{
			cmbEstudiante->Items->Clear();

			if (db == nullptr) {
				return;
			}

			EstudianteDAO estudianteDAO(*db);
			std::vector<Estudiante> estudiantes = estudianteDAO.obtenerTodos();

			for (size_t i = 0; i < estudiantes.size(); i++) {
				OpcionEstudianteAsignacion^ opcion = gcnew OpcionEstudianteAsignacion();
				opcion->Carnet = gcnew String(estudiantes[i].carnet.c_str());
				opcion->Texto = gcnew String((estudiantes[i].nombre + " " + estudiantes[i].apellido + " - Carnet: " + estudiantes[i].carnet).c_str());
				cmbEstudiante->Items->Add(opcion);
			}

			cmbEstudiante->SelectedIndex = -1;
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
				OpcionSeccionEstudiante^ opcion = gcnew OpcionSeccionEstudiante();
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
			cmbEstudiante->SelectedIndex = -1;
			cmbSeccion->SelectedIndex = -1;
			txtNotaFinal->Text = "";
			cmbEstado->SelectedIndex = -1;
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblSeccion = (gcnew System::Windows::Forms::Label());
			this->lblNotaFinal = (gcnew System::Windows::Forms::Label());
			this->lblEstado = (gcnew System::Windows::Forms::Label());
			this->cmbEstudiante = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSeccion = (gcnew System::Windows::Forms::ComboBox());
			this->txtNotaFinal = (gcnew System::Windows::Forms::TextBox());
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
			this->lblTitulo->Size = System::Drawing::Size(221, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Asignacion Estudiante";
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
			// lblEstudiante
			// 
			this->lblEstudiante->AutoSize = true;
			this->lblEstudiante->Location = System::Drawing::Point(35, 120);
			this->lblEstudiante->Name = L"lblEstudiante";
			this->lblEstudiante->Size = System::Drawing::Size(59, 13);
			this->lblEstudiante->TabIndex = 2;
			this->lblEstudiante->Text = L"Estudiante:";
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
			// lblNotaFinal
			// 
			this->lblNotaFinal->AutoSize = true;
			this->lblNotaFinal->Location = System::Drawing::Point(35, 230);
			this->lblNotaFinal->Name = L"lblNotaFinal";
			this->lblNotaFinal->Size = System::Drawing::Size(56, 13);
			this->lblNotaFinal->TabIndex = 4;
			this->lblNotaFinal->Text = L"Nota Final:";
			// 
			// lblEstado
			// 
			this->lblEstado->AutoSize = true;
			this->lblEstado->Location = System::Drawing::Point(200, 230);
			this->lblEstado->Name = L"lblEstado";
			this->lblEstado->Size = System::Drawing::Size(43, 13);
			this->lblEstado->TabIndex = 5;
			this->lblEstado->Text = L"Estado:";
			// 
			// cmbEstudiante
			// 
			this->cmbEstudiante->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEstudiante->FormattingEnabled = true;
			this->cmbEstudiante->Location = System::Drawing::Point(35, 140);
			this->cmbEstudiante->Name = L"cmbEstudiante";
			this->cmbEstudiante->Size = System::Drawing::Size(555, 21);
			this->cmbEstudiante->TabIndex = 6;
			// 
			// cmbSeccion
			// 
			this->cmbSeccion->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSeccion->FormattingEnabled = true;
			this->cmbSeccion->Location = System::Drawing::Point(35, 195);
			this->cmbSeccion->Name = L"cmbSeccion";
			this->cmbSeccion->Size = System::Drawing::Size(580, 21);
			this->cmbSeccion->TabIndex = 7;
			// 
			// txtNotaFinal
			// 
			this->txtNotaFinal->Location = System::Drawing::Point(35, 250);
			this->txtNotaFinal->Name = L"txtNotaFinal";
			this->txtNotaFinal->Size = System::Drawing::Size(140, 20);
			this->txtNotaFinal->TabIndex = 8;
			// 
			// cmbEstado
			// 
			this->cmbEstado->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEstado->FormattingEnabled = true;
			this->cmbEstado->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"ACTIVO", L"INACTIVO" });
			this->cmbEstado->Location = System::Drawing::Point(200, 250);
			this->cmbEstado->Name = L"cmbEstado";
			this->cmbEstado->Size = System::Drawing::Size(150, 21);
			this->cmbEstado->TabIndex = 9;
			// 
			// btnGuardarAsignacion
			// 
			this->btnGuardarAsignacion->Location = System::Drawing::Point(35, 295);
			this->btnGuardarAsignacion->Name = L"btnGuardarAsignacion";
			this->btnGuardarAsignacion->Size = System::Drawing::Size(165, 32);
			this->btnGuardarAsignacion->TabIndex = 10;
			this->btnGuardarAsignacion->Text = L"Guardar Asignacion";
			this->btnGuardarAsignacion->UseVisualStyleBackColor = true;
			this->btnGuardarAsignacion->Click += gcnew System::EventHandler(this, &GestionAsignacionEstudianteView::btnGuardarAsignacion_Click);
			// 
			// GestionAsignacionEstudianteView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(670, 355);
			this->Controls->Add(this->btnGuardarAsignacion);
			this->Controls->Add(this->cmbEstado);
			this->Controls->Add(this->txtNotaFinal);
			this->Controls->Add(this->cmbSeccion);
			this->Controls->Add(this->cmbEstudiante);
			this->Controls->Add(this->lblEstado);
			this->Controls->Add(this->lblNotaFinal);
			this->Controls->Add(this->lblSeccion);
			this->Controls->Add(this->lblEstudiante);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"GestionAsignacionEstudianteView";
			this->Text = L"Gestion Asignacion Estudiante";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void btnGuardarAsignacion_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbEstudiante->SelectedIndex == -1 ||
			cmbSeccion->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtNotaFinal->Text) ||
			cmbEstado->SelectedIndex == -1) {
			MessageBox::Show("Completa todos los campos de la asignacion.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			OpcionEstudianteAsignacion^ opcionEstudiante = dynamic_cast<OpcionEstudianteAsignacion^>(cmbEstudiante->SelectedItem);
			OpcionSeccionEstudiante^ opcionSeccion = dynamic_cast<OpcionSeccionEstudiante^>(cmbSeccion->SelectedItem);

			if (opcionEstudiante == nullptr || opcionSeccion == nullptr) {
				MessageBox::Show("Selecciona un estudiante y una seccion validos.");
				return;
			}

			std::string carnet = convertirAStdString(opcionEstudiante->Carnet);
			int idSeccion = opcionSeccion->Id;
			double notaFinal = Double::Parse(txtNotaFinal->Text);
			std::string estado = convertirAStdString(cmbEstado->SelectedItem->ToString());

			AsignacionEstudianteDAO asignacionDAO(*db);

			if (asignacionDAO.insertar(carnet, idSeccion, notaFinal, estado)) {
				MessageBox::Show("Asignacion estudiante guardada correctamente.");
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar la asignacion estudiante.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("La nota final debe ser un valor numerico valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar asignacion estudiante: " + ex->Message);
		}
	}
	};
}
