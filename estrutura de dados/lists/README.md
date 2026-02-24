# 📚 Estruturas de Listas em C

Este repositório contém implementações genéricas de diferentes tipos de ***listas em linguagem C***, organizadas de forma modular para facilitar reutilização, manutenção e estudo de estruturas de dados.

## 📂 Estrutura do Repositório
```
📁 lists/
│      📘 README.md
|      📜 MakeFile
|
├──  📁 include/
│   │      📑 genericFunctions_Lists.h
│   │      📑 utils.h
│   │
└──  📁 src/
    │      📄 utils.c
    │
    ├──  📁 DoublyCircularList/
    │   ├──  📁 include/
    │   │      📑 doublyCircularList.h
    │   └──  📁 src/
    │          📄 doublyLinkedCircularList_Ops.c
    │          📄 doublyLinkedCircularList_Utils.c
    │
    ├──  📁 DoublyLinkedList/
    │   ├──  📁 include/
    │   │      📑 doubleLinkedList.h
    │   └──  📁 src/
    │          📄 doublyLinkedList_Ops.c
    │          📄 doublyLinkedList_Utils.c
    │
    ├──  📁 SinglyCircularList/
    │   ├──  📁 include/
    │   │      📑 singlyCircularList.h
    │   └── src/
    │        📁 GenericFunc.h
    │          📄 singlyCircularList_Utils.c
    │          📄 singlyLinkedCircularList_Ops.c
    │
    └──  📁 SinglyLinkedList/
        ├──  📁 include/
        │      📑 singlyLinkedList.h
        └──  📁 src/
               📄 singlyLinkedList_Ops.c
               📄 singlyLinkedList_Utils.c
```

---

## 🧩 Tipos de Listas Implementadas

- Lista Simplesmente Encadeada (***Singly Linked List***)
- Lista Duplamente Encadeada (***Doubly Linked List***)
- Lista Circular Simples (***Singly Circular List***)
- Lista Circular Duplamente Encadeada (***Doubly Circular List***)

Cada implementação é dividida em:
- `include/` → arquivos de cabeçalho (.h)
- `src/` → arquivos de implementação (.c)

---

## ⚙️ Funcionalidades

As listas suportam operações como:
- Criação e liberação de memória
- Inserção de elementos
- Remoção de elementos
- Percurso e manipulação da lista
- Funções utilitárias e genéricas para reaproveitamento de código

O arquivo `GenericFunc.h` contém funções auxiliares reutilizadas entre diferentes tipos de listas.