# Trabalho Prático de Compiladores I - X++

Este repositório contém os códigos-fonte para o compilador da linguagem X++, o compilador implementa as três primeiras etapas de compilação:
1.  **Analisador Léxico:** Reconhece os tokens da linguagem (`scanner.cpp`).
2.  **Analisador Sintático:** Valida a gramática (parser descendente preditivo) (`parser.cpp`).
3.  **Tabela de Símbolos:** Utilizada para diferenciar palavras reservadas de identificadores (`scanner.cpp`).

---

* Gian Guilherme Carvalho Nunes

---


### Compilação
As instruções de compilação seguem exatamente o que foi especificado na descrição do trabalho.

Para compilar, utilize o `g++` reunindo todos os arquivos `.cpp`. O executável será nomeado `xpp_compiler`.

```bash
g++ *.cpp -o xpp_compiler