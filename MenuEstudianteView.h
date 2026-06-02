#pragma once
#include "../ProyectoFinalUMG/Usuario.h"
#include "../ProyectoFinalUMG/EstudianteDAO.h"
#include "../ProyectoFinalUMG/AsignacionEstudianteDAO.h"
#include "../ProyectoFinalUMG/NotaActividadDAO.h"
#include "../ProyectoFinalUMG/CursoAsignado.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	public ref class MenuEstudianteView : public System::Windows::Forms::Form
	{
	public:
		MenuEstudianteView(Usuario usuario, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = gcnew String(usuario.correo.c_str());
			rolUsuario = gcnew String(usuario.rol.c_str());

			lblTitulo->Text = L"MENU ESTUDIANTE";
			lblUsuario->Text = L"Bienvenido: " + correoUsuario;
			lblRol->Text = L"Rol: " + rolUsuario;

			cargarDatosEstudiante();
		}

	protected:
		~MenuEstudianteView()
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
		String^ carnetUsuario;

		System::ComponentModel::Container^ components;
		System::Windows::Forms::Label^ lblTitulo;
		System::Windows::Forms::Label^ lblUsuario;
		System::Windows::Forms::Label^ lblRol;
		System::Windows::Forms::Label^ lblNombre;
		System::Windows::Forms::Label^ lblApellido;
		System::Windows::Forms::Label^ lblCarnet;
		System::Windows::Forms::Label^ lblTelefono;
		System::Windows::Forms::Label^ lblActividadesPendientes;
		System::Windows::Forms::Label^ lblNotasActividad;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn1;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn2;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn3;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn4;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn5;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn6;
private: System::Windows::Forms::DataGridViewTextBoxColumn^ dataGridViewTextBoxColumn7;
	private: System::Windows::Forms::DataGridView^ dgvActividadesPendientes;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colCursoPendiente;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colSeccionPendiente;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colActividadPendiente;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colTipoPendiente;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colUnidadPendiente;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colFechaEntregaPendiente;
	private: System::Windows::Forms::DataGridView^ dgvNotasActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colCursoActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colSeccionActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colNombreActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colTipoActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colUnidadActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colNotaActividad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colObservacionActividad;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
		   System::Windows::Forms::DataGridView^ dgvCursos;

		void cargarDatosEstudiante()
		{
			if (db == nullptr) {
				MessageBox::Show("No hay conexion disponible.");
				return;
			}

			EstudianteDAO estudianteDAO(*db);
			Estudiante estudiante;

			System::String^ correoSystem = correoUsuario;
			std::string correo = msclr::interop::marshal_as<std::string>(correoSystem);

			if (estudianteDAO.obtenerPorCorreo(correo, estudiante)) {
				carnetUsuario = gcnew String(estudiante.carnet.c_str());

				lblNombre->Text = L"Nombre: " + gcnew String(estudiante.nombre.c_str());
				lblApellido->Text = L"Apellido: " + gcnew String(estudiante.apellido.c_str());
				lblCarnet->Text = L"Carnet: " + carnetUsuario;
				lblTelefono->Text = L"Telefono: " + gcnew String(estudiante.telefono.c_str());

				cargarCursosAsignados();
				cargarActividadesPendientes();
				cargarNotasActividad();
			}
			else {
				MessageBox::Show("No se encontraron datos del estudiante.");
			}
		}

		void cargarCursosAsignados()
		{
			if (db == nullptr || carnetUsuario == nullptr) {
				return;
			}

			AsignacionEstudianteDAO asignacionDAO(*db);
			System::String^ carnetSystem = carnetUsuario;
			std::string carnet = msclr::interop::marshal_as<std::string>(carnetSystem);

			std::vector<CursoAsignado> cursos = asignacionDAO.obtenerCursosPorCarnet(carnet);

			dgvCursos->Rows->Clear();

			for (size_t i = 0; i < cursos.size(); i++) {
				dgvCursos->Rows->Add(
					gcnew String(cursos[i].nombreCurso.c_str()),
					gcnew String(cursos[i].nombreCatedratico.c_str()),
					gcnew String(cursos[i].codigoSeccion.c_str()),
					gcnew String(cursos[i].ciclo.c_str()),
					gcnew String(cursos[i].semestre.c_str()),
					cursos[i].notaFinal.ToString("F2"),
					gcnew String(cursos[i].estado.c_str())
				);
			}
		}

		void cargarNotasActividad()
		{
			if (db == nullptr || carnetUsuario == nullptr) {
				return;
			}

			NotaActividadDAO notaDAO(*db);
			System::String^ carnetSystem = carnetUsuario;
			std::string carnet = msclr::interop::marshal_as<std::string>(carnetSystem);

			std::vector<DetalleNotaActividadEstudiante> notas = notaDAO.obtenerPorCarnet(carnet);

			dgvNotasActividad->Rows->Clear();

			for (size_t i = 0; i < notas.size(); i++) {
				dgvNotasActividad->Rows->Add(
					gcnew String(notas[i].nombreCurso.c_str()),
					gcnew String(notas[i].codigoSeccion.c_str()),
					gcnew String(notas[i].nombreActividad.c_str()),
					gcnew String(notas[i].tipoActividad.c_str()),
					gcnew String(notas[i].unidad.c_str()),
					notas[i].notaObtenida.ToString("F2"),
					gcnew String(notas[i].observacion.c_str())
				);
			}
		}

		void cargarActividadesPendientes()
		{
			if (db == nullptr || carnetUsuario == nullptr) {
				return;
			}

			NotaActividadDAO notaDAO(*db);
			System::String^ carnetSystem = carnetUsuario;
			std::string carnet = msclr::interop::marshal_as<std::string>(carnetSystem);

			std::vector<DetalleActividadPendienteEstudiante> pendientes = notaDAO.obtenerPendientesPorCarnet(carnet);

			dgvActividadesPendientes->Rows->Clear();

			for (size_t i = 0; i < pendientes.size(); i++) {
				dgvActividadesPendientes->Rows->Add(
					gcnew String(pendientes[i].nombreCurso.c_str()),
					gcnew String(pendientes[i].codigoSeccion.c_str()),
					gcnew String(pendientes[i].nombreActividad.c_str()),
					gcnew String(pendientes[i].tipoActividad.c_str()),
					gcnew String(pendientes[i].unidad.c_str()),
					gcnew String(pendientes[i].fechaEntrega.c_str())
				);
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MenuEstudianteView::typeid));
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblRol = (gcnew System::Windows::Forms::Label());
			this->lblNombre = (gcnew System::Windows::Forms::Label());
			this->lblApellido = (gcnew System::Windows::Forms::Label());
			this->lblCarnet = (gcnew System::Windows::Forms::Label());
			this->lblTelefono = (gcnew System::Windows::Forms::Label());
			this->lblActividadesPendientes = (gcnew System::Windows::Forms::Label());
			this->lblNotasActividad = (gcnew System::Windows::Forms::Label());
			this->dgvCursos = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridViewTextBoxColumn1 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn7 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn2 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn3 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn4 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn5 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dataGridViewTextBoxColumn6 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dgvActividadesPendientes = (gcnew System::Windows::Forms::DataGridView());
			this->colCursoPendiente = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colSeccionPendiente = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colActividadPendiente = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colTipoPendiente = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUnidadPendiente = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colFechaEntregaPendiente = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->dgvNotasActividad = (gcnew System::Windows::Forms::DataGridView());
			this->colCursoActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colSeccionActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNombreActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colTipoActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUnidadActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNotaActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colObservacionActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCursos))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvActividadesPendientes))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvNotasActividad))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 30);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(236, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"MENU ESTUDIANTE";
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
			// lblCarnet
			// 
			this->lblCarnet->AutoSize = true;
			this->lblCarnet->Location = System::Drawing::Point(32, 230);
			this->lblCarnet->Name = L"lblCarnet";
			this->lblCarnet->Size = System::Drawing::Size(41, 13);
			this->lblCarnet->TabIndex = 5;
			this->lblCarnet->Text = L"Carnet:";
			// 
			// lblTelefono
			// 
			this->lblTelefono->AutoSize = true;
			this->lblTelefono->Location = System::Drawing::Point(32, 260);
			this->lblTelefono->Name = L"lblTelefono";
			this->lblTelefono->Size = System::Drawing::Size(52, 13);
			this->lblTelefono->TabIndex = 6;
			this->lblTelefono->Text = L"Telefono:";
			// 
			// lblActividadesPendientes
			// 
			this->lblActividadesPendientes->AutoSize = true;
			this->lblActividadesPendientes->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			this->lblActividadesPendientes->Location = System::Drawing::Point(32, 480);
			this->lblActividadesPendientes->Name = L"lblActividadesPendientes";
			this->lblActividadesPendientes->Size = System::Drawing::Size(168, 17);
			this->lblActividadesPendientes->TabIndex = 7;
			this->lblActividadesPendientes->Text = L"Actividades por Hacer";
			// 
			// lblNotasActividad
			// 
			this->lblNotasActividad->AutoSize = true;
			this->lblNotasActividad->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			this->lblNotasActividad->Location = System::Drawing::Point(32, 690);
			this->lblNotasActividad->Name = L"lblNotasActividad";
			this->lblNotasActividad->Size = System::Drawing::Size(150, 17);
			this->lblNotasActividad->TabIndex = 8;
			this->lblNotasActividad->Text = L"Notas por Actividad";
			// 
			// dgvCursos
			// 
			this->dgvCursos->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvCursos->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(7) {
				this->dataGridViewTextBoxColumn1,
					this->dataGridViewTextBoxColumn7, this->dataGridViewTextBoxColumn2, this->dataGridViewTextBoxColumn3, this->dataGridViewTextBoxColumn4,
					this->dataGridViewTextBoxColumn5, this->dataGridViewTextBoxColumn6
			});
			this->dgvCursos->Location = System::Drawing::Point(35, 320);
			this->dgvCursos->Name = L"dgvCursos";
			this->dgvCursos->Size = System::Drawing::Size(820, 140);
			this->dgvCursos->TabIndex = 8;
			// 
			// dataGridViewTextBoxColumn1
			// 
			this->dataGridViewTextBoxColumn1->HeaderText = L"Curso";
			this->dataGridViewTextBoxColumn1->Name = L"dataGridViewTextBoxColumn1";
			this->dataGridViewTextBoxColumn1->Width = 130;
			// 
			// dataGridViewTextBoxColumn7
			// 
			this->dataGridViewTextBoxColumn7->HeaderText = L"Catedratico";
			this->dataGridViewTextBoxColumn7->Name = L"dataGridViewTextBoxColumn7";
			this->dataGridViewTextBoxColumn7->Width = 150;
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
			this->dataGridViewTextBoxColumn5->HeaderText = L"Nota Final";
			this->dataGridViewTextBoxColumn5->Name = L"dataGridViewTextBoxColumn5";
			// 
			// dataGridViewTextBoxColumn6
			// 
			this->dataGridViewTextBoxColumn6->HeaderText = L"Estado";
			this->dataGridViewTextBoxColumn6->Name = L"dataGridViewTextBoxColumn6";
			// 
			// dgvActividadesPendientes
			// 
			this->dgvActividadesPendientes->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvActividadesPendientes->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(6) {
				this->colCursoPendiente,
					this->colSeccionPendiente, this->colActividadPendiente, this->colTipoPendiente, this->colUnidadPendiente, this->colFechaEntregaPendiente
			});
			this->dgvActividadesPendientes->Location = System::Drawing::Point(35, 510);
			this->dgvActividadesPendientes->Name = L"dgvActividadesPendientes";
			this->dgvActividadesPendientes->Size = System::Drawing::Size(820, 150);
			this->dgvActividadesPendientes->TabIndex = 9;
			// 
			// colCursoPendiente
			// 
			this->colCursoPendiente->HeaderText = L"Curso";
			this->colCursoPendiente->Name = L"colCursoPendiente";
			this->colCursoPendiente->Width = 140;
			// 
			// colSeccionPendiente
			// 
			this->colSeccionPendiente->HeaderText = L"Seccion";
			this->colSeccionPendiente->Name = L"colSeccionPendiente";
			// 
			// colActividadPendiente
			// 
			this->colActividadPendiente->HeaderText = L"Actividad";
			this->colActividadPendiente->Name = L"colActividadPendiente";
			this->colActividadPendiente->Width = 180;
			// 
			// colTipoPendiente
			// 
			this->colTipoPendiente->HeaderText = L"Tipo";
			this->colTipoPendiente->Name = L"colTipoPendiente";
			// 
			// colUnidadPendiente
			// 
			this->colUnidadPendiente->HeaderText = L"Unidad";
			this->colUnidadPendiente->Name = L"colUnidadPendiente";
			// 
			// colFechaEntregaPendiente
			// 
			this->colFechaEntregaPendiente->HeaderText = L"Fecha Entrega";
			this->colFechaEntregaPendiente->Name = L"colFechaEntregaPendiente";
			this->colFechaEntregaPendiente->Width = 120;
			// 
			// dgvNotasActividad
			// 
			this->dgvNotasActividad->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvNotasActividad->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(7) {
				this->colCursoActividad,
					this->colSeccionActividad, this->colNombreActividad, this->colTipoActividad, this->colUnidadActividad, this->colNotaActividad,
					this->colObservacionActividad
			});
			this->dgvNotasActividad->Location = System::Drawing::Point(35, 720);
			this->dgvNotasActividad->Name = L"dgvNotasActividad";
			this->dgvNotasActividad->Size = System::Drawing::Size(820, 170);
			this->dgvNotasActividad->TabIndex = 10;
			// 
			// colCursoActividad
			// 
			this->colCursoActividad->HeaderText = L"Curso";
			this->colCursoActividad->Name = L"colCursoActividad";
			// 
			// colSeccionActividad
			// 
			this->colSeccionActividad->HeaderText = L"Seccion";
			this->colSeccionActividad->Name = L"colSeccionActividad";
			// 
			// colNombreActividad
			// 
			this->colNombreActividad->HeaderText = L"Actividad";
			this->colNombreActividad->Name = L"colNombreActividad";
			this->colNombreActividad->Width = 160;
			// 
			// colTipoActividad
			// 
			this->colTipoActividad->HeaderText = L"Tipo";
			this->colTipoActividad->Name = L"colTipoActividad";
			// 
			// colUnidadActividad
			// 
			this->colUnidadActividad->HeaderText = L"Unidad";
			this->colUnidadActividad->Name = L"colUnidadActividad";
			// 
			// colNotaActividad
			// 
			this->colNotaActividad->HeaderText = L"Nota";
			this->colNotaActividad->Name = L"colNotaActividad";
			// 
			// colObservacionActividad
			// 
			this->colObservacionActividad->HeaderText = L"Observacion";
			this->colObservacionActividad->Name = L"colObservacionActividad";
			this->colObservacionActividad->Width = 180;
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(753, 30);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(102, 92);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::StretchImage;
			this->pictureBox1->TabIndex = 11;
			this->pictureBox1->TabStop = false;
			// 
			// MenuEstudianteView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(900, 920);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->dgvNotasActividad);
			this->Controls->Add(this->dgvActividadesPendientes);
			this->Controls->Add(this->dgvCursos);
			this->Controls->Add(this->lblNotasActividad);
			this->Controls->Add(this->lblActividadesPendientes);
			this->Controls->Add(this->lblTelefono);
			this->Controls->Add(this->lblCarnet);
			this->Controls->Add(this->lblApellido);
			this->Controls->Add(this->lblNombre);
			this->Controls->Add(this->lblRol);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"MenuEstudianteView";
			this->Text = L"Menu Estudiante";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCursos))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvActividadesPendientes))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvNotasActividad))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	};
}
