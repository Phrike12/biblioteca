#pragma once
#include <QWidget>
#include "biblioteca/apresentador.hpp"
#include "biblioteca/biblioteca.hpp"

class QLabel;
class QLineEdit;
class QListWidget;

// QWidget vem primeiro: exigencia do moc.
class Janela final : public QWidget, public Apresentador {
    Q_OBJECT
public:
    explicit Janela(QWidget* pai = nullptr);
    void mostrar_status(const std::string& texto) override;

private:
    void emprestar();
    void devolver();
    void operar(bool emprestimo);
    void atualizar_lista();

    Biblioteca bib_;
    Usuario usuario_{"Ana"};
    // Ponteiros observadores: a arvore do Qt e a dona.
    QLineEdit* entrada_ = nullptr;
    QListWidget* lista_ = nullptr;
    QLabel* status_ = nullptr;
};
