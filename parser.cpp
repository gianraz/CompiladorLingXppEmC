#include "parser.h"
#include <iostream>

using namespace std;

Parser::Parser(string input)
{
    scanner = new Scanner(input);
    lToken = nullptr; 
}

Parser::~Parser()
{
    delete scanner;
    if (lToken)
        delete lToken;
}

void Parser::advance()
{
    if (lToken && lToken->name != END_OF_FILE)
        delete lToken;

    lToken = scanner->nextToken();
}

void Parser::match(int t)
{
    if (lToken->name == t || lToken->attribute == t)
    {
        advance();
    }
    else
    {
        cout << "Linha " << scanner->getLine() << ": ";
        cout << "Token inesperado: '" << lToken->lexeme << "'." << endl;
        exit(EXIT_FAILURE);
    }
}

void Parser::run()
{
    advance(); 
    program(); 
    match(END_OF_FILE);

    cout << "Compilacao encerrada com sucesso!" << endl;
}

void Parser::error(string str)
{
    cout << "Linha " << scanner->getLine() << ": Erro Sintatico: " << str << endl;
    exit(EXIT_FAILURE);
}

//--- implementacao das regras da gramatica ---

void Parser::program()
{
    if (lToken->name != CLASS)
    {
        error("Um programa deve comecar com a declaracao 'class'");
    }
    classList();
}

void Parser::classList()
{
    classDecl();
    while (lToken->name == CLASS)
    {
        classDecl();
    }
}

void Parser::classDecl()
{
    match(CLASS);
    match(ID);
    if (lToken->name == EXTENDS)
    {
        advance();
        match(ID);
    }
    classBody();
}

//logica de lookahead ll(k) para 'classbody':
//decide entre vardecl (int x;) ou methoddecl (int x())
//olhando o token *apos* 'type id'.
void Parser::classBody()
{
    match(SEP_LBRACE);

    while (lToken->name != SEP_RBRACE && lToken->name != END_OF_FILE)
    {
        if (lToken->name == CONSTRUCTOR)
        {
            constructDecl();
        }
        else if (lToken->name == INT || lToken->name == STRING || lToken->name == ID)
        {
            type();
            match(ID);

            //decide pelo token '(', ';', ou ','
            if (lToken->name == SEP_LPAREN)
            {
                methodBody();
            }
            else if (lToken->name == SEP_SEMICOLON || lToken->name == SEP_COMMA)
            {
                varDeclOpt(); 
                match(SEP_SEMICOLON);
            }
            else
            {
                error("Esperado '(', ';', ou ',' apos o identificador na declaracao de membro.");
            }
        }
        else
        {
            error("Token inesperado dentro do corpo da classe. Esperado declaracao de variavel, metodo ou construtor.");
        }
    }

    match(SEP_RBRACE);
}

void Parser::varDeclList()
{
    varDecl();
}

void Parser::varDecl()
{
    type();
    match(ID);
    varDeclOpt();
    match(SEP_SEMICOLON);
}

void Parser::varDeclOpt()
{
    if (lToken->name == SEP_COMMA)
    {
        advance();
        match(ID);
        varDeclOpt(); 
    }
}

void Parser::type()
{
    if (lToken->name == INT)
        advance();
    else if (lToken->name == STRING)
        advance();
    else if (lToken->name == ID)
        advance();
    else
        error("Esperado um tipo (int, string, ou id de classe)");
}

void Parser::constructDecl()
{
    match(CONSTRUCTOR);
    methodBody();
}

void Parser::methodBody()
{
    match(SEP_LPAREN);
    paramListOpt();
    match(SEP_RPAREN);
    match(SEP_LBRACE);
    statementsOpt();
    match(SEP_RBRACE);
}

void Parser::paramListOpt()
{
    if (lToken->name == INT || lToken->name == STRING || lToken->name == ID)
    {
        paramList();
    }
}

void Parser::paramList()
{
    param();
    while (lToken->name == SEP_COMMA)
    {
        advance();
        param();
    }
}

void Parser::param()
{
    type();
    match(ID);
}

void Parser::statementsOpt()
{
    //first(statement) check
    if (lToken->name == ID || lToken->name == INT || lToken->name == STRING ||
        lToken->name == PRINT || lToken->name == READ || lToken->name == RETURN ||
        lToken->name == SUPER || lToken->name == IF || lToken->name == FOR ||
        lToken->name == BREAK || lToken->name == SEP_SEMICOLON)
    {
        statements();
    }
}

