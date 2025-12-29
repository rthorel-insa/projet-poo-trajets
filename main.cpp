#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"
#include "TrajetCompose.h"
#include "Catalogue.h"

int main()
{
    cout << "Début programme" << endl;
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // INITIALISATION DU CATALOGUE DE DÉPART AVEC DES EXEMPLES
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Création du catalogue et ajout des trajets initiaux
    Catalogue Catalog;
    char catalogue_initial[] = "catalogue.csv";
    Catalog.ReconstruireCatalogue(catalogue_initial);
    cout << "fin de construction du catalogue initial" << endl;
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // BOUCLE PRINCIPALE - MENU INTERACTIF
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    for (;;)
    {
        // Affichage du menu
        cout << "Bienvenue dans le catalogue, choisissez une option" << endl;
        cout << "0. Quitter" << endl;
        cout << "1. Voir le catalogue" << endl;
        cout << "2. Ajouter un trajet au catalogue" << endl;
        cout << "3. Recherche de trajet direct" << endl;
        cout << "4. Recherche avec escales" << endl;
        cout << "5. Sauvegarde catalogue" << endl;
        cout << "6. Restitution catalogue" << endl;

        int choix;
        cin >> choix;
        switch (choix)
        {
        case 0:
        {
            cout << "au revoir" << endl;
            return 0;
        }
        case 1:
        {
            // Affichage de tous les trajets du catalogue
            cout << "Voici le catalogue : " << endl;
            Catalog.AfficherCatalogue();
            cout << endl;
            break;
        }
        case 2:
        {
            // AJOUT D'UN NOUVEAU TRAJET (SIMPLE OU COMPOSÉ)
            int nbTrajets;
            cout << "Quelle est la longueur du trajet" << endl;
            cin >> nbTrajets;
            cin.ignore(1000, '\n'); // Nettoyer le buffer après la saisie du nombre

            bool trajetValide = false;
            while (!trajetValide) // Boucle de validation : recommence si les trajets sont incohérents
            {
                TrajetSimple *pointeurTS = new TrajetSimple[nbTrajets]; // Tableau de trajets simples

                // Allocation des buffers pour les saisies utilisateur
                char *tab_depart = new char[99];
                char *tab_arrivee = new char[99];
                char *tab_moyen = new char[99];
                char arrivee_precedente[99];
                bool premiere_iteration = true;

                bool coherent = true;
                // Saisie de chaque sous-trajet
                for (int i = 0; i < nbTrajets; i++)
                {
                    cout << "Quel est le départ du trajet N° " << i << endl;
                    cin.getline(tab_depart, 99);

                    // VALIDATION IMMÉDIATE : vérifier que le départ correspond à l'arrivée précédente
                    if (nbTrajets > 1 && !premiere_iteration)
                    {
                        if (strcmp(arrivee_precedente, tab_depart) != 0)
                        {
                            cout << "Erreur: Le départ que vous avez saisi (\"" << tab_depart
                                 << "\") ne correspond pas à l'arrivée du trajet précédent (\""
                                 << arrivee_precedente << "\")." << endl;
                            cout << "Veuillez resaisir l'ensemble des trajets." << endl;
                            coherent = false;
                            break;
                        }
                    }

                    cout << "Quelle est l'arrivée du trajet N° " << i << endl;
                    cin.getline(tab_arrivee, 99);
                    cout << "Quel est le moyen du trajet N° " << i << endl;
                    cin.getline(tab_moyen, 99);

                    pointeurTS[i] = TrajetSimple(1, tab_depart, tab_arrivee, tab_moyen);

                    // Sauvegarde de l'arrivée pour valider le prochain trajet
                    strcpy(arrivee_precedente, tab_arrivee);
                    premiere_iteration = false;
                }

                if (coherent)
                {
                    if (nbTrajets > 1)
                    {
                        // Création d'un TRAJET COMPOSÉ
                        TrajetCompose *TC = new TrajetCompose(nbTrajets, pointeurTS);
                        Catalog.AjouterTrajet(TC);
                    }
                    else
                    {
                        // Création d'un TRAJET SIMPLE (copie dynamique pour le catalogue)
                        TrajetSimple *TS = new TrajetSimple(pointeurTS[0]);
                        Catalog.AjouterTrajet(TS);
                    }
                    trajetValide = true;
                }

                // Libération de la mémoire temporaire
                delete[] pointeurTS;
                delete[] tab_depart;
                delete[] tab_arrivee;
                delete[] tab_moyen;
            }
            break;
        }
        case 3:
        {
            // RECHERCHE SIMPLE : trouve les trajets directs (départ -> arrivée)
            char *tab_dep = new char[99];
            cout << "Quel est le départ du trajet recherché" << endl;
            cin.ignore(1000, '\n');
            cin.getline(tab_dep, 99);

            char *tab_arr = new char[99];
            cout << "Quelle est l'arrivée du trajet recherché" << endl;
            cin.getline(tab_arr, 99);

            Catalog.RechercheSimple(tab_dep, tab_arr);
            delete[] tab_dep;
            delete[] tab_arr;
            break;
        }
        case 4:
        {
            // RECHERCHE AVANCÉE : trouve les trajets avec escales (combinaisons possibles)
            char *tab_dep = new char[99];
            cout << "Quel est le départ du trajet recherché" << endl;
            cin.ignore(1000, '\n');
            cin.getline(tab_dep, 99);

            char *tab_arr = new char[99];
            cout << "Quelle est l'arrivée du trajet recherché" << endl;
            cin.getline(tab_arr, 99);

            Catalog.RechercheComplexe(tab_dep, tab_arr);
            delete[] tab_dep;
            delete[] tab_arr;
            break;
        }
        case 5:
        {
            cout << "Quel type de sauvegarde souhaiteriez vous :" << endl;
            cout << "1. Sans critère" << endl;
            cout << "2. Uniquement trajets simples" << endl;
            cout << "3. Uniquement trajets composés" << endl;
            cout << "4. Selon ville de départ/arrivée" << endl;
            cout << "5. Selon une sélection" << endl;
            cout << "6. Retour" << endl;
        }
        default:
            cout << "Réessayer" << endl;
        }
    }

    return 0;
}