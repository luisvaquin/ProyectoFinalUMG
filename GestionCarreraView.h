#pragma once
#include "../ProyectoFinalUMG/Carrera.h"
#include "../ProyectoFinalUMG/CarreraDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class GestionCarreraView : public System::Windows::Forms::Form
	{
	public:
		GestionCarreraView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Gestion de Carreras";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarCarreras();
		}

	protected:
		~GestionCarreraView()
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
		System::Windows::Forms::Label^ lblIdFacultad;
		System::Windows::Forms::Label^ lblNombreCarrera;
		System::Windows::Forms::TextBox^ txtIdFacultad;
		System::Windows::Forms::TextBox^ txtNombreCarrera;
		System::Windows::Forms::Button^ btnGuardarCarrera;
		System::Windows::Forms::DataGridView^ dgvCarreras;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdCarrera;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdFacultad;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
		   System::Windows::Forms::DataGridViewTextBoxColumn^ colNombreCarrera;

		void cargarCarreras()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			CarreraDAO carreraDAO(*db);
			std::vector<Carrera> carreras = carreraDAO.obtenerTodas();

			dgvCarreras->Rows->Clear();

			for (size_t i = 0; i < carreras.size(); i++) {
				dgvCarreras->Rows->Add(
					carreras[i].idCarrera.ToString(),
					carreras[i].idFacultad.ToString(),
					gcnew String(carreras[i].nombre.c_str())
				);
			}
		}

		void limpiarFormulario()
		{
			txtIdFacultad->Text = "";
			txtNombreCarrera->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(GestionCarreraView::typeid));
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblIdFacultad = (gcnew System::Windows::Forms::Label());
			this->lblNombreCarrera = (gcnew System::Windows::Forms::Label());
			this->txtIdFacultad = (gcnew System::Windows::Forms::TextBox());
			this->txtNombreCarrera = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarCarrera = (gcnew System::Windows::Forms::Button());
			this->dgvCarreras = (gcnew System::Windows::Forms::DataGridView());
			this->colIdCarrera = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colIdFacultad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNombreCarrera = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCarreras))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(226, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Gestion de Carreras";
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
			// lblIdFacultad
			// 
			this->lblIdFacultad->AutoSize = true;
			this->lblIdFacultad->Location = System::Drawing::Point(35, 115);
			this->lblIdFacultad->Name = L"lblIdFacultad";
			this->lblIdFacultad->Size = System::Drawing::Size(63, 13);
			this->lblIdFacultad->TabIndex = 2;
			this->lblIdFacultad->Text = L"Id Facultad:";
			// 
			// lblNombreCarrera
			// 
			this->lblNombreCarrera->AutoSize = true;
			this->lblNombreCarrera->Location = System::Drawing::Point(170, 115);
			this->lblNombreCarrera->Name = L"lblNombreCarrera";
			this->lblNombreCarrera->Size = System::Drawing::Size(47, 13);
			this->lblNombreCarrera->TabIndex = 3;
			this->lblNombreCarrera->Text = L"Nombre:";
			// 
			// txtIdFacultad
			// 
			this->txtIdFacultad->Location = System::Drawing::Point(35, 135);
			this->txtIdFacultad->Name = L"txtIdFacultad";
			this->txtIdFacultad->Size = System::Drawing::Size(100, 20);
			this->txtIdFacultad->TabIndex = 4;
			// 
			// txtNombreCarrera
			// 
			this->txtNombreCarrera->Location = System::Drawing::Point(170, 135);
			this->txtNombreCarrera->Name = L"txtNombreCarrera";
			this->txtNombreCarrera->Size = System::Drawing::Size(220, 20);
			this->txtNombreCarrera->TabIndex = 5;
			// 
			// btnGuardarCarrera
			// 
			this->btnGuardarCarrera->Location = System::Drawing::Point(410, 130);
			this->btnGuardarCarrera->Name = L"btnGuardarCarrera";
			this->btnGuardarCarrera->Size = System::Drawing::Size(130, 30);
			this->btnGuardarCarrera->TabIndex = 6;
			this->btnGuardarCarrera->Text = L"Guardar Carrera";
			this->btnGuardarCarrera->UseVisualStyleBackColor = true;
			this->btnGuardarCarrera->Click += gcnew System::EventHandler(this, &GestionCarreraView::btnGuardarCarrera_Click);
			// 
			// dgvCarreras
			// 
			this->dgvCarreras->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvCarreras->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
				this->colIdCarrera,
					this->colIdFacultad, this->colNombreCarrera
			});
			this->dgvCarreras->Location = System::Drawing::Point(35, 190);
			this->dgvCarreras->Name = L"dgvCarreras";
			this->dgvCarreras->Size = System::Drawing::Size(520, 220);
			this->dgvCarreras->TabIndex = 7;
			// 
			// colIdCarrera
			// 
			this->colIdCarrera->HeaderText = L"ID";
			this->colIdCarrera->Name = L"colIdCarrera";
			// 
			// colIdFacultad
			// 
			this->colIdFacultad->HeaderText = L"Id Facultad";
			this->colIdFacultad->Name = L"colIdFacultad";
			// 
			// colNombreCarrera
			// 
			this->colNombreCarrera->HeaderText = L"Nombre";
			this->colNombreCarrera->Name = L"colNombreCarrera";
			this->colNombreCarrera->Width = 250;
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::Color::Transparent;
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(441, 25);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(99, 75);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 37;
			this->pictureBox1->TabStop = false;
			// 
			// GestionCarreraView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(620, 450);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->dgvCarreras);
			this->Controls->Add(this->btnGuardarCarrera);
			this->Controls->Add(this->txtNombreCarrera);
			this->Controls->Add(this->txtIdFacultad);
			this->Controls->Add(this->lblNombreCarrera);
			this->Controls->Add(this->lblIdFacultad);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"GestionCarreraView";
			this->Text = L"Gestion Carrera";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCarreras))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void btnGuardarCarrera_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtIdFacultad->Text) ||
			String::IsNullOrWhiteSpace(txtNombreCarrera->Text)) {
			MessageBox::Show("Completa los campos de carrera.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			Carrera nuevaCarrera;
			nuevaCarrera.idFacultad = Int32::Parse(txtIdFacultad->Text);
			nuevaCarrera.nombre = msclr::interop::marshal_as<std::string>(txtNombreCarrera->Text);

			CarreraDAO carreraDAO(*db);

			if (carreraDAO.insertar(nuevaCarrera)) {
				MessageBox::Show("Carrera guardada correctamente.");
				cargarCarreras();
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar la carrera. Revisa la salida de consola.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("El Id Facultad debe ser un numero valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar carrera: " + ex->Message);
		}
	}
	};
}
