#pragma once
// Contrato de quem pode sair da biblioteca.
struct Emprestavel {
    virtual ~Emprestavel() = default;
    virtual bool disponivel() const = 0;
    virtual void emprestar() = 0;
    virtual void devolver() = 0;
};
