#pragma once
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/CatedraticoDAO.h"
#include "../ProyectoFinalUMG/AsignacionDocenteDAO.h"
#include "../ProyectoFinalUMG/GestionActividadView.h"
#include "../ProyectoFinalUMG/GestionNotaActividadView.h"
#include "../ProyectoFinalUMG/SeccionAsignadaDocente.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class MenuCatedraticoView : public System::Windows::Forms::Form
	{
	public:
		MenuCatedraticoView(Usuario usuario, dbConexion* conexion)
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
		~MenuCatedraticoView()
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
		System::Windows::Forms::Button^ btnGestionActividad;
		System::Windows::Forms::Button^ btnGestionNotas;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn1;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn2;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn3;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn4;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn5;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MenuCatedraticoView::typeid));
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblRol = (gcnew System::Windows::Forms::Label());
			this->lblNombre = (gcnew System::Windows::Forms::Label());
			this->lblApellido = (gcnew System::Windows::Forms::Label());
			this->lblCorreo = (gcnew System::Windows::Forms::Label());
			this->lblEspecialidad = (gcnew System::Windows::Forms::Label());
			this->dgvSecciones = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridViewTextBoxColumn1 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn2 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn3 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn4 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn5 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->btnGestionActividad = (gcnew System::Windows::Forms::Button());
			this->btnGestionNotas = (gcnew System::Windows::Forms::Button());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSecciones))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 30);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(255, 26);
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
			// lblNombre
			// 
			this->lblNombre->AutoSize = true;
			this->lblNombre->Location = System::Drawing::Point(32, 170);
			this->lblNombre->Name = L"lblNombre";
			this->lblNombre->Size = System::Drawing::Size(47, 13);
			this->lblNombre->TabIndex = 3;
			this->lblNombre->Text = L"Nombre:";
			// 
			// lblApellido
			// 
			this->lblApellido->AutoSize = true;
			this->lblApellido->Location = System::Drawing::Point(32, 200);
			this->lblApellido->Name = L"lblApellido";
			this->lblApellido->Size = System::Drawing::Size(47, 13);
			this->lblApellido->TabIndex = 4;
			this->lblApellido->Text = L"Apellido:";
			// 
			// lblCorreo
			// 
			this->lblCorreo->AutoSize = true;
			this->lblCorreo->Location = System::Drawing::Point(32, 230);
			this->lblCorreo->Name = L"lblCorreo";
			this->lblCorreo->Size = System::Drawing::Size(41, 13);
			this->lblCorreo->TabIndex = 5;
			this->lblCorreo->Text = L"Correo:";
			// 
			// lblEspecialidad
			// 
			this->lblEspecialidad->AutoSize = true;
			this->lblEspecialidad->Location = System::Drawing::Point(32, 260);
			this->lblEspecialidad->Name = L"lblEspecialidad";
			this->lblEspecialidad->Size = System::Drawing::Size(70, 13);
			this->lblEspecialidad->TabIndex = 6;
			this->lblEspecialidad->Text = L"Especialidad:";
			// 
			// dgvSecciones
			// 
			this->dgvSecciones->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvSecciones->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(5) {
				this->dataGridViewTextBoxColumn1,
					this->dataGridViewTextBoxColumn2, this->dataGridViewTextBoxColumn3, this->dataGridViewTextBoxColumn4, this->dataGridViewTextBoxColumn5
			});
			this->dgvSecciones->Location = System::Drawing::Point(35, 320);
			this->dgvSecciones->Name = L"dgvSecciones";
			this->dgvSecciones->Size = System::Drawing::Size(800, 140);
			this->dgvSecciones->TabIndex = 7;
			// 
			// dataGridViewTextBoxColumn1
			// 
			this->dataGridViewTextBoxColumn1->HeaderText = L"Curso";
			this->dataGridViewTextBoxColumn1->Name = L"dataGridViewTextBoxColumn1";
			// 
			// dataGridViewTextBoxColumn2
			// 
			this->dataGridViewTextBoxColumn2->HeaderText = L"Seccion";
			this->dataGridViewTextBoxColumn2->Name = L"dataGridViewTextBoxColumn2";
			// 
			// dataGridViewTextBoxColumn3
			// 
			this->dataGridViewTextBoxColumn3->HeaderText = L"Ciclo";
			this->dataGridViewTextBoxColumn3->Name = L"dataGridViewTextBoxColumn3";
			// 
			// dataGridViewTextBoxColumn4
			// 
			this->dataGridViewTextBoxColumn4->HeaderText = L"Semestre";
			this->dataGridViewTextBoxColumn4->Name = L"dataGridViewTextBoxColumn4";
			// 
			// dataGridViewTextBoxColumn5
			// 
			this->dataGridViewTextBoxColumn5->HeaderText = L"Estado";
			this->dataGridViewTextBoxColumn5->Name = L"dataGridViewTextBoxColumn5";
			// 
			// btnGestionActividad
			// 
			this->btnGestionActividad->Location = System::Drawing::Point(35, 280);
			this->btnGestionActividad->Name = L"btnGestionActividad";
			this->btnGestionActividad->Size = System::Drawing::Size(170, 28);
			this->btnGestionActividad->TabIndex = 8;
			this->btnGestionActividad->Text = L"Gestionar Actividades";
			this->btnGestionActividad->UseVisualStyleBackColor = true;
			this->btnGestionActividad->Click += gcnew System::EventHandler(this, &MenuCatedraticoView::btnGestionActividad_Click);
			// 
			// btnGestionNotas
			// 
			this->btnGestionNotas->Location = System::Drawing::Point(220, 280);
			this->btnGestionNotas->Name = L"btnGestionNotas";
			this->btnGestionNotas->Size = System::Drawing::Size(170, 28);
			this->btnGestionNotas->TabIndex = 9;
			this->btnGestionNotas->Text = L"Gestionar Notas";
			this->btnGestionNotas->UseVisualStyleBackColor = true;
			this->btnGestionNotas->Click += gcnew System::EventHandler(this, &MenuCatedraticoView::btnGestionNotas_Click);
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(377, 30);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(98, 93);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 10;
			this->pictureBox1->TabStop = false;
			// 
			// MenuCatedraticoView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(900, 500);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->btnGestionNotas);
			this->Controls->Add(this->btnGestionActividad);
			this->Controls->Add(this->dgvSecciones);
			this->Controls->Add(this->lblEspecialidad);
			this->Controls->Add(this->lblCorreo);
			this->Controls->Add(this->lblApellido);
			this->Controls->Add(this->lblNombre);
			this->Controls->Add(this->lblRol);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"MenuCatedraticoView";
			this->Text = L"Menu Catedratico";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSecciones))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void btnGestionActividad_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionActividadView^ vista =
			gcnew ProyectoFinalUMG::GestionActividadView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}
	private: System::Void btnGestionNotas_Click(System::Object^ sender, System::EventArgs^ e) {
		ProyectoFinalUMG::GestionNotaActividadView^ vista =
			gcnew ProyectoFinalUMG::GestionNotaActividadView(correoUsuario, rolUsuario, db);
		vista->ShowDialog();
	}
	};
}
