#pragma once
#include <string>
#include <utility>
#include <vector>
#include "biblioteca/item_acervo.hpp"
// Agregacao: aponta para itens, mas nao e dono deles.
class Usuario {
public:
    explicit Usuario(std::string nome) : nome_(std::move(nome)) {}
    const std::string& nome() const { return nome_; }
    std::vector<const ItemAcervo*>& emprestimos() { return emprestimos_; }
private:
    std::string nome_;
    std::vector<const ItemAcervo*> emprestimos_;
};
