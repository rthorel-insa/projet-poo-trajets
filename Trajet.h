/*************************************************************************
                           Xxx  -  description
                             -------------------
    début                : $DATE$
    copyright            : (C) $YEAR$ par $AUTHOR$
    e-mail               : $EMAIL$
*************************************************************************/

//---------- Interface de la classe <Xxx> (fichier Xxx.h) ----------------
#if !defined(Trajet_h)
#define Trajet_h

//--------------------------------------------------- Interfaces utilisées

//------------------------------------------------------------- Constantes

//------------------------------------------------------------------ Types

//------------------------------------------------------------------------
// Rôle de la classe <Xxx>
//
//
//------------------------------------------------------------------------

class Trajet
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques
    // type Méthode ( liste des paramètres );

    virtual void AfficheTrajet() const = 0;
    // Mode d'emploi : Méthode purement virtuelle (pas d'implémentation) permet uniquement de se diriger vers la méthode correspondant au type de classe
    // Que dans le .h car purement virtuelle
    // Contrat :

    virtual char* GetDepart() const = 0;
    // Mode d'emploi : renvoie si c'est un trajet simple ou composé

    virtual char** GetArrivees() = 0;

    int GetNbTrajets() const;

    char* GetName() const;

    //-------------------------------------------- Constructeurs - destructeur

    Trajet(char* name_p, int nbSousTrajets_p);
    // Mode d'emploi :
    //
    // Contrat :
    //

    virtual ~Trajet();
    // Mode d'emploi :
    //
    // Contrat :
    //

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées

    //----------------------------------------------------- Attributs protégés
    char* name;
    int nbSousTrajets;
};

//-------------------------------- Autres définitions dépendantes de <Xxx>

#endif // XXX_H
