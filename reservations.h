#ifndef RESERVATIONS_H
#define RESERVATIONS_H

#include "models.h"

void init_reservations(GestionReservations *gr);
void liberer_reservations(GestionReservations *gr);

int charger_reservations(GestionReservations *gr, const char *chemin);
int sauvegarder_reservations(const GestionReservations *gr, const char *chemin);

// Verifications metier
int est_salle_disponible(const GestionReservations *gr, const char *salle,
                         const char *date, const char *debut, const char *fin,
                         int id_ignore);
double calculer_tarif_reservation(const Salle *salle, const char *debut, const char *fin);

// Operations principales
void creer_reservation(GestionReservations *gr, const GestionSalles *gs);
void afficher_reservations(const GestionReservations *gr);
void verifier_disponibilite_interactive(const GestionReservations *gr, const GestionSalles *gs);

// Tache supplementaire : modification, annulation et recherche
void modifier_reservation(GestionReservations *gr, const GestionSalles *gs);
void annuler_ou_confirmer_reservation(GestionReservations *gr);
void rechercher_reservations(const GestionReservations *gr);

#endif
