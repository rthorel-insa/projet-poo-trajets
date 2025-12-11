/*************************************************************************
                           Catalogue  -  description
                             -------------------
    début                : $DATE$
    copyright            : (C) $YEAR$ par $AUTHOR$
    e-mail               : $EMAIL$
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
    // type Méthode ( liste des paramètres );

    void AfficherCatalogue() const;
    // Mode d'emploi :
    //
    // Contrat :

    void AjouterTrajet(Trajet *Traj);
    // Mode d'emploi :
    //
    // Contrat :

    void RechercheSimple(char * depart, char * arrivee) const;
    // Mode d'emploi :
    //
    // Contrat :

    void RechercheComplexe(char * depart, char * arrivee, int garde_fou = 3) const;
    // Le garde fou correspond au nombre de trajets maximums que peut composer le résultat de la recherche complexe

    //-------------------------------------------- Constructeurs - destructeur

    Catalogue();
    // Mode d'emploi :
    //
    // Contrat :
    //

    ~Catalogue();
    // Mode d'emploi :
    //
    // Contrat :
    //

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées
    bool ContientDestination(Trajet* trajet, char* destination) const;
    // Vérifie si une destination est présente dans les arrivées d'un trajet

    //----------------------------------------------------- Attributs protégés
    CelluleTrajet *ensembleTrajets;
    int nbTrajets;

    //-------------------------------- Autres définitions dépendantes de <Catalogue>
};
#endif // Catalogue_H
