#pragma once
#include "../ProyectoFinalUMG/Usuario.h"

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class MenuCatedratico : public System::Windows::Forms::Form
	{
	public:
		MenuCatedratico(Usuario usuario)
		{
			InitializeComponent();

			correoUsuario = gcnew String(usuario.correo.c_str());
			rolUsuario = gcnew String(usuario.rol.c_str());

			lblTitulo->Text = L"MENU CATEDRATICO";
			lblUsuario->Text = L"Bienvenido: " + correoUsuario;
			lblRol->Text = L"Rol: " + rolUsuario;
		}

	protected:
		~MenuCatedratico()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		String^ correoUsuario;
		String^ rolUsuario;

		System::ComponentModel::Container^ components;
		System::Windows::Forms::Label^ lblTitulo;
		System::Windows::Forms::Label^ lblUsuario;
		System::Windows::Forms::Label^ lblRol;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblRol = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 30);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(250, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"MENU CATEDRATICO";
			// 
			// lblUsuario
			// 
			this->lblUsuario->AutoSize = true;
			this->lblUsuario->Location = System::Drawing::Point(32, 90);
			this->lblUsuario->Name = L"lblUsuario";
			this->lblUsuario->Size = System::Drawing::Size(63, 13);
			this->lblUsuario->TabIndex = 1;
			this->lblUsuario->Text = L"Bienvenido:";
			// 
			// lblRol
			// 
			this->lblRol->AutoSize = true;
			this->lblRol->Location = System::Drawing::Point(32, 120);
			this->lblRol->Name = L"lblRol";
			this->lblRol->Size = System::Drawing::Size(26, 13);
			this->lblRol->TabIndex = 2;
			this->lblRol->Text = L"Rol:";
			// 
			// MenuCatedratico
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(900, 500);
			this->Controls->Add(this->lblRol);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"MenuCatedratico";
			this->Text = L"Menu Catedratico";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	};
}