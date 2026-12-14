#pragma once
#include "biblioteca/item_acervo.hpp"
class Revista final : public ItemAcervo {
public:
    Revista(int codigo, std::string titulo, int edicao)
        : ItemAcervo(codigo, std::move(titulo)), edicao_(edicao) {}
    std::string tipo() const override { return "Revista"; }
    std::string detalhe() const override { return "edicao " + std::to_string(edicao_); }
private:
    int edicao_;
};
