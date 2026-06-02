#pragma once
#include "../ProyectoFinalUMG/Seccion.h"
#include "../ProyectoFinalUMG/SeccionDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <mysql.h>
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class OpcionCursoSeccion
	{
	public:
		int Id;
		String^ Texto;

		virtual String^ ToString() override
		{
			return Texto;
		}
	};

	public ref class GestionSeccionView : public System::Windows::Forms::Form
	{
	public:
		GestionSeccionView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Gestion de Secciones";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarCursos();
			cargarOpcionesSemestre();
			cargarOpcionesCiclo();
			cargarSecciones();
		}

	protected:
		~GestionSeccionView()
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
		System::Windows::Forms::Label^ lblCurso;
		System::Windows::Forms::Label^ lblCodigo;
		System::Windows::Forms::Label^ lblCiclo;
		System::Windows::Forms::Label^ lblSemestre;
		System::Windows::Forms::Label^ lblCupoMaximo;
		System::Windows::Forms::ComboBox^ cmbCurso;
		System::Windows::Forms::TextBox^ txtCodigo;
		System::Windows::Forms::ComboBox^ cmbCiclo;
		System::Windows::Forms::ComboBox^ cmbSemestre;
		System::Windows::Forms::TextBox^ txtCupoMaximo;
		System::Windows::Forms::Button^ btnGuardarSeccion;
		System::Windows::Forms::DataGridView^ dgvSecciones;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdSeccion;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCurso;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCodigo;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCiclo;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colSemestre;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCupoMaximo;

		void cargarCursos()
		{
			cmbCurso->Items->Clear();

			if (db == nullptr) {
				return;
			}

			MYSQL* conexion = db->obtenerConexion();
			if (conexion == nullptr) {
				return;
			}

			std::string consulta =
				"SELECT cu.idCurso, f.nombre, ca.nombre, cu.nombre "
				"FROM Curso cu "
				"INNER JOIN Carrera ca ON cu.idCarrera = ca.idCarrera "
				"INNER JOIN Facultad f ON ca.idFacultad = f.idFacultad "
				"ORDER BY f.nombre, ca.nombre, cu.nombre";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				return;
			}

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				OpcionCursoSeccion^ opcion = gcnew OpcionCursoSeccion();
				opcion->Id = fila[0] ? atoi(fila[0]) : 0;
				opcion->Texto =
					"Fac: " + gcnew String(fila[1] ? fila[1] : "") +
					" | Carr: " + gcnew String(fila[2] ? fila[2] : "") +
					" | Curso: " + gcnew String(fila[3] ? fila[3] : "") +
					" | ID " + opcion->Id.ToString();
				cmbCurso->Items->Add(opcion);
			}

			mysql_free_result(resultado);
			cmbCurso->SelectedIndex = -1;
		}

		void cargarOpcionesSemestre()
		{
			cmbSemestre->Items->Clear();
			cmbSemestre->Items->Add(L"1");
			cmbSemestre->Items->Add(L"2");
			cmbSemestre->Items->Add(L"Verano");
			cmbSemestre->SelectedIndex = -1;
		}

		void cargarOpcionesCiclo()
		{
			cmbCiclo->Items->Clear();

			int anioActual = DateTime::Now.Year;
			for (int i = -1; i <= 3; i++) {
				cmbCiclo->Items->Add((anioActual + i).ToString());
			}

			cmbCiclo->SelectedIndex = -1;
		}

		void cargarSecciones()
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
				"SELECT s.idSeccion, cu.nombre, s.codigo, s.ciclo, s.semestre, s.cupoMaximo "
				"FROM Seccion s "
				"INNER JOIN Curso cu ON s.idCurso = cu.idCurso "
				"ORDER BY cu.nombre, s.codigo";

			if (mysql_query(conexion, consulta.c_str()) != 0) {
				MessageBox::Show("No se pudieron cargar las secciones.");
				return;
			}

			MYSQL_RES* resultado = mysql_store_result(conexion);
			if (resultado == nullptr) {
				MessageBox::Show("No se pudieron cargar las secciones.");
				return;
			}

			dgvSecciones->Rows->Clear();

			MYSQL_ROW fila;
			while ((fila = mysql_fetch_row(resultado)) != nullptr) {
				dgvSecciones->Rows->Add(
					fila[0] ? gcnew String(fila[0]) : "",
					fila[1] ? gcnew String(fila[1]) : "",
					fila[2] ? gcnew String(fila[2]) : "",
					fila[3] ? gcnew String(fila[3]) : "",
					fila[4] ? gcnew String(fila[4]) : "",
					fila[5] ? gcnew String(fila[5]) : ""
				);
			}

			mysql_free_result(resultado);
		}

		void limpiarFormulario()
		{
			cmbCurso->SelectedIndex = -1;
			txtCodigo->Text = "";
			cmbCiclo->SelectedIndex = -1;
			cmbSemestre->SelectedIndex = -1;
			txtCupoMaximo->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblCurso = (gcnew System::Windows::Forms::Label());
			this->lblCodigo = (gcnew System::Windows::Forms::Label());
			this->lblCiclo = (gcnew System::Windows::Forms::Label());
			this->lblSemestre = (gcnew System::Windows::Forms::Label());
			this->lblCupoMaximo = (gcnew System::Windows::Forms::Label());
			this->cmbCurso = (gcnew System::Windows::Forms::ComboBox());
			this->txtCodigo = (gcnew System::Windows::Forms::TextBox());
			this->cmbCiclo = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSemestre = (gcnew System::Windows::Forms::ComboBox());
			this->txtCupoMaximo = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarSeccion = (gcnew System::Windows::Forms::Button());
			this->dgvSecciones = (gcnew System::Windows::Forms::DataGridView());
			this->colIdSeccion = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCurso = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCodigo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCiclo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colSemestre = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCupoMaximo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSecciones))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(233, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Gestion de Secciones";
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
			// lblCurso
			// 
			this->lblCurso->AutoSize = true;
			this->lblCurso->Location = System::Drawing::Point(35, 115);
			this->lblCurso->Name = L"lblCurso";
			this->lblCurso->Size = System::Drawing::Size(37, 13);
			this->lblCurso->TabIndex = 2;
			this->lblCurso->Text = L"Curso:";
			// 
			// lblCodigo
			// 
			this->lblCodigo->AutoSize = true;
			this->lblCodigo->Location = System::Drawing::Point(35, 170);
			this->lblCodigo->Name = L"lblCodigo";
			this->lblCodigo->Size = System::Drawing::Size(43, 13);
			this->lblCodigo->TabIndex = 3;
			this->lblCodigo->Text = L"Codigo:";
			// 
			// lblCiclo
			// 
			this->lblCiclo->AutoSize = true;
			this->lblCiclo->Location = System::Drawing::Point(200, 170);
			this->lblCiclo->Name = L"lblCiclo";
			this->lblCiclo->Size = System::Drawing::Size(31, 13);
			this->lblCiclo->TabIndex = 4;
			this->lblCiclo->Text = L"Ciclo:";
			// 
			// lblSemestre
			// 
			this->lblSemestre->AutoSize = true;
			this->lblSemestre->Location = System::Drawing::Point(365, 170);
			this->lblSemestre->Name = L"lblSemestre";
			this->lblSemestre->Size = System::Drawing::Size(54, 13);
			this->lblSemestre->TabIndex = 5;
			this->lblSemestre->Text = L"Semestre:";
			// 
			// lblCupoMaximo
			// 
			this->lblCupoMaximo->AutoSize = true;
			this->lblCupoMaximo->Location = System::Drawing::Point(530, 170);
			this->lblCupoMaximo->Name = L"lblCupoMaximo";
			this->lblCupoMaximo->Size = System::Drawing::Size(75, 13);
			this->lblCupoMaximo->TabIndex = 6;
			this->lblCupoMaximo->Text = L"Cupo Maximo:";
			// 
			// cmbCurso
			// 
			this->cmbCurso->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCurso->FormattingEnabled = true;
			this->cmbCurso->Location = System::Drawing::Point(35, 135);
			this->cmbCurso->Name = L"cmbCurso";
			this->cmbCurso->Size = System::Drawing::Size(710, 21);
			this->cmbCurso->TabIndex = 7;
			// 
			// txtCodigo
			// 
			this->txtCodigo->Location = System::Drawing::Point(35, 190);
			this->txtCodigo->Name = L"txtCodigo";
			this->txtCodigo->Size = System::Drawing::Size(130, 20);
			this->txtCodigo->TabIndex = 8;
			// 
			// cmbCiclo
			// 
			this->cmbCiclo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCiclo->FormattingEnabled = true;
			this->cmbCiclo->Location = System::Drawing::Point(200, 190);
			this->cmbCiclo->Name = L"cmbCiclo";
			this->cmbCiclo->Size = System::Drawing::Size(130, 21);
			this->cmbCiclo->TabIndex = 9;
			// 
			// cmbSemestre
			// 
			this->cmbSemestre->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemestre->FormattingEnabled = true;
			this->cmbSemestre->Location = System::Drawing::Point(365, 190);
			this->cmbSemestre->Name = L"cmbSemestre";
			this->cmbSemestre->Size = System::Drawing::Size(130, 21);
			this->cmbSemestre->TabIndex = 10;
			// 
			// txtCupoMaximo
			// 
			this->txtCupoMaximo->Location = System::Drawing::Point(530, 190);
			this->txtCupoMaximo->Name = L"txtCupoMaximo";
			this->txtCupoMaximo->Size = System::Drawing::Size(95, 20);
			this->txtCupoMaximo->TabIndex = 11;
			// 
			// btnGuardarSeccion
			// 
			this->btnGuardarSeccion->Location = System::Drawing::Point(645, 185);
			this->btnGuardarSeccion->Name = L"btnGuardarSeccion";
			this->btnGuardarSeccion->Size = System::Drawing::Size(130, 30);
			this->btnGuardarSeccion->TabIndex = 12;
			this->btnGuardarSeccion->Text = L"Guardar Seccion";
			this->btnGuardarSeccion->UseVisualStyleBackColor = true;
			this->btnGuardarSeccion->Click += gcnew System::EventHandler(this, &GestionSeccionView::btnGuardarSeccion_Click);
			// 
			// dgvSecciones
			// 
			this->dgvSecciones->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvSecciones->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^ >(6) {
				this->colIdSeccion,
				this->colCurso,
				this->colCodigo,
				this->colCiclo,
				this->colSemestre,
				this->colCupoMaximo
			});
			this->dgvSecciones->Location = System::Drawing::Point(35, 245);
			this->dgvSecciones->Name = L"dgvSecciones";
			this->dgvSecciones->Size = System::Drawing::Size(740, 240);
			this->dgvSecciones->TabIndex = 13;
			// 
			// colIdSeccion
			// 
			this->colIdSeccion->HeaderText = L"ID";
			this->colIdSeccion->Name = L"colIdSeccion";
			this->colIdSeccion->Width = 60;
			// 
			// colCurso
			// 
			this->colCurso->HeaderText = L"Curso";
			this->colCurso->Name = L"colCurso";
			this->colCurso->Width = 220;
			// 
			// colCodigo
			// 
			this->colCodigo->HeaderText = L"Codigo";
			this->colCodigo->Name = L"colCodigo";
			// 
			// colCiclo
			// 
			this->colCiclo->HeaderText = L"Ciclo";
			this->colCiclo->Name = L"colCiclo";
			// 
			// colSemestre
			// 
			this->colSemestre->HeaderText = L"Semestre";
			this->colSemestre->Name = L"colSemestre";
			// 
			// colCupoMaximo
			// 
			this->colCupoMaximo->HeaderText = L"Cupo Maximo";
			this->colCupoMaximo->Name = L"colCupoMaximo";
			// 
			// GestionSeccionView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(820, 520);
			this->Controls->Add(this->dgvSecciones);
			this->Controls->Add(this->btnGuardarSeccion);
			this->Controls->Add(this->txtCupoMaximo);
			this->Controls->Add(this->cmbSemestre);
			this->Controls->Add(this->cmbCiclo);
			this->Controls->Add(this->txtCodigo);
			this->Controls->Add(this->cmbCurso);
			this->Controls->Add(this->lblCupoMaximo);
			this->Controls->Add(this->lblSemestre);
			this->Controls->Add(this->lblCiclo);
			this->Controls->Add(this->lblCodigo);
			this->Controls->Add(this->lblCurso);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"GestionSeccionView";
			this->Text = L"Gestion Seccion";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSecciones))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void btnGuardarSeccion_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbCurso->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtCodigo->Text) ||
			cmbCiclo->SelectedIndex == -1 ||
			cmbSemestre->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtCupoMaximo->Text)) {
			MessageBox::Show("Completa los campos de seccion.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			OpcionCursoSeccion^ opcionCurso = dynamic_cast<OpcionCursoSeccion^>(cmbCurso->SelectedItem);
			if (opcionCurso == nullptr) {
				MessageBox::Show("Selecciona un curso valido.");
				return;
			}

			Seccion nuevaSeccion;
			nuevaSeccion.idCurso = opcionCurso->Id;
			nuevaSeccion.codigo = msclr::interop::marshal_as<std::string>(txtCodigo->Text);
			nuevaSeccion.ciclo = msclr::interop::marshal_as<std::string>(cmbCiclo->SelectedItem->ToString());
			nuevaSeccion.semestre = msclr::interop::marshal_as<std::string>(cmbSemestre->SelectedItem->ToString());
			nuevaSeccion.cupoMaximo = Int32::Parse(txtCupoMaximo->Text);

			SeccionDAO seccionDAO(*db);

			if (seccionDAO.insertar(nuevaSeccion)) {
				MessageBox::Show("Seccion guardada correctamente.");
				cargarSecciones();
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar la seccion. Revisa la salida de consola.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("El cupo maximo debe ser un numero valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar seccion: " + ex->Message);
		}
	}
	};
}
