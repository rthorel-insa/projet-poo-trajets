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
            char** ArriveesTrajet = courant->trajet->GetArrivees();
            int i = 0;
            while (i < courant->trajet->GetNbTrajets())
            {
                if (strcmp(*(i+ArriveesTrajet), arrivee) == 0) // *(i+ArriveesTrajet) = ArriveesTrajet[i]
                {
                    cout << "(" << courant->trajet->GetName() << ")" << endl;
                    break;
                }
                i++;
            }
        }
        courant = courant->suivant;
    }
}

void Catalogue::RechercheComplexe(char* depart, char* arrivee, int garde_fou) const
{
    CelluleTrajet* courant = ensembleTrajets;
    while (courant != NULL)
    {
        char* DepartTrajet = courant->trajet->GetDepart();
        if (strcmp(DepartTrajet, depart) == 0)
        {
            char** ListeArrivees = courant->trajet->GetArrivees();
            int NbSousTrajets = courant->trajet->GetNbTrajets();

            // On regarde si l'arrivée n'est pas dans le même trajet
            for (int i = 0; i < NbSousTrajets; i++)
            {
                if (strcmp(*(ListeArrivees + i),arrivee) == 0)
                {
                    cout << courant->trajet->GetName() << endl;
                }
            }

            char* NvArrivee = ListeArrivees[NbSousTrajets - 1];

            // Si l'arrivée du trajet étudié n'est pas l'arrivée du trajet recherché
            if (strcmp(NvArrivee, arrivee) != 0)
            {
                int nb = RechercheRecursive(NvArrivee, arrivee, garde_fou - 1);
                
                if (nb == 1)
                {
                    cout << courant->trajet->GetName() << endl;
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
    cout << "Appel au constructeur de <Trajet>" << endl;
#endif
    nbTrajets = 0;
    ensembleTrajets = NULL;
} //----- Fin de Trajet

Catalogue::~Catalogue()
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au destructeur de <Trajet>" << endl;
#endif
    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        CelluleTrajet *suivant = courant->suivant;
        delete courant;
        courant = suivant;
    }
    ensembleTrajets = NULL;
} //----- Fin de ~Trajet

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
int Catalogue::RechercheRecursive(char* depart, char* arrivee, int garde_fou) const
{
    if (strcmp(depart,arrivee) == 0)
    {
        return 1;
    }
    else if (garde_fou == 0)
    {
        return 0;
    }
    else
    {
        CelluleTrajet * courant_rec = ensembleTrajets;
        while (courant_rec != NULL)
        {
            char** ListeArrivees_rec = courant_rec->trajet->GetArrivees();
            int NbSousTrajets_rec = courant_rec->trajet->GetNbTrajets();

            char* DepartTrajet = courant_rec->trajet->GetDepart();
            if (strcmp(DepartTrajet, depart) == 0)
            {
                // On parcourt le trajet afin de voir si l'arrivée recherchée est dans le trajet
                for (int i = 0; i < NbSousTrajets_rec; i++)
                {
                    if (strcmp(*(ListeArrivees_rec + i),arrivee) == 0)
                    {
                        cout << courant_rec->trajet->GetName() << "<-";
                        return 1;
                    }
                }

                // Si on trouve pas nouvelle étape
                char* NvArrivee = ListeArrivees_rec[NbSousTrajets_rec - 1];
                int nb = RechercheRecursive(NvArrivee, arrivee, garde_fou - 1);
                if (nb == 1)
                {
                    cout << courant_rec->trajet->GetName() << "<-";
                    return 1;
                }
            }
            courant_rec = courant_rec->suivant;
        }
        return 0;
    }
}
