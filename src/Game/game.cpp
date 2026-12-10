#include "game.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <utility>
#include <iomanip>
#include "Parcours.h"

using namespace std;

Conflit::Conflit(string premiereNation, string secondeNation)
    : nation1(std::move(premiereNation)), nation2(std::move(secondeNation))
{
    if (nation1 == nation2)
        throw invalid_argument("Une nation ne peut pas être en conflit avec elle même");
}

const string &Conflit::getNation1() const
{
    return nation1;
}

const string &Conflit::getNation2() const
{
    return nation2;
}

void Conflit::afficher() const
{
    cout << nation1 << " est en conflit avec " << nation2 << endl;
}

bool Conflit::operator==(const string &uneNation) const
{
    return uneNation == nation1 || uneNation == nation2;
}

bool Conflit::operator==(const Conflit &autre) const
{
    return oppose(autre.nation1, autre.nation2);
}

bool Conflit::oppose(const string &premiereNation, const string &secondeNation) const
{
    return (nation1 == premiereNation && nation2 == secondeNation) || (nation1 == secondeNation && nation2 == premiereNation);
}

ostream &operator<<(ostream &os, const Conflit &conflit)
{
    return os << "CONFLIT " << conflit.nation1 << " " << conflit.nation2;
}

Game::Game(const string &unFichierTransaction) : fichierTransaction(unFichierTransaction)
{
}

void Game::ecrireConflits(std::ostream &message) const
{
    for (const Conflit &c : conflits)
    {
        message << c << endl;
    }
}

void Game::verifierChargement() const
{
    if (planetes.empty() || typesVaisseaux.empty())
        throw runtime_error("Chargez les planetes (#P) et les vaisseaux (#V) avant cette commande");
}

void Game::verifierNombreParametres(std::size_t nombreAttendu, const std::vector<std::string> &parametres) const
{
    if (parametres.size() != nombreAttendu)
        throw invalid_argument("Nombre de parametres invalide : " + to_string(nombreAttendu) + " attendu(s), " + to_string(parametres.size()) + " recu(s)");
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
    string lastPlanet = fichierPlanet;
    if (!entree)
        throw runtime_error("Impossible d'ouvrir le fichier de planetes : " + fichier);

    vector<Planete> nouvellesPlanetes;
    fichierPlanet = fichier;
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
            int64_t population;
            if (!(champs >> nom >> x >> y >> population >> nation >> prixEssence))
            {
                fichierPlanet = lastPlanet;
                throw runtime_error("Planete invalide dans " + fichier + ", ligne " + to_string(numeroLigne));
            }
            champs >> ws;
            if (!champs.eof())
            {
                fichierPlanet = lastPlanet;

                throw runtime_error("Champs en trop dans " + fichier + ", ligne " + to_string(numeroLigne));
            }

            nouvellesPlanetes.emplace_back(nom, x, y, population, nation, prixEssence);
        }
    }
    if (entree.bad())
        throw runtime_error("Erreur de lecture du fichier : " + fichier);

    planetes.swap(nouvellesPlanetes);
    carte = std::make_unique<Graphe<Planete>>(planetes);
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
            double prixLocation = 0.0;
            if (!(champs >> modele >> capaciteEssence))
                throw runtime_error("Vaisseau invalide dans " + fichier + ", ligne " + to_string(numeroLigne));
            champs >> ws;
            if (!champs.eof())
            {
                if (!(champs >> prixLocation))
                    throw runtime_error("Prix de location invalide dans " + fichier + ", ligne " + to_string(numeroLigne));
                champs >> ws;
            }
            if (!champs.eof())
                throw runtime_error("Champs en trop dans " + fichier + ", ligne " + to_string(numeroLigne));

            nouveauxVaisseaux.emplace_back(modele, capaciteEssence, prixLocation);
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

