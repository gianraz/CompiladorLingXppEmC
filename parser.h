#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"

class Parser
{
private:
    Scanner *scanner;
    Token *lToken; //lookahead token

    void advance();
    void match(int);

public:
    Parser(string);
    ~Parser(); //destrutor para limpar a memória
    void run();

    //funções da Gramática (uma para cada não-terminal)
    void program();
    void classList();
    void classDecl();
    void classBody();
    void varDeclList();
    void varDecl();
    void varDeclOpt();
    void type();
    void constructDecl();
    void methodBody();
    void paramListOpt();
    void paramList();
    void param();
    void statementsOpt();
    void statements();
    void statement();
    void atribStat();
    void printStat();
    void readStat();
    void returnStat();
    void superStat();
    void ifStat();
    void forStat();
    void atribStatOpt();
    void expressionOpt();
    void lValue();
    void lValueComp();
    void expression();
    void allocExpression();
    void numExpression();
    void term();
    void unaryExpression();
    void factor();
    void argListOpt();
    void argList();

    //Função de erro
    void error(string);
};

#endif // PARSER_H