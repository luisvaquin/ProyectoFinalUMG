#pragma once
#include "../ProyectoFinalUMG/dbConexion.h"
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/UsuarioDAO.h"
#include "../ProyectoFinalUMG/Estudiante.h"
#include "../ProyectoFinalUMG/EstudianteDAO.h"
#include "../ProyectoFinalUMG/Catedratico.h"
#include "../ProyectoFinalUMG/CatedraticoDAO.h"
#include "../ProyectoFinalUMG/GestionFacultadView.h"
#include "../ProyectoFinalUMG/GestionCarreraView.h"
#include "../ProyectoFinalUMG/GestionCursoView.h"
#include "../ProyectoFinalUMG/GestionSeccionView.h"
#include "../ProyectoFinalUMG/GestionAsignacionDocenteView.h"
#include "../ProyectoFinalUMG/GestionAsignacionEstudianteView.h"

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
		System::Windows::Forms::ToolStripMenuItem^ itemAsignacionDocente;
		System::Windows::Forms::ToolStripMenuItem^ itemAsignacionEstudiante;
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
		System::Windows::Forms::Label^ lblResumenUsuarios;
		System::Windows::Forms::DataGridView^ dgvUsuarios;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colUsuarioId;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colUsuarioCorreo;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MenuAdminView::typeid));
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->menuGestion = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemFacultad = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemCarrera = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemCurso = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemSeccion = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemAsignacionDocente = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->itemAsignacionEstudiante = (gcnew System::Windows::Forms::ToolStripMenuItem());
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
			this->lblResumenUsuarios = (gcnew System::Windows::Forms::Label());
			this->dgvUsuarios = (gcnew System::Windows::Forms::DataGridView());
			this->colUsuarioId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUsuarioCorreo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUsuarioRol = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->menuStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsuarios))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) { this->menuGestion, this->itemSalir });
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(900, 24);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// menuGestion
			// 
			this->menuGestion->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(6) {
				this->itemFacultad,
					this->itemCarrera, this->itemCurso, this->itemSeccion, this->itemAsignacionDocente, this->itemAsignacionEstudiante
			});
			this->menuGestion->Name = L"menuGestion";
			this->menuGestion->Size = System::Drawing::Size(59, 20);
			this->menuGestion->Text = L"Gestion";
			// 
			// itemFacultad
			// 
			this->itemFacultad->Name = L"itemFacultad";
			this->itemFacultad->Size = System::Drawing::Size(191, 22);
			this->itemFacultad->Text = L"Gestion Facultad";
			this->itemFacultad->Click += gcnew System::EventHandler(this, &MenuAdminView::itemFacultad_Click);
			// 
			// itemCarrera
			// 
			this->itemCarrera->Name = L"itemCarrera";
			this->itemCarrera->Size = System::Drawing::Size(191, 22);
			this->itemCarrera->Text = L"Gestion Carrera";
			this->itemCarrera->Click += gcnew System::EventHandler(this, &MenuAdminView::itemCarrera_Click);
			// 
			// itemCurso
			// 
			this->itemCurso->Name = L"itemCurso";
			this->itemCurso->Size = System::Drawing::Size(191, 22);
			this->itemCurso->Text = L"Gestion Curso";
			this->itemCurso->Click += gcnew System::EventHandler(this, &MenuAdminView::itemCurso_Click);
			// 
			// itemSeccion
			// 
			this->itemSeccion->Name = L"itemSeccion";
			this->itemSeccion->Size = System::Drawing::Size(191, 22);
			this->itemSeccion->Text = L"Gestion Seccion";
			this->itemSeccion->Click += gcnew System::EventHandler(this, &MenuAdminView::itemSeccion_Click);
			// 
			// itemAsignacionDocente
			// 
			this->itemAsignacionDocente->Name = L"itemAsignacionDocente";
			this->itemAsignacionDocente->Size = System::Drawing::Size(191, 22);
			this->itemAsignacionDocente->Text = L"Asignacion Docente";
			this->itemAsignacionDocente->Click += gcnew System::EventHandler(this, &MenuAdminView::itemAsignacionDocente_Click);
			// 
			// itemAsignacionEstudiante
			// 
			this->itemAsignacionEstudiante->Name = L"itemAsignacionEstudiante";
			this->itemAsignacionEstudiante->Size = System::Drawing::Size(191, 22);
			this->itemAsignacionEstudiante->Text = L"Asignacion Estudiante";
			this->itemAsignacionEstudiante->Click += gcnew System::EventHandler(this, &MenuAdminView::itemAsignacionEstudiante_Click);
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
			this->lblTitulo->Size = System::Drawing::Size(296, 29);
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
			this->btnGuardarUsuario->Location = System::Drawing::Point(700, 177);
			this->btnGuardarUsuario->Name = L"btnGuardarUsuario";
			this->btnGuardarUsuario->Size = System::Drawing::Size(165, 32);
			this->btnGuardarUsuario->TabIndex = 10;
			this->btnGuardarUsuario->Text = L"Guardar Usuario";
			this->btnGuardarUsuario->UseVisualStyleBackColor = true;
			this->btnGuardarUsuario->Click += gcnew System::EventHandler(this, &MenuAdminView::btnGuardarUsuario_Click);
			// 
			// lblCarnetEstudiante
			// 
			this->lblCarnetEstudiante->AutoSize = true;
			this->lblCarnetEstudiante->Location = System::Drawing::Point(35, 460);
			this->lblCarnetEstudiante->Name = L"lblCarnetEstudiante";
			this->lblCarnetEstudiante->Size = System::Drawing::Size(41, 13);
			this->lblCarnetEstudiante->TabIndex = 11;
			this->lblCarnetEstudiante->Text = L"Carnet:";
			// 
			// lblIdUsuarioEstudiante
			// 
			this->lblIdUsuarioEstudiante->AutoSize = true;
			this->lblIdUsuarioEstudiante->Location = System::Drawing::Point(95, 460);
			this->lblIdUsuarioEstudiante->Name = L"lblIdUsuarioEstudiante";
			this->lblIdUsuarioEstudiante->Size = System::Drawing::Size(58, 13);
			this->lblIdUsuarioEstudiante->TabIndex = 12;
			this->lblIdUsuarioEstudiante->Text = L"Id Usuario:";
			// 
			// lblNombreEstudiante
			// 
			this->lblNombreEstudiante->AutoSize = true;
			this->lblNombreEstudiante->Location = System::Drawing::Point(166, 460);
			this->lblNombreEstudiante->Name = L"lblNombreEstudiante";
			this->lblNombreEstudiante->Size = System::Drawing::Size(47, 13);
			this->lblNombreEstudiante->TabIndex = 13;
			this->lblNombreEstudiante->Text = L"Nombre:";
			// 
			// lblApellidoEstudiante
			// 
			this->lblApellidoEstudiante->AutoSize = true;
			this->lblApellidoEstudiante->Location = System::Drawing::Point(298, 460);
			this->lblApellidoEstudiante->Name = L"lblApellidoEstudiante";
			this->lblApellidoEstudiante->Size = System::Drawing::Size(47, 13);
			this->lblApellidoEstudiante->TabIndex = 14;
			this->lblApellidoEstudiante->Text = L"Apellido:";
			// 
			// lblCorreoEstudiante
			// 
			this->lblCorreoEstudiante->AutoSize = true;
			this->lblCorreoEstudiante->Location = System::Drawing::Point(430, 460);
			this->lblCorreoEstudiante->Name = L"lblCorreoEstudiante";
			this->lblCorreoEstudiante->Size = System::Drawing::Size(41, 13);
			this->lblCorreoEstudiante->TabIndex = 15;
			this->lblCorreoEstudiante->Text = L"Correo:";
			// 
			// lblTelefonoEstudiante
			// 
			this->lblTelefonoEstudiante->AutoSize = true;
			this->lblTelefonoEstudiante->Location = System::Drawing::Point(608, 460);
			this->lblTelefonoEstudiante->Name = L"lblTelefonoEstudiante";
			this->lblTelefonoEstudiante->Size = System::Drawing::Size(52, 13);
			this->lblTelefonoEstudiante->TabIndex = 16;
			this->lblTelefonoEstudiante->Text = L"Telefono:";
			// 
			// txtCarnetEstudiante
			// 
			this->txtCarnetEstudiante->Location = System::Drawing::Point(35, 480);
			this->txtCarnetEstudiante->Name = L"txtCarnetEstudiante";
			this->txtCarnetEstudiante->Size = System::Drawing::Size(41, 20);
			this->txtCarnetEstudiante->TabIndex = 17;
			// 
			// txtIdUsuarioEstudiante
			// 
			this->txtIdUsuarioEstudiante->Location = System::Drawing::Point(98, 480);
			this->txtIdUsuarioEstudiante->Name = L"txtIdUsuarioEstudiante";
			this->txtIdUsuarioEstudiante->Size = System::Drawing::Size(37, 20);
			this->txtIdUsuarioEstudiante->TabIndex = 18;
			// 
			// txtNombreEstudiante
			// 
			this->txtNombreEstudiante->Location = System::Drawing::Point(169, 480);
			this->txtNombreEstudiante->Name = L"txtNombreEstudiante";
			this->txtNombreEstudiante->Size = System::Drawing::Size(115, 20);
			this->txtNombreEstudiante->TabIndex = 19;
			// 
			// txtApellidoEstudiante
			// 
			this->txtApellidoEstudiante->Location = System::Drawing::Point(301, 480);
			this->txtApellidoEstudiante->Name = L"txtApellidoEstudiante";
			this->txtApellidoEstudiante->Size = System::Drawing::Size(115, 20);
			this->txtApellidoEstudiante->TabIndex = 20;
			// 
			// txtCorreoEstudiante
			// 
			this->txtCorreoEstudiante->Location = System::Drawing::Point(433, 480);
			this->txtCorreoEstudiante->Name = L"txtCorreoEstudiante";
			this->txtCorreoEstudiante->Size = System::Drawing::Size(165, 20);
			this->txtCorreoEstudiante->TabIndex = 21;
			// 
			// txtTelefonoEstudiante
			// 
			this->txtTelefonoEstudiante->Location = System::Drawing::Point(610, 480);
			this->txtTelefonoEstudiante->Name = L"txtTelefonoEstudiante";
			this->txtTelefonoEstudiante->Size = System::Drawing::Size(108, 20);
			this->txtTelefonoEstudiante->TabIndex = 22;
			// 
			// btnGuardarEstudiante
			// 
			this->btnGuardarEstudiante->Location = System::Drawing::Point(738, 474);
			this->btnGuardarEstudiante->Name = L"btnGuardarEstudiante";
			this->btnGuardarEstudiante->Size = System::Drawing::Size(127, 30);
			this->btnGuardarEstudiante->TabIndex = 23;
			this->btnGuardarEstudiante->Text = L"Guardar Estudiante";
			this->btnGuardarEstudiante->UseVisualStyleBackColor = true;
			this->btnGuardarEstudiante->Click += gcnew System::EventHandler(this, &MenuAdminView::btnGuardarEstudiante_Click);
			// 
			// lblIdUsuarioCatedratico
			// 
			this->lblIdUsuarioCatedratico->AutoSize = true;
			this->lblIdUsuarioCatedratico->Location = System::Drawing::Point(35, 535);
			this->lblIdUsuarioCatedratico->Name = L"lblIdUsuarioCatedratico";
			this->lblIdUsuarioCatedratico->Size = System::Drawing::Size(80, 13);
			this->lblIdUsuarioCatedratico->TabIndex = 24;
			this->lblIdUsuarioCatedratico->Text = L"Id Usuario Cat.:";
			// 
			// lblNombreCatedratico
			// 
			this->lblNombreCatedratico->AutoSize = true;
			this->lblNombreCatedratico->Location = System::Drawing::Point(147, 535);
			this->lblNombreCatedratico->Name = L"lblNombreCatedratico";
			this->lblNombreCatedratico->Size = System::Drawing::Size(47, 13);
			this->lblNombreCatedratico->TabIndex = 25;
			this->lblNombreCatedratico->Text = L"Nombre:";
			// 
			// lblApellidoCatedratico
			// 
			this->lblApellidoCatedratico->AutoSize = true;
			this->lblApellidoCatedratico->Location = System::Drawing::Point(279, 535);
			this->lblApellidoCatedratico->Name = L"lblApellidoCatedratico";
			this->lblApellidoCatedratico->Size = System::Drawing::Size(47, 13);
			this->lblApellidoCatedratico->TabIndex = 26;
			this->lblApellidoCatedratico->Text = L"Apellido:";
			// 
			// lblCorreoCatedratico
			// 
			this->lblCorreoCatedratico->AutoSize = true;
			this->lblCorreoCatedratico->Location = System::Drawing::Point(407, 535);
			this->lblCorreoCatedratico->Name = L"lblCorreoCatedratico";
			this->lblCorreoCatedratico->Size = System::Drawing::Size(41, 13);
			this->lblCorreoCatedratico->TabIndex = 27;
			this->lblCorreoCatedratico->Text = L"Correo:";
			// 
			// lblEspecialidadCatedratico
			// 
			this->lblEspecialidadCatedratico->AutoSize = true;
			this->lblEspecialidadCatedratico->Location = System::Drawing::Point(587, 535);
			this->lblEspecialidadCatedratico->Name = L"lblEspecialidadCatedratico";
			this->lblEspecialidadCatedratico->Size = System::Drawing::Size(70, 13);
			this->lblEspecialidadCatedratico->TabIndex = 28;
			this->lblEspecialidadCatedratico->Text = L"Especialidad:";
			// 
			// txtIdUsuarioCatedratico
			// 
			this->txtIdUsuarioCatedratico->Location = System::Drawing::Point(35, 555);
			this->txtIdUsuarioCatedratico->Name = L"txtIdUsuarioCatedratico";
			this->txtIdUsuarioCatedratico->Size = System::Drawing::Size(100, 20);
			this->txtIdUsuarioCatedratico->TabIndex = 29;
			// 
			// txtNombreCatedratico
			// 
			this->txtNombreCatedratico->Location = System::Drawing::Point(150, 555);
			this->txtNombreCatedratico->Name = L"txtNombreCatedratico";
			this->txtNombreCatedratico->Size = System::Drawing::Size(115, 20);
			this->txtNombreCatedratico->TabIndex = 30;
			// 
			// txtApellidoCatedratico
			// 
			this->txtApellidoCatedratico->Location = System::Drawing::Point(282, 555);
			this->txtApellidoCatedratico->Name = L"txtApellidoCatedratico";
			this->txtApellidoCatedratico->Size = System::Drawing::Size(115, 20);
			this->txtApellidoCatedratico->TabIndex = 31;
			// 
			// txtCorreoCatedratico
			// 
			this->txtCorreoCatedratico->Location = System::Drawing::Point(406, 555);
			this->txtCorreoCatedratico->Name = L"txtCorreoCatedratico";
			this->txtCorreoCatedratico->Size = System::Drawing::Size(165, 20);
			this->txtCorreoCatedratico->TabIndex = 32;
			// 
			// txtEspecialidadCatedratico
			// 
			this->txtEspecialidadCatedratico->Location = System::Drawing::Point(590, 555);
			this->txtEspecialidadCatedratico->Name = L"txtEspecialidadCatedratico";
			this->txtEspecialidadCatedratico->Size = System::Drawing::Size(128, 20);
			this->txtEspecialidadCatedratico->TabIndex = 33;
			// 
			// btnGuardarCatedratico
			// 
			this->btnGuardarCatedratico->Location = System::Drawing::Point(738, 549);
			this->btnGuardarCatedratico->Name = L"btnGuardarCatedratico";
			this->btnGuardarCatedratico->Size = System::Drawing::Size(118, 30);
			this->btnGuardarCatedratico->TabIndex = 34;
			this->btnGuardarCatedratico->Text = L"Guardar Catedratico";
			this->btnGuardarCatedratico->UseVisualStyleBackColor = true;
			this->btnGuardarCatedratico->Click += gcnew System::EventHandler(this, &MenuAdminView::btnGuardarCatedratico_Click);
			// 
			// lblResumenUsuarios
			// 
			this->lblResumenUsuarios->AutoSize = true;
			this->lblResumenUsuarios->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Bold));
			this->lblResumenUsuarios->Location = System::Drawing::Point(35, 205);
			this->lblResumenUsuarios->Name = L"lblResumenUsuarios";
			this->lblResumenUsuarios->Size = System::Drawing::Size(235, 18);
			this->lblResumenUsuarios->TabIndex = 4;
			this->lblResumenUsuarios->Text = L"Resumen Usuarios Existentes";
			// 
			// dgvUsuarios
			// 
			this->dgvUsuarios->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvUsuarios->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
				this->colUsuarioId,
					this->colUsuarioCorreo, this->colUsuarioRol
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
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::Color::Transparent;
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(353, 72);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(118, 100);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 35;
			this->pictureBox1->TabStop = false;
			// 
			// MenuAdminView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(900, 596);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->btnGuardarCatedratico);
			this->Controls->Add(this->txtEspecialidadCatedratico);
			this->Controls->Add(this->txtCorreoCatedratico);
			this->Controls->Add(this->txtApellidoCatedratico);
			this->Controls->Add(this->txtNombreCatedratico);
			this->Controls->Add(this->txtIdUsuarioCatedratico);
			this->Controls->Add(this->lblEspecialidadCatedratico);
			this->Controls->Add(this->lblCorreoCatedratico);
			this->Controls->Add(this->lblApellidoCatedratico);
			this->Controls->Add(this->lblNombreCatedratico);
			this->Controls->Add(this->lblIdUsuarioCatedratico);
			this->Controls->Add(this->btnGuardarEstudiante);
			this->Controls->Add(this->txtTelefonoEstudiante);
			this->Controls->Add(this->txtCorreoEstudiante);
			this->Controls->Add(this->txtApellidoEstudiante);
			this->Controls->Add(this->txtNombreEstudiante);
			this->Controls->Add(this->txtIdUsuarioEstudiante);
			this->Controls->Add(this->txtCarnetEstudiante);
			this->Controls->Add(this->lblTelefonoEstudiante);
			this->Controls->Add(this->lblCorreoEstudiante);
			this->Controls->Add(this->lblApellidoEstudiante);
			this->Controls->Add(this->lblNombreEstudiante);
			this->Controls->Add(this->lblIdUsuarioEstudiante);
			this->Controls->Add(this->lblCarnetEstudiante);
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
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"MenuAdminView";
			this->Text = L"Menu Admin";
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvUsuarios))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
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

	private: System::Void itemAsignacionDocente_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionAsignacionDocenteView^ vista = gcnew ProyectoFinalUMG::GestionAsignacionDocenteView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}

	private: System::Void itemAsignacionEstudiante_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionAsignacionEstudianteView^ vista = gcnew ProyectoFinalUMG::GestionAsignacionEstudianteView(correoUsuario, rolUsuario, db);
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
				MessageBox::Show("No se pudo guardar el estudiante.");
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
				MessageBox::Show("No se pudo guardar el catedratico.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("El Id Usuario del catedratico debe ser un numero valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar catedratico: " + ex->Message);
		}
	}

	private: System::Void itemSalir_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
