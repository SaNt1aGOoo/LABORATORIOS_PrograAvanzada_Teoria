#pragma once
#include <stdexcept>
#include <string>

// Excepcion para credenciales invalidas
class CredencialesIncorrectasException : public std::runtime_error {
public:
    CredencialesIncorrectasException()
        : std::runtime_error("Error: Nombre de usuario o contrasena incorrectos.") {}
};

// Excepcion para problemas de disponibilidad o limites de libros
class LibroNoDisponibleException : public std::runtime_error {
public:
    LibroNoDisponibleException(const std::string& mensaje)
        : std::runtime_error("Error de disponibilidad: " + mensaje) {}
};

// Excepcion para devoluciones tardias
class DevolucionFueraDePlazoException : public std::runtime_error {
public:
    DevolucionFueraDePlazoException(const std::string& mensaje)
        : std::runtime_error("Advertencia de devolucion: " + mensaje) {}
};
