#pragma once
#include "../ProyectoFinalUMG/AuthController.h"
#include "../ProyectoFinalUMG/MenuAdmin.h"
#include "../ProyectoFinalUMG/MenuEstudiante.h"
#include "../ProyectoFinalUMG/MenuCatedratico.h"
#include <msclr/marshal_cppstd.h>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class Login : public System::Windows::Forms::Form
	{
	public:
		Login(AuthController* controller)
		{
			InitializeComponent();
			authController = controller;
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
		System::ComponentModel::Container^ components;

		System::Windows::Forms::TextBox^ txtCorreo;
		System::Windows::Forms::TextBox^ txtPassword;
		System::Windows::Forms::Label^ lblCorreo;
		System::Windows::Forms::Label^ lblPassword;
		System::Windows::Forms::Label^ label1;
		System::Windows::Forms::Button^ btnIngresar;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Login::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->lblCorreo = (gcnew System::Windows::Forms::Label());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtCorreo = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnIngresar = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(36, 35);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(232, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"BIENVENIDO - CONTROL DE USUARIO UMG";
			this->label1->Click += gcnew System::EventHandler(this, &Login::label1_Click);
			// 
			// lblCorreo
			// 
			this->lblCorreo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCorreo->ForeColor = System::Drawing::Color::Red;
			this->lblCorreo->Location = System::Drawing::Point(36, 97);
			this->lblCorreo->MaximumSize = System::Drawing::Size(100, 100);
			this->lblCorreo->Name = L"lblCorreo";
			this->lblCorreo->Size = System::Drawing::Size(100, 20);
			this->lblCorreo->TabIndex = 1;
			this->lblCorreo->Text = L"Correo:";
			this->lblCorreo->Click += gcnew System::EventHandler(this, &Login::lblCorreo_Click);
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Location = System::Drawing::Point(36, 145);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(64, 13);
			this->lblPassword->TabIndex = 3;
			this->lblPassword->Text = L"Contrasena:";
			// 
			// txtCorreo
			// 
			this->txtCorreo->Location = System::Drawing::Point(140, 97);
			this->txtCorreo->Name = L"txtCorreo";
			this->txtCorreo->Size = System::Drawing::Size(332, 20);
			this->txtCorreo->TabIndex = 2;
			// 
			// txtPassword
			// 
			this->txtPassword->Location = System::Drawing::Point(140, 142);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(332, 20);
			this->txtPassword->TabIndex = 4;
			this->txtPassword->UseSystemPasswordChar = true;
			// 
			// btnIngresar
			// 
			this->btnIngresar->Location = System::Drawing::Point(140, 190);
			this->btnIngresar->Name = L"btnIngresar";
			this->btnIngresar->Size = System::Drawing::Size(100, 30);
			this->btnIngresar->TabIndex = 5;
			this->btnIngresar->Text = L"Ingresar";
			this->btnIngresar->UseVisualStyleBackColor = true;
			this->btnIngresar->Click += gcnew System::EventHandler(this, &Login::btnIngresar_Click);
			// 
			// Login
			// 
			this->ClientSize = System::Drawing::Size(1089, 647);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->lblCorreo);
			this->Controls->Add(this->txtCorreo);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->btnIngresar);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"Login";
			this->Text = L"Control UMG-Login";
			this->Load += gcnew System::EventHandler(this, &Login::Login_Load);
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private:
		System::Void btnIngresar_Click(System::Object^ sender, System::EventArgs^ e)
		{
			std::string correo = msclr::interop::marshal_as<std::string>(txtCorreo->Text);
			std::string password = msclr::interop::marshal_as<std::string>(txtPassword->Text);

			Usuario usuarioAutenticado;
			bool acceso = authController->iniciarSesion(correo, password, usuarioAutenticado);

			if (acceso) {
				if (usuarioAutenticado.rol == "ADMIN") {
					ProyectoFinalUMG::MenuAdmin^ menu = gcnew ProyectoFinalUMG::MenuAdmin(usuarioAutenticado);
					menu->Show();
					this->Hide();
				}
				else if (usuarioAutenticado.rol == "ESTUDIANTE") {
					ProyectoFinalUMG::MenuEstudiante^ menu = gcnew ProyectoFinalUMG::MenuEstudiante(usuarioAutenticado);
					menu->Show();
					this->Hide();
				}
				else if (usuarioAutenticado.rol == "CATEDRATICO") {
					ProyectoFinalUMG::MenuCatedratico^ menu = gcnew ProyectoFinalUMG::MenuCatedratico(usuarioAutenticado);
					menu->Show();
					this->Hide();
				}
				else {
					MessageBox::Show(
						"El usuario tiene un rol no reconocido.",
						"Error",
						MessageBoxButtons::OK,
						MessageBoxIcon::Error
					);
				}
			}
			else {
				MessageBox::Show(
					"Credenciales incorrectas.",
					"Error",
					MessageBoxButtons::OK,
					MessageBoxIcon::Error
				);
			}
		}

	private:
		System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
		}

	private:
		System::Void lblCorreo_Click(System::Object^ sender, System::EventArgs^ e) {
		}

	private:
		System::Void Login_Load(System::Object^ sender, System::EventArgs^ e) {
		}
	};
}