/*************************************************************************
                           Catalogue  -  description
                             -------------------
    début                : 12/12/2025
    copyright            : (C) 2025 par THOREL Romain et HAUSERMANN-PERNET Tristan
    e-mail               : romain.thorel@insa-lyon.fr et tristan.hausermann-pernet@insa-lyon.fr
*************************************************************************/

//---------- Réalisation de la classe <Catalogue> (fichier Catalogue.cpp) ------------

//---------------------------------------------------------------- INCLUDE

//-------------------------------------------------------- Include système
using namespace std;
#include <iostream>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>

//------------------------------------------------------ Include personnel
#include "Trajet.h"
#include "Catalogue.h"
#include "TrajetCompose.h"
#include "TrajetSimple.h"

//------------------------------------------------------------- Constantes

//----------------------------------------------------------------- PUBLIC

//----------------------------------------------------- Méthodes publiques
void Catalogue::AjouterTrajet(Trajet *Traj)
// Algorithme : Ajoute un trajet à la fin de la liste chaînée
{
    nbTrajets++;
    CelluleTrajet *nouveau = new CelluleTrajet;
    nouveau->trajet = Traj;
    nouveau->suivant = NULL;

    // Si c'est le premier trajet, initialiser la liste
    if (ensembleTrajets == NULL)
    {
        ensembleTrajets = nouveau;
    }
    // Sinon, parcourir jusqu'à la fin et ajouter
    else
    {
        CelluleTrajet *courant = ensembleTrajets;
        while (courant->suivant != NULL)
        {
            courant = courant->suivant;
        }
        courant->suivant = nouveau;
    }
} //----- Fin de AjouterTrajet

void Catalogue::AfficherCatalogue() const
// Algorithme : Parcourt la liste chaînée et affiche chaque trajet avec son numéro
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
} //----- Fin de AfficherCatalogue

void Catalogue::RechercheSimple(char *depart, char *arrivee) const
// Algorithme : Parcourt le catalogue et affiche les trajets dont le départ et l'arrivée correspondent
{
    cout << "Voici les trajets correspondant à votre recherche simple" << endl;
    cout << "--------------------------------------------------" << endl;
    bool trouve = false;
    CelluleTrajet *courant = ensembleTrajets;

    // Parcours de tous les trajets du catalogue
    while (courant != NULL)
    {
        char *departTrajet = courant->trajet->GetDepart();

        // Vérifier si le départ correspond
        if (strcmp(depart, departTrajet) == 0)
        {
            if (ContientDestination(courant->trajet, arrivee))
            {
                courant->trajet->AfficheTrajet();
                cout << endl;
                trouve = true;
            }
        }
        courant = courant->suivant;
    }
    if (!trouve)
    {
        cout << "Aucun trajet trouvé." << endl;
    }
    cout << "--------------------------------------------------" << endl;
} //----- Fin de RechercheSimple

void Catalogue::RechercheComplexe(char *depart, char *arrivee, int garde_fou) const
// Algorithme : Lance la recherche récursive pour trouver tous les chemins possibles avec escales
{
    cout << "Voici les trajets correspondant à votre recherche complexe de " << depart << " à " << arrivee << endl;
    cout << "--------------------------------------------------" << endl;

    // Vérifier si un chemin existe avant de lancer la recherche récursive
    if (!CheminExiste(depart, arrivee, garde_fou))
    {
        cout << "Aucun trajet trouvé." << endl;
    }
    else
    {
        RechercheComplexeRecursive(depart, arrivee, garde_fou, 0);
    }
    cout << "--------------------------------------------------" << endl;
} //----- Fin de RechercheComplexe

