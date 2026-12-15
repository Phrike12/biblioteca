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

## Saída de `make roda`

```text
[1] Livro: Dom Casmurro (Machado de Assis, disponivel)
[2] Livro: Vidas Secas (Graciliano Ramos, disponivel)
[3] Revista: Ciencia Hoje (edicao 400)
[4] Livro: Percy Jackson (Rick Riordan, disponivel)
[5] Livro: Off Campus (Elle Kennedy, disponivel)
[6] Livro: Duna (Frank Herbert, disponivel)
[7] Livro: Vingadores: A queda (Brian Michael Bendis, disponivel)
[8] Livro: Doctor Who: Shada (Gareth Roberts, disponivel)
[9] Livro: Jogos Vorazes (Suzanne Collins, disponivel)
[10] Livro: It: A Coisa (Stephen King, disponivel)
[11] Livro: Shadowhunters (Cassandra Clare, disponivel)
[12] Livro: Entrevista com o Vampiro (Anne Rice, disponivel)
[13] Livro: Manifesto Comunista (Marx e Engels, disponivel)
[14] Livro: Heartstopper (Alice Oseman, disponivel)
[15] Livro: Marvel Guerras Secretas (Jim Shooter, disponivel)
Feito: Dom Casmurro
O item ja esta emprestado.
Este item e so para consulta local.
Feito: Dom Casmurro
item inexistente: 99
vivos=0
```
