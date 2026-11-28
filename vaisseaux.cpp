#include "vaisseaux.h"

#include <utility>

vaisseaux::vaisseaux(std::string modele, const double capacite_essence)
    : modele(std::move(modele)),
      capaciteEssence(capacite_essence) {
}

std::string vaisseaux::getModele() const {
    return modele;
}

double vaisseaux::capacite_essence() const {
    return capaciteEssence;
}