void Catalogue::RechercheComplexeRecursive(char *depart, char *arrivee, int garde_fou, int profondeur) const
// Algorithme : Recherche récursive avec backtracking
//              - garde_fou : limite la profondeur de recherche (nombre max de trajets combinés)
//              - profondeur : niveau actuel dans l'arbre de recherche (pour l'indentation)
{
    // Cas de base: limite de profondeur atteinte (protection contre boucle infinie)
    if (garde_fou == 0)
    {
        return;
    }

    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        char *departTrajet = courant->trajet->GetDepart();

        // Vérifier si ce trajet part du bon endroit
        if (strcmp(departTrajet, depart) == 0)
        {
            // Vérifier si la destination finale est dans ce trajet (chemin direct)
            if (ContientDestination(courant->trajet, arrivee))
            {
                // Trajet direct trouvé - afficher avec indentation
                for (int i = 0; i < profondeur; i++)
                {
                    cout << "  ";
                }
                courant->trajet->AfficheTrajet();
                cout << endl;
            }
            else
            {
                // Continuer récursivement depuis la dernière arrivée du trajet actuel
                char **listeArrivees = courant->trajet->GetArrivees();
                int nbSousTrajets = courant->trajet->GetNbTrajets();
                char *derniereArrivee = listeArrivees[nbSousTrajets - 1];

                // Vérifier d'abord s'il existe un chemin depuis cette arrivée vers la destination
                // (optimisation : évite d'afficher des chemins qui ne mènent nulle part)
                if (CheminExiste(derniereArrivee, arrivee, garde_fou - 1))
                {
                    // Afficher ce trajet car il fait partie d'un chemin valide
                    for (int i = 0; i < profondeur; i++)
                    {
                        cout << "  ";
                    }
                    courant->trajet->AfficheTrajet();
                    cout << endl;

                    // Appel récursif
                    RechercheComplexeRecursive(derniereArrivee, arrivee, garde_fou - 1, profondeur + 1);
                }
            }
        }

        courant = courant->suivant;
    }
} //----- Fin de RechercheComplexeRecursive

void Catalogue::SauvegardeSansCritere() const
// Algorithme :
{
    fstream file;
    file.open("catalogue.csv", ios::out | ios::app);

    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        Trajet *trajetCourant = courant->trajet;
        int nbSousTrajets = trajetCourant->GetNbTrajets();
        file << nbSousTrajets << ";";

        char** listeArrivees = trajetCourant->GetArrivees();
        char** listeMoyens = trajetCourant->GetMoyens();

        file << trajetCourant->GetDepart() << ";" << listeArrivees[0] << ";" << listeMoyens[0] << ";";

        for (int i = 0; i < nbSousTrajets; ++i)
        {
            file << listeArrivees[i-1] << ";" << listeArrivees[i] << ";" << listeMoyens[i] << ";"; 
        }
        courant = courant->suivant;
    }

    file.close();
} //----- Fin de SauvegardeSansCritere

void Catalogue::SauvegardeSelonType(char* type) const
{
    fstream file;
    file.open("catalogue.csv", ios::out | ios::app);

    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        Trajet *trajetCourant = courant->trajet;
        int nbSousTrajets = trajetCourant->GetNbTrajets();

        if (((strcmp(type, "TC") == 0) && (nbSousTrajets > 1)) || ((strcmp(type, "TS")) && (nbSousTrajets == 1)))
        {         
            file << nbSousTrajets << ";";

            char** listeArrivees = trajetCourant->GetArrivees();
            char** listeMoyens = trajetCourant->GetMoyens();

            file << trajetCourant->GetDepart() << ";" << listeArrivees[0] << ";" << listeMoyens[0] << ";";

            for (int i = 0; i < nbSousTrajets; ++i)
            {
                file << listeArrivees[i-1] << ";" << listeArrivees[i] << ";" << listeMoyens[i] << ";"; 
            }
        }
        courant = courant->suivant;
    }

    file.close();
}

