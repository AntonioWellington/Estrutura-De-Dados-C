# 📥 Fila

- 📌 Este diretório contém implementações de dius tipos de **filas**.
- ♻️ O código foi organizado para facilitar reutilização e manutenção, utilizando um  arquivo de cabeçalho comum (`filas.h`).

---

## 🧩 Estruturas implementadas

- 🔗 fila simplesmente encadeada
- 🔗🔗 fila duplamente encadeada

---

## 🗃️ Estrutura do diretório

```bash
fila/
├── doubly_linked_queue.c
├── simple_queue.c
├── queue.h
└── README.md 
```

---

## 📝 filas.h

O arquivo `queue.h` centraliza:
- Definições das estruturas (`struct`)
- Protótipos das funções
- Inclusões padrão necessárias

Isso evita duplicação de código e mantém as implementações consistentes.

---

## ⚙️ Funcionalidades comuns

As filas podem conter funções como:
- ➕📦 Enfilherar;
- ➖📦 Desenfilerar;
- 🖨️ Impressão;
- ❌ Destruição de fila;
- 📊 Tamanho da fila;
- 📦 inicialização da fila;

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