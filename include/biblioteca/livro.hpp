#pragma once
#include "biblioteca/item_acervo.hpp"
class Livro final : public ItemAcervo, public Emprestavel {
public:
    Livro(int codigo, std::string titulo, std::string autor)
        : ItemAcervo(codigo, std::move(titulo)), autor_(std::move(autor)) { ++vivos_; ++criados_; }
    ~Livro() override { --vivos_; }
    std::string tipo() const override { return "Livro"; }
    std::string detalhe() const override { return autor_ + (livre_ ? ", disponivel" : ", emprestado"); }
    Emprestavel* como_emprestavel() override { return this; }
    bool disponivel() const override { return livre_; }
    void emprestar() override { livre_ = false; }
    void devolver() override { livre_ = true; }
    static int vivos() { return vivos_; }
    static int criados() { return criados_; }
private:
    std::string autor_;
    bool livre_ = true;
    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};
