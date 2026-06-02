#pragma once
#include "../ProyectoFinalUMG/Facultad.h"
#include "../ProyectoFinalUMG/FacultadDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class GestionFacultadView : public System::Windows::Forms::Form
	{
	public:
		GestionFacultadView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Gestion de Facultades";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarFacultades();
		}

	protected:
		~GestionFacultadView()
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
		System::Windows::Forms::Label^ lblNombreFacultad;
		System::Windows::Forms::TextBox^ txtNombreFacultad;
		System::Windows::Forms::Button^ btnGuardarFacultad;
		System::Windows::Forms::DataGridView^ dgvFacultades;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdFacultad;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
		   System::Windows::Forms::DataGridViewTextBoxColumn^ colNombreFacultad;

		void cargarFacultades()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			FacultadDAO facultadDAO(*db);
			std::vector<Facultad> facultades = facultadDAO.obtenerTodas();

			dgvFacultades->Rows->Clear();

			for (size_t i = 0; i < facultades.size(); i++) {
				dgvFacultades->Rows->Add(
					facultades[i].idFacultad.ToString(),
					gcnew String(facultades[i].nombre.c_str())
				);
			}
		}

		void limpiarFormulario()
		{
			txtNombreFacultad->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(GestionFacultadView::typeid));
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblNombreFacultad = (gcnew System::Windows::Forms::Label());
			this->txtNombreFacultad = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarFacultad = (gcnew System::Windows::Forms::Button());
			this->dgvFacultades = (gcnew System::Windows::Forms::DataGridView());
			this->colIdFacultad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNombreFacultad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFacultades))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(250, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Gestion de Facultades";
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
			// lblNombreFacultad
			// 
			this->lblNombreFacultad->AutoSize = true;
			this->lblNombreFacultad->Location = System::Drawing::Point(35, 115);
			this->lblNombreFacultad->Name = L"lblNombreFacultad";
			this->lblNombreFacultad->Size = System::Drawing::Size(47, 13);
			this->lblNombreFacultad->TabIndex = 2;
			this->lblNombreFacultad->Text = L"Nombre:";
			// 
			// txtNombreFacultad
			// 
			this->txtNombreFacultad->Location = System::Drawing::Point(35, 135);
			this->txtNombreFacultad->Name = L"txtNombreFacultad";
			this->txtNombreFacultad->Size = System::Drawing::Size(240, 20);
			this->txtNombreFacultad->TabIndex = 3;
			// 
			// btnGuardarFacultad
			// 
			this->btnGuardarFacultad->Location = System::Drawing::Point(290, 130);
			this->btnGuardarFacultad->Name = L"btnGuardarFacultad";
			this->btnGuardarFacultad->Size = System::Drawing::Size(130, 30);
			this->btnGuardarFacultad->TabIndex = 4;
			this->btnGuardarFacultad->Text = L"Guardar Facultad";
			this->btnGuardarFacultad->UseVisualStyleBackColor = true;
			this->btnGuardarFacultad->Click += gcnew System::EventHandler(this, &GestionFacultadView::btnGuardarFacultad_Click);
			// 
			// dgvFacultades
			// 
			this->dgvFacultades->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFacultades->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(2) {
				this->colIdFacultad,
					this->colNombreFacultad
			});
			this->dgvFacultades->Location = System::Drawing::Point(35, 190);
			this->dgvFacultades->Name = L"dgvFacultades";
			this->dgvFacultades->Size = System::Drawing::Size(500, 220);
			this->dgvFacultades->TabIndex = 5;
			// 
			// colIdFacultad
			// 
			this->colIdFacultad->HeaderText = L"ID";
			this->colIdFacultad->Name = L"colIdFacultad";
			// 
			// colNombreFacultad
			// 
			this->colNombreFacultad->HeaderText = L"Nombre";
			this->colNombreFacultad->Name = L"colNombreFacultad";
			this->colNombreFacultad->Width = 300;
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::Color::Transparent;
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(436, 25);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(99, 75);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 36;
			this->pictureBox1->TabStop = false;
			// 
			// GestionFacultadView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(600, 450);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->dgvFacultades);
			this->Controls->Add(this->btnGuardarFacultad);
			this->Controls->Add(this->txtNombreFacultad);
			this->Controls->Add(this->lblNombreFacultad);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"GestionFacultadView";
			this->Text = L"Gestion Facultad";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFacultades))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void btnGuardarFacultad_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtNombreFacultad->Text)) {
			MessageBox::Show("Ingresa el nombre de la facultad.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		Facultad nuevaFacultad;
		nuevaFacultad.nombre = msclr::interop::marshal_as<std::string>(txtNombreFacultad->Text);

		FacultadDAO facultadDAO(*db);

		if (facultadDAO.insertar(nuevaFacultad)) {
			MessageBox::Show("Facultad guardada correctamente.");
			cargarFacultades();
			limpiarFormulario();
		}
		else {
			MessageBox::Show("No se pudo guardar la facultad. Revisa la salida de consola.");
		}
	}
	};
}
