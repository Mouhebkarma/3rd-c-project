#ifndef SALLES_H
#define SALLES_H

#include "models.h"

void init_salles(GestionSalles *gs);
void liberer_salles(GestionSalles *gs);

int charger_tarifs(GestionSalles *gs, const char *chemin);
int sauvegarder_tarifs(const GestionSalles *gs, const char *chemin);

void afficher_salles(const GestionSalles *gs);
Salle *trouver_salle_par_nom(const GestionSalles *gs, const char *nom);

void ajouter_salle_interactive(GestionSalles *gs);
void modifier_tarif_salle(GestionSalles *gs);

#endif
