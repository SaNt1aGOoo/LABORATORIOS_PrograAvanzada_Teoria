#pragma once
#include <string>

class IUsuario {
public:
    virtual ~IUsuario() {}

    virtual std::string prestarLibro(std::string nombreLibro, bool esColeccionExclusiva) = 0;
    virtual std::string devolverLibro(std::string nombreLibro, int diasRetraso) = 0;
    virtual std::string consultarHistorial() = 0;
    virtual bool verificarCredenciales(std::string usr, std::string pwd) = 0;

    virtual std::string getNombreUsuario() = 0;
};

