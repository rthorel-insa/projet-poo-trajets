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

char *TrajetCompose::GetDepart() const
{
    if (ensembleTrajetsSimples != NULL)
    {
        CelluleTrajetSimple *courant = ensembleTrajetsSimples;
        return (courant->trajet)->GetDepart();
    }
    return (char *)"Erreur : aucun départ disponible";
}

char **TrajetCompose::GetArrivees()
{
    CelluleTrajetSimple *courant = ensembleTrajetsSimples;
    int count = 0;
    while (courant != NULL)
    {
        listeArrivees[count] = ((courant->trajet)->GetArrivees())[0];
        count++;
        courant = courant->suivant;
    }
    return listeArrivees;
}

//-------------------------------------------- Constructeurs - destructeur
TrajetCompose::TrajetCompose(char *name_p, int nbSousTrajets_p, TrajetSimple *listeTrajetsSimple_p) : Trajet(name_p, nbSousTrajets_p)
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
    listeArrivees = new char *[nbSousTrajets];
    CelluleTrajetSimple *celluleActuelle = new CelluleTrajetSimple;

    // renommage de la liste en parametres pour qu'il soit plus court
    TrajetSimple *l_TS_p = listeTrajetsSimple_p;

    // Copie du premier élément avec le constructeur de copie
    TrajetSimple *trajetCopie = new TrajetSimple(*l_TS_p);

    // Mise en place de la liste chainée
    celluleActuelle->trajet = trajetCopie;
    celluleActuelle->suivant = NULL;
    ensembleTrajetsSimples = celluleActuelle;

    for (int i = 1; i < nbSousTrajets; i++)
    {
        // On vérifie que le trajet composé est cohérent
        if (strcmp(*(celluleActuelle->trajet->GetArrivees()), l_TS_p[i].GetDepart()) == 0)
        {
            // Création d'une nouvelle cellule
            CelluleTrajetSimple *celluleSuivante = new CelluleTrajetSimple;
            celluleActuelle->suivant = celluleSuivante;

            // Copie du trajet simple avec le constructeur de copie
            TrajetSimple *trajetCopie = new TrajetSimple(l_TS_p[i]);

            // Mise en place de la copie dans la cellule
            celluleSuivante->trajet = trajetCopie;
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

TrajetCompose::TrajetCompose(const TrajetCompose &other) : Trajet(other)
// Algorithme : Copie profonde de la liste chaînée de trajets simples
{
#ifdef MAP
    cout << "Appel au constructeur de copie de <TrajetCompose>" << endl;
#endif
    listeArrivees = new char *[nbSousTrajets];

    if (other.ensembleTrajetsSimples == NULL)
    {
        ensembleTrajetsSimples = NULL;
        return;
    }

    // Copie du premier élément
    CelluleTrajetSimple *courantSource = other.ensembleTrajetsSimples;
    CelluleTrajetSimple *nouvelleCellule = new CelluleTrajetSimple;
    nouvelleCellule->trajet = new TrajetSimple(*(courantSource->trajet));
    nouvelleCellule->suivant = NULL;
    ensembleTrajetsSimples = nouvelleCellule;

    // Copie des éléments suivants
    CelluleTrajetSimple *courantDestination = nouvelleCellule;
    courantSource = courantSource->suivant;

    while (courantSource != NULL)
    {
        nouvelleCellule = new CelluleTrajetSimple;
        nouvelleCellule->trajet = new TrajetSimple(*(courantSource->trajet));
        nouvelleCellule->suivant = NULL;
        courantDestination->suivant = nouvelleCellule;
        courantDestination = nouvelleCellule;
        courantSource = courantSource->suivant;
    }
} //----- Fin du constructeur de copie

TrajetCompose &TrajetCompose::operator=(const TrajetCompose &other)
// Algorithme : Libère la mémoire existante puis copie profonde
{
#ifdef MAP
    cout << "Appel à l'operator= de <TrajetCompose>" << endl;
#endif
    if (this != &other)
    {
        // Libération de la mémoire existante
        delete[] listeArrivees;
        CelluleTrajetSimple *courant = ensembleTrajetsSimples;
        while (courant != NULL)
        {
            CelluleTrajetSimple *suivant = courant->suivant;
            delete courant->trajet;
            delete courant;
            courant = suivant;
        }

        // Copie de la classe de base
        Trajet::operator=(other);

        // Allocation et copie des nouveaux éléments
        listeArrivees = new char *[nbSousTrajets];

        if (other.ensembleTrajetsSimples == NULL)
        {
            ensembleTrajetsSimples = NULL;
        }
        else
        {
            // Copie du premier élément
            CelluleTrajetSimple *courantSource = other.ensembleTrajetsSimples;
            CelluleTrajetSimple *nouvelleCellule = new CelluleTrajetSimple;
            nouvelleCellule->trajet = new TrajetSimple(*(courantSource->trajet));
            nouvelleCellule->suivant = NULL;
            ensembleTrajetsSimples = nouvelleCellule;

            // Copie des éléments suivants
            CelluleTrajetSimple *courantDestination = nouvelleCellule;
            courantSource = courantSource->suivant;

            while (courantSource != NULL)
            {
                nouvelleCellule = new CelluleTrajetSimple;
                nouvelleCellule->trajet = new TrajetSimple(*(courantSource->trajet));
                nouvelleCellule->suivant = NULL;
                courantDestination->suivant = nouvelleCellule;
                courantDestination = nouvelleCellule;
                courantSource = courantSource->suivant;
            }
        }
    }
    return *this;
} //----- Fin de operator=

TrajetCompose::~TrajetCompose()
// Algorithme :
//
{
#ifdef MAP
    cout << "Appel au destructeur de <TrajetCompose>" << endl;
#endif

    delete[] listeArrivees;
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
