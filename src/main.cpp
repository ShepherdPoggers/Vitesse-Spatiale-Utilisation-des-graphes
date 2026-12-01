#include <cassert>
#include <iostream>
#include <stdexcept>
#include "game.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        cerr << "Utilisation : " << argv[0] << " fichierTransactions.txt\n";
        return 1;
    }

    try
    {
        Game jeu(argv[1]);
        jeu.exectuer();
    }
    catch (const std::exception &e)
    {
        cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
    return 0;
}
