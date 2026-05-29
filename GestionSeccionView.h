#pragma once
#include "../ProyectoFinalUMG/Seccion.h"
#include "../ProyectoFinalUMG/SeccionDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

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
		System::Windows::Forms::Label^ lblIdCurso;
		System::Windows::Forms::Label^ lblCodigo;
		System::Windows::Forms::Label^ lblCiclo;
		System::Windows::Forms::Label^ lblSemestre;
		System::Windows::Forms::Label^ lblCupoMaximo;
		System::Windows::Forms::TextBox^ txtIdCurso;
		System::Windows::Forms::TextBox^ txtCodigo;
		System::Windows::Forms::TextBox^ txtCiclo;
		System::Windows::Forms::TextBox^ txtSemestre;
		System::Windows::Forms::TextBox^ txtCupoMaximo;
		System::Windows::Forms::Button^ btnGuardarSeccion;
		System::Windows::Forms::DataGridView^ dgvSecciones;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdSeccion;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdCurso;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCodigo;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCiclo;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colSemestre;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colCupoMaximo;

		void cargarSecciones()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			SeccionDAO seccionDAO(*db);
			std::vector<Seccion> secciones = seccionDAO.obtenerTodas();

			dgvSecciones->Rows->Clear();

			for (size_t i = 0; i < secciones.size(); i++) {
				dgvSecciones->Rows->Add(
					secciones[i].idSeccion.ToString(),
					secciones[i].idCurso.ToString(),
					gcnew String(secciones[i].codigo.c_str()),
					gcnew String(secciones[i].ciclo.c_str()),
					gcnew String(secciones[i].semestre.c_str()),
					secciones[i].cupoMaximo.ToString()
				);
			}
		}

		void limpiarFormulario()
		{
			txtIdCurso->Text = "";
			txtCodigo->Text = "";
			txtCiclo->Text = "";
			txtSemestre->Text = "";
			txtCupoMaximo->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblIdCurso = (gcnew System::Windows::Forms::Label());
			this->lblCodigo = (gcnew System::Windows::Forms::Label());
			this->lblCiclo = (gcnew System::Windows::Forms::Label());
			this->lblSemestre = (gcnew System::Windows::Forms::Label());
			this->lblCupoMaximo = (gcnew System::Windows::Forms::Label());
			this->txtIdCurso = (gcnew System::Windows::Forms::TextBox());
			this->txtCodigo = (gcnew System::Windows::Forms::TextBox());
			this->txtCiclo = (gcnew System::Windows::Forms::TextBox());
			this->txtSemestre = (gcnew System::Windows::Forms::TextBox());
			this->txtCupoMaximo = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarSeccion = (gcnew System::Windows::Forms::Button());
			this->dgvSecciones = (gcnew System::Windows::Forms::DataGridView());
			this->colIdSeccion = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colIdCurso = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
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
			// lblIdCurso
			// 
			this->lblIdCurso->AutoSize = true;
			this->lblIdCurso->Location = System::Drawing::Point(35, 115);
			this->lblIdCurso->Name = L"lblIdCurso";
			this->lblIdCurso->Size = System::Drawing::Size(49, 13);
			this->lblIdCurso->TabIndex = 2;
			this->lblIdCurso->Text = L"Id Curso:";
			// 
			// lblCodigo
			// 
			this->lblCodigo->AutoSize = true;
			this->lblCodigo->Location = System::Drawing::Point(125, 115);
			this->lblCodigo->Name = L"lblCodigo";
			this->lblCodigo->Size = System::Drawing::Size(43, 13);
			this->lblCodigo->TabIndex = 3;
			this->lblCodigo->Text = L"Codigo:";
			// 
			// lblCiclo
			// 
			this->lblCiclo->AutoSize = true;
			this->lblCiclo->Location = System::Drawing::Point(235, 115);
			this->lblCiclo->Name = L"lblCiclo";
			this->lblCiclo->Size = System::Drawing::Size(31, 13);
			this->lblCiclo->TabIndex = 4;
			this->lblCiclo->Text = L"Ciclo:";
			// 
			// lblSemestre
			// 
			this->lblSemestre->AutoSize = true;
			this->lblSemestre->Location = System::Drawing::Point(375, 115);
			this->lblSemestre->Name = L"lblSemestre";
			this->lblSemestre->Size = System::Drawing::Size(54, 13);
			this->lblSemestre->TabIndex = 5;
			this->lblSemestre->Text = L"Semestre:";
			// 
			// lblCupoMaximo
			// 
			this->lblCupoMaximo->AutoSize = true;
			this->lblCupoMaximo->Location = System::Drawing::Point(500, 115);
			this->lblCupoMaximo->Name = L"lblCupoMaximo";
			this->lblCupoMaximo->Size = System::Drawing::Size(75, 13);
			this->lblCupoMaximo->TabIndex = 6;
			this->lblCupoMaximo->Text = L"Cupo Maximo:";
			// 
			// txtIdCurso
			// 
			this->txtIdCurso->Location = System::Drawing::Point(35, 135);
			this->txtIdCurso->Name = L"txtIdCurso";
			this->txtIdCurso->Size = System::Drawing::Size(75, 20);
			this->txtIdCurso->TabIndex = 7;
			// 
			// txtCodigo
			// 
			this->txtCodigo->Location = System::Drawing::Point(125, 135);
			this->txtCodigo->Name = L"txtCodigo";
			this->txtCodigo->Size = System::Drawing::Size(90, 20);
			this->txtCodigo->TabIndex = 8;
			// 
			// txtCiclo
			// 
			this->txtCiclo->Location = System::Drawing::Point(235, 135);
			this->txtCiclo->Name = L"txtCiclo";
			this->txtCiclo->Size = System::Drawing::Size(120, 20);
			this->txtCiclo->TabIndex = 9;
			// 
			// txtSemestre
			// 
			this->txtSemestre->Location = System::Drawing::Point(375, 135);
			this->txtSemestre->Name = L"txtSemestre";
			this->txtSemestre->Size = System::Drawing::Size(110, 20);
			this->txtSemestre->TabIndex = 10;
			// 
			// txtCupoMaximo
			// 
			this->txtCupoMaximo->Location = System::Drawing::Point(500, 135);
			this->txtCupoMaximo->Name = L"txtCupoMaximo";
			this->txtCupoMaximo->Size = System::Drawing::Size(95, 20);
			this->txtCupoMaximo->TabIndex = 11;
			// 
			// btnGuardarSeccion
			// 
			this->btnGuardarSeccion->Location = System::Drawing::Point(610, 130);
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
					this->colIdCurso,
					this->colCodigo,
					this->colCiclo,
					this->colSemestre,
					this->colCupoMaximo
			});
			this->dgvSecciones->Location = System::Drawing::Point(35, 190);
			this->dgvSecciones->Name = L"dgvSecciones";
			this->dgvSecciones->Size = System::Drawing::Size(705, 240);
			this->dgvSecciones->TabIndex = 13;
			// 
			// colIdSeccion
			// 
			this->colIdSeccion->HeaderText = L"ID";
			this->colIdSeccion->Name = L"colIdSeccion";
			// 
			// colIdCurso
			// 
			this->colIdCurso->HeaderText = L"Id Curso";
			this->colIdCurso->Name = L"colIdCurso";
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
			this->colCiclo->Width = 120;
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
			this->ClientSize = System::Drawing::Size(790, 470);
			this->Controls->Add(this->dgvSecciones);
			this->Controls->Add(this->btnGuardarSeccion);
			this->Controls->Add(this->txtCupoMaximo);
			this->Controls->Add(this->txtSemestre);
			this->Controls->Add(this->txtCiclo);
			this->Controls->Add(this->txtCodigo);
			this->Controls->Add(this->txtIdCurso);
			this->Controls->Add(this->lblCupoMaximo);
			this->Controls->Add(this->lblSemestre);
			this->Controls->Add(this->lblCiclo);
			this->Controls->Add(this->lblCodigo);
			this->Controls->Add(this->lblIdCurso);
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
		if (String::IsNullOrWhiteSpace(txtIdCurso->Text) ||
			String::IsNullOrWhiteSpace(txtCodigo->Text) ||
			String::IsNullOrWhiteSpace(txtCiclo->Text) ||
			String::IsNullOrWhiteSpace(txtSemestre->Text) ||
			String::IsNullOrWhiteSpace(txtCupoMaximo->Text)) {
			MessageBox::Show("Completa los campos de seccion.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			Seccion nuevaSeccion;
			nuevaSeccion.idCurso = Int32::Parse(txtIdCurso->Text);
			nuevaSeccion.codigo = msclr::interop::marshal_as<std::string>(txtCodigo->Text);
			nuevaSeccion.ciclo = msclr::interop::marshal_as<std::string>(txtCiclo->Text);
			nuevaSeccion.semestre = msclr::interop::marshal_as<std::string>(txtSemestre->Text);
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
			MessageBox::Show("Id Curso y Cupo Maximo deben ser numeros validos.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar seccion: " + ex->Message);
		}
	}
	};
}