void Catalogue::SauvegardeSelonVille(char* depart_demandee, char* arrivee_demandee) const
{
    fstream file;
    file.open("catalogue.csv", ios::out | ios::app);

    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        Trajet *trajetCourant = courant->trajet;
        int nbSousTrajets = trajetCourant->GetNbTrajets();
        char* depart = trajetCourant->GetDepart();
        char** listeArrivees = trajetCourant->GetArrivees();
        char** listeMoyens = trajetCourant->GetMoyens();

        if ((depart_demandee == NULL) && (arrivee_demandee == NULL))
        {
            cout << "Erreur" << endl;
            return;
        }
        else
        {
            if ((depart_demandee != NULL) && (arrivee_demandee != NULL))
            {
                if ((strcmp(depart, depart_demandee) == 0) && (strcmp(listeArrivees[nbSousTrajets-1], arrivee_demandee) == 0))
                {
                    file << nbSousTrajets << ";";
                    file << trajetCourant->GetDepart() << ";" << listeArrivees[0] << ";" << listeMoyens[0] << ";";
                    for (int i = 0; i < nbSousTrajets; ++i)
                    {
                        file << listeArrivees[i-1] << ";" << listeArrivees[i] << ";" << listeMoyens[i] << ";"; 
                    }
                }
            }
            else if ((arrivee_demandee != NULL) && (depart_demandee == NULL))
            {
                if (strcmp(arrivee_demandee, listeArrivees[nbSousTrajets-1]) == 0)
                {
                    file << nbSousTrajets << ";";
                    file << trajetCourant->GetDepart() << ";" << listeArrivees[0] << ";" << listeMoyens[0] << ";";
                    for (int i = 0; i < nbSousTrajets; ++i)
                    {
                        file << listeArrivees[i-1] << ";" << listeArrivees[i] << ";" << listeMoyens[i] << ";"; 
                    }
                }
            }
            else
            {
                if (strcmp(depart_demandee, depart) == 0)
                {
                    file << nbSousTrajets << ";";
                    file << trajetCourant->GetDepart() << ";" << listeArrivees[0] << ";" << listeMoyens[0] << ";";
                    for (int i = 0; i < nbSousTrajets; ++i)
                    {
                        file << listeArrivees[i-1] << ";" << listeArrivees[i] << ";" << listeMoyens[i] << ";"; 
                    }
                }
            }
        }   
        courant = courant->suivant;        
    }
    file.close();
}

void Catalogue::ReconstruireCatalogue(char *nom_catalogue)
{
    cout << "Début de la fonction Reconstruire" << endl;
    ifstream file(nom_catalogue); // Utilisation de ifstream pour la lecture (plus sûr)

    if (!file) {
        cerr << "Erreur : Impossible d'ouvrir le fichier." << endl;
        return;
    }

    // --- ÉTAPE 1 : SE PLACER À LA FIN DE LA LISTE EXISTANTE ---
    CelluleTrajet *courant = ensembleTrajets;
    
    // Si la liste n'est pas vide, on avance jusqu'au dernier élément
    if (courant != NULL) {
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
    }
    cout << "Positionnement en fin de liste terminé." << endl;

    vector<string> row;
    string line, word;

    // --- ÉTAPE 2 : LECTURE DU FICHIER LIGNE PAR LIGNE ---
    while (getline(file, line))
    {
        if (line.empty()) continue; // On ignore les lignes vides

        stringstream s(line);
        row.clear();

        while (getline(s, word, ';')) {
            row.push_back(word);
        }

        // SÉCURITÉ : On vérifie qu'on a bien lu des données
        if (row.empty()) continue;

        int nbSousTrajets = atoi(row[0].c_str());
        
        // --- ÉTAPE 3 : PRÉPARATION DES DONNÉES (Ton tableau de TrajetSimple) ---
        
        // Note : Cela suppose que TrajetSimple a un constructeur par défaut
        TrajetSimple *tableauTS = new TrajetSimple[nbSousTrajets]; 

        for (int i = 0; i < nbSousTrajets; i++)
        {
            // Calcul des index pour récupérer VilleDepart, VilleArrivee, Transport
            // Format supposé : nb; Dep1; Arr1; Trans1; Dep2; Arr2; Trans2...
            int idxDep = 1 + (3 * i);
            int idxArr = 2 + (3 * i);
            int idxTra = 3 + (3 * i);

            // Sécurité anti-crash si la ligne est corrompue
            if (idxTra >= row.size()) {
                cerr << "Erreur : Ligne mal formée dans le fichier." << endl;
                break; 
            }

            // On utilise c_str() et un cast (char*) pour correspondre à tes constructeurs
            // C'est plus sûr que &row[...][0]
            tableauTS[i] = TrajetSimple(
                1, 
                (char*)row[idxDep].c_str(), 
                (char*)row[idxArr].c_str(), 
                (char*)row[idxTra].c_str()
            );
        }

        // --- ÉTAPE 4 : CRÉATION DE LA CELLULE ET DU TRAJET FINAL ---
        
        CelluleTrajet *nvCell = new CelluleTrajet;
        nvCell->suivant = NULL;

        if (nbSousTrajets > 1) {
            // Cas Trajet Composé
            // On passe le tableau. Attention : TrajetCompose doit gérer la copie ou l'appartenance.
            nvCell->trajet = new TrajetCompose(nbSousTrajets, tableauTS);
            cout << "Trajet composé créé." << endl;
        } 
        else {
            // Cas Trajet Simple
            // On utilise le constructeur de copie pour créer un nouveau TS à partir du tableau
            nvCell->trajet = new TrajetSimple(tableauTS[0]);
            cout << "Trajet simple créé." << endl;
        }

        // Nettoyage du tableau temporaire (Important si TrajetCompose fait une copie profonde)
        // Si TrajetCompose prend juste le pointeur sans copier, enlevez cette ligne !
        // delete[] tableauTS; 

        // --- ÉTAPE 5 : CHAÎNAGE DANS LA LISTE ---
        
        if (ensembleTrajets == NULL) {
            // Si la liste était vide au début
            ensembleTrajets = nvCell;
            courant = nvCell;
        } else {
            // Si on avait déjà des éléments, on ajoute à la suite
            courant->suivant = nvCell;
            courant = nvCell;
        }
    }

    cout << "Reconstruction terminée." << endl;
}

