#include "UsuarioRegular.h"
#include "Excepciones.h"

using namespace std;

UsuarioRegular::UsuarioRegular(string usr, string pwd) {
    this->username = usr;
    this->password = pwd;
}

string UsuarioRegular::prestarLibro(string nombreLibro, bool esColeccionExclusiva) {
    if (esColeccionExclusiva) {
        throw LibroNoDisponibleException("Los usuarios regulares no tienen acceso a colecciones exclusivas.");
    }
    if (librosPrestados.size() >= LIMITE_LIBROS) {
        throw LibroNoDisponibleException("Has alcanzado el limite maximo de " + to_string(LIMITE_LIBROS) + " libros permitidos.");
    }

    librosPrestados.push_back(nombreLibro);
    historial.push_back("PRESTAMO: " + nombreLibro);
    return "Prestamo exitoso del libro regular: " + nombreLibro;
}

string UsuarioRegular::devolverLibro(string nombreLibro, int diasRetraso) {
    for (size_t i = 0; i < librosPrestados.size(); i++) {
        if (librosPrestados[i] == nombreLibro) {
            librosPrestados.erase(librosPrestados.begin() + i);
            historial.push_back("DEVOLUCION: " + nombreLibro);

            if (diasRetraso > 0) {
                throw DevolucionFueraDePlazoException("Devolviste '" + nombreLibro + "' con " + to_string(diasRetraso) + " dias de retraso. Se aplicara una penalizacion a tu cuenta.");
            }
            return "Devolucion exitosa de: " + nombreLibro;
        }
    }
    throw LibroNoDisponibleException("No tienes el libro '" + nombreLibro + "' en tus prestamos actuales.");
}

string UsuarioRegular::consultarHistorial() {
    if (historial.empty()) return "No hay movimientos en el historial.";
    string resultado = "--- Historial de " + username + " ---\n";
    for (const string& mov : historial) {
        resultado += mov + "\n";
    }
    return resultado;
}

bool UsuarioRegular::verificarCredenciales(string usr, string pwd) {
    return (this->username == usr && this->password == pwd);
}

string UsuarioRegular::getNombreUsuario() {
    return username;
}