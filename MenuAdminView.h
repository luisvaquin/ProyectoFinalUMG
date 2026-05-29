#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/UsuarioDAO.h"
#include "../ProyectoFinalUMG/GestionFacultadView.h"
#include "../ProyectoFinalUMG/GestionCarreraView.h"
#include "../ProyectoFinalUMG/GestionCursoView.h"
#include "../ProyectoFinalUMG/GestionSeccionView.h"

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class MenuAdminView : public System::Windows::Forms::Form
	{
	public:
		MenuAdminView(Usuario usuario, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = gcnew String(usuario.correo.c_str());
			rolUsuario = gcnew String(usuario.rol.c_str());

			lblTitulo->Text = L"Panel de Administracion";
			lblUsuario->Text = L"Bienvenido: " + correoUsuario;
			lblRol->Text = L"Rol: " + rolUsuario;

			cargarUsuarios();
		}

	protected:
		~MenuAdminView()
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

		System::Windows::Forms::MenuStrip^ menuStrip1;
		System::Windows::Forms::ToolStripMenuItem^ menuGestion;
		System::Windows::Forms::ToolStripMenuItem^ itemFacultad;
		System::Windows::Forms::ToolStripMenuItem^ itemCarrera;
		System::Windows::Forms::ToolStripMenuItem^ itemCurso;
		System::Windows::Forms::ToolStripMenuItem^ itemSeccion;
		System::Windows::Forms::ToolStripMenuItem^ itemSalir;

		System::Windows::Forms::Label^ lblTitulo;
		System::Windows::Forms::Label^ lblUsuario;
		System::Windows::Forms::Label^ lblRol;
		System::Windows::Forms::Label^ lblNuevoCorreo;
		System::Windows::Forms::Label^ lblNuevoPassword;
		System::Windows::Forms::Label^ lblNuevoRol;
		System::Windows::Forms::TextBox^ txtNuevoCorreo;
		System::Windows::Forms::TextBox^ txtNuevoPassword;
		System::Windows::Forms::ComboBox^ cmbRol;
		System::Windows::Forms::Button^ btnGuardarUsuario;
		System::Windows::Forms::Label^ lblResumenUsuarios;
		System::Windows::Forms::DataGridView^ dgvUsuarios;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colUsuarioId;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colUsuarioCorreo;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colUsuarioRol;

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

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->menuGestion = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemFacultad = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemCarrera = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemCurso = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemSeccion = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemSalir = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblRol = (gcnew System::Windows::Forms::Label());
			this->lblNuevoCorreo = (gcnew System::Windows::Forms::Label());
			this->lblNuevoPassword = (gcnew System::Windows::Forms::Label());
			this->lblNuevoRol = (gcnew System::Windows::Forms::Label());
			this->txtNuevoCorreo = (gcnew System::Windows::Forms::TextBox());
			this->txtNuevoPassword = (gcnew System::Windows::Forms::TextBox());
			this->cmbRol = (gcnew System::Windows::Forms::ComboBox());
			this->btnGuardarUsuario = (gcnew System::Windows::Forms::Button());
			this->lblResumenUsuarios = (gcnew System::Windows::Forms::Label());
			this->dgvUsuarios = (gcnew System::Windows::Forms::DataGridView());
			this->colUsuarioId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUsuarioCorreo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUsuarioRol = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsuarios))->BeginInit();
			this->menuStrip1->SuspendLayout();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^ >(2) {
				this->menuGestion,
					this->itemSalir
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(900, 24);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// menuGestion
			// 
			this->menuGestion->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^ >(4) {
				this->itemFacultad,
					this->itemCarrera,
					this->itemCurso,
					this->itemSeccion
			});
			this->menuGestion->Name = L"menuGestion";
			this->menuGestion->Size = System::Drawing::Size(59, 20);
			this->menuGestion->Text = L"Gestion";
			// 
			// itemFacultad
			// 
			this->itemFacultad->Name = L"itemFacultad";
			this->itemFacultad->Size = System::Drawing::Size(180, 22);
			this->itemFacultad->Text = L"Gestion Facultad";
			this->itemFacultad->Click += gcnew System::EventHandler(this, &MenuAdminView::itemFacultad_Click);
			// 
			// itemCarrera
			// 
			this->itemCarrera->Name = L"itemCarrera";
			this->itemCarrera->Size = System::Drawing::Size(180, 22);
			this->itemCarrera->Text = L"Gestion Carrera";
			this->itemCarrera->Click += gcnew System::EventHandler(this, &MenuAdminView::itemCarrera_Click);
			// 
			// itemCurso
			// 
			this->itemCurso->Name = L"itemCurso";
			this->itemCurso->Size = System::Drawing::Size(180, 22);
			this->itemCurso->Text = L"Gestion Curso";
			this->itemCurso->Click += gcnew System::EventHandler(this, &MenuAdminView::itemCurso_Click);
			// 
			// itemSeccion
			// 
			this->itemSeccion->Name = L"itemSeccion";
			this->itemSeccion->Size = System::Drawing::Size(180, 22);
			this->itemSeccion->Text = L"Gestion Seccion";
			this->itemSeccion->Click += gcnew System::EventHandler(this, &MenuAdminView::itemSeccion_Click);
			// 
			// itemSalir
			// 
			this->itemSalir->Name = L"itemSalir";
			this->itemSalir->Size = System::Drawing::Size(41, 20);
			this->itemSalir->Text = L"Salir";
			this->itemSalir->Click += gcnew System::EventHandler(this, &MenuAdminView::itemSalir_Click);
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 60);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(258, 29);
			this->lblTitulo->TabIndex = 1;
			this->lblTitulo->Text = L"Panel de Administracion";
			// 
			// lblUsuario
			// 
			this->lblUsuario->AutoSize = true;
			this->lblUsuario->Location = System::Drawing::Point(32, 120);
			this->lblUsuario->Name = L"lblUsuario";
			this->lblUsuario->Size = System::Drawing::Size(63, 13);
			this->lblUsuario->TabIndex = 2;
			this->lblUsuario->Text = L"Bienvenido:";
			// 
			// lblRol
			// 
			this->lblRol->AutoSize = true;
			this->lblRol->Location = System::Drawing::Point(32, 150);
			this->lblRol->Name = L"lblRol";
			this->lblRol->Size = System::Drawing::Size(26, 13);
			this->lblRol->TabIndex = 3;
			this->lblRol->Text = L"Rol:";
			// 
			// lblNuevoCorreo
			// 
			this->lblNuevoCorreo->AutoSize = true;
			this->lblNuevoCorreo->Location = System::Drawing::Point(530, 60);
			this->lblNuevoCorreo->Name = L"lblNuevoCorreo";
			this->lblNuevoCorreo->Size = System::Drawing::Size(41, 13);
			this->lblNuevoCorreo->TabIndex = 4;
			this->lblNuevoCorreo->Text = L"Correo:";
			// 
			// lblNuevoPassword
			// 
			this->lblNuevoPassword->AutoSize = true;
			this->lblNuevoPassword->Location = System::Drawing::Point(530, 100);
			this->lblNuevoPassword->Name = L"lblNuevoPassword";
			this->lblNuevoPassword->Size = System::Drawing::Size(56, 13);
			this->lblNuevoPassword->TabIndex = 5;
			this->lblNuevoPassword->Text = L"Password:";
			// 
			// lblNuevoRol
			// 
			this->lblNuevoRol->AutoSize = true;
			this->lblNuevoRol->Location = System::Drawing::Point(530, 140);
			this->lblNuevoRol->Name = L"lblNuevoRol";
			this->lblNuevoRol->Size = System::Drawing::Size(26, 13);
			this->lblNuevoRol->TabIndex = 6;
			this->lblNuevoRol->Text = L"Rol:";
			// 
			// txtNuevoCorreo
			// 
			this->txtNuevoCorreo->Location = System::Drawing::Point(610, 57);
			this->txtNuevoCorreo->Name = L"txtNuevoCorreo";
			this->txtNuevoCorreo->Size = System::Drawing::Size(255, 20);
			this->txtNuevoCorreo->TabIndex = 7;
			// 
			// txtNuevoPassword
			// 
			this->txtNuevoPassword->Location = System::Drawing::Point(610, 97);
			this->txtNuevoPassword->Name = L"txtNuevoPassword";
			this->txtNuevoPassword->Size = System::Drawing::Size(255, 20);
			this->txtNuevoPassword->TabIndex = 8;
			// 
			// cmbRol
			// 
			this->cmbRol->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbRol->FormattingEnabled = true;
			this->cmbRol->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"ADMIN", L"ESTUDIANTE", L"CATEDRATICO" });
			this->cmbRol->Location = System::Drawing::Point(610, 137);
			this->cmbRol->Name = L"cmbRol";
			this->cmbRol->Size = System::Drawing::Size(255, 21);
			this->cmbRol->TabIndex = 9;
			// 
			// btnGuardarUsuario
			// 
			this->btnGuardarUsuario->Location = System::Drawing::Point(610, 173);
			this->btnGuardarUsuario->Name = L"btnGuardarUsuario";
			this->btnGuardarUsuario->Size = System::Drawing::Size(165, 32);
			this->btnGuardarUsuario->TabIndex = 10;
			this->btnGuardarUsuario->Text = L"Guardar Usuario";
			this->btnGuardarUsuario->UseVisualStyleBackColor = true;
			this->btnGuardarUsuario->Click += gcnew System::EventHandler(this, &MenuAdminView::btnGuardarUsuario_Click);
			// 
			// lblResumenUsuarios
			// 
			this->lblResumenUsuarios->AutoSize = true;
			this->lblResumenUsuarios->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Bold));
			this->lblResumenUsuarios->Location = System::Drawing::Point(35, 205);
			this->lblResumenUsuarios->Name = L"lblResumenUsuarios";
			this->lblResumenUsuarios->Size = System::Drawing::Size(145, 18);
			this->lblResumenUsuarios->TabIndex = 4;
			this->lblResumenUsuarios->Text = L"Resumen Usuarios";
			// 
			// dgvUsuarios
			// 
			this->dgvUsuarios->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvUsuarios->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^ >(3) {
				this->colUsuarioId,
				this->colUsuarioCorreo,
				this->colUsuarioRol
			});
			this->dgvUsuarios->Location = System::Drawing::Point(35, 235);
			this->dgvUsuarios->Name = L"dgvUsuarios";
			this->dgvUsuarios->ReadOnly = true;
			this->dgvUsuarios->RowHeadersVisible = false;
			this->dgvUsuarios->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvUsuarios->Size = System::Drawing::Size(830, 215);
			this->dgvUsuarios->TabIndex = 5;
			// 
			// colUsuarioId
			// 
			this->colUsuarioId->HeaderText = L"ID";
			this->colUsuarioId->Name = L"colUsuarioId";
			this->colUsuarioId->ReadOnly = true;
			this->colUsuarioId->Width = 70;
			// 
			// colUsuarioCorreo
			// 
			this->colUsuarioCorreo->HeaderText = L"Correo";
			this->colUsuarioCorreo->Name = L"colUsuarioCorreo";
			this->colUsuarioCorreo->ReadOnly = true;
			this->colUsuarioCorreo->Width = 500;
			// 
			// colUsuarioRol
			// 
			this->colUsuarioRol->HeaderText = L"Rol";
			this->colUsuarioRol->Name = L"colUsuarioRol";
			this->colUsuarioRol->ReadOnly = true;
			this->colUsuarioRol->Width = 180;
			// 
			// MenuAdminView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(900, 490);
			this->Controls->Add(this->btnGuardarUsuario);
			this->Controls->Add(this->cmbRol);
			this->Controls->Add(this->txtNuevoPassword);
			this->Controls->Add(this->txtNuevoCorreo);
			this->Controls->Add(this->lblNuevoRol);
			this->Controls->Add(this->lblNuevoPassword);
			this->Controls->Add(this->lblNuevoCorreo);
			this->Controls->Add(this->dgvUsuarios);
			this->Controls->Add(this->lblResumenUsuarios);
			this->Controls->Add(this->lblRol);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Controls->Add(this->menuStrip1);
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"MenuAdminView";
			this->Text = L"Menu Admin";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsuarios))->EndInit();
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void itemFacultad_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionFacultadView^ vista = gcnew ProyectoFinalUMG::GestionFacultadView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}

	private: System::Void itemCarrera_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionCarreraView^ vista = gcnew ProyectoFinalUMG::GestionCarreraView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}

	private: System::Void itemCurso_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionCursoView^ vista = gcnew ProyectoFinalUMG::GestionCursoView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}

	private: System::Void itemSeccion_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionSeccionView^ vista = gcnew ProyectoFinalUMG::GestionSeccionView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}

	private: System::Void btnGuardarUsuario_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtNuevoCorreo->Text) ||
			String::IsNullOrWhiteSpace(txtNuevoPassword->Text) ||
			cmbRol->SelectedIndex == -1) {
			MessageBox::Show("Completa todos los campos del usuario.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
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

	private: System::Void itemSalir_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
