# 📚 Pilha

- 📌 Este diretório contém implementações de uma **pilha**.
- ♻️ O código foi organizado para facilitar reutilização e manutenção, utilizando um  arquivo de cabeçalho comum (`pilha.h`).

---

## 🧩 Estruturas implementadas

- 🔗 pilha

---

## 🗃️ Estrutura do diretório

```bash
pilha/
├── stack.c
├── stack.h
└── README.md 
```

---

## 📝 pilha.h

O arquivo `pilha.h` centraliza:
- Definições das estruturas (`struct`)
- Protótipos das funções
- Inclusões padrão necessárias

Isso evita duplicação de código e mantém as implementações consistentes.

---

## ⚙️ Funcionalidades comuns

A pilha podem conter funções como:
- ➕📦 Empilhar;
- ➖📦 Desempilhar;
- 🖨️ Impressão;
- ❌ Destruição de pilha;
- 📊 Tamanho da pilha;
- 📦 inicialização da pilha;

---

## 🛠️ Compilação

- Exemplo usando `gcc`:

```bash
gcc lista_simples.c -o lista_simples
```
- Ou compilando muitos arquivos exemplo:

```bash 
gcc lista_simples.c lista_dupla.c lista_circular.c -o listas
```