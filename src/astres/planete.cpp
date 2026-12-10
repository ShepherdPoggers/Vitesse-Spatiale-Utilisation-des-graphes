#include "planete.h"
#include <cmath>
#include <iostream>
#include <ostream>

#include <utility>

// Constructor
Planete::Planete(std::string name, const double x, const double y, const int64_t population, std::string nation,
                 const double prix_essence)
    : nom(std::move(name)),
      nation(std::move(nation)),
      x(x),
      y(y),
      population(population),
      prixEssence(prix_essence)
{
}

// Getter
std::string Planete::getNom() const
{
    return nom;
}

std::string Planete::getNation() const
{
    return nation;
}

double Planete::getX() const
{
    return x;
}

double Planete::getY() const
{
    return y;
}

int Planete::getPopulation() const
{
    return population;
}

double Planete::prix_essence() const
{
    return prixEssence;
}

void Planete::afficher() const
{
    afficher(std::cout);
}

void Planete::afficher(std::ostream &sortie) const
{
    sortie << "Nom : " << nom << '\n'
              << "Nation : " << nation << '\n'
              << "Position : (" << x << ", " << y << ")\n"
              << "Population : " << population << '\n'
              << "Prix de l'essence : " << prixEssence << '\n';
}

bool Planete::operator==(const std::string &unString) const
{
    return nom == unString;
}

std::ostream& operator<<(std::ostream& sortie, const Planete& planete)
{
    return sortie << planete.nom;
}


bool Planete::operator==(const Planete &unePlanete) const
{
    return nom == unePlanete.nom;
}


double Planete::calculerDistance(const Planete& p1, const Planete& p2)
{

    double dx = (p1.x - p2.x);
    double dy = (p1.y - p2.y);
    double hyp = sqrt((pow(dx, 2) + pow(dy, 2)));

    return hyp;
}
