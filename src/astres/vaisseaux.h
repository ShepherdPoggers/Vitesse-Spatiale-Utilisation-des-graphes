#ifndef VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_VAISSEAUX_H
#define VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_VAISSEAUX_H
#include <iosfwd>
#include <string>

class Vaisseaux
{
    std::string modele;
    double capaciteEssence = 0.0;
    double prixLocation;

public:
    Vaisseaux(std::string modele, double capacite_essence, double unPrixLocation = 0.0);

    std::string getModele() const;
    double getCapaciteEssence() const;
    bool operator==(const std::string &unString) const;
    double getPrixLocation() const;
    friend std::ostream& operator<<(std::ostream& sortie, const Vaisseaux& vaisseau);
};

#endif // VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_VAISSEAUX_H
