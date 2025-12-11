/*************************************************************************
                           TrajetCompose  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
*************************************************************************/

//---------- Interface de la classe <TrajetCompose> (fichier TrajetCompose.h) ----------------
#if !defined(TrajetCompose_H)
#define TrajetCompose_H

//--------------------------------------------------- Interfaces utilisées
#include "Trajet.h"
#include "TrajetSimple.h"
//------------------------------------------------------------- Constantes

//------------------------------------------------------------------ Types
typedef struct CelluleTrajetSimple
{
    TrajetSimple *trajet;
    struct CelluleTrajetSimple *suivant;
} CelluleTrajetSimple;
//------------------------------------------------------------------------
// Rôle de la classe <TrajetCompose>
//
// Représente un trajet complexe composé d'une succession de trajets simples.
// Chaque sous-trajet doit être cohérent : l'arrivée du trajet N doit
// correspondre au départ du trajet N+1. La classe gère automatiquement
// cette validation lors de la construction.
//------------------------------------------------------------------------

class TrajetCompose : public Trajet
{
    //----------------------------------------------------------------- PUBLIC

public:
    //----------------------------------------------------- Méthodes publiques

    void AfficheTrajet() const override;
    // Mode d'emploi : Affiche le trajet composé avec tous ses sous-trajets
    // Contrat : Aucun

    char *GetDepart() const override;
    // Mode d'emploi : Retourne le départ du premier sous-trajet
    // Contrat : Retourne un pointeur valide ou un message d'erreur si la liste est vide

    char **GetArrivees() override;
    // Mode d'emploi : Retourne la liste de toutes les arrivées des sous-trajets
    // Contrat : Retourne un tableau de pointeurs vers des chaînes de caractères

    //-------------------------------------------- Constructeurs - destructeur
    TrajetCompose(char *name_p, int nbSousTrajets_p, TrajetSimple *listeTrajetsSimple_p);
    // Mode d'emploi : Construit un trajet composé à partir d'un tableau de trajets simples
    // Contrat : listeTrajetsSimple_p doit pointer vers un tableau de nbSousTrajets_p éléments
    //           Les trajets doivent être cohérents (arrivée[i] = départ[i+1])

    TrajetCompose(const TrajetCompose &other);
    // Mode d'emploi : Constructeur de copie, effectue une copie profonde
    // Contrat : Aucun

    TrajetCompose &operator=(const TrajetCompose &other);
    // Mode d'emploi : Opérateur d'affectation, effectue une copie profonde
    // Contrat : Aucun

    ~TrajetCompose();
    // Mode d'emploi : Libère la mémoire de tous les sous-trajets
    // Contrat : Aucun

    //------------------------------------------------------------------ PRIVE

protected:
    //----------------------------------------------------- Méthodes protégées

    //----------------------------------------------------- Attributs protégés
    CelluleTrajetSimple *ensembleTrajetsSimples;
    char **listeArrivees;
};

//-------------------------------- Autres définitions dépendantes de <TrajetCompose>

#endif // TrajetCompose_H