//-------------------------------------------- Constructeurs - destructeur
Catalogue::Catalogue()
// Algorithme : Initialise un catalogue vide avec nbTrajets à 0 et ensembleTrajets à NULL
{
#ifdef MAP
    cout << "Appel au constructeur de <Catalogue>" << endl;
#endif
    nbTrajets = 0;
    ensembleTrajets = NULL;
} //----- Fin de Catalogue

Catalogue::Catalogue(const Catalogue &other)
// Algorithme : Copie profonde de la liste chaînée de trajets
{
#ifdef MAP
    cout << "Appel au constructeur de copie de <Catalogue>" << endl;
#endif
    nbTrajets = other.nbTrajets;

    if (other.ensembleTrajets == NULL)
    {
        ensembleTrajets = NULL;
        return;
    }

    // Copie du premier élément
    CelluleTrajet *courantSource = other.ensembleTrajets;
    CelluleTrajet *nouvelleCellule = new CelluleTrajet;

    // Déterminer le type de trajet et copier en conséquence
    TrajetSimple *ts = dynamic_cast<TrajetSimple *>(courantSource->trajet);
    if (ts != NULL)
    {
        nouvelleCellule->trajet = new TrajetSimple(*ts);
    }
    else
    {
        TrajetCompose *tc = dynamic_cast<TrajetCompose *>(courantSource->trajet);
        nouvelleCellule->trajet = new TrajetCompose(*tc);
    }
    nouvelleCellule->suivant = NULL;
    ensembleTrajets = nouvelleCellule;

    // Copie des éléments suivants
    CelluleTrajet *courantDestination = nouvelleCellule;
    courantSource = courantSource->suivant;

    while (courantSource != NULL)
    {
        nouvelleCellule = new CelluleTrajet;

        TrajetSimple *ts = dynamic_cast<TrajetSimple *>(courantSource->trajet);
        if (ts != NULL)
        {
            nouvelleCellule->trajet = new TrajetSimple(*ts);
        }
        else
        {
            TrajetCompose *tc = dynamic_cast<TrajetCompose *>(courantSource->trajet);
            nouvelleCellule->trajet = new TrajetCompose(*tc);
        }

        nouvelleCellule->suivant = NULL;
        courantDestination->suivant = nouvelleCellule;
        courantDestination = nouvelleCellule;
        courantSource = courantSource->suivant;
    }
} //----- Fin du constructeur de copie

