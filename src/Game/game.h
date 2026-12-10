
#pragma once
#include <cstddef>
#include <list>
#include <memory>
#include <string>
#include <vector>
#include <ostream>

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

class Conflit
{
private:
    std::string nation1;
    std::string nation2;

public:
    Conflit(std::string premiereNation, std::string secondeNation);
    const std::string &getNation1() const;
    const std::string &getNation2() const;
    void afficher() const;
    // Indique si une nation participe à ce conflit.
    bool operator==(const std::string &uneNation) const;
    // L'ordre des deux nations ne change pas le conflit.
    bool operator==(const Conflit &autre) const;
    bool oppose(const std::string &premiereNation, const std::string &secondeNation) const;
    friend std::ostream &operator<<(std::ostream &os, const Conflit &conflit);
};

class Game
{
private:
    const std::string fichierTransaction;
    std::string fichierPlanet;
    std::list<Transaction> transactions;
    std::vector<Planete> planetes;
    std::vector<Vaisseaux> typesVaisseaux;
    std::vector<Conflit> conflits;
    std::unique_ptr<Graphe<Planete>> carte;
    void ecrireConflits(std::ostream &message) const;
    void verifierChargement() const;
    void verifierNombreParametres(std::size_t nombreAttendu, const std::vector<std::string> &parametres) const;

public:
    explicit Game(const std::string &unFichierTransaction);
    // #P : nom x y population nation prixEssence, une planète par ligne.
    void ChargerPlanetes(const std::string &fichier);
    // #V : modele capaciteEssence [prixLocation], prix par défaut : 0.0.
    void ChargerVaisseaux(const std::string &fichier);
    const std::vector<Planete> &getPlanetes() const { return planetes; }
    const std::vector<Vaisseaux> &getVaisseaux() const { return typesVaisseaux; }
    void construireGraph(const Vaisseaux &v, bool avecCout = false);
    const Vaisseaux &trouverVaisseau(const std::string &unString) const;
    const Planete &trouverPlanet(const std::string &unString) const;
    void trouverSiChemin(const std::string &v, const std::string &p1, const std::string &p2);
    // prix reçoit le coût du carburant seul, ou -1 si aucun chemin n'existe.
    void trouverPlusCourtChemin(const std::string &vNom, const std::string &p1Nom, const std::string &p2Nom, const std::string &chemin, bool utiliseCout = false, double* prix = nullptr, bool afficher = true);
    // Ajoute les transactions du fichier dans l'ordre, sans les exécuter.
    void ChargerTransaction();
    void locationMoinsChere(const std::string &p1Nom, const std::string &p2Nom, const std::string &chemin);
    void trouverSecteur(const std::string &vNom, const std::string &chemin);
    void afficherTout();
    void exectuer();
};

#endif // GAME_H
