#include <iostream>
#include "dbConexion.h"
#include "../ProyectoFinalUMG/UsuarioDAO.h"
#include "../ProyectoFinalUMG/AuthController.h"
#include "../ProyectoFinalUMG/Login.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(cli::array<System::String^>^ args)
{
	dbConexion db;

	if (!db.conectarBD()) {
		MessageBox::Show("No se pudo conectar a la base de datos.");
		return 1;
	}

	UsuarioDAO usuarioDAO(db);
	AuthController authController(usuarioDAO);

	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew ProyectoFinalUMG::Login(&authController, &db));

	db.cerrarConexion();
	return 0;
}