void Game::construireGraph(const Vaisseaux &v, bool avecCout)
{
    Parcours::reinitialiserMarques(*carte);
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

            bool enConflit = std::any_of(conflits.begin(), conflits.end(),
                                         [&](const Conflit &conflit)
                                         {
                                             return conflit.oppose(p1.getNation(), p2.getNation());
                                         });

            if (distance <= distancePermise && !enConflit)
            {
                double aller = distance;
                double retour = distance;

                if (avecCout)
                {
                    aller *= p1.prix_essence();
                    retour *= p2.prix_essence();
                }

                carte->definirArete(i, j, aller);
                carte->definirArete(j, i, retour);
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

    Parcours::BFS(*carte, indiceP1, [](int) {});
    if (carte->obtenirMarque(indiceP2) == Parcours::VISITE)
        cout << "Un chemin existe entre " << p1 << " et " << p2 << endl;
    else
        cout << "Aucun chemin n'existe entre " << p1 << " et " << p2 << endl;
}

void Game::locationMoinsChere(const std::string &p1Nom, const std::string &p2Nom, const std::string &chemin)
{
    vector<double> list(typesVaisseaux.size());
    for (size_t i = 0; i < typesVaisseaux.size(); i++)
    {
        trouverPlusCourtChemin(typesVaisseaux[i].getModele(), p1Nom, p2Nom, "", true, &list[i], false);
        if (list[i] >= 0)
            list[i] += typesVaisseaux[i].getPrixLocation();
    }

    ostringstream message;
    message << fixed << setprecision(2);

    int plusPetit = -1;

    for (size_t i = 0; i < list.size(); ++i)
    {
        double cout = list[i];
        if (cout >= 0)
        {
            if (plusPetit == -1 || cout < list[plusPetit])
                plusPetit = static_cast<int>(i);

            message << typesVaisseaux[i].getModele()
                    << " : " << cout << endl;
        }
        else
            message << typesVaisseaux[i].getModele() << " : trajet impossible" << endl;
    }

    if (plusPetit != -1)
    {
        const Vaisseaux &retenu = typesVaisseaux[plusPetit];
        message << "\nVaisseau retenu : " << retenu.getModele() << endl;
        message << "Location : " << retenu.getPrixLocation() << endl;
        message << "Carburant : " << list[plusPetit] - retenu.getPrixLocation() << endl;
        message << "Total : " << list[plusPetit] << endl;
        cout << message.str();
        trouverPlusCourtChemin(retenu.getModele(), p1Nom, p2Nom, chemin, true);
    }
    else
    {
        message << "Aucun vaisseau ne peut effectuer ce trajet." << endl;
        cout << message.str();
    }
}

void Game::trouverPlusCourtChemin(const std::string &vNom, const std::string &p1Nom, const std::string &p2Nom, const std::string &chemin, bool utiliseCout, double *prix, bool afficher)
{
    const Vaisseaux v = trouverVaisseau(vNom);
    const Planete p1 = trouverPlanet(p1Nom);
    const Planete p2 = trouverPlanet(p2Nom);
    construireGraph(v, utiliseCout);
    int indiceP1 = carte->trouverIndice(p1);
    int indiceP2 = carte->trouverIndice(p2);
    double poids = 0;
    string route;
    if (utiliseCout)
        route = "3";
    else
        route = "2";

    stack<int> solution = Parcours::dijkstra(*carte, indiceP1, indiceP2, poids);
    ostringstream message;
    message << fixed << setprecision(2);
    message << "ROUTE " << route << endl;
    message << "PLANETES " << fichierPlanet << endl;
    message << "VAISSEAU " << v.getModele()
        << " " << v.getCapaciteEssence() << endl;
    message << "DEPART " << p1 << endl;
    message << "ARRIVEE " << p2 << endl;
    ecrireConflits(message);

    double coutTotal = 0;
    if (carte->obtenirMarque(indiceP2) == Parcours::VISITE)
    {
        double distanceTotale = 0;
        message << "CHEMIN " << solution.size() << endl;
        message << p1.getNom() << " " << 0.0 << " " << 0.0 << endl;
        // On prend la solution au debut puisqu'on reduit la taille de la pile au fur et à mesure du parcours
        int size = int(solution.size());
        int precedent = solution.top();
        solution.pop();
        while (!solution.empty())
        {
            int courrant = solution.top();
            solution.pop();
            const Planete &depart = planetes[precedent];
            const Planete &arrivee = planetes[courrant];

            double distance = Planete::calculerDistance(depart, arrivee);
            double cout = distance * depart.prix_essence();

            distanceTotale += distance;
            coutTotal += cout;

            message << arrivee.getNom() << " "
                    << distance << " " << cout << endl;
            precedent = courrant;
        }
        message << "TOTAL " << distanceTotale << " "
                << coutTotal << " " << std::max(0, size - 2) << endl;
    }
    else
    {
        message << "CHEMIN 0" << endl;
        coutTotal = -1;
    }
    if (afficher)
        std::cout << message.str();

    if (!chemin.empty())
    {
        std::ofstream fichier(chemin);

        if (!fichier)
            throw std::runtime_error("Impossible d'ouvrir : " + chemin);

        fichier << message.str();
    }
    if (prix != nullptr)
        *prix = coutTotal;
}

void Game::trouverSecteur(const std::string &vNom, const std::string &chemin)
{
    const Vaisseaux v = trouverVaisseau(vNom);
    construireGraph(v);
    vector<vector<Planete>> secteurs;
    Parcours::reinitialiserMarques(*carte);
    for (int i = 0; i < carte->nombreDeSommets(); i++)
    {
        if (carte->obtenirMarque(i) == Parcours::NON_VISITE)
        {
            vector<Planete> secteur;
            Parcours::BFS(*carte, i, [&](int indice)
                          { secteur.push_back(planetes[indice]); });
            secteurs.push_back(move(secteur));
        }
    }

    ostringstream message;
    message << fixed << setprecision(2);
    message << "SECTEURS " << secteurs.size() << endl;
    message << "PLANETES " << fichierPlanet << endl;
    message << "VAISSEAU " << v.getModele() << " " << v.getCapaciteEssence() << endl;
    ecrireConflits(message);
    for (size_t i = 0; i < secteurs.size(); i++)
    {
        size_t size = secteurs[i].size();
        message << "SECTEUR " << size << " ";
        for (size_t j = 0; j < size; j++)
        {
            message << secteurs[i][j] << " ";
        }
        message << endl;
    }
    cout << message.str();
    if (!chemin.empty())
    {
        std::ofstream fichier(chemin);

        if (!fichier)
            throw std::runtime_error("Impossible d'ouvrir : " + chemin);

        fichier << message.str();
    }
}

void Game::afficherTout()
{
    ostringstream message;
    message << fixed << setprecision(2);
    message << "VAISSEAUX :" << endl;
    for (const Vaisseaux &v : typesVaisseaux)
    {
        message << v << endl;
    }
    message << "PLANETE :" << endl;
    for (const Planete &p : planetes)
    {
        p.afficher(message);
    }
    message << "CONFLIT :" << endl;
    ecrireConflits(message);

    cout << message.str();
}

void Game::exectuer()
{
    ChargerTransaction();
    string param;
    for (const Transaction &t : transactions)
    {
        try
        {
            param = t.operation;
            if (param != "#P" && param != "#V")
                verifierChargement();

            if (param == "#P")
            {
                verifierNombreParametres(1, t.parametres);
                ChargerPlanetes(t.parametres[0]);
            }
            else if (param == "#V")
            {
                verifierNombreParametres(1, t.parametres);
                ChargerVaisseaux(t.parametres[0]);
            }
            else if (param == "?1")
            {
                verifierNombreParametres(3, t.parametres);
                trouverSiChemin(t.parametres[0], t.parametres[1], t.parametres[2]);
            }
            else if (param == "?2")
            {
                verifierNombreParametres(t.parametres.size() == 4 ? 4 : 3, t.parametres);
                string chemin = "";
                if (t.parametres.size() == 4)
                    chemin = t.parametres[3];
                trouverPlusCourtChemin(t.parametres[0], t.parametres[1], t.parametres[2], chemin);
            }
            else if (param == "?3")
            {
                verifierNombreParametres(t.parametres.size() == 4 ? 4 : 3, t.parametres);
                string chemin = "";
                if (t.parametres.size() == 4)
                    chemin = t.parametres[3];
                trouverPlusCourtChemin(t.parametres[0], t.parametres[1], t.parametres[2], chemin, true);
            }
            else if (param == "?4")
            {
                verifierNombreParametres(t.parametres.size() == 3 ? 3 : 2, t.parametres);
                string chemin = t.parametres.size() == 3 ? t.parametres[2] : "";
                locationMoinsChere(t.parametres[0], t.parametres[1], chemin);
            }
            else if (param == "/")
            {
                verifierNombreParametres(2, t.parametres);

                Conflit conflit(t.parametres[0], t.parametres[1]);
                if (std::find(conflits.begin(), conflits.end(), conflit) == conflits.end())
                    conflits.push_back(conflit);
            }
            else if (param == "!S")
            {
                verifierNombreParametres(t.parametres.size() == 2 ? 2 : 1, t.parametres);
                string chemin = "";
                if (t.parametres.size() == 2)
                    chemin = t.parametres[1];
                trouverSecteur(t.parametres[0], chemin);
            }
            else if (param == "&")
            {
                verifierNombreParametres(0, t.parametres);
                afficherTout();
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << endl;
        }
    }
}
