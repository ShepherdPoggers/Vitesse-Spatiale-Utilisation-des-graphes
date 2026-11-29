
#pragma once
#include <list>
#include <string>
#include <vector>

#include "planete.h"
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
    const std::string &fichierTransaction;
    std::list<Transaction>transactions;
    std::vector<planete> planetes;
    std::vector<vaisseaux> typesVaisseaux;

public:
    explicit Game(const std::string &unFichierTransaction);
    // #P : nom x y population nation prixEssence, une planète par ligne.
    void ChargerPlanetes(const std::string &fichier);
    // #V : modele capaciteEssence, un type de vaisseau par ligne.
    void ChargerVaisseaux(const std::string &fichier);
    const std::vector<planete> &getPlanetes() const { return planetes; }
    const std::vector<vaisseaux> &getVaisseaux() const { return typesVaisseaux; }

    // Ajoute les transactions du fichier dans l'ordre, sans les exécuter.
    void ChargerTransaction();
    void exectuer();
};

#endif // GAME_H
