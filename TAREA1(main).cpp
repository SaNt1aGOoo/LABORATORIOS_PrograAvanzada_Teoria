#include <iostream>
#include <string>
#include <vector>
#include "IUsuario.h"
#include "UsuarioRegular.h"
#include "UsuarioPremium.h"
#include "Excepciones.h"

using namespace std;

int main() {
    // Base de datos simulada de usuarios
    vector<IUsuario*> usuarios;
    usuarios.push_back(new UsuarioRegular("estudiante1", "1234"));
    usuarios.push_back(new UsuarioPremium("profesor1", "admin"));

    IUsuario* usuarioLogueado = nullptr;
    int intentos = 0;
    const int MAX_INTENTOS = 3;

    cout << "========================================" << endl;
    cout << " BIENVENIDO A LA BIBLIOTECA DIGITAL" << endl;
    cout << "========================================" << endl;

    // --- SISTEMA DE AUTENTICACION CON BLOQUEO ---
    while (intentos < MAX_INTENTOS && usuarioLogueado == nullptr) {
        string usr, pwd;
        cout << "\nIntento " << (intentos + 1) << " de " << MAX_INTENTOS << endl;
        cout << "Ingrese nombre de usuario: ";
        cin >> usr;
        cout << "Ingrese contrasena: ";
        cin >> pwd;

        try {
            bool autenticado = false;
            for (IUsuario* u : usuarios) {
                if (u->verificarCredenciales(usr, pwd)) {
                    usuarioLogueado = u;
                    autenticado = true;
                    break;
                }
            }

            if (!autenticado) {
                throw CredencialesIncorrectasException();
            }
            cout << "\n[!] Autenticacion exitosa. Bienvenido " << usuarioLogueado->getNombreUsuario() << "!" << endl;
        }
        catch (const exception& e) {
            cout << e.what() << endl;
            intentos++;
        }
    }

    if (usuarioLogueado == nullptr) {
        cout << "\n[SISTEMA BLOQUEADO] Demasiados intentos fallidos. Saliendo..." << endl;
        return 0; // Termina el programa
    }

    // --- MENU INTERACTIVO PRINCIPAL ---
    int opcion = 0;
    while (opcion != 4) {
        cout << "\n--- MENU DE OPERACIONES ---" << endl;
        cout << "1. Prestar Libro" << endl;
        cout << "2. Devolver Libro" << endl;
        cout << "3. Consultar Historial" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            string nombreLibro;
            int tipoLibro;
            cout << "Nombre del libro a prestar: ";
            cin >> ws; // Limpia el buffer
            getline(cin, nombreLibro);
            cout << "Es un libro de coleccion exclusiva? (1: Si, 0: No): ";
            cin >> tipoLibro;

            try {
                // Las clases retornan un string, el main lo imprime
                string respuesta = usuarioLogueado->prestarLibro(nombreLibro, tipoLibro == 1);
                cout << "\n[EXITO] " << respuesta << endl;
            }
            catch (const exception& e) {
                cout << "\n[ERROR] " << e.what() << endl;
            }
        }
        else if (opcion == 2) {
            string nombreLibro;
            int diasRetraso;
            cout << "Nombre del libro a devolver: ";
            cin >> ws;
            getline(cin, nombreLibro);
            cout << "Dias de retraso (0 si se entrega a tiempo): ";
            cin >> diasRetraso;

            try {
                string respuesta = usuarioLogueado->devolverLibro(nombreLibro, diasRetraso);
                cout << "\n[EXITO] " << respuesta << endl;
            }
            catch (const exception& e) {
                cout << "\n[AVISO/ERROR] " << e.what() << endl;
                // Si la excepcion fue por retraso, la devolucion internamente SI se efectuo.
            }
        }
        else if (opcion == 3) {
            cout << "\n" << usuarioLogueado->consultarHistorial() << endl;
        }
        else if (opcion == 4) {
            cout << "\nCerrando sesion... Hasta pronto!" << endl;
        }
        else {
            cout << "\nOpcion no valida. Intente de nuevo." << endl;
        }
    }

    // Liberacion de memoria dinamica
    for (IUsuario* u : usuarios) {
        delete u;
    }

    return 0;
}