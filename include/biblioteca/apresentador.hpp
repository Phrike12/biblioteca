#pragma once
#include <string>
// Contrato de quem sabe mostrar o proprio estado.
struct Apresentador {
    virtual ~Apresentador() = default;
    virtual void mostrar_status(const std::string& texto) = 0;
};
