#pragma once
#include "../ProyectoFinalUMG/Curso.h"
#include "../ProyectoFinalUMG/CursoDAO.h"
#include "../ProyectoFinalUMG/CarreraDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <mysql.h>
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class OpcionCarreraCurso
	{
	public:
		int Id;
		String^ Texto;

		virtual String^ ToString() override
		{
			return Texto;
		}
	};

	public ref class GestionCursoView : public System::Windows::Forms::Form
	{
	public:
		GestionCursoView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Gestion de Cursos";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarCarreras();
			cargarCursos();
		}

	protected:
		~GestionCursoView()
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
		System::Windows::Forms::Label^ lblCarrera;
		System::Windows::Forms::Label^ lblNombreCurso;
		System::Windows::Forms::Label^ lblCreditos;
		System::Windows::Forms::ComboBox^ cmbCarrera;
		System::Windows::Forms::TextBox^ txtNombreCurso;
		System::Windows::Forms::TextBox^ txtCreditos;
		System::Windows::Forms::Button^ btnGuardarCurso;
		System::Windows::Forms::DataGridView^ dgvCursos;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdCurso;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdCarrera;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colNombreCurso;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCreditos;

		void cargarCarreras()
		{
			cmbCarrera->Items->Clear();

			if (db == nullptr) {
				return;
			}

			MYSQL* conexion = db->obtenerConexion();
			if (conexion == nullptr) {
				return;
			}

			std::string consulta =
				"SELECT c.idCarrera, f.nombre, c.nombre "
				"FROM Carrera c "
				"INNER JOIN Facultad f ON c.idFacultad = f.idFacultad "
				"ORDER BY f.nombre, c.nombre";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				return;
			}

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				OpcionCarreraCurso^ opcion = gcnew OpcionCarreraCurso();
				opcion->Id = fila[0] ? atoi(fila[0]) : 0;
				opcion->Texto =
					"Fac: " + gcnew String(fila[1] ? fila[1] : "") +
					" | Carr: " + gcnew String(fila[2] ? fila[2] : "") +
					" | ID " + opcion->Id.ToString();
				cmbCarrera->Items->Add(opcion);
			}

			mysql_free_result(resultado);
			cmbCarrera->SelectedIndex = -1;
		}

		void cargarCursos()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			MYSQL* conexion = db->obtenerConexion();
			if (conexion == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			std::string consulta =
				"SELECT cu.idCurso, cu.idCarrera, ca.nombre, cu.nombre, cu.creditos "
				"FROM Curso cu "
				"INNER JOIN Carrera ca ON cu.idCarrera = ca.idCarrera "
				"ORDER BY ca.nombre, cu.nombre";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				MessageBox::Show("No se pudieron cargar los cursos.");
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				MessageBox::Show("No se pudieron cargar los cursos.");
				return;
			}

			dgvCursos->Rows->Clear();

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				String^ nombreCursoConCarrera =
					gcnew String(fila[3] ? fila[3] : "") +
					" (" + gcnew String(fila[2] ? fila[2] : "") + ")";

				dgvCursos->Rows->Add(
					fila[0] ? gcnew String(fila[0]) : "",
					fila[1] ? gcnew String(fila[1]) : "",
					nombreCursoConCarrera,
					fila[4] ? gcnew String(fila[4]) : ""
				);
			}

			mysql_free_result(resultado);
		}

		void limpiarFormulario()
		{
			cmbCarrera->SelectedIndex = -1;
			txtNombreCurso->Text = "";
			txtCreditos->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblCarrera = (gcnew System::Windows::Forms::Label());
			this->lblNombreCurso = (gcnew System::Windows::Forms::Label());
			this->lblCreditos = (gcnew System::Windows::Forms::Label());
			this->cmbCarrera = (gcnew System::Windows::Forms::ComboBox());
			this->txtNombreCurso = (gcnew System::Windows::Forms::TextBox());
			this->txtCreditos = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarCurso = (gcnew System::Windows::Forms::Button());
			this->dgvCursos = (gcnew System::Windows::Forms::DataGridView());
			this->colIdCurso = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colIdCarrera = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNombreCurso = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCreditos = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCursos))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(194, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Gestion de Cursos";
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
			// lblCarrera
			// 
			this->lblCarrera->AutoSize = true;
			this->lblCarrera->Location = System::Drawing::Point(35, 115);
			this->lblCarrera->Name = L"lblCarrera";
			this->lblCarrera->Size = System::Drawing::Size(45, 13);
			this->lblCarrera->TabIndex = 2;
			this->lblCarrera->Text = L"Carrera:";
			// 
			// lblNombreCurso
			// 
			this->lblNombreCurso->AutoSize = true;
			this->lblNombreCurso->Location = System::Drawing::Point(35, 170);
			this->lblNombreCurso->Name = L"lblNombreCurso";
			this->lblNombreCurso->Size = System::Drawing::Size(77, 13);
			this->lblNombreCurso->TabIndex = 3;
			this->lblNombreCurso->Text = L"Nombre Curso:";
			// 
			// lblCreditos
			// 
			this->lblCreditos->AutoSize = true;
			this->lblCreditos->Location = System::Drawing::Point(460, 170);
			this->lblCreditos->Name = L"lblCreditos";
			this->lblCreditos->Size = System::Drawing::Size(48, 13);
			this->lblCreditos->TabIndex = 4;
			this->lblCreditos->Text = L"Creditos:";
			// 
			// cmbCarrera
			// 
			this->cmbCarrera->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCarrera->FormattingEnabled = true;
			this->cmbCarrera->Location = System::Drawing::Point(35, 135);
			this->cmbCarrera->Name = L"cmbCarrera";
			this->cmbCarrera->Size = System::Drawing::Size(585, 21);
			this->cmbCarrera->TabIndex = 5;
			// 
			// txtNombreCurso
			// 
			this->txtNombreCurso->Location = System::Drawing::Point(35, 190);
			this->txtNombreCurso->Name = L"txtNombreCurso";
			this->txtNombreCurso->Size = System::Drawing::Size(400, 20);
			this->txtNombreCurso->TabIndex = 6;
			// 
			// txtCreditos
			// 
			this->txtCreditos->Location = System::Drawing::Point(460, 190);
			this->txtCreditos->Name = L"txtCreditos";
			this->txtCreditos->Size = System::Drawing::Size(160, 20);
			this->txtCreditos->TabIndex = 7;
			// 
			// btnGuardarCurso
			// 
			this->btnGuardarCurso->Location = System::Drawing::Point(35, 230);
			this->btnGuardarCurso->Name = L"btnGuardarCurso";
			this->btnGuardarCurso->Size = System::Drawing::Size(130, 30);
			this->btnGuardarCurso->TabIndex = 8;
			this->btnGuardarCurso->Text = L"Guardar Curso";
			this->btnGuardarCurso->UseVisualStyleBackColor = true;
			this->btnGuardarCurso->Click += gcnew System::EventHandler(this, &GestionCursoView::btnGuardarCurso_Click);
			// 
			// dgvCursos
			// 
			this->dgvCursos->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvCursos->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^ >(4) {
				this->colIdCurso,
				this->colIdCarrera,
				this->colNombreCurso,
				this->colCreditos
			});
			this->dgvCursos->Location = System::Drawing::Point(35, 285);
			this->dgvCursos->Name = L"dgvCursos";
			this->dgvCursos->Size = System::Drawing::Size(760, 220);
			this->dgvCursos->TabIndex = 9;
			// 
			// colIdCurso
			// 
			this->colIdCurso->HeaderText = L"ID";
			this->colIdCurso->Name = L"colIdCurso";
			this->colIdCurso->Width = 60;
			// 
			// colIdCarrera
			// 
			this->colIdCarrera->HeaderText = L"Id Carrera";
			this->colIdCarrera->Name = L"colIdCarrera";
			this->colIdCarrera->Width = 80;
			// 
			// colNombreCurso
			// 
			this->colNombreCurso->HeaderText = L"Nombre (Carrera)";
			this->colNombreCurso->Name = L"colNombreCurso";
			this->colNombreCurso->Width = 450;
			// 
			// colCreditos
			// 
			this->colCreditos->HeaderText = L"Creditos";
			this->colCreditos->Name = L"colCreditos";
			this->colCreditos->Width = 90;
			// 
			// GestionCursoView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(840, 540);
			this->Controls->Add(this->dgvCursos);
			this->Controls->Add(this->btnGuardarCurso);
			this->Controls->Add(this->txtCreditos);
			this->Controls->Add(this->txtNombreCurso);
			this->Controls->Add(this->cmbCarrera);
			this->Controls->Add(this->lblCreditos);
			this->Controls->Add(this->lblNombreCurso);
			this->Controls->Add(this->lblCarrera);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"GestionCursoView";
			this->Text = L"Gestion Curso";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCursos))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void btnGuardarCurso_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbCarrera->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtNombreCurso->Text) ||
			String::IsNullOrWhiteSpace(txtCreditos->Text)) {
			MessageBox::Show("Completa los campos de curso.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			OpcionCarreraCurso^ opcionCarrera = dynamic_cast<OpcionCarreraCurso^>(cmbCarrera->SelectedItem);
			if (opcionCarrera == nullptr) {
				MessageBox::Show("Selecciona una carrera valida.");
				return;
			}

			Curso nuevoCurso;
			nuevoCurso.idCarrera = opcionCarrera->Id;
			nuevoCurso.nombre = msclr::interop::marshal_as<std::string>(txtNombreCurso->Text);
			nuevoCurso.creditos = Int32::Parse(txtCreditos->Text);

			CursoDAO cursoDAO(*db);

			if (cursoDAO.insertar(nuevoCurso)) {
				MessageBox::Show("Curso guardado correctamente.");
				cargarCursos();
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar el curso. Revisa la salida de consola.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("Los creditos deben ser un numero valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar curso: " + ex->Message);
		}
	}
	};
}
