#ifndef TOKEN_H
#define TOKEN_H

#include <iostream>
#include <ctype.h> //Funções de caracteres
#include <string>

using namespace std;

// Enum com todos os nomes de tokens da linguagem X++
enum Names
{
    UNDEF,

    // Palavras Reservadas
    CLASS,
    EXTENDS,
    INT,
    STRING,
    BREAK,
    PRINT,
    READ,
    RETURN,
    SUPER,
    IF,
    ELSE,
    FOR,
    NEW,
    CONSTRUCTOR,

    // Literais
    ID,                // Identificador
    INTEGER_LITERAL, // Inteiro
    STRING_LITERAL,  // String

    // Operadores
    OP_LT,     // <
    OP_GT,     // >
    OP_LE,     // <=
    OP_GE,     // >=
    OP_ADD,    // +
    OP_SUB,    // -
    OP_MUL,    // *
    OP_DIV,    // /
    OP_MOD,    // %
    OP_ASSIGN, // =
    OP_EQ,     // ==
    OP_NE,     // !=

    // Separadores
    SEP_LPAREN,   // (
    SEP_RPAREN,   // )
    SEP_LBRACKET, // [
    SEP_RBRACKET, // ]
    SEP_LBRACE,   // {
    SEP_RBRACE,   // }
    SEP_SEMICOLON, // ;
    SEP_COMMA,    // ,
    SEP_DOT,      // .

    // Fim de Arquivo
    END_OF_FILE
};

class Token
{
public:
    int name;
    int attribute;
    string lexeme;

    Token(int name)
    {
        this->name = name;
        attribute = UNDEF;
    }

    Token(int name, string l)
    {
        this->name = name;
        attribute = UNDEF;
        lexeme = l;
    }

    Token(int name, int attr)
    {
        this->name = name;
        attribute = attr;
    }
};

#endif 