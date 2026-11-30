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

    Game *jeu = new Game(argv[1]);
    jeu->exectuer();
    delete jeu;
    return 0;
}