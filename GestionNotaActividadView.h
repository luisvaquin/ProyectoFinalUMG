#pragma once
#include "../ProyectoFinalUMG/NotaActividad.h"
#include "../ProyectoFinalUMG/NotaActividadDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <mysql.h>
#include <msclr/marshal_cppstd.h>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;
	using namespace System::Runtime::InteropServices;

	ref class OpcionAsignacionNota
	{
	public:
		int idAsignacionEstudiante;
		int idSeccion;
		String^ descripcion;

		OpcionAsignacionNota(int idAsignacion, int idSec, String^ texto)
		{
			idAsignacionEstudiante = idAsignacion;
			idSeccion = idSec;
			descripcion = texto;
		}

		virtual String^ ToString() override
		{
			return descripcion;
		}
	};

	ref class OpcionActividadNota
	{
	public:
		int idActividad;
		String^ descripcion;

		OpcionActividadNota(int id, String^ texto)
		{
			idActividad = id;
			descripcion = texto;
		}

		virtual String^ ToString() override
		{
			return descripcion;
		}
	};

	public ref class GestionNotaActividadView : public System::Windows::Forms::Form
	{
	public:
		GestionNotaActividadView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Gestion de Nota Actividad";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarAsignacionesEstudiante();
			cargarNotasActividad();
		}

	protected:
		~GestionNotaActividadView()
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
		System::Windows::Forms::Label^ lblAsignacionEstudiante;
		System::Windows::Forms::Label^ lblActividad;
		System::Windows::Forms::Label^ lblNotaObtenida;
		System::Windows::Forms::Label^ lblObservacion;
		System::Windows::Forms::ComboBox^ cmbAsignacionEstudiante;
		System::Windows::Forms::ComboBox^ cmbActividad;
		System::Windows::Forms::TextBox^ txtNotaObtenida;
		System::Windows::Forms::TextBox^ txtObservacion;
		System::Windows::Forms::Button^ btnGuardarNota;
		System::Windows::Forms::DataGridView^ dgvNotas;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdNotaActividad;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdAsignacionEstudiante;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdActividad;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colNotaObtenida;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colObservacion;

		std::string convertirAStdString(String^ texto)
		{
			IntPtr ptr = Marshal::StringToHGlobalAnsi(texto);
			std::string resultado = static_cast<const char*>(ptr.ToPointer());
			Marshal::FreeHGlobal(ptr);
			return resultado;
		}

		void cargarAsignacionesEstudiante()
		{
			cmbAsignacionEstudiante->Items->Clear();
			cmbActividad->Items->Clear();

			if (db == nullptr) {
				return;
			}

			MYSQL* conexion = db->obtenerConexion();
			if (conexion == nullptr) {
				return;
			}

			std::string consulta =
				"SELECT ae.idAsignacionEstudiante, ae.idSeccion, ae.carnetEstudiante, "
				"e.nombre, e.apellido, s.codigo, s.ciclo, s.semestre "
				"FROM AsignacionEstudiante ae "
				"INNER JOIN Estudiante e ON ae.carnetEstudiante = e.carnet "
				"INNER JOIN Seccion s ON ae.idSeccion = s.idSeccion "
				"ORDER BY ae.idAsignacionEstudiante";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				return;
			}

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				int idAsignacion = fila[0] ? atoi(fila[0]) : 0;
				int idSeccion = fila[1] ? atoi(fila[1]) : 0;
				String^ descripcion =
					"ID " + idAsignacion.ToString() +
					" - " + gcnew String(fila[3] ? fila[3] : "") +
					" " + gcnew String(fila[4] ? fila[4] : "") +
					" - Carnet " + gcnew String(fila[2] ? fila[2] : "") +
					" - Seccion " + gcnew String(fila[5] ? fila[5] : "") +
					" - " + gcnew String(fila[6] ? fila[6] : "") +
					" - " + gcnew String(fila[7] ? fila[7] : "");

				cmbAsignacionEstudiante->Items->Add(
					gcnew OpcionAsignacionNota(idAsignacion, idSeccion, descripcion)
				);
			}

			mysql_free_result(resultado);
			cmbAsignacionEstudiante->SelectedIndex = -1;
		}

		void cargarActividadesPorSeccion(int idSeccion)
		{
			cmbActividad->Items->Clear();

			if (db == nullptr) {
				return;
			}

			MYSQL* conexion = db->obtenerConexion();
			if (conexion == nullptr) {
				return;
			}

			std::string consulta =
				"SELECT idActividad, nombre, tipo, unidad "
				"FROM Actividad "
				"WHERE idSeccion = " + std::to_string(idSeccion) +
				" ORDER BY idActividad";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				return;
			}

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				int idActividad = fila[0] ? atoi(fila[0]) : 0;
				String^ descripcion =
					"ID " + idActividad.ToString() +
					" - " + gcnew String(fila[1] ? fila[1] : "") +
					" - " + gcnew String(fila[2] ? fila[2] : "") +
					" - " + gcnew String(fila[3] ? fila[3] : "");

				cmbActividad->Items->Add(gcnew OpcionActividadNota(idActividad, descripcion));
			}

			mysql_free_result(resultado);
			cmbActividad->SelectedIndex = -1;
		}

		void cargarNotasActividad()
		{
			if (db == nullptr) {
				return;
			}

			NotaActividadDAO notaDAO(*db);
			std::vector<NotaActividad> notas = notaDAO.obtenerTodas();

			dgvNotas->Rows->Clear();

			for (size_t i = 0; i < notas.size(); i++) {
				dgvNotas->Rows->Add(
					notas[i].idNotaActividad.ToString(),
					notas[i].idAsignacionEstudiante.ToString(),
					notas[i].idActividad.ToString(),
					notas[i].notaObtenida.ToString("F2"),
					gcnew String(notas[i].observacion.c_str())
				);
			}
		}

		void limpiarFormulario()
		{
			cmbAsignacionEstudiante->SelectedIndex = -1;
			cmbActividad->Items->Clear();
			txtNotaObtenida->Text = "";
			txtObservacion->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblAsignacionEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblActividad = (gcnew System::Windows::Forms::Label());
			this->lblNotaObtenida = (gcnew System::Windows::Forms::Label());
			this->lblObservacion = (gcnew System::Windows::Forms::Label());
			this->cmbAsignacionEstudiante = (gcnew System::Windows::Forms::ComboBox());
			this->cmbActividad = (gcnew System::Windows::Forms::ComboBox());
			this->txtNotaObtenida = (gcnew System::Windows::Forms::TextBox());
			this->txtObservacion = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarNota = (gcnew System::Windows::Forms::Button());
			this->dgvNotas = (gcnew System::Windows::Forms::DataGridView());
			this->colIdNotaActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colIdAsignacionEstudiante = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colIdActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNotaObtenida = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colObservacion = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvNotas))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(252, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Gestion de Nota Actividad";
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
			// lblAsignacionEstudiante
			// 
			this->lblAsignacionEstudiante->AutoSize = true;
			this->lblAsignacionEstudiante->Location = System::Drawing::Point(35, 110);
			this->lblAsignacionEstudiante->Name = L"lblAsignacionEstudiante";
			this->lblAsignacionEstudiante->Size = System::Drawing::Size(114, 13);
			this->lblAsignacionEstudiante->TabIndex = 2;
			this->lblAsignacionEstudiante->Text = L"Asignacion Estudiante:";
			// 
			// lblActividad
			// 
			this->lblActividad->AutoSize = true;
			this->lblActividad->Location = System::Drawing::Point(35, 165);
			this->lblActividad->Name = L"lblActividad";
			this->lblActividad->Size = System::Drawing::Size(54, 13);
			this->lblActividad->TabIndex = 3;
			this->lblActividad->Text = L"Actividad:";
			// 
			// lblNotaObtenida
			// 
			this->lblNotaObtenida->AutoSize = true;
			this->lblNotaObtenida->Location = System::Drawing::Point(35, 220);
			this->lblNotaObtenida->Name = L"lblNotaObtenida";
			this->lblNotaObtenida->Size = System::Drawing::Size(79, 13);
			this->lblNotaObtenida->TabIndex = 4;
			this->lblNotaObtenida->Text = L"Nota Obtenida:";
			// 
			// lblObservacion
			// 
			this->lblObservacion->AutoSize = true;
			this->lblObservacion->Location = System::Drawing::Point(180, 220);
			this->lblObservacion->Name = L"lblObservacion";
			this->lblObservacion->Size = System::Drawing::Size(67, 13);
			this->lblObservacion->TabIndex = 5;
			this->lblObservacion->Text = L"Observacion:";
			// 
			// cmbAsignacionEstudiante
			// 
			this->cmbAsignacionEstudiante->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAsignacionEstudiante->FormattingEnabled = true;
			this->cmbAsignacionEstudiante->Location = System::Drawing::Point(35, 130);
			this->cmbAsignacionEstudiante->Name = L"cmbAsignacionEstudiante";
			this->cmbAsignacionEstudiante->Size = System::Drawing::Size(650, 21);
			this->cmbAsignacionEstudiante->TabIndex = 6;
			this->cmbAsignacionEstudiante->SelectedIndexChanged += gcnew System::EventHandler(this, &GestionNotaActividadView::cmbAsignacionEstudiante_SelectedIndexChanged);
			// 
			// cmbActividad
			// 
			this->cmbActividad->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbActividad->FormattingEnabled = true;
			this->cmbActividad->Location = System::Drawing::Point(35, 185);
			this->cmbActividad->Name = L"cmbActividad";
			this->cmbActividad->Size = System::Drawing::Size(650, 21);
			this->cmbActividad->TabIndex = 7;
			// 
			// txtNotaObtenida
			// 
			this->txtNotaObtenida->Location = System::Drawing::Point(35, 240);
			this->txtNotaObtenida->Name = L"txtNotaObtenida";
			this->txtNotaObtenida->Size = System::Drawing::Size(120, 20);
			this->txtNotaObtenida->TabIndex = 8;
			// 
			// txtObservacion
			// 
			this->txtObservacion->Location = System::Drawing::Point(183, 240);
			this->txtObservacion->Name = L"txtObservacion";
			this->txtObservacion->Size = System::Drawing::Size(502, 20);
			this->txtObservacion->TabIndex = 9;
			// 
			// btnGuardarNota
			// 
			this->btnGuardarNota->Location = System::Drawing::Point(35, 280);
			this->btnGuardarNota->Name = L"btnGuardarNota";
			this->btnGuardarNota->Size = System::Drawing::Size(150, 32);
			this->btnGuardarNota->TabIndex = 10;
			this->btnGuardarNota->Text = L"Guardar Nota";
			this->btnGuardarNota->UseVisualStyleBackColor = true;
			this->btnGuardarNota->Click += gcnew System::EventHandler(this, &GestionNotaActividadView::btnGuardarNota_Click);
			// 
			// dgvNotas
			// 
			this->dgvNotas->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvNotas->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^ >(5) {
				this->colIdNotaActividad,
				this->colIdAsignacionEstudiante,
				this->colIdActividad,
				this->colNotaObtenida,
				this->colObservacion
			});
			this->dgvNotas->Location = System::Drawing::Point(35, 335);
			this->dgvNotas->Name = L"dgvNotas";
			this->dgvNotas->Size = System::Drawing::Size(650, 220);
			this->dgvNotas->TabIndex = 11;
			// 
			// colIdNotaActividad
			// 
			this->colIdNotaActividad->HeaderText = L"ID";
			this->colIdNotaActividad->Name = L"colIdNotaActividad";
			this->colIdNotaActividad->Width = 60;
			// 
			// colIdAsignacionEstudiante
			// 
			this->colIdAsignacionEstudiante->HeaderText = L"Id Asignacion";
			this->colIdAsignacionEstudiante->Name = L"colIdAsignacionEstudiante";
			// 
			// colIdActividad
			// 
			this->colIdActividad->HeaderText = L"Id Actividad";
			this->colIdActividad->Name = L"colIdActividad";
			// 
			// colNotaObtenida
			// 
			this->colNotaObtenida->HeaderText = L"Nota";
			this->colNotaObtenida->Name = L"colNotaObtenida";
			// 
			// colObservacion
			// 
			this->colObservacion->HeaderText = L"Observacion";
			this->colObservacion->Name = L"colObservacion";
			this->colObservacion->Width = 220;
			// 
			// GestionNotaActividadView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(740, 590);
			this->Controls->Add(this->dgvNotas);
			this->Controls->Add(this->btnGuardarNota);
			this->Controls->Add(this->txtObservacion);
			this->Controls->Add(this->txtNotaObtenida);
			this->Controls->Add(this->cmbActividad);
			this->Controls->Add(this->cmbAsignacionEstudiante);
			this->Controls->Add(this->lblObservacion);
			this->Controls->Add(this->lblNotaObtenida);
			this->Controls->Add(this->lblActividad);
			this->Controls->Add(this->lblAsignacionEstudiante);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"GestionNotaActividadView";
			this->Text = L"Gestion Nota Actividad";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvNotas))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	private: System::Void cmbAsignacionEstudiante_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		OpcionAsignacionNota^ asignacionSeleccionada =
			dynamic_cast<OpcionAsignacionNota^>(cmbAsignacionEstudiante->SelectedItem);

		if (asignacionSeleccionada == nullptr) {
			cmbActividad->Items->Clear();
			return;
		}

		cargarActividadesPorSeccion(asignacionSeleccionada->idSeccion);
	}

	private: System::Void btnGuardarNota_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbAsignacionEstudiante->SelectedIndex == -1 ||
			cmbActividad->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtNotaObtenida->Text)) {
			MessageBox::Show("Completa los campos obligatorios de la nota.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			OpcionAsignacionNota^ asignacionSeleccionada =
				dynamic_cast<OpcionAsignacionNota^>(cmbAsignacionEstudiante->SelectedItem);
			OpcionActividadNota^ actividadSeleccionada =
				dynamic_cast<OpcionActividadNota^>(cmbActividad->SelectedItem);

			if (asignacionSeleccionada == nullptr || actividadSeleccionada == nullptr) {
				MessageBox::Show("Selecciona una asignacion y una actividad validas.");
				return;
			}

			NotaActividad nuevaNota;
			nuevaNota.idAsignacionEstudiante = asignacionSeleccionada->idAsignacionEstudiante;
			nuevaNota.idActividad = actividadSeleccionada->idActividad;
			nuevaNota.notaObtenida = Double::Parse(txtNotaObtenida->Text);
			nuevaNota.observacion = convertirAStdString(txtObservacion->Text);

			NotaActividadDAO notaDAO(*db);

			if (notaDAO.insertar(nuevaNota)) {
				MessageBox::Show("Nota guardada correctamente.");
				cargarNotasActividad();
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar la nota de actividad.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("La nota obtenida debe ser un valor numerico valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar nota de actividad: " + ex->Message);
		}
	}
	};
}
