/*************************************************************************
                           TrajetSimple  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
*************************************************************************/

//---------- Réalisation de la classe <TrajetSimple> (fichier TrajetSimple.cpp) ------------

//---------------------------------------------------------------- INCLUDE

//-------------------------------------------------------- Include système
using namespace std;
#include <iostream>

//------------------------------------------------------ Include personnel
#include "TrajetSimple.h"
#include "Trajet.h"

//------------------------------------------------------------- Constantes

//----------------------------------------------------------------- PUBLIC

//----------------------------------------------------- Méthodes publiques
// type TrajetSimple::Méthode ( liste des paramètres )
// Algorithme :
//
//{
//} //----- Fin de Méthode
char *TrajetSimple::GetDepart() const
{
    return depart;
} //----- Fin de Méthode

char **TrajetSimple::GetArrivees()
{
    listeArrivees = &arrivee;
    return listeArrivees;
} //----- Fin de Méthode

char *TrajetSimple::GetMoyen() const
{
    return moyen;
} //----- Fin de Méthode

void TrajetSimple::AfficheTrajet() const
{
    cout << name << " = de " << depart << " à " << arrivee << " en " << moyen << endl;
}

//-------------------------------------------- Constructeurs - destructeur
// Constructeur inline dans le .h donc on doit pas le redéfinir dans le .cpp

TrajetSimple::~TrajetSimple()
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au destructeur de <TrajetSimple>" << endl;
#endif
    if (depart != NULL)
    {
        delete[] depart;
    }
    if (arrivee != NULL)
    {
        delete[] arrivee;
    }
    if (moyen != NULL)
    {
        delete[] moyen;
    }
} //----- Fin de ~TrajetSimple

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
