#ifndef MODELS_H
#define MODELS_H

// Taille max des chaines utilisees dans les structures
#define MAX_NOM 60
#define MAX_EQUIP 150
#define MAX_DATE 12
#define MAX_HEURE 6
#define MAX_STATUT 20

#define FICHIER_TARIFS "tarifs_config.txt"
#define FICHIER_RESERVATIONS "reservations.txt"
#define DOSSIER_FACTURES "factures"

// Pourcentage de remise si la reservation dure au moins 4 heures
#define SEUIL_REMISE_HEURES 4.0
#define TAUX_REMISE 0.10

typedef struct {
    char nom[MAX_NOM];
    int capacite;
    double tarif_horaire;
    char equipements[MAX_EQUIP];
} Salle;

typedef struct {
    int id;
    char nom_client[MAX_NOM];
    char salle[MAX_NOM];
    char date[MAX_DATE];         // Format JJ/MM/AAAA
    char heure_debut[MAX_HEURE]; // Format HH:MM
    char heure_fin[MAX_HEURE];   // Format HH:MM
    int nombre_personnes;
    double tarif;
    char statut[MAX_STATUT];     // "Confirmee", "En attente", "Annulee"
} Reservation;

// Conteneur dynamique pour les salles
typedef struct {
    Salle *liste;
    int nb;
    int capacite_tab;
} GestionSalles;

// Conteneur dynamique pour les reservations
typedef struct {
    Reservation *liste;
    int nb;
    int capacite_tab;
    int prochain_id;
} GestionReservations;

#endif
