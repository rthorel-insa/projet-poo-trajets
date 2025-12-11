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
    cout << "Voici les trajets correspondant à votre recherche simple" << endl;
    bool trouve = false;
    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        char * DepartTrajet = courant->trajet->GetDepart();
        if (strcmp(depart, DepartTrajet) == 0)
        {
            if (ContientDestination(courant->trajet, arrivee))
            {
                courant->trajet->AfficheTrajet();
                trouve = true;
            }
        }
        courant = courant->suivant;
    }
    if (!trouve)
    {
        cout << "Aucun trajet trouvé." << endl;
    }
}

void Catalogue::RechercheComplexe(char* depart, char* arrivee, int garde_fou) const
{
    cout << "Voici les trajets correspondant à votre recherche complexe de " << depart << " à " << arrivee << endl;
    RechercheComplexeRecursive(depart, arrivee, garde_fou, 0);
}

void Catalogue::RechercheComplexeRecursive(char* depart, char* arrivee, int garde_fou, int profondeur) const
{
    // Cas de base: limite de profondeur atteinte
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
                // Trajet direct trouvé - afficher
                for (int i = 0; i < profondeur; i++)
                {
                    cout << "  ";
                }
                courant->trajet->AfficheTrajet();
            }
            else
            {
                // Sinon, continuer récursivement depuis la dernière arrivée
                char** listeArrivees = courant->trajet->GetArrivees();
                int nbSousTrajets = courant->trajet->GetNbTrajets();
                char* derniereArrivee = listeArrivees[nbSousTrajets - 1];

                // Essayer de continuer depuis cette arrivée
                // On vérifie d'abord s'il existe un chemin vers la destination
                if (CheminExiste(derniereArrivee, arrivee, garde_fou - 1))
                {
                    // Afficher ce trajet car il fait partie d'un chemin valide
                    for (int i = 0; i < profondeur; i++)
                    {
                        cout << "  ";
                    }
                    courant->trajet->AfficheTrajet();
                    
                    // Appel récursif
                    RechercheComplexeRecursive(derniereArrivee, arrivee, garde_fou - 1, profondeur + 1);
                }
            }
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

bool Catalogue::CheminExiste(char* depart, char* arrivee, int garde_fou) const
// Algorithme : Vérifie récursivement s'il existe un chemin de depart à arrivee
{
    if (garde_fou == 0)
    {
        return false;
    }
    
    CelluleTrajet* courant = ensembleTrajets;
    while (courant != NULL)
    {
        if (strcmp(courant->trajet->GetDepart(), depart) == 0)
        {
            // Si ce trajet contient directement la destination
            if (ContientDestination(courant->trajet, arrivee))
            {
                return true;
            }
            
            // Sinon, vérifier récursivement depuis la dernière arrivée
            char** listeArrivees = courant->trajet->GetArrivees();
            int nbSousTrajets = courant->trajet->GetNbTrajets();
            char* derniereArrivee = listeArrivees[nbSousTrajets - 1];
            
            if (CheminExiste(derniereArrivee, arrivee, garde_fou - 1))
            {
                return true;
            }
        }
        courant = courant->suivant;
    }
    
    return false;
}
