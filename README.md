# Système de Gestion de Réservations (Projet C Avancée)

Logiciel console en langage C pour la gestion des réservations de salles de réunion (espaces de coworking et petites entreprises), avec vérification des conflits, facturation automatique, statistiques d'utilisation et persistance des données.

## Fonctionnalités réalisées

- **Modèle de données (`models.h`)** :
  - `Salle` : `nom`, `capacite`, `tarif_horaire`, `equipements`
  - `Reservation` : `id`, `nom_client`, `salle`, `date`, `heure_debut`, `heure_fin`, `nombre_personnes`, `tarif`, `statut`
- **Système de réservation (`reservations.c` / `reservations.h`)** :
  - Vérification de la disponibilité d'une salle sur une date et un créneau horaire
  - Vérification de la capacité maximale de la salle
  - Détection automatique des chevauchements horaires entre réservations actives
  - Calcul automatique du tarif (`tarif_horaire * duree`)
- **Gestion des tarifs et des salles (`salles.c` / `salles.h`)** :
  - Tarifs horaires propres à chaque salle
  - Sauvegarde et chargement depuis `tarifs_config.txt`
  - Ajout de nouvelles salles et modification des tarifs horaires depuis le menu
- **Génération de factures (`facturation.c` / `facturation.h`)** :
  - Création automatique de factures texte dans le dossier `factures/` (`factures/facture_<id>.txt`)
  - Contient : numéro de facture, client, salle, date, créneau, durée, remise éventuelle et montant total
- **Statistiques d'utilisation (`statistiques.c` / `statistiques.h`)** :
  - Chiffre d'affaires et heures réservées par salle
  - Nombre de réservations et chiffre d'affaires par mois (`MM/AAAA`)
  - Classement des salles les plus populaires
- **Persistance des données** :
  - Chargement automatique de `tarifs_config.txt` et `reservations.txt` au démarrage
  - Sauvegarde automatique après chaque ajout, modification ou changement de statut
- **Tâches supplémentaires ajoutées** :
  - Modification de réservation (avec re-vérification des conflits et mise à jour de la facture)
  - Changement de statut (`Confirmee`, `En attente`, `Annulee` — une réservation annulée libère le créneau)
  - Recherche multi-critères (par client, par salle ou par date)
  - Remise automatique de 10% pour toute réservation d'une durée de 4 heures ou plus

## Structure du projet

```text
the 3rd project/
├── main.c              # Menu principal et boucle de l'application
├── models.h            # Structures Salle, Reservation et conteneurs dynamiques
├── salles.c / .h       # Gestion des salles et du fichier tarifs_config.txt
├── reservations.c / .h # Gestion des reservations, conflits et recherches
├── facturation.c / .h  # Generation des factures dans factures/
├── statistiques.c / .h # Calcul des statistiques et classement des salles
├── utils.c / .h        # Saisie securisee, validation dates/heures, utilitaires
├── tarifs_config.txt   # Configuration initiale des salles et tarifs
├── Makefile            # Compilation avec gcc
└── readme.md           # Documentation du projet
```

## Compilation et exécution

Avec `gcc` (MinGW / MSYS2 sur Windows, ou Linux/macOS) :

```bash
gcc -Wall -Wextra -std=c11 -O2 main.c salles.c reservations.c facturation.c statistiques.c utils.c -o gestion_reservations
```

Ou avec `make` / `mingw32-make` :

```bash
make
```

Puis lancer l'application :

```bash
# Windows
gestion_reservations.exe

# Linux / macOS
./gestion_reservations
```
