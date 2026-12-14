#pragma once
#include <string>
#include <utility>
#include "biblioteca/emprestavel.hpp"
// Base abstrata de tudo o que esta no acervo.
class ItemAcervo {
public:
    ItemAcervo(int codigo, std::string titulo) : codigo_(codigo), titulo_(std::move(titulo)) {}
    virtual ~ItemAcervo() = default;
    ItemAcervo(const ItemAcervo&) = delete;
    ItemAcervo& operator=(const ItemAcervo&) = delete;
    int codigo() const { return codigo_; }
    const std::string& titulo() const { return titulo_; }
    virtual std::string tipo() const = 0;
    virtual std::string detalhe() const = 0;
    virtual Emprestavel* como_emprestavel() { return nullptr; }
    // Moldura fixa: o conteudo vem das derivadas.
    std::string descricao() const {
        return "[" + std::to_string(codigo_) + "] " + tipo() + ": " + titulo_ + " (" + detalhe() + ")";
    }
private:
    int codigo_;
    std::string titulo_;
};
