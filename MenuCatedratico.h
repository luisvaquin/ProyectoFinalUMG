#pragma once
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/CatedraticoDAO.h"
#include "../ProyectoFinalUMG/AsignacionDocenteDAO.h"
#include "../ProyectoFinalUMG/SeccionAsignadaDocente.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class MenuCatedratico : public System::Windows::Forms::Form
	{
	public:
		MenuCatedratico(Usuario usuario, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = gcnew String(usuario.correo.c_str());
			rolUsuario = gcnew String(usuario.rol.c_str());

			lblTitulo->Text = L"MENU CATEDRATICO";
			lblUsuario->Text = L"Bienvenido: " + correoUsuario;
			lblRol->Text = L"Rol: " + rolUsuario;

			cargarDatosCatedratico();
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
		dbConexion* db;
		String^ correoUsuario;
		String^ rolUsuario;
		int idCatedraticoActual = 0;

		System::ComponentModel::Container^ components;
		System::Windows::Forms::Label^ lblTitulo;
		System::Windows::Forms::Label^ lblUsuario;
		System::Windows::Forms::Label^ lblRol;
		System::Windows::Forms::Label^ lblNombre;
		System::Windows::Forms::Label^ lblApellido;
		System::Windows::Forms::Label^ lblCorreo;
		System::Windows::Forms::Label^ lblEspecialidad;
		System::Windows::Forms::DataGridView^ dgvSecciones;

		void cargarDatosCatedratico()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			CatedraticoDAO catedraticoDAO(*db);
			Catedratico catedratico;

			System::String^ correoSystem = correoUsuario;
			std::string correo = msclr::interop::marshal_as<std::string>(correoSystem);

			if (catedraticoDAO.obtenerPorCorreo(correo, catedratico)) {
				idCatedraticoActual = catedratico.idCatedratico;

				lblNombre->Text = L"Nombre: " + gcnew String(catedratico.nombre.c_str());
				lblApellido->Text = L"Apellido: " + gcnew String(catedratico.apellido.c_str());
				lblCorreo->Text = L"Correo: " + gcnew String(catedratico.correo.c_str());
				lblEspecialidad->Text = L"Especialidad: " + gcnew String(catedratico.especialidad.c_str());

				cargarSeccionesAsignadas();
			}
			else {
				MessageBox::Show("No se encontraron datos del catedratico.");
			}
		}

		void cargarSeccionesAsignadas()
		{
			if (db == nullptr || idCatedraticoActual == 0) {
				return;
			}

			AsignacionDocenteDAO asignacionDAO(*db);
			std::vector<SeccionAsignadaDocente> secciones =
				asignacionDAO.obtenerSeccionesPorCatedratico(idCatedraticoActual);

			dgvSecciones->Rows->Clear();

			for (size_t i = 0; i < secciones.size(); i++) {
				dgvSecciones->Rows->Add(
					gcnew String(secciones[i].nombreCurso.c_str()),
					gcnew String(secciones[i].codigoSeccion.c_str()),
					gcnew String(secciones[i].ciclo.c_str()),
					gcnew String(secciones[i].semestre.c_str()),
					gcnew String(secciones[i].estado.c_str())
				);
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblRol = (gcnew System::Windows::Forms::Label());
			this->lblNombre = (gcnew System::Windows::Forms::Label());
			this->lblApellido = (gcnew System::Windows::Forms::Label());
			this->lblCorreo = (gcnew System::Windows::Forms::Label());
			this->lblEspecialidad = (gcnew System::Windows::Forms::Label());
			this->dgvSecciones = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSecciones))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 30);
			this->lblTitulo->Text = L"MENU CATEDRATICO";
			// 
			// lblUsuario
			// 
			this->lblUsuario->AutoSize = true;
			this->lblUsuario->Location = System::Drawing::Point(32, 90);
			this->lblUsuario->Text = L"Bienvenido:";
			// 
			// lblRol
			// 
			this->lblRol->AutoSize = true;
			this->lblRol->Location = System::Drawing::Point(32, 120);
			this->lblRol->Text = L"Rol:";
			// 
			// lblNombre
			// 
			this->lblNombre->AutoSize = true;
			this->lblNombre->Location = System::Drawing::Point(32, 170);
			this->lblNombre->Text = L"Nombre:";
			// 
			// lblApellido
			// 
			this->lblApellido->AutoSize = true;
			this->lblApellido->Location = System::Drawing::Point(32, 200);
			this->lblApellido->Text = L"Apellido:";
			// 
			// lblCorreo
			// 
			this->lblCorreo->AutoSize = true;
			this->lblCorreo->Location = System::Drawing::Point(32, 230);
			this->lblCorreo->Text = L"Correo:";
			// 
			// lblEspecialidad
			// 
			this->lblEspecialidad->AutoSize = true;
			this->lblEspecialidad->Location = System::Drawing::Point(32, 260);
			this->lblEspecialidad->Text = L"Especialidad:";
			// 
			// dgvSecciones
			// 
			this->dgvSecciones->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvSecciones->Location = System::Drawing::Point(35, 320);
			this->dgvSecciones->Size = System::Drawing::Size(800, 140);
			this->dgvSecciones->Columns->Add(L"colCurso", L"Curso");
			this->dgvSecciones->Columns->Add(L"colSeccion", L"Seccion");
			this->dgvSecciones->Columns->Add(L"colCiclo", L"Ciclo");
			this->dgvSecciones->Columns->Add(L"colSemestre", L"Semestre");
			this->dgvSecciones->Columns->Add(L"colEstado", L"Estado");
			// 
			// MenuCatedratico
			// 
			this->ClientSize = System::Drawing::Size(900, 500);
			this->Controls->Add(this->dgvSecciones);
			this->Controls->Add(this->lblEspecialidad);
			this->Controls->Add(this->lblCorreo);
			this->Controls->Add(this->lblApellido);
			this->Controls->Add(this->lblNombre);
			this->Controls->Add(this->lblRol);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Text = L"Menu Catedratico";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSecciones))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	};
}