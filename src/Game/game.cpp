#include "game.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include "Parcours.h"

using namespace std;

Game::Game(const string &unFichierTransaction) : fichierTransaction(unFichierTransaction)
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

void Game::ChargerPlanetes(const string &fichier)
{
    ifstream entree(fichier);
    if (!entree)
        throw runtime_error("Impossible d'ouvrir le fichier de planetes : " + fichier);

    vector<Planete> nouvellesPlanetes;
    string ligne;
    int numeroLigne = 0;
    while (getline(entree, ligne))
    {
        ++numeroLigne;
        istringstream champs(ligne);
        champs >> ws;
        if (!champs.eof())
        {
            string nom, nation;
            double x, y, prixEssence;
            int population;
            if (!(champs >> nom >> x >> y >> population >> nation >> prixEssence))
                throw runtime_error("Planete invalide dans " + fichier + ", ligne " + to_string(numeroLigne));
            champs >> ws;
            if (!champs.eof())
                throw runtime_error("Champs en trop dans " + fichier + ", ligne " + to_string(numeroLigne));

            nouvellesPlanetes.emplace_back(nom, x, y, population, nation, prixEssence);
        }
    }
    if (entree.bad())
        throw runtime_error("Erreur de lecture du fichier : " + fichier);

    planetes.swap(nouvellesPlanetes);
    carte = new Graphe<Planete>(planetes);
}

void Game::ChargerVaisseaux(const string &fichier)
{
    ifstream entree(fichier);
    if (!entree)
        throw runtime_error("Impossible d'ouvrir le fichier de vaisseaux : " + fichier);

    vector<Vaisseaux> nouveauxVaisseaux;
    string ligne;
    int numeroLigne = 0;
    while (getline(entree, ligne))
    {
        ++numeroLigne;
        istringstream champs(ligne);
        champs >> ws;
        if (!champs.eof())
        {
            string modele;
            double capaciteEssence;
            if (!(champs >> modele >> capaciteEssence))
                throw runtime_error("Vaisseau invalide dans " + fichier + ", ligne " + to_string(numeroLigne));
            champs >> ws;
            if (!champs.eof())
                throw runtime_error("Champs en trop dans " + fichier + ", ligne " + to_string(numeroLigne));

            nouveauxVaisseaux.emplace_back(modele, capaciteEssence);
        }
    }
    if (entree.bad())
        throw runtime_error("Erreur de lecture du fichier : " + fichier);

    typesVaisseaux.swap(nouveauxVaisseaux);
}

const Vaisseaux &Game::trouverVaisseau(const string &unString) const
{
    for (size_t i = 0; i < typesVaisseaux.size(); i++)
    {
        if (typesVaisseaux[i] == unString)
            return typesVaisseaux[i];
    }

    throw invalid_argument("Le modèle de vaissau recherché n'existe pas");
}

const Planete &Game::trouverPlanet(const string &unString) const
{
    for (size_t i = 0; i < planetes.size(); i++)
    {
        if (planetes[i] == unString)

            return planetes[i];
    }

    throw invalid_argument("La planète recherché n'existe pas");
}

void Game::construireGraph(const Vaisseaux &v)
{
    reinitialiserMarques(*carte);
    carte->effacerAretes();
    size_t size = planetes.size();
    double distancePermise = v.getCapaciteEssence();
    double distance;
    for (size_t i = 0; i < size; i++)
    {
        const Planete &p1 = planetes[i];
        for (size_t j = i + 1; j < size; j++)
        {
            const Planete &p2 = planetes[j];
            distance = Planete::calculerDistance(p1, p2);
            if (distance <= distancePermise)
            {
                carte->definirArete(i, j, distance);
                carte->definirArete(j, i, distance);
            }
        }
    }
}

void Game::trouverSiChemin(const std::string &vNom, const std::string &p1Nom, const std::string &p2Nom)
{
    const Vaisseaux v = trouverVaisseau(vNom);
    const Planete p1 = trouverPlanet(p1Nom);
    const Planete p2 = trouverPlanet(p2Nom);
    construireGraph(v);
    int indiceP1 = carte->trouverIndice(p1);
    int indiceP2 = carte->trouverIndice(p2);

    BFS(*carte, indiceP1, [](int) {});
    if (carte->obtenirMarque(indiceP2) == VISITE)
        cout << "Un chemin existe entre " << p1 << " et " << p2 << endl;
    else
        cout << "Aucun chemin n'existe entre " << p1 << " et " << p2 << endl;
}

void Game::trouverPlusCourtChemin(const std::string &vNom, const std::string &p1Nom, const std::string &p2Nom)
{
    const Vaisseaux v = trouverVaisseau(vNom);
    const Planete p1 = trouverPlanet(p1Nom);
    const Planete p2 = trouverPlanet(p2Nom);
    construireGraph(v);
    int indiceP1 = carte->trouverIndice(p1);
    int indiceP2 = carte->trouverIndice(p2);
    double poids = 0;
    vector<int> solution = dijkstra(*carte, indiceP1, indiceP2, poids);
    if (carte->obtenirMarque(indiceP2) == VISITE)
    {
        for(const int& i : solution)
        {
            cout << planetes[i] << "--> ";
        }
        cout << endl;
    }
    else
        cout << "Aucun chemin n'existe entre " << p1 << " et " << p2 << endl;
}

void Game::exectuer()
{
    ChargerTransaction();
    string param;
    for (const Transaction &t : transactions)
    {
        param = t.operation;
        if (param == "#P")
        {
            ChargerPlanetes(t.parametres[0]);
        }
        else if (param == "#V")
        {
            ChargerVaisseaux(t.parametres[0]);
        }
        else if (param == "?1")
        {
            trouverSiChemin(t.parametres[0], t.parametres[1], t.parametres[2]);
        }
        else if (param == "?2")
        {
            trouverPlusCourtChemin(t.parametres[0], t.parametres[1], t.parametres[2]);
        }
        else if (param == "?3")
        {
            // À compléter : traiter la requête ?3.
        }
        else if (param == "/")
        {
            // À compléter : traiter la commande /.
        }
        else if (param == "!S")
        {
            // À compléter : traiter la commande !S.
        }
        else if (param == "&")
        {
            // À compléter : traiter la commande &.
        }
    }
}
