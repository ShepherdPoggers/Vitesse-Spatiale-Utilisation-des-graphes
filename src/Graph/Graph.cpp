#include "Graph.h"

// ----- Edge -----

Edge::Edge() { vert = -1; wt = -1; }
Edge::Edge(int v, double w) { vert = v; wt = w; }
int Edge::vertex() { return vert; }
double Edge::weight() { return wt; }
