/*************************************************************************
                           Catalogue  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
*************************************************************************/

//---------- Interface de la classe <Catalogue> (fichier Catalogue.h) ----------------
#if !defined(Catalogue_H)
#define Catalogue_H

//--------------------------------------------------- Interfaces utilisées
#include "Trajet.h"
#include "TrajetSimple.h"
#include "TrajetCompose.h"
//------------------------------------------------------------- Constantes

//------------------------------------------------------------------ Types
typedef struct CelluleTrajet
{
    Trajet *trajet;
    struct CelluleTrajet *suivant;

} CelluleTrajet;

//------------------------------------------------------------------------
// Rôle de la classe <Catalogue>
//
//
//------------------------------------------------------------------------

class Catalogue
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques

    void AfficherCatalogue() const;
    // Mode d'emploi : Affiche tous les trajets du catalogue avec leur numéro
    // Contrat : Aucun

    void AjouterTrajet(Trajet *Traj);
    // Mode d'emploi : Ajoute un trajet à la fin du catalogue
    // Contrat : Traj doit être un pointeur valide vers un objet Trajet alloué dynamiquement

    void RechercheSimple(char *depart, char *arrivee) const;
    // Mode d'emploi : Recherche et affiche les trajets directs entre depart et arrivee
    // Contrat : depart et arrivee doivent être des pointeurs valides

    void RechercheComplexe(char *depart, char *arrivee, int garde_fou = 3) const;
    // Mode d'emploi : Recherche et affiche tous les trajets possibles avec escales
    //                 garde_fou limite le nombre maximum de trajets composés
    // Contrat : depart et arrivee doivent être des pointeurs valides, garde_fou > 0

    //-------------------------------------------- Constructeurs - destructeur

    Catalogue();
    // Mode d'emploi : Construit un catalogue vide
    // Contrat : Aucun

    Catalogue(const Catalogue &other);
    // Mode d'emploi : Constructeur de copie, effectue une copie profonde de tous les trajets
    // Contrat : Aucun

    Catalogue &operator=(const Catalogue &other);
    // Mode d'emploi : Opérateur d'affectation, effectue une copie profonde de tous les trajets
    // Contrat : Aucun

    ~Catalogue();
    // Mode d'emploi : Libère la mémoire de tous les trajets du catalogue
    // Contrat : Aucun

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées
    bool ContientDestination(Trajet *trajet, char *destination) const;
    // Vérifie si une destination est présente dans les arrivées d'un trajet

    void RechercheComplexeRecursive(char *depart, char *arrivee, int garde_fou, int profondeur) const;
    // Méthode récursive pour la recherche complexe avec indentation selon la profondeur

    bool CheminExiste(char *depart, char *arrivee, int garde_fou) const;
    // Vérifie s'il existe un chemin entre depart et arrivee avec le garde-fou donné

    //----------------------------------------------------- Attributs protégés
    CelluleTrajet *ensembleTrajets;
    int nbTrajets;

    //-------------------------------- Autres définitions dépendantes de <Catalogue>
};
#endif // Catalogue_H
