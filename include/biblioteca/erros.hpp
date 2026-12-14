#pragma once
#include <stdexcept>
#include <string>
// Recusas esperadas (vao em variant).
enum class MotivoRecusa { ja_emprestado, nao_emprestavel, limite_atingido, nao_esta_com_usuario };
std::string texto_motivo(MotivoRecusa motivo);

// Falhas excepcionais.
class erro_biblioteca : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
class item_inexistente final : public erro_biblioteca {
public:
    explicit item_inexistente(int codigo) : erro_biblioteca("item inexistente"), codigo_(codigo) {}
    int codigo() const { return codigo_; }
private:
    int codigo_;
};
class codigo_duplicado final : public erro_biblioteca {
public:
    explicit codigo_duplicado(int codigo) : erro_biblioteca("codigo ja cadastrado"), codigo_(codigo) {}
    int codigo() const { return codigo_; }
private:
    int codigo_;
};
