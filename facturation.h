#ifndef FACTURATION_H
#define FACTURATION_H

#include "models.h"

int generer_facture(const Reservation *res, const Salle *salle, int afficher_console);
void menu_facturation(const GestionReservations *gr, const GestionSalles *gs);

#endif
