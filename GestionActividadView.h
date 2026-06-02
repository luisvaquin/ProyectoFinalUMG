#pragma once
#include "../ProyectoFinalUMG/Actividad.h"
#include "../ProyectoFinalUMG/ActividadDAO.h"
#include "../ProyectoFinalUMG/Seccion.h"
#include "../ProyectoFinalUMG/SeccionDAO.h"
#include "../ProyectoFinalUMG/dbConexion.h"
#include <msclr/marshal_cppstd.h>
#include <vector>

namespace ProyectoFinalUMG {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	ref class OpcionSeccionActividad
	{
	public:
		int idSeccion;
		String^ descripcion;

		OpcionSeccionActividad(int id, String^ texto)
		{
			idSeccion = id;
			descripcion = texto;
		}

		virtual String^ ToString() override
		{
			return descripcion;
		}
	};

	public ref class GestionActividadView : public System::Windows::Forms::Form
	{
	public:
		GestionActividadView(String^ correo, String^ rol, dbConexion* conexion)
		{
			InitializeComponent();

			db = conexion;
			correoUsuario = correo;
			rolUsuario = rol;

			lblTitulo->Text = L"Gestion de Actividades";
			lblUsuario->Text = L"Usuario: " + correoUsuario;

			cargarSecciones();
			cargarActividades();
		}

	protected:
		~GestionActividadView()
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
		System::Windows::Forms::Label^ lblSeccion;
		System::Windows::Forms::Label^ lblNombre;
		System::Windows::Forms::Label^ lblTipo;
		System::Windows::Forms::Label^ lblPonderacion;
		System::Windows::Forms::Label^ lblFechaEntrega;
		System::Windows::Forms::Label^ lblUnidad;
		System::Windows::Forms::ComboBox^ cmbSeccion;
		System::Windows::Forms::TextBox^ txtNombre;
		System::Windows::Forms::ComboBox^ cmbTipo;
		System::Windows::Forms::TextBox^ txtPonderacion;
		System::Windows::Forms::DateTimePicker^ dtpFechaEntrega;
		System::Windows::Forms::TextBox^ txtUnidad;
		System::Windows::Forms::Button^ btnGuardarActividad;
		System::Windows::Forms::DataGridView^ dgvActividades;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colIdActividad;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colSeccion;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colNombreActividad;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colTipo;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colPonderacion;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colFechaEntrega;
		System::Windows::Forms::DataGridViewTextBoxColumn^ colUnidad;

		void cargarSecciones()
		{
			cmbSeccion->Items->Clear();

			if (db == nullptr) {
				return;
			}

			SeccionDAO seccionDAO(*db);
			std::vector<Seccion> secciones = seccionDAO.obtenerTodas();

			for (size_t i = 0; i < secciones.size(); i++) {
				String^ descripcion =
					"ID " + secciones[i].idSeccion.ToString() +
					" - " + gcnew String(secciones[i].codigo.c_str()) +
					" - " + gcnew String(secciones[i].ciclo.c_str()) +
					" - " + gcnew String(secciones[i].semestre.c_str());

				cmbSeccion->Items->Add(gcnew OpcionSeccionActividad(secciones[i].idSeccion, descripcion));
			}

			cmbSeccion->SelectedIndex = -1;
		}

		void cargarActividades()
		{
			if (db == nullptr) {
				return;
			}

			ActividadDAO actividadDAO(*db);
			std::vector<Actividad> actividades = actividadDAO.obtenerTodas();

			dgvActividades->Rows->Clear();

			for (size_t i = 0; i < actividades.size(); i++) {
				dgvActividades->Rows->Add(
					actividades[i].idActividad.ToString(),
					actividades[i].idSeccion.ToString(),
					gcnew String(actividades[i].nombre.c_str()),
					gcnew String(actividades[i].tipo.c_str()),
					actividades[i].ponderacion.ToString("F2"),
					gcnew String(actividades[i].fechaEntrega.c_str()),
					gcnew String(actividades[i].unidad.c_str())
				);
			}
		}

		void limpiarFormulario()
		{
			cmbSeccion->SelectedIndex = -1;
			txtNombre->Text = "";
			cmbTipo->SelectedIndex = -1;
			txtPonderacion->Text = "";
			dtpFechaEntrega->Value = DateTime::Now;
			txtUnidad->Text = "";
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->lblTitulo = (gcnew System::Windows::Forms::Label());
			this->lblUsuario = (gcnew System::Windows::Forms::Label());
			this->lblSeccion = (gcnew System::Windows::Forms::Label());
			this->lblNombre = (gcnew System::Windows::Forms::Label());
			this->lblTipo = (gcnew System::Windows::Forms::Label());
			this->lblPonderacion = (gcnew System::Windows::Forms::Label());
			this->lblFechaEntrega = (gcnew System::Windows::Forms::Label());
			this->lblUnidad = (gcnew System::Windows::Forms::Label());
			this->cmbSeccion = (gcnew System::Windows::Forms::ComboBox());
			this->txtNombre = (gcnew System::Windows::Forms::TextBox());
			this->cmbTipo = (gcnew System::Windows::Forms::ComboBox());
			this->txtPonderacion = (gcnew System::Windows::Forms::TextBox());
			this->dtpFechaEntrega = (gcnew System::Windows::Forms::DateTimePicker());
			this->txtUnidad = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardarActividad = (gcnew System::Windows::Forms::Button());
			this->dgvActividades = (gcnew System::Windows::Forms::DataGridView());
			this->colIdActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colSeccion = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colNombreActividad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colTipo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colPonderacion = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colFechaEntrega = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colUnidad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvActividades))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitulo
			// 
			this->lblTitulo->AutoSize = true;
			this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Bold));
			this->lblTitulo->Location = System::Drawing::Point(30, 25);
			this->lblTitulo->Name = L"lblTitulo";
			this->lblTitulo->Size = System::Drawing::Size(239, 26);
			this->lblTitulo->TabIndex = 0;
			this->lblTitulo->Text = L"Gestion de Actividades";
			// 
			// lblUsuario
			// 
			this->lblUsuario->AutoSize = true;
			this->lblUsuario->Location = System::Drawing::Point(32, 70);
			this->lblUsuario->Name = L"lblUsuario";
			this->lblUsuario->Size = System::Drawing::Size(46, 13);
			this->lblUsuario->TabIndex = 1;
			this->lblUsuario->Text = L"Usuario:";
			// 
			// lblSeccion
			// 
			this->lblSeccion->AutoSize = true;
			this->lblSeccion->Location = System::Drawing::Point(35, 110);
			this->lblSeccion->Name = L"lblSeccion";
			this->lblSeccion->Size = System::Drawing::Size(46, 13);
			this->lblSeccion->TabIndex = 2;
			this->lblSeccion->Text = L"Seccion:";
			// 
			// lblNombre
			// 
			this->lblNombre->AutoSize = true;
			this->lblNombre->Location = System::Drawing::Point(35, 165);
			this->lblNombre->Name = L"lblNombre";
			this->lblNombre->Size = System::Drawing::Size(47, 13);
			this->lblNombre->TabIndex = 3;
			this->lblNombre->Text = L"Nombre:";
			// 
			// lblTipo
			// 
			this->lblTipo->AutoSize = true;
			this->lblTipo->Location = System::Drawing::Point(330, 165);
			this->lblTipo->Name = L"lblTipo";
			this->lblTipo->Size = System::Drawing::Size(31, 13);
			this->lblTipo->TabIndex = 4;
			this->lblTipo->Text = L"Tipo:";
			// 
			// lblPonderacion
			// 
			this->lblPonderacion->AutoSize = true;
			this->lblPonderacion->Location = System::Drawing::Point(35, 220);
			this->lblPonderacion->Name = L"lblPonderacion";
			this->lblPonderacion->Size = System::Drawing::Size(69, 13);
			this->lblPonderacion->TabIndex = 5;
			this->lblPonderacion->Text = L"Ponderacion:";
			// 
			// lblFechaEntrega
			// 
			this->lblFechaEntrega->AutoSize = true;
			this->lblFechaEntrega->Location = System::Drawing::Point(180, 220);
			this->lblFechaEntrega->Name = L"lblFechaEntrega";
			this->lblFechaEntrega->Size = System::Drawing::Size(80, 13);
			this->lblFechaEntrega->TabIndex = 6;
			this->lblFechaEntrega->Text = L"Fecha Entrega:";
			// 
			// lblUnidad
			// 
			this->lblUnidad->AutoSize = true;
			this->lblUnidad->Location = System::Drawing::Point(420, 220);
			this->lblUnidad->Name = L"lblUnidad";
			this->lblUnidad->Size = System::Drawing::Size(44, 13);
			this->lblUnidad->TabIndex = 7;
			this->lblUnidad->Text = L"Unidad:";
			// 
			// cmbSeccion
			// 
			this->cmbSeccion->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSeccion->FormattingEnabled = true;
			this->cmbSeccion->Location = System::Drawing::Point(35, 130);
			this->cmbSeccion->Name = L"cmbSeccion";
			this->cmbSeccion->Size = System::Drawing::Size(560, 21);
			this->cmbSeccion->TabIndex = 8;
			// 
			// txtNombre
			// 
			this->txtNombre->Location = System::Drawing::Point(35, 185);
			this->txtNombre->Name = L"txtNombre";
			this->txtNombre->Size = System::Drawing::Size(270, 20);
			this->txtNombre->TabIndex = 9;
			// 
			// cmbTipo
			// 
			this->cmbTipo->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbTipo->FormattingEnabled = true;
			this->cmbTipo->Items->AddRange(gcnew cli::array< System::Object^ >(4) {
				L"TAREA", L"EXAMEN", L"PROYECTO", L"LABORATORIO"
			});
			this->cmbTipo->Location = System::Drawing::Point(330, 185);
			this->cmbTipo->Name = L"cmbTipo";
			this->cmbTipo->Size = System::Drawing::Size(265, 21);
			this->cmbTipo->TabIndex = 10;
			// 
			// txtPonderacion
			// 
			this->txtPonderacion->Location = System::Drawing::Point(35, 240);
			this->txtPonderacion->Name = L"txtPonderacion";
			this->txtPonderacion->Size = System::Drawing::Size(120, 20);
			this->txtPonderacion->TabIndex = 11;
			// 
			// dtpFechaEntrega
			// 
			this->dtpFechaEntrega->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpFechaEntrega->Location = System::Drawing::Point(183, 240);
			this->dtpFechaEntrega->Name = L"dtpFechaEntrega";
			this->dtpFechaEntrega->Size = System::Drawing::Size(200, 20);
			this->dtpFechaEntrega->TabIndex = 12;
			// 
			// txtUnidad
			// 
			this->txtUnidad->Location = System::Drawing::Point(423, 240);
			this->txtUnidad->Name = L"txtUnidad";
			this->txtUnidad->Size = System::Drawing::Size(172, 20);
			this->txtUnidad->TabIndex = 13;
			// 
			// btnGuardarActividad
			// 
			this->btnGuardarActividad->Location = System::Drawing::Point(35, 280);
			this->btnGuardarActividad->Name = L"btnGuardarActividad";
			this->btnGuardarActividad->Size = System::Drawing::Size(150, 32);
			this->btnGuardarActividad->TabIndex = 14;
			this->btnGuardarActividad->Text = L"Guardar Actividad";
			this->btnGuardarActividad->UseVisualStyleBackColor = true;
			this->btnGuardarActividad->Click += gcnew System::EventHandler(this, &GestionActividadView::btnGuardarActividad_Click);
			// 
			// dgvActividades
			// 
			this->dgvActividades->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvActividades->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^ >(7) {
				this->colIdActividad,
				this->colSeccion,
				this->colNombreActividad,
				this->colTipo,
				this->colPonderacion,
				this->colFechaEntrega,
				this->colUnidad
			});
			this->dgvActividades->Location = System::Drawing::Point(35, 335);
			this->dgvActividades->Name = L"dgvActividades";
			this->dgvActividades->Size = System::Drawing::Size(760, 220);
			this->dgvActividades->TabIndex = 15;
			// 
			// colIdActividad
			// 
			this->colIdActividad->HeaderText = L"ID";
			this->colIdActividad->Name = L"colIdActividad";
			this->colIdActividad->Width = 60;
			// 
			// colSeccion
			// 
			this->colSeccion->HeaderText = L"Seccion";
			this->colSeccion->Name = L"colSeccion";
			// 
			// colNombreActividad
			// 
			this->colNombreActividad->HeaderText = L"Nombre";
			this->colNombreActividad->Name = L"colNombreActividad";
			this->colNombreActividad->Width = 180;
			// 
			// colTipo
			// 
			this->colTipo->HeaderText = L"Tipo";
			this->colTipo->Name = L"colTipo";
			// 
			// colPonderacion
			// 
			this->colPonderacion->HeaderText = L"Ponderacion";
			this->colPonderacion->Name = L"colPonderacion";
			// 
			// colFechaEntrega
			// 
			this->colFechaEntrega->HeaderText = L"Fecha Entrega";
			this->colFechaEntrega->Name = L"colFechaEntrega";
			// 
			// colUnidad
			// 
			this->colUnidad->HeaderText = L"Unidad";
			this->colUnidad->Name = L"colUnidad";
			// 
			// GestionActividadView
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(840, 590);
			this->Controls->Add(this->dgvActividades);
			this->Controls->Add(this->btnGuardarActividad);
			this->Controls->Add(this->txtUnidad);
			this->Controls->Add(this->dtpFechaEntrega);
			this->Controls->Add(this->txtPonderacion);
			this->Controls->Add(this->cmbTipo);
			this->Controls->Add(this->txtNombre);
			this->Controls->Add(this->cmbSeccion);
			this->Controls->Add(this->lblUnidad);
			this->Controls->Add(this->lblFechaEntrega);
			this->Controls->Add(this->lblPonderacion);
			this->Controls->Add(this->lblTipo);
			this->Controls->Add(this->lblNombre);
			this->Controls->Add(this->lblSeccion);
			this->Controls->Add(this->lblUsuario);
			this->Controls->Add(this->lblTitulo);
			this->Name = L"GestionActividadView";
			this->Text = L"Gestion Actividad";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvActividades))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

	private: System::Void btnGuardarActividad_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbSeccion->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtNombre->Text) ||
			cmbTipo->SelectedIndex == -1 ||
			String::IsNullOrWhiteSpace(txtPonderacion->Text) ||
			String::IsNullOrWhiteSpace(txtUnidad->Text)) {
			MessageBox::Show("Completa todos los campos de la actividad.");
			return;
		}

		if (db == nullptr) {
			MessageBox::Show("No hay conexion disponible.");
			return;
		}

		try {
			OpcionSeccionActividad^ seccionSeleccionada =
				dynamic_cast<OpcionSeccionActividad^>(cmbSeccion->SelectedItem);

			if (seccionSeleccionada == nullptr) {
				MessageBox::Show("Selecciona una seccion valida.");
				return;
			}

			Actividad nuevaActividad;
			nuevaActividad.idSeccion = seccionSeleccionada->idSeccion;
			nuevaActividad.nombre = msclr::interop::marshal_as<std::string>(txtNombre->Text);
			nuevaActividad.tipo = msclr::interop::marshal_as<std::string>(cmbTipo->SelectedItem->ToString());
			nuevaActividad.ponderacion = Double::Parse(txtPonderacion->Text);
			nuevaActividad.fechaEntrega = msclr::interop::marshal_as<std::string>(dtpFechaEntrega->Value.ToString("yyyy-MM-dd"));
			nuevaActividad.unidad = msclr::interop::marshal_as<std::string>(txtUnidad->Text);

			ActividadDAO actividadDAO(*db);

			if (actividadDAO.insertar(nuevaActividad)) {
				MessageBox::Show("Actividad guardada correctamente.");
				cargarActividades();
				limpiarFormulario();
			}
			else {
				MessageBox::Show("No se pudo guardar la actividad.");
			}
		}
		catch (FormatException^) {
			MessageBox::Show("La ponderacion debe ser un valor numerico valido.");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Error al procesar actividad: " + ex->Message);
		}
	}
	};
}
