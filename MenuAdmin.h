#pragma once
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/UsuarioDAO.h"
#include "../ProyectoFinalUMG/Estudiante.h"
#include "../ProyectoFinalUMG/EstudianteDAO.h"
#include "../ProyectoFinalUMG/Catedratico.h"
#include "../ProyectoFinalUMG/CatedraticoDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class MenuAdmin : public System::Windows::Forms::Form
	{
	public:
		MenuAdmin(Usuario usuario, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = gcnew String(usuario.correo.c_str());
			rolUsuario = gcnew String(usuario.rol.c_str());

			lblTitulo->Text = L"MENU ADMIN";
			lblUsuario->Text = L"Bienvenido: " + correoUsuario;
			lblRol->Text = L"Rol: " + rolUsuario;

			cmbRol->Items->Add("ADMIN");
			cmbRol->Items->Add("ESTUDIANTE");
			cmbRol->Items->Add("CATEDRATICO");
			cmbRol->SelectedIndex = -1;

			cargarUsuarios();
		}

	protected:
		~MenuAdmin()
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
		System::Windows::Forms::Label^ lblRol;
		System::Windows::Forms::DataGridView^ dgvUsuarios;

		System::Windows::Forms::Label^ lblNuevoCorreo;
		System::Windows::Forms::Label^ lblNuevoPassword;
		System::Windows::Forms::Label^ lblNuevoRol;
		System::Windows::Forms::TextBox^ txtNuevoCorreo;
		System::Windows::Forms::TextBox^ txtNuevoPassword;
		System::Windows::Forms::ComboBox^ cmbRol;
		System::Windows::Forms::Button^ btnGuardarUsuario;

		System::Windows::Forms::Label^ lblCarnetEstudiante;
		System::Windows::Forms::Label^ lblIdUsuarioEstudiante;
		System::Windows::Forms::Label^ lblNombreEstudiante;
		System::Windows::Forms::Label^ lblApellidoEstudiante;
		System::Windows::Forms::Label^ lblCorreoEstudiante;
		System::Windows::Forms::Label^ lblTelefonoEstudiante;

		System::Windows::Forms::TextBox^ txtCarnetEstudiante;
		System::Windows::Forms::TextBox^ txtIdUsuarioEstudiante;
		System::Windows::Forms::TextBox^ txtNombreEstudiante;
		System::Windows::Forms::TextBox^ txtApellidoEstudiante;
		System::Windows::Forms::TextBox^ txtCorreoEstudiante;
		System::Windows::Forms::TextBox^ txtTelefonoEstudiante;
		System::Windows::Forms::Button^ btnGuardarEstudiante;

		System::Windows::Forms::Label^ lblIdUsuarioCatedratico;
		System::Windows::Forms::Label^ lblNombreCatedratico;
		System::Windows::Forms::Label^ lblApellidoCatedratico;
		System::Windows::Forms::Label^ lblCorreoCatedratico;
		System::Windows::Forms::Label^ lblEspecialidadCatedratico;

		System::Windows::Forms::TextBox^ txtIdUsuarioCatedratico;
		System::Windows::Forms::TextBox^ txtNombreCatedratico;
		System::Windows::Forms::TextBox^ txtApellidoCatedratico;
		System::Windows::Forms::TextBox^ txtCorreoCatedratico;
		System::Windows::Forms::TextBox^ txtEspecialidadCatedratico;
		System::Windows::Forms::Button^ btnGuardarCatedratico;

		void cargarUsuarios()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			UsuarioDAO usuarioDAO(*db);
			std::vector<Usuario> usuarios = usuarioDAO.obtenerTodos();

			dgvUsuarios->Rows->Clear();

			for (size_t i = 0; i < usuarios.size(); i++) {
				dgvUsuarios->Rows->Add(
					usuarios[i].idUsuario.ToString(),
					gcnew String(usuarios[i].correo.c_str()),
					gcnew String(usuarios[i].rol.c_str())
				);
			}
		}

		void limpiarFormularioUsuario()
		{
			txtNuevoCorreo->Text = "";
			txtNuevoPassword->Text = "";
			cmbRol->SelectedIndex = -1;
		}

		void limpiarFormularioEstudiante()
		{
			txtCarnetEstudiante->Text = "";
			txtIdUsuarioEstudiante->Text = "";
			txtNombreEstudiante->Text = "";
			txtApellidoEstudiante->Text = "";
			txtCorreoEstudiante->Text = "";
			txtTelefonoEstudiante->Text = "";
		}

		void limpiarFormularioCatedratico()
		{
			txtIdUsuarioCatedratico->Text = "";
			txtNombreCatedratico->Text = "";
			txtApellidoCatedratico->Text = "";
			txtCorreoCatedratico->Text = "";
			txtEspecialidadCatedratico->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblRol = (gcnew System::Windows::Forms::Label());
			this->dgvUsuarios = (gcnew System::Windows::Forms::DataGridView());

			this->lblNuevoCorreo = (gcnew System::Windows::Forms::Label());
			this->lblNuevoPassword = (gcnew System::Windows::Forms::Label());
			this->lblNuevoRol = (gcnew System::Windows::Forms::Label());
			this->txtNuevoCorreo = (gcnew System::Windows::Forms::TextBox());
			this->txtNuevoPassword = (gcnew System::Windows::Forms::TextBox());
			this->cmbRol = (gcnew System::Windows::Forms::ComboBox());
			this->btnGuardarUsuario = (gcnew System::Windows::Forms::Button());

			this->lblCarnetEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblIdUsuarioEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblNombreEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblApellidoEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblCorreoEstudiante = (gcnew System::Windows::Forms::Label());
			this->lblTelefonoEstudiante = (gcnew System::Windows::Forms::Label());

			this->txtCarnetEstudiante = (gcnew System::Windows::Forms::TextBox());
			this->txtIdUsuarioEstudiante = (gcnew System::Windows::Forms::TextBox());
			this->txtNombreEstudiante = (gcnew System::Windows::Forms::TextBox());
			this->txtApellidoEstudiante = (gcnew System::Windows::Forms::TextBox());
			this->txtCorreoEstudiante = (gcnew System::Windows::Forms::TextBox());
			this->txtTelefonoEstudiante = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarEstudiante = (gcnew System::Windows::Forms::Button());

			this->lblIdUsuarioCatedratico = (gcnew System::Windows::Forms::Label());
			this->lblNombreCatedratico = (gcnew System::Windows::Forms::Label());
			this->lblApellidoCatedratico = (gcnew System::Windows::Forms::Label());
			this->lblCorreoCatedratico = (gcnew System::Windows::Forms::Label());
			this->lblEspecialidadCatedratico = (gcnew System::Windows::Forms::Label());

			this->txtIdUsuarioCatedratico = (gcnew System::Windows::Forms::TextBox());
			this->txtNombreCatedratico = (gcnew System::Windows::Forms::TextBox());
			this->txtApellidoCatedratico = (gcnew System::Windows::Forms::TextBox());
			this->txtCorreoCatedratico = (gcnew System::Windows::Forms::TextBox());
			this->txtEspecialidadCatedratico = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarCatedratico = (gcnew System::Windows::Forms::Button());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsuarios))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 20);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(175, 26);
			this->lblTitulo->Text = L"MENU ADMIN";
			// 
			// lblUsuario
			// 
			this->lblUsuario->AutoSize = true;
			this->lblUsuario->Location = System::Drawing::Point(32, 70);
			this->lblUsuario->Name = L"lblUsuario";
			this->lblUsuario->Size = System::Drawing::Size(63, 13);
			this->lblUsuario->Text = L"Bienvenido:";
			// 
			// lblRol
			// 
			this->lblRol->AutoSize = true;
			this->lblRol->Location = System::Drawing::Point(32, 95);
			this->lblRol->Name = L"lblRol";
			this->lblRol->Size = System::Drawing::Size(26, 13);
			this->lblRol->Text = L"Rol:";
			// 
			// dgvUsuarios
			// 
			this->dgvUsuarios->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvUsuarios->Location = System::Drawing::Point(35, 130);
			this->dgvUsuarios->Name = L"dgvUsuarios";
			this->dgvUsuarios->Size = System::Drawing::Size(600, 220);
			this->dgvUsuarios->Columns->Add(L"colId", L"ID");
			this->dgvUsuarios->Columns->Add(L"colCorreo", L"Correo");
			this->dgvUsuarios->Columns->Add(L"colRol", L"Rol");
			// 
			// lblNuevoCorreo
			// 
			this->lblNuevoCorreo->AutoSize = true;
			this->lblNuevoCorreo->Location = System::Drawing::Point(680, 130);
			this->lblNuevoCorreo->Text = L"Correo:";
			// 
			// txtNuevoCorreo
			// 
			this->txtNuevoCorreo->Location = System::Drawing::Point(680, 150);
			this->txtNuevoCorreo->Size = System::Drawing::Size(220, 20);
			// 
			// lblNuevoPassword
			// 
			this->lblNuevoPassword->AutoSize = true;
			this->lblNuevoPassword->Location = System::Drawing::Point(680, 185);
			this->lblNuevoPassword->Text = L"Password:";
			// 
			// txtNuevoPassword
			// 
			this->txtNuevoPassword->Location = System::Drawing::Point(680, 205);
			this->txtNuevoPassword->Size = System::Drawing::Size(220, 20);
			// 
			// lblNuevoRol
			// 
			this->lblNuevoRol->AutoSize = true;
			this->lblNuevoRol->Location = System::Drawing::Point(680, 240);
			this->lblNuevoRol->Text = L"Rol:";
			// 
			// cmbRol
			// 
			this->cmbRol->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbRol->Location = System::Drawing::Point(680, 260);
			this->cmbRol->Size = System::Drawing::Size(220, 21);
			// 
			// btnGuardarUsuario
			// 
			this->btnGuardarUsuario->Location = System::Drawing::Point(680, 300);
			this->btnGuardarUsuario->Size = System::Drawing::Size(140, 30);
			this->btnGuardarUsuario->Text = L"Guardar Usuario";
			this->btnGuardarUsuario->UseVisualStyleBackColor = true;
			this->btnGuardarUsuario->Click += gcnew System::EventHandler(this, &MenuAdmin::btnGuardarUsuario_Click);
			// 
			// lblCarnetEstudiante
			// 
			this->lblCarnetEstudiante->AutoSize = true;
			this->lblCarnetEstudiante->Location = System::Drawing::Point(35, 380);
			this->lblCarnetEstudiante->Text = L"Carnet:";
			// 
			// txtCarnetEstudiante
			// 
			this->txtCarnetEstudiante->Location = System::Drawing::Point(35, 400);
			this->txtCarnetEstudiante->Size = System::Drawing::Size(120, 20);
			// 
			// lblIdUsuarioEstudiante
			// 
			this->lblIdUsuarioEstudiante->AutoSize = true;
			this->lblIdUsuarioEstudiante->Location = System::Drawing::Point(170, 380);
			this->lblIdUsuarioEstudiante->Text = L"Id Usuario:";
			// 
			// txtIdUsuarioEstudiante
			// 
			this->txtIdUsuarioEstudiante->Location = System::Drawing::Point(170, 400);
			this->txtIdUsuarioEstudiante->Size = System::Drawing::Size(80, 20);
			// 
			// lblNombreEstudiante
			// 
			this->lblNombreEstudiante->AutoSize = true;
			this->lblNombreEstudiante->Location = System::Drawing::Point(265, 380);
			this->lblNombreEstudiante->Text = L"Nombre:";
			// 
			// txtNombreEstudiante
			// 
			this->txtNombreEstudiante->Location = System::Drawing::Point(265, 400);
			this->txtNombreEstudiante->Size = System::Drawing::Size(120, 20);
			// 
			// lblApellidoEstudiante
			// 
			this->lblApellidoEstudiante->AutoSize = true;
			this->lblApellidoEstudiante->Location = System::Drawing::Point(400, 380);
			this->lblApellidoEstudiante->Text = L"Apellido:";
			// 
			// txtApellidoEstudiante
			// 
			this->txtApellidoEstudiante->Location = System::Drawing::Point(400, 400);
			this->txtApellidoEstudiante->Size = System::Drawing::Size(120, 20);
			// 
			// lblCorreoEstudiante
			// 
			this->lblCorreoEstudiante->AutoSize = true;
			this->lblCorreoEstudiante->Location = System::Drawing::Point(535, 380);
			this->lblCorreoEstudiante->Text = L"Correo:";
			// 
			// txtCorreoEstudiante
			// 
			this->txtCorreoEstudiante->Location = System::Drawing::Point(535, 400);
			this->txtCorreoEstudiante->Size = System::Drawing::Size(150, 20);
			// 
			// lblTelefonoEstudiante
			// 
			this->lblTelefonoEstudiante->AutoSize = true;
			this->lblTelefonoEstudiante->Location = System::Drawing::Point(700, 380);
			this->lblTelefonoEstudiante->Text = L"Telefono:";
			// 
			// txtTelefonoEstudiante
			// 
			this->txtTelefonoEstudiante->Location = System::Drawing::Point(700, 400);
			this->txtTelefonoEstudiante->Size = System::Drawing::Size(120, 20);
			// 
			// btnGuardarEstudiante
			// 
			this->btnGuardarEstudiante->Location = System::Drawing::Point(35, 440);
			this->btnGuardarEstudiante->Size = System::Drawing::Size(150, 30);
			this->btnGuardarEstudiante->Text = L"Guardar Estudiante";
			this->btnGuardarEstudiante->UseVisualStyleBackColor = true;
			this->btnGuardarEstudiante->Click += gcnew System::EventHandler(this, &MenuAdmin::btnGuardarEstudiante_Click);
			// 
			// lblIdUsuarioCatedratico
			// 
			this->lblIdUsuarioCatedratico->AutoSize = true;
			this->lblIdUsuarioCatedratico->Location = System::Drawing::Point(35, 480);
			this->lblIdUsuarioCatedratico->Text = L"Id Usuario Cat.:";
			// 
			// txtIdUsuarioCatedratico
			// 
			this->txtIdUsuarioCatedratico->Location = System::Drawing::Point(35, 500);
			this->txtIdUsuarioCatedratico->Size = System::Drawing::Size(100, 20);
			// 
			// lblNombreCatedratico
			// 
			this->lblNombreCatedratico->AutoSize = true;
			this->lblNombreCatedratico->Location = System::Drawing::Point(150, 480);
			this->lblNombreCatedratico->Text = L"Nombre:";
			// 
			// txtNombreCatedratico
			// 
			this->txtNombreCatedratico->Location = System::Drawing::Point(150, 500);
			this->txtNombreCatedratico->Size = System::Drawing::Size(120, 20);
			// 
			// lblApellidoCatedratico
			// 
			this->lblApellidoCatedratico->AutoSize = true;
			this->lblApellidoCatedratico->Location = System::Drawing::Point(285, 480);
			this->lblApellidoCatedratico->Text = L"Apellido:";
			// 
			// txtApellidoCatedratico
			// 
			this->txtApellidoCatedratico->Location = System::Drawing::Point(285, 500);
			this->txtApellidoCatedratico->Size = System::Drawing::Size(120, 20);
			// 
			// lblCorreoCatedratico
			// 
			this->lblCorreoCatedratico->AutoSize = true;
			this->lblCorreoCatedratico->Location = System::Drawing::Point(420, 480);
			this->lblCorreoCatedratico->Text = L"Correo:";
			// 
			// txtCorreoCatedratico
			// 
			this->txtCorreoCatedratico->Location = System::Drawing::Point(420, 500);
			this->txtCorreoCatedratico->Size = System::Drawing::Size(150, 20);
			// 
			// lblEspecialidadCatedratico
			// 
			this->lblEspecialidadCatedratico->AutoSize = true;
			this->lblEspecialidadCatedratico->Location = System::Drawing::Point(585, 480);
			this->lblEspecialidadCatedratico->Text = L"Especialidad:";
			// 
			// txtEspecialidadCatedratico
			// 
			this->txtEspecialidadCatedratico->Location = System::Drawing::Point(585, 500);
			this->txtEspecialidadCatedratico->Size = System::Drawing::Size(150, 20);
			// 
			// btnGuardarCatedratico
			// 
			this->btnGuardarCatedratico->Location = System::Drawing::Point(750, 495);
			this->btnGuardarCatedratico->Size = System::Drawing::Size(150, 30);
			this->btnGuardarCatedratico->Text = L"Guardar Catedratico";
			this->btnGuardarCatedratico->UseVisualStyleBackColor = true;
			this->btnGuardarCatedratico->Click += gcnew System::EventHandler(this, &MenuAdmin::btnGuardarCatedratico_Click);
			// 
			// MenuAdmin
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(980, 560);
			this->Controls->Add(this->btnGuardarCatedratico);
			this->Controls->Add(this->txtEspecialidadCatedratico);
			this->Controls->Add(this->lblEspecialidadCatedratico);
			this->Controls->Add(this->txtCorreoCatedratico);
			this->Controls->Add(this->lblCorreoCatedratico);
			this->Controls->Add(this->txtApellidoCatedratico);
			this->Controls->Add(this->lblApellidoCatedratico);
			this->Controls->Add(this->txtNombreCatedratico);
			this->Controls->Add(this->lblNombreCatedratico);
			this->Controls->Add(this->txtIdUsuarioCatedratico);
			this->Controls->Add(this->lblIdUsuarioCatedratico);
			this->Controls->Add(this->btnGuardarEstudiante);
			this->Controls->Add(this->txtTelefonoEstudiante);
			this->Controls->Add(this->lblTelefonoEstudiante);
			this->Controls->Add(this->txtCorreoEstudiante);
			this->Controls->Add(this->lblCorreoEstudiante);
			this->Controls->Add(this->txtApellidoEstudiante);
			this->Controls->Add(this->lblApellidoEstudiante);
			this->Controls->Add(this->txtNombreEstudiante);
			this->Controls->Add(this->lblNombreEstudiante);
			this->Controls->Add(this->txtIdUsuarioEstudiante);
			this->Controls->Add(this->lblIdUsuarioEstudiante);
			this->Controls->Add(this->txtCarnetEstudiante);
			this->Controls->Add(this->lblCarnetEstudiante);
			this->Controls->Add(this->btnGuardarUsuario);
			this->Controls->Add(this->cmbRol);
			this->Controls->Add(this->txtNuevoPassword);
			this->Controls->Add(this->txtNuevoCorreo);
			this->Controls->Add(this->lblNuevoRol);
			this->Controls->Add(this->lblNuevoPassword);
			this->Controls->Add(this->lblNuevoCorreo);
			this->Controls->Add(this->dgvUsuarios);
			this->Controls->Add(this->lblRol);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"MenuAdmin";
			this->Text = L"Menu Admin";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsuarios))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void btnGuardarUsuario_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtNuevoCorreo->Text) ||
			String::IsNullOrWhiteSpace(txtNuevoPassword->Text) ||
			cmbRol->SelectedIndex == -1) {
			MessageBox::Show("Completa todos los campos del usuario.");
			return;
		}

		Usuario nuevoUsuario;
		nuevoUsuario.correo = msclr::interop::marshal_as<std::string>(txtNuevoCorreo->Text);
		nuevoUsuario.password = msclr::interop::marshal_as<std::string>(txtNuevoPassword->Text);
		nuevoUsuario.rol = msclr::interop::marshal_as<std::string>(cmbRol->SelectedItem->ToString());

		UsuarioDAO usuarioDAO(*db);

		if (usuarioDAO.insertar(nuevoUsuario)) {
			MessageBox::Show("Usuario guardado correctamente.");
			cargarUsuarios();
			limpiarFormularioUsuario();
		}
		else {
			MessageBox::Show("No se pudo guardar el usuario.");
		}
	}

	private: System::Void btnGuardarEstudiante_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtCarnetEstudiante->Text) ||
			String::IsNullOrWhiteSpace(txtIdUsuarioEstudiante->Text) ||
			String::IsNullOrWhiteSpace(txtNombreEstudiante->Text) ||
			String::IsNullOrWhiteSpace(txtApellidoEstudiante->Text) ||
			String::IsNullOrWhiteSpace(txtCorreoEstudiante->Text)) {
			MessageBox::Show("Completa los campos obligatorios del estudiante.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible para guardar el estudiante.");
			return;
		}

		try {
			Estudiante nuevoEstudiante;
			nuevoEstudiante.carnet = msclr::interop::marshal_as<std::string>(txtCarnetEstudiante->Text);
			nuevoEstudiante.idUsuario = Int32::Parse(txtIdUsuarioEstudiante->Text);
			nuevoEstudiante.nombre = msclr::interop::marshal_as<std::string>(txtNombreEstudiante->Text);
			nuevoEstudiante.apellido = msclr::interop::marshal_as<std::string>(txtApellidoEstudiante->Text);
			nuevoEstudiante.correo = msclr::interop::marshal_as<std::string>(txtCorreoEstudiante->Text);
			nuevoEstudiante.telefono = msclr::interop::marshal_as<std::string>(txtTelefonoEstudiante->Text);

			EstudianteDAO estudianteDAO(*db);

			if (estudianteDAO.insertar(nuevoEstudiante)) {
				MessageBox::Show("Estudiante guardado correctamente.");
				limpiarFormularioEstudiante();
			}
			else {
				MessageBox::Show("No se pudo guardar el estudiante. Revisa la salida de consola para ver el error de MySQL.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("El Id Usuario debe ser un numero valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar estudiante: " + ex->Message);
		}
	}

	private: System::Void btnGuardarCatedratico_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtIdUsuarioCatedratico->Text) ||
			String::IsNullOrWhiteSpace(txtNombreCatedratico->Text) ||
			String::IsNullOrWhiteSpace(txtApellidoCatedratico->Text) ||
			String::IsNullOrWhiteSpace(txtCorreoCatedratico->Text)) {
			MessageBox::Show("Completa los campos obligatorios del catedratico.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible para guardar el catedratico.");
			return;
		}

		try {
			Catedratico nuevoCatedratico;
			nuevoCatedratico.idUsuario = Int32::Parse(txtIdUsuarioCatedratico->Text);
			nuevoCatedratico.nombre = msclr::interop::marshal_as<std::string>(txtNombreCatedratico->Text);
			nuevoCatedratico.apellido = msclr::interop::marshal_as<std::string>(txtApellidoCatedratico->Text);
			nuevoCatedratico.correo = msclr::interop::marshal_as<std::string>(txtCorreoCatedratico->Text);
			nuevoCatedratico.especialidad = msclr::interop::marshal_as<std::string>(txtEspecialidadCatedratico->Text);

			CatedraticoDAO catedraticoDAO(*db);

			if (catedraticoDAO.insertar(nuevoCatedratico)) {
				MessageBox::Show("Catedratico guardado correctamente.");
				limpiarFormularioCatedratico();
			}
			else {
				MessageBox::Show("No se pudo guardar el catedratico. Revisa la salida de consola.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("El Id Usuario del catedratico debe ser un numero valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar catedratico: " + ex->Message);
		}
	}
	};
}