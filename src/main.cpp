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
    bib.cadastrar(std::make_unique<Livro>(4, "Percy Jackson", "Rick Riordan"));
    bib.cadastrar(std::make_unique<Livro>(5, "Off Campus", "Elle Kennedy"));
        bib.cadastrar(std::make_unique<Livro>(6, "Duna", "Frank Herbert"));
        bib.cadastrar(std::make_unique<Livro>(7, "Vingadores: A Queda", "Brian Michael Bendis"));
        bib.cadastrar(std::make_unique<Livro>(8, "Doctor Who: Shada", "Gareth Roberts"));
    bib.cadastrar(std::make_unique<Livro>(9, "Jogos Vorazes", "Suzanne Collins"));
    bib.cadastrar(std::make_unique<Livro>(10, "It: A Coisa", "Stephen King"));
    bib.cadastrar(std::make_unique<Livro>(11, "Shadowhunters", "Cassandra Clare"));
    bib.cadastrar(std::make_unique<Livro>(12, "Entrevista com o Vampiro", "Anne Rice"));
    bib.cadastrar(std::make_unique<Livro>(13, "Manifesto Comunista", "Marx e Engels"));
    bib.cadastrar(std::make_unique<Livro>(14, "Heartstopper", "Alice Oseman"));
    bib.cadastrar(std::make_unique<Livro>(15, "Marvel Guerras Secretas", "Jim Shooter"));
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
