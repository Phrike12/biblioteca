#include "janela.hpp"
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <memory>
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"

Janela::Janela(QWidget* pai) : QWidget(pai) {
    setWindowTitle("Biblioteca");
    resize(600, 350);
    bib_.cadastrar(std::make_unique<Livro>(1, "Dom Casmurro", "Machado de Assis"));
    bib_.cadastrar(std::make_unique<Livro>(2, "Vidas Secas", "Graciliano Ramos"));
    bib_.cadastrar(std::make_unique<Revista>(3, "Ciencia Hoje", 400));
    bib_.cadastrar(std::make_unique<Livro>(4, "Percy Jackson", "Rick Riordan"));
    bib_.cadastrar(std::make_unique<Livro>(5, "Off Campus", "Elle Kennedy"));
    bib_.cadastrar(std::make_unique<Livro>(6, "Duna", "Frank Herbert"));
    bib_.cadastrar(std::make_unique<Livro>(7, "Vingadores: A Queda", "Brian Michael Bendis"));
    bib_.cadastrar(std::make_unique<Livro>(8, "Doctor Who: Shada", "Gareth Roberts"));
    bib_.cadastrar(std::make_unique<Livro>(9, "Jogos Vorazes", "Suzanne Collins"));
    bib_.cadastrar(std::make_unique<Livro>(10, "It: A Coisa", "Stephen King"));
    bib_.cadastrar(std::make_unique<Livro>(11, "Shadowhunters", "Cassandra Clare"));
    bib_.cadastrar(std::make_unique<Livro>(12, "Entrevista com o Vampiro", "Anne Rice"));
    bib_.cadastrar(std::make_unique<Livro>(13, "Manifesto Comunista", "Marx e Engels"));
    bib_.cadastrar(std::make_unique<Livro>(14, "Heartstopper", "Alice Oseman"));
    bib_.cadastrar(std::make_unique<Livro>(15, "Marvel Guerras Secretas", "Jim Shooter"));

    auto* principal = new QVBoxLayout(this);
    auto* linha = new QHBoxLayout();
    lista_ = new QListWidget(this);
    entrada_ = new QLineEdit(this);
    auto* botao_emprestar = new QPushButton("Emprestar", this);
    auto* botao_devolver = new QPushButton("Devolver", this);
    status_ = new QLabel("Digite o codigo de um item.", this);

    principal->addWidget(new QLabel("Acervo (usuario: Ana)", this));
    principal->addWidget(lista_);
    linha->addWidget(entrada_);
    linha->addWidget(botao_emprestar);
    linha->addWidget(botao_devolver);
    principal->addLayout(linha);
    principal->addWidget(status_);

    connect(botao_emprestar, &QPushButton::clicked, this, &Janela::emprestar);
    connect(botao_devolver, &QPushButton::clicked, this, &Janela::devolver);
    connect(entrada_, &QLineEdit::returnPressed, this, &Janela::emprestar);
    atualizar_lista();
}

void Janela::mostrar_status(const std::string& texto) {
    status_->setText(QString::fromStdString(texto));
}

void Janela::emprestar() { operar(true); }
void Janela::devolver() { operar(false); }

void Janela::operar(bool emprestimo) {
    bool numero = false;
    const int codigo = entrada_->text().toInt(&numero);
    if (!numero) {
        QMessageBox::warning(this, "Entrada invalida", "Digite um codigo numerico.");
        return;
    }
    try {
        const Resultado r = emprestimo ? bib_.emprestar(usuario_, codigo)
                                       : bib_.devolver(usuario_, codigo);
        if (const auto* motivo = std::get_if<MotivoRecusa>(&r))
            mostrar_status(texto_motivo(*motivo));
        else
            mostrar_status("Feito: " + std::get<const ItemAcervo*>(r)->titulo());
        atualizar_lista();
    } catch (const item_inexistente& e) {
        QMessageBox::critical(this, "Erro",
            QString("%1: %2").arg(e.what()).arg(e.codigo()));
    }
}

// A lista e um reflexo da colecao, refeita a partir dela.
void Janela::atualizar_lista() {
    lista_->clear();
    for (const auto& item : bib_.acervo())
        lista_->addItem(QString::fromStdString(item->descricao()));
}
