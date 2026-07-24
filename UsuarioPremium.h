#pragma once
#include "IUsuario.h"
#include <vector>

class UsuarioPremium : public IUsuario {
private:
    std::string username;
    std::string password;
    std::vector<std::string> librosPrestados;
    std::vector<std::string> historial;
    const int LIMITE_LIBROS = 10;

public:
    UsuarioPremium(std::string usr, std::string pwd);

    std::string prestarLibro(std::string nombreLibro, bool esColeccionExclusiva) override;
    std::string devolverLibro(std::string nombreLibro, int diasRetraso) override;
    std::string consultarHistorial() override;
    bool verificarCredenciales(std::string usr, std::string pwd) override;
    std::string getNombreUsuario() override;
};
