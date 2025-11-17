#include "parser.h"
#include <iostream> //necessário para cout

using namespace std; //necessário para cout

int main(int argc, char *argv[])
{
    // verifica se foi executado corretamente
    // essa main espera receber o nome do arquivo a ser
    // executado na linha de comando.
    if (argc != 2)
    {
        cout << "Uso: ./compiler nome_arquivo.mj\n";
        return 1;
    }

    Parser *parser = new Parser(argv[1]);

    parser->run();

    delete parser; //libera a memória alocada

    return 0;
}