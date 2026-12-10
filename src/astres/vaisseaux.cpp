#include "vaisseaux.h"

#include <ostream>
#include <utility>
#include <stdexcept>


Vaisseaux::Vaisseaux(std::string modele, const double capacite_essence, double unPrixLocation)
    : modele(std::move(modele)),
      capaciteEssence(capacite_essence), prixLocation(unPrixLocation) 
{
    if(prixLocation < 0)
        throw std::invalid_argument("Le prix de location ne peut pas être négatif");

}

std::string Vaisseaux::getModele() const {
    return modele;
}

double Vaisseaux::getCapaciteEssence() const {
    return capaciteEssence;
}

bool Vaisseaux::operator==(const std::string &unString) const
{
    return modele == unString;
}

std::ostream& operator<<(std::ostream& sortie, const Vaisseaux& vaisseau)
{
    return sortie << vaisseau.modele << " " << vaisseau.capaciteEssence << " " << vaisseau.prixLocation;
}

double Vaisseaux::getPrixLocation() const
{
    return prixLocation;
}
