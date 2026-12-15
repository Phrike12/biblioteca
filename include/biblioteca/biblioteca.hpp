#pragma once
#include <memory>
#include <variant>
#include "biblioteca/colecao.hpp"
#include "biblioteca/erros.hpp"
#include "biblioteca/item_acervo.hpp"
#include "biblioteca/usuario.hpp"
using Resultado = std::variant<const ItemAcervo*, MotivoRecusa>;
class Biblioteca {
public:
    void cadastrar(std::unique_ptr<ItemAcervo> item);
    Resultado emprestar(Usuario& usuario, int codigo);
    Resultado devolver(Usuario& usuario, int codigo);
    const Colecao<ItemAcervo>& acervo() const { return acervo_; }
private:
    ItemAcervo& buscar(int codigo);
    Colecao<ItemAcervo> acervo_;
};

// Acervo inicial, usado pelos dois front-ends.
void popular_acervo(Biblioteca& bib);
