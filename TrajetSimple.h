/*************************************************************************
                           TrajetSimple  -  description
                             -------------------
    début                : $DATE$
    copyright            : (C) $YEAR$ par $AUTHOR$
    e-mail               : $EMAIL$
*************************************************************************/

//---------- Interface de la classe <TrajetSimple> (fichier TrajetSimple.h) ----------------
#if !defined(TrajetSimple_H)
#define TrajetSimple_H

//--------------------------------------------------- Interfaces utilisées
#include "Trajet.h"
//------------------------------------------------------------- Constantes

//------------------------------------------------------------------ Types

//------------------------------------------------------------------------
// Rôle de la classe <TrajetSimple>
//
//
//------------------------------------------------------------------------

class TrajetSimple : public Trajet
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques
    // type Méthode ( liste des paramètres );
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

    char *GetMoyen() const;
    // Mode d'emploi :
    //
    // Contrat :
    //

    void AfficheTrajet() const override; 
    // Mode d'emploi :
    //
    // Contrat :
    //


    //-------------------------------------------- Constructeurs - destructeur
    TrajetSimple(char *name_p, int nbSousTrajets_p ,char *depart_p, char *arrivee_p, char *moyen_p) : Trajet(name_p, nbSousTrajets_p)
    // Mode d'emploi :
    //
    // Contrat :
    //
    {
        depart = new char[99];
        strcpy(depart, depart_p);
        arrivee = new char[99];
        strcpy(arrivee, arrivee_p);
        moyen = new char[99];
        strcpy(moyen, moyen_p);
    }

    TrajetSimple() 
        : depart(nullptr), arrivee(nullptr), moyen(nullptr)
    {}

    ~TrajetSimple();
    // Mode d'emploi :
    //
    // Contrat :
    //

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées

    //----------------------------------------------------- Attributs protégés
    char *depart;
    char *arrivee;
    char *moyen;
    char** ListeArrivees;
};

//-------------------------------- Autres définitions dépendantes de <TrajetSimple>

#endif // TrajetSimple_H
