#include "planete.h"

#include <utility>

//Constructor
planete::planete(std::string name, const double x, const double y, const int population, std::string nation,
                 const double prix_essence)
    : nom(std::move(name)),
      nation(std::move(nation)),
      x(x),
      y(y),
      population(population),
      prixEssence(prix_essence) {
}

//Getter
std::string planete::getNom() const {
    return nom;
}

std::string planete::getNation() const {
    return nation;
}

double planete::getX() const {
    return x;
}

double planete::getY() const {
    return y;
}

int planete::getPopulation() const {
    return population;
}

double planete::prix_essence() const {
    return prixEssence;
}
