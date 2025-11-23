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
#include <cstring>

//------------------------------------------------------ Include personnel
#include "TrajetCompose.h"
#include "Trajet.h"
#include "TrajetSimple.h"

//------------------------------------------------------------- Constantes

//----------------------------------------------------------------- PUBLIC

//----------------------------------------------------- Méthodes publiques
// type TrajetCompose::Méthode ( liste des paramètres )
void TrajetCompose::AfficheTrajet() const
// Algorithme :
//
{
    CelluleTrajetSimple *courant = ensembleTrajetsSimples;
    cout << name;
    while (courant != NULL)
    {
        cout << " de " << (courant->trajet)->GetDepart() << " à " << (courant->trajet)->GetArrivees()[0] << " en " << (courant->trajet)->GetMoyen();
        courant = courant->suivant;
        if (courant != NULL)
        {
            cout << " - ";
        }
    }
    cout << endl;
}
//----- Fin de Méthode

char* TrajetCompose::GetDepart() const
{
    if (ensembleTrajetsSimples != NULL)
    {
        CelluleTrajetSimple *courant = ensembleTrajetsSimples;
        return (courant->trajet)->GetDepart();
    }
    return (char*)"Erreur : aucun départ disponible";
}

char **TrajetCompose::GetArrivees()
{
    CelluleTrajetSimple *courant = ensembleTrajetsSimples;
    int count = 0;
    while (courant != NULL)
    {
        ListeArrivees[count] = ((courant->trajet)->GetArrivees())[0];
        count++;
        courant = courant->suivant;
    }
    return ListeArrivees;
}

//-------------------------------------------- Constructeurs - destructeur
TrajetCompose::TrajetCompose(char* name_p, TrajetSimple *listeTrajetsSimple_p, int nbSousTrajets_p) : Trajet(name_p)
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au constructeur de <TrajetCompose>" << endl;
#endif
    nbSousTrajets = nbSousTrajets_p;
    ListeArrivees = new char*[nbSousTrajets];
    CelluleTrajetSimple *celluleActuelle = new CelluleTrajetSimple;
    celluleActuelle->trajet = &listeTrajetsSimple_p[0];
    celluleActuelle->suivant = NULL;
    ensembleTrajetsSimples = celluleActuelle;

    for (int i = 1; i < nbSousTrajets; i++)
    {
        // On vérifie que le trajet composé est cohérent
        if (strcmp(celluleActuelle->trajet->GetArrivees()[0], listeTrajetsSimple_p[i].GetDepart()) == 0)
        {
            CelluleTrajetSimple *celluleSuivante = new CelluleTrajetSimple;
            celluleActuelle->suivant = celluleSuivante;
            celluleSuivante->trajet = &listeTrajetsSimple_p[i];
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

    delete[] ListeArrivees;
    // Parcours et libération de la liste chaînée de CelluleTrajetSimple
    CelluleTrajetSimple *courant = ensembleTrajetsSimples;
    while (courant != NULL)
    {
        CelluleTrajetSimple *suivant = courant->suivant;
        // Si TrajetCompose est propriétaire des TrajetSimple, décommenter la ligne suivante :
        // delete courant->trajet;
        delete courant;
        courant = suivant;
    }
    ensembleTrajetsSimples = NULL;
} //----- Fin de ~TrajetCompose

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
