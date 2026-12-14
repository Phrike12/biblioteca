#include "biblioteca/biblioteca.hpp"
#include <algorithm>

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