void Parser::statements()
{
    statement();
    //first(statement) check
    while (lToken->name == ID || lToken->name == INT || lToken->name == STRING ||
           lToken->name == PRINT || lToken->name == READ || lToken->name == RETURN ||
           lToken->name == SUPER || lToken->name == IF || lToken->name == FOR ||
           lToken->name == BREAK || lToken->name == SEP_SEMICOLON)
    {
        statement();
    }
}

//logica de lookahead ll(k) para 'statement'.
//decide entre vardecl (tipoid nomeid;) ou atribstat (lvalue = ...)
//olhando o token *apos* o primeiro id.
void Parser::statement()
{
    switch (lToken->name)
    {
    case ID: 
    {
        //1. copia o primeiro token
        Token firstToken = *lToken;
        
        //2. avanca para o segundo token
        advance();

        //3. decide o caminho
        
        //cenario 1: declaracao de variavel (ex: ponto p;)
        if (lToken->name == ID)
        {
            match(ID); 
            varDeclOpt(); 
            match(SEP_SEMICOLON); 
        }
        //cenario 2: atribuicao (ex: p = ...; ou p.x = ...;)
        else if (lToken->name == OP_ASSIGN || lToken->name == SEP_DOT || lToken->name == SEP_LBRACKET)
        {
            lValueComp(); 
            match(OP_ASSIGN); 

            //logica de lookahead ll(k) para atribuicao (regra 23)
            //decide entre allocexpression ou expression
            
            //first(allocexpression) = { new, int, string, id }
            if (lToken->name == NEW || lToken->name == INT || lToken->name == STRING)
            {
                allocExpression();
            }
            else if (lToken->name == ID)
            {
                //ambiguidade: 'id [...]' (alloc) vs 'id ...' (expr)
                Token idToken = *lToken; 
                advance();               
                
                if (lToken->name == SEP_LBRACKET)
                {
                    //e 'id [' (allocexpression -> type [ expression ])
                    //in-line da regra 35
                    match(SEP_LBRACKET); 
                    expression();
                    match(SEP_RBRACKET); 
                }
                else
                {
                    //e 'id' ... (expression -> factor -> lvalue)
                    //in-line do inicio de expression()
                    lValueComp(); 
                    
                    //in-line do resto de numexpression() e expression()
                    while (lToken->name == OP_MUL || lToken->name == OP_DIV || lToken->name == OP_MOD)
                    {
                        advance();
                        unaryExpression();
                    }
                    while (lToken->name == OP_ADD || lToken->name == OP_SUB)
                    {
                        advance();
                        term();
                    }
                    if (lToken->name == OP_LT || lToken->name == OP_GT ||
                        lToken->name == OP_LE || lToken->name == OP_GE ||
                        lToken->name == OP_EQ || lToken->name == OP_NE)
                    {
                        advance(); 
                        numExpression();
                    }
                }
            }
            else
            {
                //e expression (comeca com '+', '-', literal, etc.)
                expression();
            }
            
            match(SEP_SEMICOLON); 
        }
        else
        {
            error("Token inesperado apos identificador em um statement. Esperado id (para declaracao) ou '=', '.', '[' (para atribuicao).");
        }
        
        break;
    }

    //--- outros casos do statement (sem ambiguidade) ---

    case INT:
    case STRING:
        varDeclList(); 
        break;

    case PRINT:
        printStat();
        match(SEP_SEMICOLON);
        break;
    case READ:
        readStat();
        match(SEP_SEMICOLON);
        break;
    case RETURN:
        returnStat();
        match(SEP_SEMICOLON);
        break;
    case SUPER:
        superStat();
        match(SEP_SEMICOLON);
        break;
    case IF:
        ifStat();
        break;
    case FOR:
        forStat();
        break;
    case BREAK:
        advance();
        match(SEP_SEMICOLON);
        break;
    case SEP_SEMICOLON: //statement vazio
        advance();
        break;
    default:
        error("Esperado um statement");
    }
}

//usado apenas dentro do 'for'
void Parser::atribStat()
{
    lValue();
    match(OP_ASSIGN);
    
    //logica simplificada para 'for'
    if(lToken->name == NEW)
    {
        allocExpression();
    } else {
        expression();
    }
}

void Parser::printStat()
{
    match(PRINT);
    expression();
}

void Parser::readStat()
{
    match(READ);
    lValue();
}

void Parser::returnStat()
{
    match(RETURN);
    expression();
}

