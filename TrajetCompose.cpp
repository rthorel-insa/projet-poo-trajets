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
    cout << name << " = ";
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
TrajetCompose::TrajetCompose(char* name_p, int nbSousTrajets_p, TrajetSimple *listeTrajetsSimple_p) : Trajet(name_p, nbSousTrajets_p)
/* Algorithme:
    - Allocation de mémoire pour ListeArrivees
    - Creation de notre liste chainée de trajet simple
        - Pour cela nous prenons la liste mise en paramètres et nous copions chaque objet dans notre nouvelle liste
*/
{
#ifdef MAP
    cout << "Appel au constructeur de <TrajetCompose>" << endl;
#endif
    // Allocations mémoire
    ListeArrivees = new char*[NbSousTrajets];
    CelluleTrajetSimple *celluleActuelle = new CelluleTrajetSimple;


    // renommage de la liste en parametres pour qu'il soit plus court
    TrajetSimple* l_TS_p = listeTrajetsSimple_p;

    // Copie du premier élément
    TrajetSimple *TrajetCopy = new TrajetSimple(l_TS_p->GetName(), 1, l_TS_p->GetDepart(), *l_TS_p->GetArrivees(), l_TS_p->GetMoyen());

    // Mise en place de la liste chainée
    celluleActuelle->trajet = TrajetCopy;
    celluleActuelle->suivant = NULL;
    ensembleTrajetsSimples = celluleActuelle;

    for (int i = 1; i < NbSousTrajets; i++)
    {
        // On vérifie que le trajet composé est cohérent
        if (strcmp(*(celluleActuelle->trajet->GetArrivees()), l_TS_p[i].GetDepart()) == 0)
        {
            // Création d'une nouvelle cellule
            CelluleTrajetSimple *celluleSuivante = new CelluleTrajetSimple;
            celluleActuelle->suivant = celluleSuivante;

            // Copie des valeurs du tableau récupéré 
            TrajetSimple *TrajetCopy = new TrajetSimple(l_TS_p[i].GetName(), 1, l_TS_p[i].GetDepart(), *l_TS_p[i].GetArrivees(), l_TS_p->GetMoyen());

            // Mise en place de la copie dans la cecllule
            celluleSuivante->trajet = TrajetCopy;
            celluleSuivante->suivant = NULL;

            // Suite du parcours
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

        delete courant->trajet;
        delete courant;
        courant = suivant;
    }
    ensembleTrajetsSimples = NULL;
} //----- Fin de ~TrajetCompose

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
