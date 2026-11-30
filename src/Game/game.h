
#pragma once
#include <list>
#include <string>
#include <vector>

#include "planete.h"
#include "Graph.h"
#include "vaisseaux.h"

#ifndef GAME_H
#define GAME_H

struct Transaction
{
    std::string operation;
    std::vector<std::string> parametres;
};

class Game
{
private:
    const std::string fichierTransaction;
    std::list<Transaction> transactions;
    std::vector<Planete> planetes;
    std::vector<Vaisseaux> typesVaisseaux;
    Graphe<Planete>* carte;

public:
    explicit Game(const std::string &unFichierTransaction);
    // #P : nom x y population nation prixEssence, une planète par ligne.
    void ChargerPlanetes(const std::string &fichier);
    // #V : modele capaciteEssence, un type de vaisseau par ligne.
    void ChargerVaisseaux(const std::string &fichier);
    const std::vector<Planete> &getPlanetes() const { return planetes; }
    const std::vector<Vaisseaux> &getVaisseaux() const { return typesVaisseaux; }
    void construireGraph(const Vaisseaux &v);
    const Vaisseaux &trouverVaisseau(const std::string &unString) const;
    const Planete &trouverPlanet(const std::string &unString) const;
    void trouverSiChemin(const std::string& v, const std::string& p1, const std::string& p2);
    void trouverPlusCourtChemin(const std::string &vNom, const std::string &p1Nom, const std::string &p2Nom);
    // Ajoute les transactions du fichier dans l'ordre, sans les exécuter.
    void ChargerTransaction();
    void exectuer();
};

#endif // GAME_H
