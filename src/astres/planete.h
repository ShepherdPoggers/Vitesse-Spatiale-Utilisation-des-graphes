#ifndef VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_PLANETE_H
#define VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_PLANETE_H
#include <iosfwd>
#include <string>
#include <cstdint>

class Planete
{
    std::string nom;
    std::string nation;
    double x = 0.0;
    double y = 0.0;
    // Utilisation int64_t pour supporter très grande pop.
    int64_t population = 0;
    double prixEssence = 0.0;

public:
    // Constructor
    Planete(std::string name, double x, double y, int64_t population, std::string nation,
            double prix_essence);

    // Getter
    std::string getNom() const;
    std::string getNation() const;
    double getX() const;
    double getY() const;
    int getPopulation() const;
    double prix_essence() const;
    void afficher() const;
    void afficher(std::ostream &sortie) const;
    static double calculerDistance(const Planete &p1, const Planete &p2);

    bool operator==(const std::string &unString) const;
    bool operator==(const Planete&unePlanete) const;
    friend std::ostream& operator<<(std::ostream& sortie, const Planete& planete);
};

#endif // VITESSE_SPATIALE_UTILISATION_DES_GRAPHES_PLANETE_H
