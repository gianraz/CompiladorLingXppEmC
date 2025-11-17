#include "scanner.h"
#include <iostream>

using namespace std;

//construtor que recebe uma string com o nome do arquivo
// de entrada e preenche input com seu conteúdo.
Scanner::Scanner(string inputFileName)
{
    pos = 0;
    line = 1;

    //nicializa o mapa de palavras reservadas (Etapa 3)
    reservedWords["class"] = CLASS;
    reservedWords["extends"] = EXTENDS;
    reservedWords["int"] = INT;
    reservedWords["string"] = STRING;
    reservedWords["break"] = BREAK;
    reservedWords["print"] = PRINT;
    reservedWords["read"] = READ;
    reservedWords["return"] = RETURN;
    reservedWords["super"] = SUPER;
    reservedWords["if"] = IF;
    reservedWords["else"] = ELSE;
    reservedWords["for"] = FOR;
    reservedWords["new"] = NEW;
    reservedWords["constructor"] = CONSTRUCTOR;

    ifstream inputFile(inputFileName, ios::in);
    string lineContent;

    if (inputFile.is_open())
    {
        while (getline(inputFile, lineContent))
        {
            this->input.append(lineContent + '\n');
        }
        inputFile.close();
    }
    else
    {
        cout << "Erro: Nao foi possivel abrir o arquivo '" << inputFileName << "'\n";
        exit(EXIT_FAILURE);
    }
}

int Scanner::getLine()
{
    return line;
}

//mettodo que retorna o próximo token da entrada
Token *Scanner::nextToken()
{
    string lexeme;
    Token *tok;
    char c;

    while (pos < input.length())
    {
        c = input[pos];

        // 1. Ignorar espaços em branco e newlines
        if (isspace(c))
        {
            if (c == '\n')
                line++;
            pos++;
            continue;
        }

        // 2. Ignorar comentários
        if (c == '/')
        {
            //comentário de linha
            if (input[pos + 1] == '/')
            {
                pos += 2;
                while (pos < input.length() && input[pos] != '\n')
                {
                    pos++;
                }
                if (pos < input.length() && input[pos] == '\n')
                {
                    line++;
                    pos++;
                }
                continue;
            }
            //comentário de bloco
            else if (input[pos + 1] == '*')
            {
                pos += 2;
                while (pos < input.length() - 1)
                {
                    if (input[pos] == '*' && input[pos + 1] == '/')
                    {
                        pos += 2;
                        break; //fim do comentário de bloco
                    }
                    if (input[pos] == '\n')
                    {
                        line++;
                    }
                    pos++;
                }
                if (pos >= input.length() - 1)
                {
                    lexicalError("Comentario de bloco nao fechado");
                }
                continue;
            }
            //se não for comentário, é operador de divisão
            else
            {
                pos++;
                return new Token(OP_DIV, "/");
            }
        }

        // 3. Reconhecer Identificadores e Palavras Reservadas
        if (isalpha(c) || c == '_')
        {
            lexeme = c;
            pos++;
            while (pos < input.length() && (isalnum(input[pos]) || input[pos] == '_'))
            {
                lexeme += input[pos];
                pos++;
            }

            //Checa se é palavra reservada
            if (reservedWords.count(lexeme))
            {
                return new Token(reservedWords[lexeme], lexeme);
            }
            //senão, é um ID
            return new Token(ID, lexeme);
        }

        // 4. Reconhecer INTEGER_LITERAL
        if (isdigit(c))
        {
            lexeme = c;
            pos++;
            while (pos < input.length() && isdigit(input[pos]))
            {
                lexeme += input[pos];
                pos++;
            }
            return new Token(INTEGER_LITERAL, lexeme);
        }

        // 5. Reconhecer STRING_LITERAL
        if (c == '"')
        {
            pos++; //consome o " inicial
            lexeme = "";
            while (pos < input.length() && input[pos] != '"')
            {
                if (input[pos] == '\n')
                {
                    lexicalError("String literal nao pode conter quebra de linha");
                }
                lexeme += input[pos];
                pos++;
            }
            if (pos == input.length())
            {
                lexicalError("String literal nao fechada");
            }
            pos++; //consome o " final
            return new Token(STRING_LITERAL, lexeme);
        }

        // 6. Reconhecer Operadores
        switch (c)
        {
        case '<':
            pos++;
            if (pos < input.length() && input[pos] == '=')
            {
                pos++;
                return new Token(OP_LE, "<=");
            }
            return new Token(OP_LT, "<");
        case '>':
            pos++;
            if (pos < input.length() && input[pos] == '=')
            {
                pos++;
                return new Token(OP_GE, ">=");
            }
            return new Token(OP_GT, ">");
        case '=':
            pos++;
            if (pos < input.length() && input[pos] == '=')
            {
                pos++;
                return new Token(OP_EQ, "==");
            }
            return new Token(OP_ASSIGN, "=");
        case '!':
            pos++;
            if (pos < input.length() && input[pos] == '=')
            {
                pos++;
                return new Token(OP_NE, "!=");
            }
            lexicalError("Caractere '!' inesperado");
            break;
        case '+':
            pos++;
            return new Token(OP_ADD, "+");
        case '-':
            pos++;
            return new Token(OP_SUB, "-");
        case '*':
            pos++;
            return new Token(OP_MUL, "*");
        case '%':
            pos++;
            return new Token(OP_MOD, "%");
        }

        // 7. Reconhecer Separadores
        switch (c)
        {
        case '(':
            pos++;
            return new Token(SEP_LPAREN, "(");
        case ')':
            pos++;
            return new Token(SEP_RPAREN, ")");
        case '[':
            pos++;
            return new Token(SEP_LBRACKET, "[");
        case ']':
            pos++;
            return new Token(SEP_RBRACKET, "]");
        case '{':
            pos++;
            return new Token(SEP_LBRACE, "{");
        case '}':
            pos++;
            return new Token(SEP_RBRACE, "}");
        case ';':
            pos++;
            return new Token(SEP_SEMICOLON, ";");
        case ',':
            pos++;
            return new Token(SEP_COMMA, ",");
        case '.':
            pos++;
            return new Token(SEP_DOT, ".");
        }

        // 8. Caractere inválido
        lexicalError("Caractere inválido: '" + string(1, c) + "'");
    }

    // Fim do arquivo
    return new Token(END_OF_FILE);
}

void Scanner::lexicalError(string msg)
{
    cout << "Linha " << line << ": Erro Léxico: " << msg << endl;
    exit(EXIT_FAILURE);
}