/*************************************************************************
                           TrajetCompose  -  description
                             -------------------
    début                : $DATE$
    copyright            : (C) $YEAR$ par $AUTHOR$
    e-mail               : $EMAIL$
*************************************************************************/

//---------- Réalisation de la classe <TrajetCompose> (fichier TrajetCompose.cpp) ------------

//---------------------------------------------------------------- INCLUDE

//-------------------------------------------------------- Include système
using namespace std;
#include <iostream>

//------------------------------------------------------ Include personnel
#include "TrajetCompose.h"

//------------------------------------------------------------- Constantes

//----------------------------------------------------------------- PUBLIC

//----------------------------------------------------- Méthodes publiques
// type TrajetCompose::Méthode ( liste des paramètres )
// Algorithme :
//
//{
//} //----- Fin de Méthode
//-------------------------------------------- Constructeurs - destructeur
TrajetCompose::TrajetCompose(TrajetSimple **listeTrajetsSimple_p, int nbSousTrajets_p)
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au constructeur de <TrajetCompose>" << endl;
#endif
    CelluleTrajetSimple *celluleActuelle = new CelluleTrajetSimple;
    celluleActuelle->trajet = listeTrajetsSimple_p[0];
    celluleActuelle->suivant = NULL;

    for (int i = 1; i < nbSousTrajets; i++)
    {
        // On vérifie que le trajet composé est cohérent
        if (celluleActuelle->trajet->getArrivee() == listeTrajetsSimple_p[i]->getDepart())
        {
            CelluleTrajetSimple *celluleSuivante = new CelluleTrajetSimple;
            celluleActuelle->suivant = celluleSuivante;
            celluleSuivante->trajet = listeTrajetsSimple_p[i];
            celluleSuivante->suivant = NULL;
            celluleActuelle = celluleSuivante;
        }
        else
        {
            cout << "Le trajet n'est pas valide" << endl;
            break;
        }
    }
} //----- Fin de TrajetCompose

TrajetCompose::~TrajetCompose()
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au destructeur de <TrajetCompose>" << endl;
#endif
} //----- Fin de ~TrajetCompose

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
