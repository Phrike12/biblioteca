#include "biblioteca/biblioteca.hpp"
#include <algorithm>
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"

std::string texto_motivo(MotivoRecusa motivo) {
    switch (motivo) {
        case MotivoRecusa::ja_emprestado: return "O item ja esta emprestado.";
        case MotivoRecusa::nao_emprestavel: return "Este item e so para consulta local.";
        case MotivoRecusa::limite_atingido: return "O usuario atingiu o limite de 2 emprestimos.";
        case MotivoRecusa::nao_esta_com_usuario: return "O item nao esta com este usuario.";
    }
    return "Motivo desconhecido.";
}

ItemAcervo& Biblioteca::buscar(int codigo) {
    for (const auto& item : acervo_)
        if (item->codigo() == codigo) return *item;
    throw item_inexistente(codigo);
}

void Biblioteca::cadastrar(std::unique_ptr<ItemAcervo> item) {
    for (const auto& existente : acervo_)
        if (existente->codigo() == item->codigo()) throw codigo_duplicado(item->codigo());
    acervo_ += std::move(item);
}

Resultado Biblioteca::emprestar(Usuario& usuario, int codigo) {
    ItemAcervo& item = buscar(codigo);
    Emprestavel* e = item.como_emprestavel();
    if (!e) return MotivoRecusa::nao_emprestavel;
    if (!e->disponivel()) return MotivoRecusa::ja_emprestado;
    if (usuario.emprestimos().size() >= 2) return MotivoRecusa::limite_atingido;
    usuario.emprestimos().push_back(&item);
    e->emprestar();
    return &item;
}

Resultado Biblioteca::devolver(Usuario& usuario, int codigo) {
    ItemAcervo& item = buscar(codigo);
    auto& lista = usuario.emprestimos();
    auto pos = std::find(lista.begin(), lista.end(), &item);
    if (pos == lista.end()) return MotivoRecusa::nao_esta_com_usuario;
    lista.erase(pos);
    item.como_emprestavel()->devolver();
    return &item;
}

void popular_acervo(Biblioteca& bib) {
    bib.cadastrar(std::make_unique<Livro>(1, "Dom Casmurro", "Machado de Assis"));
    bib.cadastrar(std::make_unique<Livro>(2, "Vidas Secas", "Graciliano Ramos"));
    bib.cadastrar(std::make_unique<Revista>(3, "Ciencia Hoje", 400));
    bib.cadastrar(std::make_unique<Livro>(4, "Percy Jackson", "Rick Riordan"));
    bib.cadastrar(std::make_unique<Livro>(5, "Off Campus", "Elle Kennedy"));
    bib.cadastrar(std::make_unique<Livro>(6, "Duna", "Frank Herbert"));
    bib.cadastrar(std::make_unique<Livro>(7, "Vingadores: A queda", "Brian Michael Bendis"));
    bib.cadastrar(std::make_unique<Livro>(8, "Doctor Who: Shada", "Gareth Roberts"));
    bib.cadastrar(std::make_unique<Livro>(9, "Jogos Vorazes", "Suzanne Collins"));
    bib.cadastrar(std::make_unique<Livro>(10, "It: A Coisa", "Stephen King"));
    bib.cadastrar(std::make_unique<Livro>(11, "Shadowhunters", "Cassandra Clare"));
    bib.cadastrar(std::make_unique<Livro>(12, "Entrevista com o Vampiro", "Anne Rice"));
    bib.cadastrar(std::make_unique<Livro>(13, "Manifesto Comunista", "Marx e Engels"));
    bib.cadastrar(std::make_unique<Livro>(14, "Heartstopper", "Alice Oseman"));
    bib.cadastrar(std::make_unique<Livro>(15, "Marvel Guerras Secretas", "Jim Shooter"));
}
