#include "Graph.h"

// ----- Arete -----

Arete::Arete() { destination = -1; valeurPoids = -1; }
Arete::Arete(int v, double w) { destination = v; valeurPoids = w; }
int Arete::sommetDestination() { return destination; }
double Arete::poids() { return valeurPoids; }
