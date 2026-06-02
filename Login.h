#pragma once
#include "../ProyectoFinalUMG/AuthController.h"
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include "../ProyectoFinalUMG/MenuAdminView.h"
#include "../ProyectoFinalUMG/MenuEstudianteView.h"
#include "../ProyectoFinalUMG/MenuCatedraticoView.h"
#include <msclr/marshal_cppstd.h>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class Login : public System::Windows::Forms::Form
	{
	public:
		Login(AuthController* controller, dbConexion* conexion)
		{
			InitializeComponent();
			authController = controller;
			db = conexion;
		}

	protected:
		~Login()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		AuthController* authController;
		dbConexion* db;

		System::ComponentModel::Container^ components;
		System::Windows::Forms::Label^ lblCorreo;
		System::Windows::Forms::Label^ lblPassword;
		System::Windows::Forms::TextBox^ txtCorreo;
		System::Windows::Forms::TextBox^ txtPassword;
		System::Windows::Forms::Button^ btnLogin;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Label^ label1;
		   System::Windows::Forms::Label^ lblTitulo;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Login::typeid));
			this->lblCorreo = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtCorreo = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// lblCorreo
			// 
			this->lblCorreo->AutoSize = true;
			this->lblCorreo->Location = System::Drawing::Point(55, 105);
			this->lblCorreo->Name = L"lblCorreo";
			this->lblCorreo->Size = System::Drawing::Size(41, 13);
			this->lblCorreo->TabIndex = 1;
			this->lblCorreo->Text = L"Correo:";
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(55, 165);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(56, 13);
			this->lblPassword->TabIndex = 3;
			this->lblPassword->Text = L"Password:";
			this->lblPassword->Click += gcnew System::EventHandler(this, &Login::lblPassword_Click);
			// 
			// txtCorreo
			// 
			this->txtCorreo->Location = System::Drawing::Point(55, 125);
			this->txtCorreo->Name = L"txtCorreo";
			this->txtCorreo->Size = System::Drawing::Size(250, 20);
			this->txtCorreo->TabIndex = 2;
			// 
			// txtPassword
			// 
			this->txtPassword->Location = System::Drawing::Point(55, 185);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->PasswordChar = '*';
			this->txtPassword->Size = System::Drawing::Size(250, 20);
			this->txtPassword->TabIndex = 4;
			// 
			// btnLogin
			// 
			this->btnLogin->Location = System::Drawing::Point(121, 235);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(130, 35);
			this->btnLogin->TabIndex = 5;
			this->btnLogin->Text = L"Iniciar Sesion";
			this->btnLogin->UseVisualStyleBackColor = true;
			this->btnLogin->Click += gcnew System::EventHandler(this, &Login::btnLogin_Click);
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(201, 26);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(157, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Iniciar Sesion";
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::Color::Transparent;
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(324, 125);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(118, 100);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 6;
			this->pictureBox1->TabStop = false;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->label1->Location = System::Drawing::Point(159, 64);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(232, 26);
			this->label1->TabIndex = 7;
			this->label1->Text = L"Control Cursos UMG";
			this->label1->Click += gcnew System::EventHandler(this, &Login::label1_Click);
			// 
			// Login
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(509, 308);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->btnLogin);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtCorreo);
			this->Controls->Add(this->lblCorreo);
			this->Controls->Add(this->lblTitulo);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"Login";
			this->Text = L"Login";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtCorreo->Text) ||
			String::IsNullOrWhiteSpace(txtPassword->Text)) {
			MessageBox::Show("Completa correo y password.");
			return;
		}

		if (authController == nullptr || db == nullptr) {
			MessageBox::Show("No hay controlador de autenticacion o conexion disponible.");
			return;
		}

		std::string correo = msclr::interop::marshal_as<std::string>(txtCorreo->Text);
		std::string password = msclr::interop::marshal_as<std::string>(txtPassword->Text);

		Usuario usuarioAutenticado;

		if (authController->iniciarSesion(correo, password, usuarioAutenticado)) {
			this->Hide();

			if (usuarioAutenticado.rol == "ADMIN") {
				ProyectoFinalUMG::MenuAdminView^ menu = gcnew ProyectoFinalUMG::MenuAdminView(usuarioAutenticado, db);
				menu->ShowDialog();
			}
			else if (usuarioAutenticado.rol == "ESTUDIANTE") {
				ProyectoFinalUMG::MenuEstudianteView^ menu = gcnew ProyectoFinalUMG::MenuEstudianteView(usuarioAutenticado, db);
				menu->ShowDialog();
			}
			else if (usuarioAutenticado.rol == "CATEDRATICO") {
				ProyectoFinalUMG::MenuCatedraticoView^ menu = gcnew ProyectoFinalUMG::MenuCatedraticoView(usuarioAutenticado, db);
				menu->ShowDialog();
			}
			else {
				MessageBox::Show("Rol no reconocido.");
			}

			this->Show();
		}
		else {
			MessageBox::Show("Correo o password incorrectos.");
		}
	}
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void lblPassword_Click(System::Object^ sender, System::EventArgs^ e) {
}
};
}
