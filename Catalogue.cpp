/*************************************************************************
                           Trajet  -  description
                             -------------------
    début                : $DATE$
    copyright            : (C) $YEAR$ par $AUTHOR$
    e-mail               : $EMAIL$
*************************************************************************/

//---------- Réalisation de la classe <Trajet> (fichier Trajet.cpp) ------------

//---------------------------------------------------------------- INCLUDE

//-------------------------------------------------------- Include système
using namespace std;
#include <iostream>
#include <cstring>

//------------------------------------------------------ Include personnel
#include "Trajet.h"
#include "Catalogue.h"
#include "TrajetCompose.h"
#include "TrajetSimple.h"

//------------------------------------------------------------- Constantes

//----------------------------------------------------------------- PUBLIC

//----------------------------------------------------- Méthodes publiques
// type Trajet::Méthode ( liste des paramètres )
void Catalogue::AjouterTrajet(Trajet *Traj)
// Algorithme :
//
{
    nbTrajets++;
    CelluleTrajet *nouveau = new CelluleTrajet;
    nouveau->trajet = Traj;
    nouveau->suivant = NULL;
    // 1er trajet de la liste
    if (ensembleTrajets == NULL)
    {
        ensembleTrajets = nouveau;
    }
    // Trajet quelconque
    else
    {
        CelluleTrajet *courant = ensembleTrajets;
        while (courant->suivant != NULL)
        {
            courant = courant->suivant;
        }
        courant->suivant = nouveau;
    }
}
//----- Fin de Méthode

void Catalogue::AfficherCatalogue() const
{
    CelluleTrajet *courant = ensembleTrajets;
    int count = 1;
    while (courant != NULL)
    {
        cout << count << " : ";
        courant->trajet->AfficheTrajet();
        courant = courant->suivant;
        count++;
    }
}

void Catalogue::RechercheSimple(char* depart, char* arrivee) const
{
    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        char * DepartTrajet = courant->trajet->GetDepart();
        if (strcmp(depart, DepartTrajet) == 0)
        {
            if (ContientDestination(courant->trajet, arrivee))
            {
                cout << "(" << courant->trajet->GetName() << ")" << endl;
            }
        }
        courant = courant->suivant;
    }
}

void Catalogue::RechercheComplexe(char* depart, char* arrivee, int garde_fou) const
{
    // Cas de base: destination atteinte ou limite de profondeur
    if (strcmp(depart, arrivee) == 0)
    {
        return;
    }
    
    if (garde_fou == 0)
    {
        return;
    }

    CelluleTrajet* courant = ensembleTrajets;
    while (courant != NULL)
    {
        char* departTrajet = courant->trajet->GetDepart();
        
        // Vérifier si ce trajet part du bon endroit
        if (strcmp(departTrajet, depart) == 0)
        {
            // Vérifier si la destination finale est dans ce trajet
            if (ContientDestination(courant->trajet, arrivee))
            {
                cout << courant->trajet->GetName() << endl;
                return;
            }

            // Sinon, continuer récursivement depuis la dernière arrivée
            char** listeArrivees = courant->trajet->GetArrivees();
            int nbSousTrajets = courant->trajet->GetNbTrajets();
            char* derniereArrivee = listeArrivees[nbSousTrajets - 1];

            // Appel récursif
            RechercheComplexe(derniereArrivee, arrivee, garde_fou - 1);
            
            // Afficher ce trajet (s'affichera lors du retour de récursion)
            cout << courant->trajet->GetName() << endl;
        }
        
        courant = courant->suivant;
    }
}

//-------------------------------------------- Constructeurs - destructeur
Catalogue::Catalogue()
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au constructeur de <Catalogue>" << endl;
#endif
    nbTrajets = 0;
    ensembleTrajets = NULL;
} //----- Fin de Catalogue

Catalogue::~Catalogue()
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au destructeur de <Catalogue>" << endl;
#endif
    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        CelluleTrajet *suivant = courant->suivant;
        delete courant->trajet;
        delete courant;
        courant = suivant;
    }
    ensembleTrajets = NULL;
} //----- Fin de ~Catalogue

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
bool Catalogue::ContientDestination(Trajet* trajet, char* destination) const
// Algorithme : Parcourt toutes les arrivées du trajet pour vérifier
// si la destination recherchée s'y trouve
{
    char** arrivees = trajet->GetArrivees();
    int nbTrajets = trajet->GetNbTrajets();
    
    for (int i = 0; i < nbTrajets; i++)
    {
        if (strcmp(arrivees[i], destination) == 0)
        {
            return true;
        }
    }
    return false;
}
