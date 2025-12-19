/*************************************************************************
                           TrajetCompose  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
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
void TrajetCompose::AfficheTrajet() const
// Algorithme : Parcourt la liste chaînée et affiche chaque sous-trajet
{
    CelluleTrajetSimple *courant = ensembleTrajetsSimples;

    // Affichage de chaque segment du trajet composé
    while (courant != NULL)
    {
        cout << " de " << (courant->trajet)->GetDepart() << " à " << (courant->trajet)->GetArrivees()[0] << " en " << (courant->trajet)->GetMoyens()[0];
        courant = courant->suivant;
        if (courant != NULL)
        {
            cout << " - ";
        }
    }
    cout << endl;
} //----- Fin de AfficheTrajet

char *TrajetCompose::GetDepart() const
// Algorithme : Retourne le départ du premier sous-trajet si la liste n'est pas vide
{
    if (ensembleTrajetsSimples != NULL)
    {
        CelluleTrajetSimple *courant = ensembleTrajetsSimples;
        return (courant->trajet)->GetDepart();
    }
    return (char *)"Erreur : aucun départ disponible";
} //----- Fin de GetDepart

char **TrajetCompose::GetArrivees()
// Algorithme : Parcourt tous les sous-trajets et remplit le tableau des arrivées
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
} //----- Fin de GetArrivees

char **TrajetCompose::GetMoyens() const
// Algorithme : Parcourt tous les sous-trajets et remplit le tableau des arrivées
{
    CelluleTrajetSimple *courant = ensembleTrajetsSimples;
    int count = 0;
    while (courant != NULL)
    {
        listeMoyens[count] = ((courant->trajet)->GetMoyens())[0];
        count++;
        courant = courant->suivant;
    }
    return listeMoyens;
} //----- Fin de GetArrivees

//-------------------------------------------- Constructeurs - destructeur
TrajetCompose::TrajetCompose(int nbSousTrajets_p, TrajetSimple *listeTrajetsSimple_p) : Trajet(nbSousTrajets_p)
/* Algorithme:
    - Allocation de mémoire pour le tableau des arrivées
    - Création d'une liste chaînée de trajets simples par copie profonde
    - Validation de la cohérence : arrivée[i] = départ[i+1]
*/
{
#ifdef MAP
    cout << "Appel au constructeur de <TrajetCompose>" << endl;
#endif
    // Allocation du tableau pour stocker toutes les arrivées
    listeArrivees = new char *[nbSousTrajets];
    CelluleTrajetSimple *celluleActuelle = new CelluleTrajetSimple;

    TrajetSimple *l_TS_p = listeTrajetsSimple_p;

    // Copie du premier élément avec le constructeur de copie (copie profonde)
    TrajetSimple *trajetCopie = new TrajetSimple(*l_TS_p);

    // Initialisation de la liste chaînée
    celluleActuelle->trajet = trajetCopie;
    celluleActuelle->suivant = NULL;
    ensembleTrajetsSimples = celluleActuelle;

    // Copie des éléments suivants avec validation de cohérence
    for (int i = 1; i < nbSousTrajets; i++)
    {
        // VALIDATION : l'arrivée du trajet précédent doit être le départ du suivant
        if (strcmp(listeTrajetsSimple_p[i - 1].GetArrivees()[0], listeTrajetsSimple_p[i].GetDepart()) == 0)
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
// Algorithme : Libère listeArrivees puis parcourt et détruit tous les éléments de la liste chaînée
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
