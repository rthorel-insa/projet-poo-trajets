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
// Algorithme : Retourne simplement le pointeur vers la chaîne de caractères depart
{
    return depart;
} //----- Fin de GetDepart

char **TrajetSimple::GetArrivees()
// Algorithme : Initialise listeArrivees avec l'adresse de arrivee et retourne ce tableau
{
    listeArrivees = &arrivee;
    return listeArrivees;
} //----- Fin de GetArrivees

char *TrajetSimple::GetMoyen() const
// Algorithme : Retourne simplement le pointeur vers la chaîne de caractères moyen
{
    return moyen;
} //----- Fin de GetMoyen

void TrajetSimple::AfficheTrajet() const
// Algorithme : Affiche le trajet au format "nom = de départ à arrivée en moyen"
{
    cout << name << " = de " << depart << " à " << arrivee << " en " << moyen << endl;
} //----- Fin de AfficheTrajet

//-------------------------------------------- Constructeurs - destructeur
// Constructeur inline dans le .h donc on doit pas le redéfinir dans le .cpp

TrajetSimple::~TrajetSimple()
// Algorithme : Libère la mémoire allouée pour depart, arrivee et moyen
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
