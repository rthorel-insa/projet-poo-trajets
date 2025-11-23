/*************************************************************************
                           TrajetCompose  -  description
                             -------------------
    début                : $DATE$
    copyright            : (C) $YEAR$ par $AUTHOR$
    e-mail               : $EMAIL$
*************************************************************************/

//---------- Interface de la classe <TrajetCompose> (fichier TrajetCompose.h) ----------------
#if !defined(TrajetCompose_H)
#define TrajetCompose_H

//--------------------------------------------------- Interfaces utilisées
#include "Trajet.h"
#include "TrajetSimple.h"
//------------------------------------------------------------- Constantes

//------------------------------------------------------------------ Types
typedef struct CelluleTrajetSimple
{
    TrajetSimple *trajet;
    struct CelluleTrajetSimple *suivant;
} CelluleTrajetSimple;
//------------------------------------------------------------------------
// Rôle de la classe <TrajetCompose>
//
//
//------------------------------------------------------------------------

class TrajetCompose : public Trajet
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques
    // type Méthode ( liste des paramètres );
    void AfficheTrajet() const override; // Toujours utiliser override sur les méthodes qui redéfinissent une méthode d’une classe mère.
    // Mode d'emploi :
    //
    // Contrat :
    //

    char *GetDepart() const override;
    // Mode d'emploi :
    //
    // Contrat :
    //

    char **GetArrivees() override;
    // Mode d'emploi :
    //
    // Contrat :
    //

    //-------------------------------------------- Constructeurs - destructeur
    TrajetCompose(char* name_p, TrajetSimple *listeTrajetsSimple_p, int nbSousTrajets_p);
    // Mode d'emploi :
    //
    // Contrat :
    //

    ~TrajetCompose() override;
    // Mode d'emploi :
    //
    // Contrat :
    //

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées

    //----------------------------------------------------- Attributs protégés
    CelluleTrajetSimple *ensembleTrajetsSimples;
    int nbSousTrajets;
    char** ListeArrivees;
};

//-------------------------------- Autres définitions dépendantes de <TrajetCompose>

#endif // TrajetCompose_H
