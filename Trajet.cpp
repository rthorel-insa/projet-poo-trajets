/*************************************************************************
                           Trajet  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
*************************************************************************/

//---------- Réalisation de la classe <Trajet> (fichier Trajet.cpp) ------------

//---------------------------------------------------------------- INCLUDE

//-------------------------------------------------------- Include système
using namespace std;
#include <iostream>

//------------------------------------------------------ Include personnel
#include "Trajet.h"

//------------------------------------------------------------- Constantes

//----------------------------------------------------------------- PUBLIC

//----------------------------------------------------- Méthodes publiques

//-------------------------------------------- Constructeurs - destructeur
Trajet::~Trajet()
// Algorithme : Libère la mémoire allouée pour le nom du trajet
{
#ifdef MAP
    cout << "Appel au destructeur de <Trajet>" << endl;
#endif

    if (name != NULL)
    {
        delete[] name;
    }
} //----- Fin de ~Trajet

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
