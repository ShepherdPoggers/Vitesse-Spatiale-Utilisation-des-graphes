#ifndef VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_PLANETE_H
#define VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_PLANETE_H
#include <string>


class planete {
    std::string nom;
    std::string nation;
    double x = 0.0;
    double y = 0.0;
    int population = 0;
    double prixEssence = 0.0;

public:
    //Constructor
    planete(std::string name, double x, double y, int population, std::string nation,
            double prix_essence);

    //Getter
    std::string getNom() const;
    std::string getNation() const;
    double getX() const;
    double getY() const;
    int getPopulation() const;
    double prix_essence() const;
};


#endif //VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_PLANETE_H
