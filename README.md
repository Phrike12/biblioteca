# Biblioteca: exercício final de POO

UFPB · POO · 2026.2 · Prof. Carlos Eduardo C. F. Batista

Paulo Henrique Nunes Fernandes e Silva · Matrícula: 20250019714

## O tema

Este projeto representa o balcão de empréstimos de uma biblioteca. O acervo reúne livros e uma revista, cada item identificado por um código. Todo item sabe se descrever no mesmo formato, mas o detalhe muda: o livro informa autor e situação, a revista informa a edição.

Nem tudo o que está no acervo pode ser levado para casa. O livro cumpre o contrato de empréstimo e a revista fica para consulta local. Cada usuário pode estar com até dois itens, e cada recusa tem um motivo, mostrado com o mesmo texto no terminal e na janela Qt.

## Como compilar e rodar

```bash
make             # terminal e janela
make GUI=OFF     # só o terminal, sem Qt
make roda        # demonstração no terminal
./build/janela   # interface gráfica
make verifica    # confere se a saída termina em vivos=0
make limpa       # apaga a pasta build
```

## As classes

| Classe | Papel | Forma de herança |
|---|---|---|
| `ItemAcervo` | Dados comuns e formato da descrição | base abstrata, não copiável |
| `Emprestavel` | Contrato de emprestar e devolver | interface pura |
| `Livro` | Item que sai da biblioteca | pública e múltipla, `final` |
| `Revista` | Item de consulta local | pública, `final` |
| `Colecao<T>` | Guarda e é dona dos itens | privada, de `std::vector` |

Completam o projeto `Biblioteca` (regras), `Usuario` (quem pega emprestado) e `Janela` (interface Qt).
