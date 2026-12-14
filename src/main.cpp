#include <iostream>
#include <memory>
#include "biblioteca/apresentador.hpp"
#include "biblioteca/biblioteca.hpp"
#include "biblioteca/contrato.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"

namespace {
class Terminal final : public Apresentador {
public:
    void mostrar_status(const std::string& texto) override { std::cout << texto << '\n'; }
};
void relatar(Apresentador& tela, const Resultado& r) {
    if (const auto* motivo = std::get_if<MotivoRecusa>(&r))
        tela.mostrar_status(texto_motivo(*motivo));
    else
        tela.mostrar_status("Feito: " + std::get<const ItemAcervo*>(r)->titulo());
}
}

int main() {
    {
        Terminal tela;
        Biblioteca bib;
        Usuario ana("Ana");
        bib.cadastrar(std::make_unique<Livro>(1, "Dom Casmurro", "Machado de Assis"));
        bib.cadastrar(std::make_unique<Livro>(2, "Vidas Secas", "Graciliano Ramos"));
        bib.cadastrar(std::make_unique<Revista>(3, "Ciencia Hoje", 400));
        for (const auto& item : bib.acervo()) tela.mostrar_status(item->descricao());
        relatar(tela, bib.emprestar(ana, 1));
        relatar(tela, bib.emprestar(ana, 1));
        relatar(tela, bib.emprestar(ana, 3));
        relatar(tela, bib.devolver(ana, 1));
        try {
            relatar(tela, bib.emprestar(ana, 99));
        } catch (const item_inexistente& e) {
            std::cout << e.what() << ": " << e.codigo() << '\n';
        }
    }
    std::cout << "vivos=" << Livro::vivos() << '\n';
}