void Parser::superStat()
{
    match(SUPER);
    match(SEP_LPAREN);
    argListOpt();
    match(SEP_RPAREN);
}

void Parser::ifStat()
{
    match(IF);
    match(SEP_LPAREN);
    expression();
    match(SEP_RPAREN);
    match(SEP_LBRACE);
    statements();
    match(SEP_RBRACE);

    if (lToken->name == ELSE)
    {
        advance();
        match(SEP_LBRACE);
        statements();
        match(SEP_RBRACE);
    }
}

void Parser::forStat()
{
    match(FOR);
    match(SEP_LPAREN);
    atribStatOpt();
    match(SEP_SEMICOLON); 
    expressionOpt();
    match(SEP_SEMICOLON);
    atribStatOpt();
    match(SEP_RPAREN);
    match(SEP_LBRACE);
    statements();
    match(SEP_RBRACE);
}

void Parser::atribStatOpt()
{
    if (lToken->name == ID) 
    {
        atribStat();
    }
}

void Parser::expressionOpt()
{
    if (lToken->name == OP_ADD || lToken->name == OP_SUB ||
        lToken->name == INTEGER_LITERAL || lToken->name == STRING_LITERAL ||
        lToken->name == ID || lToken->name == SEP_LPAREN)
    {
        expression();
    }
}

void Parser::lValue()
{
    match(ID);
    lValueComp();
}

//logica recursiva para 'correntes' (ex: obj.metodo().array[i])
void Parser::lValueComp()
{
    if (lToken->name == SEP_DOT)
    {
        advance();
        match(ID);
        if (lToken->name == SEP_LPAREN)
        {
            //chamada de metodo: . id ( arglistopt )
            advance();
            argListOpt();
            match(SEP_RPAREN);
            lValueComp(); 
        }
        else
        {
            //acesso a membro: . id
            lValueComp(); 
        }
    }
    else if (lToken->name == SEP_LBRACKET)
    {
        //acesso a array: [ expression ]
        advance();
        expression();
        match(SEP_RBRACKET);
        lValueComp(); 
    }
}

void Parser::expression()
{
    numExpression();
    //operadores relacionais
    if (lToken->name == OP_LT || lToken->name == OP_GT ||
        lToken->name == OP_LE || lToken->name == OP_GE ||
        lToken->name == OP_EQ || lToken->name == OP_NE)
    {
        advance(); 
        numExpression();
    }
}

void Parser::allocExpression()
{
    if (lToken->name == NEW)
    {
        //new id (...)
        advance();
        match(ID);
        match(SEP_LPAREN);
        argListOpt();
        match(SEP_RPAREN);
    }
    else if (lToken->name == INT || lToken->name == STRING || lToken->name == ID)
    {
        //type [ expression ]
        type();
        match(SEP_LBRACKET);
        expression();
        match(SEP_RBRACKET);
    }
    else
    {
        error("Esperado 'new' ou um tipo na expressao de alocacao");
    }
}

//trata precedencia de operadores (+, -)
void Parser::numExpression()
{
    term();
    while (lToken->name == OP_ADD || lToken->name == OP_SUB)
    {
        advance();
        term();
    }
}

//trata precedencia de operadores (*, /, %)
void Parser::term()
{
    unaryExpression();
    while (lToken->name == OP_MUL || lToken->name == OP_DIV || lToken->name == OP_MOD)
    {
        advance();
        unaryExpression();
    }
}

void Parser::unaryExpression()
{
    if (lToken->name == OP_ADD || lToken->name == OP_SUB)
    {
        advance();
    }
    factor();
}

void Parser::factor()
{
    switch (lToken->name)
    {
    case INTEGER_LITERAL:
        advance();
        break;
    case STRING_LITERAL:
        advance();
        break;
    case ID: 
        lValue();
        break;
    case SEP_LPAREN: 
        advance();
        expression();
        match(SEP_RPAREN);
        break;
    default:
        error("Esperado um fator (literal, id, ou expressao entre parenteses)");
    }
}

void Parser::argListOpt()
{
    if (lToken->name == OP_ADD || lToken->name == OP_SUB ||
        lToken->name == INTEGER_LITERAL || lToken->name == STRING_LITERAL ||
        lToken->name == ID || lToken->name == SEP_LPAREN)
    {
        argList();
    }
}

void Parser::argList()
{
    expression();
    while (lToken->name == SEP_COMMA)
    {
        advance();
        expression();
    }
}