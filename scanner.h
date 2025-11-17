#ifndef SCANNER_H
#define SCANNER_H

#include <fstream>
#include <string>
#include <map> // Necessário para o mapa de palavras reservadas
#include "token.h"

using namespace std;

class Scanner
{
private:
    string input; //armazena o texto de entrada
    int pos;      //posição atual
    int line;     //linha atual

    //mapa para palavras reservadas 
    map<string, int> reservedWords;

public:
    //construtor
    Scanner(string);

    int getLine();

    //método que retorna o próximo token da entrada
    Token *nextToken();

    //método para reportar erros
    void lexicalError(string);
};

#endif // SCANNER_H