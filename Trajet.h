/*************************************************************************
                           Trajet  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
*************************************************************************/

//---------- Interface de la classe <Xxx> (fichier Xxx.h) ----------------
#if !defined(Trajet_h)
#define Trajet_h
#include <cstring>

//--------------------------------------------------- Interfaces utilisées

//------------------------------------------------------------- Constantes

//------------------------------------------------------------------ Types

//------------------------------------------------------------------------
// Rôle de la classe <Trajet>
//
// Classe abstraite de base représentant un trajet entre deux villes.
// Elle définit l'interface commune pour tous les types de trajets
// (simples ou composés) et permet la gestion polymorphique d'une collection
// hétérogène de trajets.
//------------------------------------------------------------------------

class Trajet
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques

    virtual void AfficheTrajet() const = 0;
    // Mode d'emploi : Affiche les informations du trajet (départ, arrivée, moyen)
    // Méthode purement virtuelle implémentée par les classes dérivées
    // Contrat : Aucun

    virtual char *GetDepart() const = 0;
    // Mode d'emploi : Retourne le lieu de départ du trajet
    // Contrat : Retourne un pointeur valide vers une chaîne de caractères

    virtual char **GetArrivees() = 0;
    // Mode d'emploi : Retourne la liste des arrivées du trajet
    // Contrat : Retourne un tableau de pointeurs vers des chaînes de caractères

    int GetNbTrajets() const { return nbSousTrajets; }
    // Mode d'emploi : Retourne le nombre de sous-trajets composant ce trajet
    // Contrat : Retourne un entier >= 1

    char *GetName() const { return name; }
    // Mode d'emploi : Retourne le nom du trajet
    // Contrat : Retourne un pointeur valide vers une chaîne de caractères

    //-------------------------------------------- Constructeurs - destructeur

    Trajet(char *name_p, int nbSousTrajets_p) : nbSousTrajets(nbSousTrajets_p)
    {
#ifdef MAP
        cout << "Appel au constructeur de <Trajet>" << endl;
#endif
        name = new char[99];
        strcpy(name, name_p);
    }
    // Mode d'emploi : Construit un trajet avec le nom et le nombre de sous-trajets spécifiés
    // Contrat : name_p doit être un pointeur valide, nbSousTrajets_p doit être > 0

    // Constructeur par défaut permet de créer une liste d'objets
    Trajet()
        : name(NULL), nbSousTrajets(0)
    // Mode d'emploi : Construit un trajet vide sans nom ni sous-trajets
    // Contrat : Aucun
    {
#ifdef MAP
        cout << "Appel au constructeur par défaut de <Trajet>" << endl;
#endif
    }

    Trajet(const Trajet &other) : nbSousTrajets(other.nbSousTrajets)
    // Mode d'emploi : Constructeur de copie, effectue une copie profonde du nom
    // Contrat : Aucun
    {
#ifdef MAP
        cout << "Appel au constructeur de copie de <Trajet>" << endl;
#endif
        if (other.name != NULL)
        {
            name = new char[99];
            strcpy(name, other.name);
        }
        else
        {
            name = NULL;
        }
    }

    Trajet &operator=(const Trajet &other)
    // Mode d'emploi : Opérateur d'affectation, effectue une copie profonde du nom
    // Contrat : Aucun
    {
#ifdef MAP
        cout << "Appel à l'operator= de <Trajet>" << endl;
#endif
        if (this != &other)
        {
            if (name != NULL)
            {
                delete[] name;
            }

            if (other.name != NULL)
            {
                name = new char[99];
                strcpy(name, other.name);
            }
            else
            {
                name = NULL;
            }
            nbSousTrajets = other.nbSousTrajets;
        }
        return *this;
    }

    virtual ~Trajet();
    // Mode d'emploi : Libère la mémoire allouée pour le nom du trajet
    // Contrat : Aucun

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées

    //----------------------------------------------------- Attributs protégés
    char *name;
    int nbSousTrajets;
};
#endif // Trajet_h
