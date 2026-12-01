#pragma once

#include <cassert>
#include <vector>

// Arête reliant un sommet à une destination, avec un poids.
class Arete
{
    int destination;
    double valeurPoids;

public:
    Arete();
    Arete(int v, double w);
    int sommetDestination() const;
    double poids() const;
};

template <typename T>
class Graphe
{
private:
    std::vector<std::vector<Arete>> connexions; // Connexions sortantes de chaque sommet
    std::vector<T> sommets;
    int nombreSommets, nombreAretes; // Nombre de sommets et d’arêtes
    int *marques;                    // Tableau des marques de visite
    void initialiser(int n);

public:
    Graphe(const std::vector<T> &listeSommets);
    Graphe(const Graphe &) = delete;
    Graphe &operator=(const Graphe &) = delete;
    ~Graphe();

    int nombreDeSommets();
    int nombreDAretes();
    int premierVoisin(int v);
    int voisinSuivant(int v, int w);
    void definirArete(int i, int j, double poids);
    void supprimerArete(int i, int j);
    bool existeArete(int i, int j);
    double poids(int i, int j);
    int obtenirMarque(int v);
    void definirMarque(int v, int val);
    const T &sommet(int indice) const;
    const std::vector<Arete> &voisins(int pos) const;
    // Retourne le premier indice correspondant, ou -1 si l'élément est absent.
    // T doit pouvoir être comparé à Element avec operator==.
    template <typename Element>
    int trouverIndice(const Element &element) const;
    void effacerAretes();
};

// ----- Graphe -----

template <typename T>
Graphe<T>::Graphe(const std::vector<T> &listeSommets)
{
    sommets = listeSommets;
    initialiser(static_cast<int>(sommets.size()));
}

template <typename T>
Graphe<T>::~Graphe()
{
    delete[] marques;
}

template <typename T>
void Graphe<T>::initialiser(int n)
{
    nombreSommets = n;
    nombreAretes = 0;

    marques = new int[n];
    for (int i = 0; i < nombreSommets; i++)
        marques[i] = 0;

    connexions.resize(nombreSommets);
}

template <typename T>
int Graphe<T>::nombreDeSommets() { return nombreSommets; }

template <typename T>
int Graphe<T>::nombreDAretes() { return nombreAretes; }

template <typename T>
int Graphe<T>::premierVoisin(int v)
{
    if (connexions[v].empty())
        return nombreSommets;

    return connexions[v].front().sommetDestination();
}

template <typename T>
int Graphe<T>::voisinSuivant(int v, int w)
{
    for (auto it = connexions[v].begin(); it != connexions[v].end(); ++it)
    {
        if (it->sommetDestination() == w)
        {
            ++it;
            return it != connexions[v].end() ? it->sommetDestination() : nombreSommets;
        }
    }

    return nombreSommets;
}

template <typename T>
void Graphe<T>::definirArete(int i, int j, double poids)
{
    assert(poids >= 0);
    auto &voisins = connexions[i];
    auto it = voisins.begin();
    // Conserve les voisins dans l'ordre croissant de leur indice.
    while (it != voisins.end() && it->sommetDestination() < j)
        ++it;

    if (it != voisins.end() && it->sommetDestination() == j)
    {
        *it = Arete(j, poids);
    }
    else
    {
        voisins.insert(it, Arete(j, poids));
        ++nombreAretes;
    }
}

template <typename T>
void Graphe<T>::supprimerArete(int i, int j)
{
    auto &voisins = connexions[i];
    for (auto it = voisins.begin(); it != voisins.end(); ++it)
    {
        if (it->sommetDestination() == j)
        {
            voisins.erase(it);
            --nombreAretes;
            return;
        }
    }
}

template <typename T>
bool Graphe<T>::existeArete(int i, int j)
{
    for (auto &arete : connexions[i])
    {
        if (arete.sommetDestination() == j)
            return true;
    }

    return false;
}

template <typename T>
void Graphe<T>::effacerAretes()
{
    for (auto &voisins : connexions)
        voisins.clear();

    nombreAretes = 0;
}

template <typename T>
double Graphe<T>::poids(int i, int j)
{
    for (auto &arete : connexions[i])
    {
        if (arete.sommetDestination() == j)
            return arete.poids();
    }

    return 0;
}

template <typename T>
int Graphe<T>::obtenirMarque(int v) { return marques[v]; }

template <typename T>
void Graphe<T>::definirMarque(int v, int val) { marques[v] = val; }

template <typename T>
const T &Graphe<T>::sommet(int indice) const
{
    return sommets.at(indice);
}

template <typename T>
template <typename Element>
int Graphe<T>::trouverIndice(const Element &element) const
{
    for (int i = 0; i < nombreSommets; ++i)
    {
        if (sommets[i] == element)
            return i;
    }

    return -1;
}

template <typename T>
const std::vector<Arete> &Graphe<T>::voisins(int pos) const
{
    return connexions[pos];
}
