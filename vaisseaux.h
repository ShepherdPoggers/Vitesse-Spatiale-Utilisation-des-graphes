#ifndef VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_VAISSEAUX_H
#define VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_VAISSEAUX_H
#include <string>


class vaisseaux {
    std::string modele;
    double capaciteEssence = 0.0;

public:
    vaisseaux(std::string modele, double capacite_essence);

    std::string getModele() const;
    double capacite_essence() const;
};


#endif //VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_VAISSEAUX_H
