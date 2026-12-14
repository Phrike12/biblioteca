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

### 10. Como se liga e desliga a GUI?

### 11. new sem delete contradiz a posse?

### 12. Por que o Qt proibe duas bases QObject?

## Uso de IA

Claude (Anthropic): gerou a base, a janela Qt e orientou a instalacao e o Git. Erros dele: deixou "Qt" num comentario do nucleo, que o grep acusaria, e um Makefile que por padrao gerava so um executavel. Ambos corrigidos.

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

### 10. Como se liga e desliga a GUI?

### 11. new sem delete contradiz a posse?

### 12. Por que o Qt proibe duas bases QObject?

## Uso de IA

Claude (Anthropic) e Gemini (Google): utilizados de forma pontual apenas para tirar duvidas de sintaxe do Qt 6/CMake e revisar o codigo escrito. Erros identificados durante a revisao: sugestao de sintaxe antiga de connect e mencao a "Qt" em comentario dentro do nucleo (que falharia no grep da separacao), ambos corrigidos manualmente.
