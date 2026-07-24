#include "UsuarioPremium.h"
#include "Excepciones.h"

using namespace std;

UsuarioPremium::UsuarioPremium(string usr, string pwd) {
    this->username = usr;
    this->password = pwd;
}

string UsuarioPremium::prestarLibro(string nombreLibro, bool esColeccionExclusiva) {
    if (librosPrestados.size() >= LIMITE_LIBROS) {
        throw LibroNoDisponibleException("Has alcanzado el limite Premium de " + to_string(LIMITE_LIBROS) + " libros.");
    }

    librosPrestados.push_back(nombreLibro);
    historial.push_back("PRESTAMO PREMIUM: " + nombreLibro + (esColeccionExclusiva ? " (Exclusivo)" : ""));
    return "Prestamo exitoso. Disfruta tu libro, usuario Premium: " + nombreLibro;
}

string UsuarioPremium::devolverLibro(string nombreLibro, int diasRetraso) {
    for (size_t i = 0; i < librosPrestados.size(); i++) {
        if (librosPrestados[i] == nombreLibro) {
            librosPrestados.erase(librosPrestados.begin() + i);
            historial.push_back("DEVOLUCION PREMIUM: " + nombreLibro);

            if (diasRetraso > 0) {
                throw DevolucionFueraDePlazoException("Devolucion de '" + nombreLibro + "' retrasada por " + to_string(diasRetraso) + " dias. (Sin penalizacion severa por ser Premium).");
            }
            return "Devolucion exitosa de: " + nombreLibro;
        }
    }
    throw LibroNoDisponibleException("No tienes el libro '" + nombreLibro + "' prestado.");
}

string UsuarioPremium::consultarHistorial() {
    if (historial.empty()) return "No hay movimientos en el historial Premium.";
    string resultado = "--- Historial Premium de " + username + " ---\n";
    for (const string& mov : historial) {
        resultado += mov + "\n";
    }
    return resultado;
}

bool UsuarioPremium::verificarCredenciales(string usr, string pwd) {
    return (this->username == usr && this->password == pwd);
}

string UsuarioPremium::getNombreUsuario() {
    return username;
}