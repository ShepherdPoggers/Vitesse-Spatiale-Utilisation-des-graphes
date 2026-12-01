#pragma once
#include <queue>
#include "Graph.h"
#include "list"
#include <limits>
#include <algorithm>
#include <stack>

namespace Parcours
{

    const int NON_VISITE = 0;
    const int VISITE = 1;

    // Remet toutes les marques à zéro avant un nouveau parcours.
    template <typename T>
    void reinitialiserMarques(Graphe<T> &g)
    {
        for (int v = 0; v < g.nombreDeSommets(); ++v)
        {
            g.definirMarque(v, NON_VISITE);
        }
    }

    // Visite les sommets accessibles depuis le sommet de départ.
    template <typename T, typename Visite>
    void BFS(Graphe<T> &g, int debut, Visite visiter)
    {
        std::queue<int> file;
        file.push(debut);
        g.definirMarque(debut, VISITE);

        while (!file.empty())
        {
            int v = file.front();
            file.pop();
            visiter(v);

            for (int w = g.premierVoisin(v); w < g.nombreDeSommets(); w = g.voisinSuivant(v, w))
            {
                if (g.obtenirMarque(w) == NON_VISITE)
                {
                    g.definirMarque(w, VISITE);
                    file.push(w);
                }
            }
        }
    }

    // Parcours un graph pour trouver le chemin le plus cours entre deux sommets
    template <typename T>
    std::stack<int> dijkstra(Graphe<T> &g, const int &debut, const int &fin, double &poids)
    {
        // Utilisation de l'infini si un sommet n'est pas encore visiter INFINI sera toujours plus grand
        const double INFINI = std::numeric_limits<double>::infinity();
        reinitialiserMarques(g);
        std::vector<double> distances(g.nombreDeSommets(), INFINI);
        std::vector<int> precedent(g.nombreDeSommets(), -1);
        // Permet de le début du parcours au début
        distances[debut] = 0.0;
        int pos = -1;

        while (pos != fin)
        {
            double plusPetit = INFINI;
            pos = -1;
            // Recherche du sommet avec la plus petite étiquette
            for (size_t i = 0; i < distances.size(); i++)
            {
                double marque = g.obtenirMarque(i);
                if (marque == NON_VISITE && distances[i] < plusPetit)
                {
                    pos = i;
                    plusPetit = distances[i];
                }
            }
            // Aucun sommet encore accessible : la destination est inatteignable.
            if (pos == -1)
            {
                poids = INFINI;
                return {};
            }
            if (pos >= 0)
            {
                // Attribution des étiquettes aux sommets voisins du courrant
                for (int voisin = g.premierVoisin(pos);
                     voisin < g.nombreDeSommets();
                     voisin = g.voisinSuivant(pos, voisin))
                {
                    double distance = g.poids(pos, voisin);
                    if (distance + plusPetit < distances[voisin])
                    {
                        distances[voisin] = (distance + plusPetit);
                        precedent[voisin] = pos;
                    }
                }
                g.definirMarque(pos, VISITE);
            }
        }
        // Utilise un stack puisqu'on ajoute du dernier au premier
        // et qu'on parcoureras du premier au dernier par la suite
        std::stack<int> solution;
        pos = fin;
        while (pos != -1)
        {
            solution.push(pos);
            pos = precedent[pos];
        }
        poids = distances[fin];
        return solution;
    }
}