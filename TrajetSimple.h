/*************************************************************************
                           TrajetSimple  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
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
// Représente un trajet direct entre une ville de départ et une ville
// d'arrivée, effectué avec un moyen de transport unique (train, avion, auto...).
// C'est la brique élémentaire qui compose les trajets complexes.
//------------------------------------------------------------------------

class TrajetSimple : public Trajet
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques

    char *GetDepart() const override;
    // Mode d'emploi : Retourne le lieu de départ du trajet simple
    // Contrat : Retourne un pointeur valide vers une chaîne de caractères

    char **GetArrivees() override;
    // Mode d'emploi : Retourne la liste des arrivées (une seule pour un trajet simple)
    // Contrat : Retourne un tableau de pointeurs vers des chaînes de caractères

    char *GetMoyen() const;
    // Mode d'emploi : Retourne le moyen de transport utilisé
    // Contrat : Retourne un pointeur valide vers une chaîne de caractères

    void AfficheTrajet() const override;
    // Mode d'emploi : Affiche le trajet sous la forme "de départ à arrivée en moyen"
    // Contrat : Aucun

    //-------------------------------------------- Constructeurs - destructeur
    TrajetSimple(int nbSousTrajets_p, char *depart_p, char *arrivee_p, char *moyen_p) : Trajet(nbSousTrajets_p), listeArrivees(NULL)
    // Mode d'emploi : Construit un trajet simple avec départ, arrivée et moyen spécifiés
    // Contrat : Tous les pointeurs doivent être valides
    {
#ifdef MAP
        cout << "Appel au constructeur de <TrajetSimple>" << endl;
#endif
        depart = new char[99];
        strcpy(depart, depart_p);
        arrivee = new char[99];
        strcpy(arrivee, arrivee_p);
        moyen = new char[99];
        strcpy(moyen, moyen_p);
    }

    TrajetSimple()
        : depart(NULL), arrivee(NULL), moyen(NULL), listeArrivees(NULL)
    // Mode d'emploi : Construit un trajet simple vide
    // Contrat : Aucun
    {
#ifdef MAP
        cout << "Appel au constructeur par défaut de <TrajetSimple>" << endl;
#endif
    }

    TrajetSimple(const TrajetSimple &other) : Trajet(other), listeArrivees(NULL)
    // Mode d'emploi : Constructeur de copie, effectue une copie profonde de depart, arrivee et moyen
    // Contrat : Aucun
    {
#ifdef MAP
        cout << "Appel au constructeur de copie de <TrajetSimple>" << endl;
#endif
        if (other.depart != NULL)
        {
            depart = new char[99];
            strcpy(depart, other.depart);
        }
        else
        {
            depart = NULL;
        }

        if (other.arrivee != NULL)
        {
            arrivee = new char[99];
            strcpy(arrivee, other.arrivee);
        }
        else
        {
            arrivee = NULL;
        }

        if (other.moyen != NULL)
        {
            moyen = new char[99];
            strcpy(moyen, other.moyen);
        }
        else
        {
            moyen = NULL;
        }
    }

    TrajetSimple &operator=(const TrajetSimple &other);
    // Mode d'emploi : Opérateur d'affectation, effectue une copie profonde de depart, arrivee et moyen
    // Contrat : Aucun

    ~TrajetSimple();
    // Mode d'emploi : Libère la mémoire allouée pour départ, arrivée et moyen
    // Contrat : Aucun

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées

    //----------------------------------------------------- Attributs protégés
    char *depart;
    char *arrivee;
    char *moyen;
    char **listeArrivees;
};

//-------------------------------- Autres définitions dépendantes de <TrajetSimple>

#endif // TrajetSimple_H