Catalogue &Catalogue::operator=(const Catalogue &other)
// Algorithme : Libère la mémoire existante puis copie profonde
{
#ifdef MAP
    cout << "Appel à l'operator= de <Catalogue>" << endl;
#endif
    if (this != &other)
    {
        // Libération de la mémoire existante
        CelluleTrajet *courant = ensembleTrajets;
        while (courant != NULL)
        {
            CelluleTrajet *suivant = courant->suivant;
            delete courant->trajet;
            delete courant;
            courant = suivant;
        }

        // Copie des attributs simples
        nbTrajets = other.nbTrajets;

        if (other.ensembleTrajets == NULL)
        {
            ensembleTrajets = NULL;
        }
        else
        {
            // Copie du premier élément
            CelluleTrajet *courantSource = other.ensembleTrajets;
            CelluleTrajet *nouvelleCellule = new CelluleTrajet;

            TrajetSimple *ts = dynamic_cast<TrajetSimple *>(courantSource->trajet);
            if (ts != NULL)
            {
                nouvelleCellule->trajet = new TrajetSimple(*ts);
            }
            else
            {
                TrajetCompose *tc = dynamic_cast<TrajetCompose *>(courantSource->trajet);
                nouvelleCellule->trajet = new TrajetCompose(*tc);
            }
            nouvelleCellule->suivant = NULL;
            ensembleTrajets = nouvelleCellule;

            // Copie des éléments suivants
            CelluleTrajet *courantDestination = nouvelleCellule;
            courantSource = courantSource->suivant;

            while (courantSource != NULL)
            {
                nouvelleCellule = new CelluleTrajet;

                TrajetSimple *ts = dynamic_cast<TrajetSimple *>(courantSource->trajet);
                if (ts != NULL)
                {
                    nouvelleCellule->trajet = new TrajetSimple(*ts);
                }
                else
                {
                    TrajetCompose *tc = dynamic_cast<TrajetCompose *>(courantSource->trajet);
                    nouvelleCellule->trajet = new TrajetCompose(*tc);
                }

                nouvelleCellule->suivant = NULL;
                courantDestination->suivant = nouvelleCellule;
                courantDestination = nouvelleCellule;
                courantSource = courantSource->suivant;
            }
        }
    }
    return *this;
} //----- Fin de operator=

Catalogue::~Catalogue()
// Algorithme : Parcourt et détruit tous les trajets et cellules de la liste chaînée
{
#ifdef MAP
    cout << "Appel au destructeur de <Catalogue>" << endl;
#endif
    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        CelluleTrajet *suivant = courant->suivant;
        delete courant->trajet;
        delete courant;
        courant = suivant;
    }
    ensembleTrajets = NULL;
} //----- Fin de ~Catalogue

//------------------------------------------------------------------ PRIVE

//----------------------------------------------------- Méthodes protégées
bool Catalogue::ContientDestination(Trajet *trajet, char *destination) const
// Algorithme : Parcourt toutes les arrivées du trajet pour vérifier
// si la destination recherchée s'y trouve
{
    char **arrivees = trajet->GetArrivees();
    int nbTrajets = trajet->GetNbTrajets();

    for (int i = 0; i < nbTrajets; i++)
    {
        if (strcmp(arrivees[i], destination) == 0)
        {
            return true;
        }
    }
    return false;
} //----- Fin de ContientDestination

bool Catalogue::CheminExiste(char *depart, char *arrivee, int garde_fou) const
// Algorithme : Vérifie récursivement s'il existe un chemin de depart à arrivee
//              Utilisé pour optimiser RechercheComplexe (ne pas afficher de chemins incomplets)
{
    // Cas de base : limite atteinte
    if (garde_fou == 0)
    {
        return false;
    }

    CelluleTrajet *courant = ensembleTrajets;
    while (courant != NULL)
    {
        if (strcmp(courant->trajet->GetDepart(), depart) == 0)
        {
            // Si ce trajet contient directement la destination
            if (ContientDestination(courant->trajet, arrivee))
            {
                return true;
            }

            // Sinon, vérifier récursivement depuis la dernière arrivée
            char **listeArrivees = courant->trajet->GetArrivees();
            int nbSousTrajets = courant->trajet->GetNbTrajets();
            char *derniereArrivee = listeArrivees[nbSousTrajets - 1];

            if (CheminExiste(derniereArrivee, arrivee, garde_fou - 1))
            {
                return true;
            }
        }
        courant = courant->suivant;
    }

    return false;
} //----- Fin de CheminExiste
