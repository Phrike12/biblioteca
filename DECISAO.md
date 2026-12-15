# DECISAO

## Unidade III - o segundo front-end

## O que o compilador disse

### 1. AUTOMOC desligado (ligacao)
```
main.cpp:(.text._ZN6JanelaD2Ev[_ZN6JanelaD5Ev]+0x13): undefined reference to `vtable for Janela'
/usr/bin/ld: main.cpp:(.text._ZN6JanelaD2Ev[_ZN6JanelaD5Ev]+0x25): undefined reference to `vtable for Janela'
/usr/bin/ld: main.cpp:(.text._ZN6JanelaD2Ev[_ZN6JanelaD5Ev]+0x3b): undefined reference to `vtable for Janela'
collect2: error: ld returned 1 exit status
```

### 2. Ordem das bases invertida (compilacao)
```
/home/donnie/biblioteca/build/janela_autogen/DMHXEJ42XS/moc_janela.cpp:60:48: error: ‘staticMetaObject’ is not a member of ‘Apresentador’
   60 |     QMetaObject::SuperData::link<Apresentador::staticMetaObject>(),
      |                                                ^~~~~~~~~~~~~~~~
/home/donnie/biblioteca/build/janela_autogen/DMHXEJ42XS/moc_janela.cpp:60:65: error: no matching function for call to ‘QMetaObject::SuperData::link<<expression error> >()’
```

### 3. Duas classes do Qt (moc e compilador)
```
AutoMoc: /home/donnie/biblioteca/gui/janela.hpp:34:1: warning: Class DoisPais inherits from two QObject subclasses QWidget and QLabel. This is not supported!
/home/donnie/biblioteca/build/janela_autogen/DMHXEJ42XS/moc_janela.cpp:156:21: error: ‘QObject’ is an ambiguous base of ‘DoisPais’
```

## Respostas

### 9. O que mudou de lugar?
O núcleo já estava separado desde o primeiro commit ("Adiciona nucleo, terminal e janela Qt"). A regra do limite de 2 empréstimos e a função `texto_motivo` ficam em `src/biblioteca.cpp`; o terminal (`src/main.cpp`) e a janela (`gui/janela.cpp`) apenas chamam o núcleo e mostram o texto, cada um à sua maneira. Por isso a janela não precisou de um segundo `switch`. Na revisão final, o cadastro dos 15 itens, que estava no `main` do terminal e repetido em `janela.cpp`, foi movido para a função `popular_acervo`, no núcleo, porque o acervo não pertence a nenhuma das interfaces.

### 10. Como se liga e desliga a GUI?
A opção se chama BIBLIOTECA_GUI. make (ou make GUI=ON) constrói o terminal e a janela; make GUI=OFF constrói só o terminal, o que equivale a cmake -S . -B build -DBIBLIOTECA_GUI=OFF seguido de cmake --build build. O find_package do Qt, o AUTOMOC e o alvo janela ficam dentro de if(BIBLIOTECA_GUI), então com a opção desligada o Qt não é sequer procurado.

### 11. new sem delete contradiz a posse?

Não contradiz, pois o Qt usa a árvore de objetos (QObject) como disciplina de posse: ao criar new QPushButton("Emprestar", this), a própria janela assume a posse do botão (e dos demais widgets) e os destrói automaticamente quando sai de escopo ao fim do main, após app.exec() retornar. No meu projeto, a fronteira entre as duas políticas fica na atualização da interface: o núcleo (Biblioteca) detém a posse exclusiva dos livros e revistas via Colecao com std::unique_ptr, enquanto a janela é dona dos widgets (pela árvore de objetos do Qt) e também de `bib_` e `usuario_` (por composição); atualizar_lista() copia apenas o texto formatado para o QListWidget, sem transferir posse dos itens.

### 12. Por que o Qt proibe duas bases QObject?
Porque um QObject representa uma identidade única na árvore de objetos do Qt, com nome, pai, lista de filhos e conexões, e não apenas dados compartilháveis. Se DoisPais herdasse de QWidget e QLabel, teria duas cópias de QObject, e não haveria resposta única sobre quem é o pai ou quais conexões valem para um objeto que deveria ser um só. A herança virtual juntaria as cópias, mas as duas classes passariam a disputar o mesmo nome, pai e conexões, embora cada uma tenha sido feita para ser um objeto inteiro por si.
## Uso de IA

Todo o código foi escrito, revisado, compilado sob o portão `-Werror` (`make verifica` e `make GUI=OFF`) e testado nos dois front-ends por mim antes dos commits.

* **Claude (Anthropic):** usado como apoio para consultar sintaxe de Qt 6 Widgets e CMake (`BIBLIOTECA_GUI` e `AUTOMOC`), revisar o isolamento entre o núcleo e a GUI e conferir os erros de terminal durante as três quebras obrigatórias.
* **Gemini (Google):** usado para revisar a separação arquitetural do projeto, validar as respostas discursivas (perguntas 9 a 12) e estruturar a documentação (`DECISAO.md` e `README.md`).

**O que precisei corrigir nas sugestões das IAs:**
* **Limpeza no núcleo:** remoção da palavra `"Qt"` de um comentário de cabeçalho no núcleo, para que `grep -rn "Q" include/ src/biblioteca.cpp` (os arquivos do núcleo) retorne vazio.
* **Alvos no `Makefile`:** ajuste na configuração inicial que compilava apenas um executável por padrão, garantindo que `make` gere `terminal` e `janela` e que `make GUI=OFF` compile apenas o terminal.
* **Resposta 12:** correção da primeira explicação sugerida pelo Gemini sobre herança virtual no `QObject`, ajustando o argumento para mostrar que ela unificaria as cópias e faria as duas classes disputarem a mesma identidade.
