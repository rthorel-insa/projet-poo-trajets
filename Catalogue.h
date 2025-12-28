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
// Gère une collection hétérogène de trajets (simples et composés).
// Permet d'ajouter, d'afficher et de rechercher des trajets selon deux modes :
// - Recherche simple : trouve les trajets directs entre deux villes
// - Recherche complexe : trouve tous les chemins possibles avec escales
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

    void SauvegardeSansCritere() const;

    void ReconstruireCatalogue(char* nom_catalogue);

    void SauvegardeSelonType(char* type) const;

    void SauvegardeSelonVille(char* depart_demandee, char* arrivee_demandee) const;

    void SauvegardeSelection() const;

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
    // Mode d'emploi : Vérifie si une destination est présente dans les arrivées d'un trajet
    // Contrat : trajet et destination doivent être des pointeurs valides

    void RechercheComplexeRecursive(char *depart, char *arrivee, int garde_fou, int profondeur) const;
    // Mode d'emploi : Méthode récursive pour la recherche complexe avec indentation selon la profondeur
    // Contrat : depart et arrivee doivent être des pointeurs valides, garde_fou > 0

    bool CheminExiste(char *depart, char *arrivee, int garde_fou) const;
    // Mode d'emploi : Vérifie s'il existe un chemin entre depart et arrivee avec le garde-fou donné
    // Contrat : depart et arrivee doivent être des pointeurs valides, garde_fou > 0

    //----------------------------------------------------- Attributs protégés
    CelluleTrajet *ensembleTrajets;
    int nbTrajets;
};
#endif // Catalogue_H
