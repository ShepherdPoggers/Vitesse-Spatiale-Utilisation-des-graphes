#include "game.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

Game::Game(const string& unFichierTransaction) : fichierTransaction(unFichierTransaction)
{
}

void Game::ChargerTransaction()
{
    ifstream fichier(fichierTransaction);
    if (!fichier)
        throw invalid_argument("Impossible d'ouvrir le fichier : " + fichierTransaction);

    string ligne;
    while (getline(fichier, ligne))
    {
        Transaction t;
        istringstream flux(ligne);
        int compteur = 0;
        string element;
        while (flux >> element)
        {
            if (compteur == 0)
                t.operation = element;
            else
                t.parametres.push_back(element);
            compteur++;
        }

        if (compteur > 0)
            transactions.push_back(t);
    }
    if (fichier.bad())
        throw runtime_error("Erreur de lecture du fichier : " + fichierTransaction);
}

void Game::ChargerPlanetes(const string& fichier)
{
    ifstream entree(fichier);
    if (!entree)
        throw runtime_error("Impossible d'ouvrir le fichier de planetes : " + fichier);

    vector<planete> nouvellesPlanetes;
    string ligne;
    int numeroLigne = 0;
    while (getline(entree, ligne)) {
        ++numeroLigne;
        istringstream champs(ligne);
        champs >> ws;
        if (!champs.eof()) {
            string nom, nation;
            double x, y, prixEssence;
            int population;
            if (!(champs >> nom >> x >> y >> population >> nation >> prixEssence))
                throw runtime_error("Planete invalide dans " + fichier
                                         + ", ligne " + to_string(numeroLigne));
            champs >> ws;
            if (!champs.eof())
                throw runtime_error("Champs en trop dans " + fichier
                                         + ", ligne " + to_string(numeroLigne));

            nouvellesPlanetes.emplace_back(nom, x, y, population, nation, prixEssence);
        }
    }
    if (entree.bad())
        throw runtime_error("Erreur de lecture du fichier : " + fichier);

    planetes.swap(nouvellesPlanetes);
}

void Game::ChargerVaisseaux(const string& fichier)
{
    ifstream entree(fichier);
    if (!entree)
        throw runtime_error("Impossible d'ouvrir le fichier de vaisseaux : " + fichier);

    vector<vaisseaux> nouveauxVaisseaux;
    string ligne;
    int numeroLigne = 0;
    while (getline(entree, ligne)) {
        ++numeroLigne;
        istringstream champs(ligne);
        champs >> ws;
        if (!champs.eof()) {
            string modele;
            double capaciteEssence;
            if (!(champs >> modele >> capaciteEssence))
                throw runtime_error("Vaisseau invalide dans " + fichier
                                         + ", ligne " + to_string(numeroLigne));
            champs >> ws;
            if (!champs.eof())
                throw runtime_error("Champs en trop dans " + fichier
                                         + ", ligne " + to_string(numeroLigne));

            nouveauxVaisseaux.emplace_back(modele, capaciteEssence);
        }
    }
    if (entree.bad())
        throw runtime_error("Erreur de lecture du fichier : " + fichier);

    typesVaisseaux.swap(nouveauxVaisseaux);
}


void Game::exectuer()
{
    ChargerTransaction();
    string param;
    for(const Transaction& t : transactions)
    {
        param = t.operation;
        if(param == "#P")
        {
           ChargerPlanetes(t.parametres[0]);
        }
        else if(param == "#V")
        {
            ChargerVaisseaux(t.parametres[0]);
        }
        else if(param == "?1")
        {
            
        }
        else if(param == "?2")
        {
            // À compléter : traiter la requête ?2.
        }
        else if(param == "?3")
        {
            // À compléter : traiter la requête ?3.
        }
        else if(param == "/")
        {
            // À compléter : traiter la commande /.
        }
        else if(param == "!S")
        {
            // À compléter : traiter la commande !S.
        }
        else if(param == "&")
        {
            // À compléter : traiter la commande &.
        }
    }




}
