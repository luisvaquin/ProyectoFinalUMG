#pragma once
#include "../ProyectoFinalUMG/Curso.h"
#include "../ProyectoFinalUMG/CursoDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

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
		System::Windows::Forms::Label^ lblIdCarrera;
		System::Windows::Forms::Label^ lblNombreCurso;
		System::Windows::Forms::Label^ lblCreditos;
		System::Windows::Forms::TextBox^ txtIdCarrera;
		System::Windows::Forms::TextBox^ txtNombreCurso;
		System::Windows::Forms::TextBox^ txtCreditos;
		System::Windows::Forms::Button^ btnGuardarCurso;
		System::Windows::Forms::DataGridView^ dgvCursos;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdCurso;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdCarrera;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colNombreCurso;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCreditos;

		void cargarCursos()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			CursoDAO cursoDAO(*db);
			std::vector<Curso> cursos = cursoDAO.obtenerTodos();

			dgvCursos->Rows->Clear();

			for (size_t i = 0; i < cursos.size(); i++) {
				dgvCursos->Rows->Add(
					cursos[i].idCurso.ToString(),
					cursos[i].idCarrera.ToString(),
					gcnew String(cursos[i].nombre.c_str()),
					cursos[i].creditos.ToString()
				);
			}
		}

		void limpiarFormulario()
		{
			txtIdCarrera->Text = "";
			txtNombreCurso->Text = "";
			txtCreditos->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblIdCarrera = (gcnew System::Windows::Forms::Label());
			this->lblNombreCurso = (gcnew System::Windows::Forms::Label());
			this->lblCreditos = (gcnew System::Windows::Forms::Label());
			this->txtIdCarrera = (gcnew System::Windows::Forms::TextBox());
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
			// lblIdCarrera
			// 
			this->lblIdCarrera->AutoSize = true;
			this->lblIdCarrera->Location = System::Drawing::Point(35, 115);
			this->lblIdCarrera->Name = L"lblIdCarrera";
			this->lblIdCarrera->Size = System::Drawing::Size(55, 13);
			this->lblIdCarrera->TabIndex = 2;
			this->lblIdCarrera->Text = L"Id Carrera:";
			// 
			// lblNombreCurso
			// 
			this->lblNombreCurso->AutoSize = true;
			this->lblNombreCurso->Location = System::Drawing::Point(150, 115);
			this->lblNombreCurso->Name = L"lblNombreCurso";
			this->lblNombreCurso->Size = System::Drawing::Size(47, 13);
			this->lblNombreCurso->TabIndex = 3;
			this->lblNombreCurso->Text = L"Nombre:";
			// 
			// lblCreditos
			// 
			this->lblCreditos->AutoSize = true;
			this->lblCreditos->Location = System::Drawing::Point(385, 115);
			this->lblCreditos->Name = L"lblCreditos";
			this->lblCreditos->Size = System::Drawing::Size(48, 13);
			this->lblCreditos->TabIndex = 4;
			this->lblCreditos->Text = L"Creditos:";
			// 
			// txtIdCarrera
			// 
			this->txtIdCarrera->Location = System::Drawing::Point(35, 135);
			this->txtIdCarrera->Name = L"txtIdCarrera";
			this->txtIdCarrera->Size = System::Drawing::Size(100, 20);
			this->txtIdCarrera->TabIndex = 5;
			// 
			// txtNombreCurso
			// 
			this->txtNombreCurso->Location = System::Drawing::Point(150, 135);
			this->txtNombreCurso->Name = L"txtNombreCurso";
			this->txtNombreCurso->Size = System::Drawing::Size(220, 20);
			this->txtNombreCurso->TabIndex = 6;
			// 
			// txtCreditos
			// 
			this->txtCreditos->Location = System::Drawing::Point(385, 135);
			this->txtCreditos->Name = L"txtCreditos";
			this->txtCreditos->Size = System::Drawing::Size(90, 20);
			this->txtCreditos->TabIndex = 7;
			// 
			// btnGuardarCurso
			// 
			this->btnGuardarCurso->Location = System::Drawing::Point(490, 130);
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
			this->dgvCursos->Location = System::Drawing::Point(35, 190);
			this->dgvCursos->Name = L"dgvCursos";
			this->dgvCursos->Size = System::Drawing::Size(585, 220);
			this->dgvCursos->TabIndex = 9;
			// 
			// colIdCurso
			// 
			this->colIdCurso->HeaderText = L"ID";
			this->colIdCurso->Name = L"colIdCurso";
			// 
			// colIdCarrera
			// 
			this->colIdCarrera->HeaderText = L"Id Carrera";
			this->colIdCarrera->Name = L"colIdCarrera";
			// 
			// colNombreCurso
			// 
			this->colNombreCurso->HeaderText = L"Nombre";
			this->colNombreCurso->Name = L"colNombreCurso";
			this->colNombreCurso->Width = 230;
			// 
			// colCreditos
			// 
			this->colCreditos->HeaderText = L"Creditos";
			this->colCreditos->Name = L"colCreditos";
			// 
			// GestionCursoView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(680, 450);
			this->Controls->Add(this->dgvCursos);
			this->Controls->Add(this->btnGuardarCurso);
			this->Controls->Add(this->txtCreditos);
			this->Controls->Add(this->txtNombreCurso);
			this->Controls->Add(this->txtIdCarrera);
			this->Controls->Add(this->lblCreditos);
			this->Controls->Add(this->lblNombreCurso);
			this->Controls->Add(this->lblIdCarrera);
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
		if (String::IsNullOrWhiteSpace(txtIdCarrera->Text) ||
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
			Curso nuevoCurso;
			nuevoCurso.idCarrera = Int32::Parse(txtIdCarrera->Text);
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
			MessageBox::Show("Id Carrera y Creditos deben ser numeros validos.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar curso: " + ex->Message);
		}
	}
	};
}