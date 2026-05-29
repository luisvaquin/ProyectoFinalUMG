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
		System::Windows::Forms::Label^ lblTitulo;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblCorreo = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtCorreo = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(110, 35);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(150, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Iniciar Sesion";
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
			// txtCorreo
			// 
			this->txtCorreo->Location = System::Drawing::Point(55, 125);
			this->txtCorreo->Name = L"txtCorreo";
			this->txtCorreo->Size = System::Drawing::Size(250, 20);
			this->txtCorreo->TabIndex = 2;
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(55, 165);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(56, 13);
			this->lblPassword->TabIndex = 3;
			this->lblPassword->Text = L"Password:";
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
			this->btnLogin->Location = System::Drawing::Point(115, 235);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(130, 35);
			this->btnLogin->TabIndex = 5;
			this->btnLogin->Text = L"Iniciar Sesion";
			this->btnLogin->UseVisualStyleBackColor = true;
			this->btnLogin->Click += gcnew System::EventHandler(this, &Login::btnLogin_Click);
			// 
			// Login
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(370, 320);
			this->Controls->Add(this->btnLogin);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtCorreo);
			this->Controls->Add(this->lblCorreo);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"Login";
			this->Text = L"Login";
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
	};
}
