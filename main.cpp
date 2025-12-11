#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"
#include "TrajetCompose.h"
#include "Catalogue.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    // Configure la console Windows pour UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Création du catalogue de départ
    char lyon[] = "Lyon";
    char bordeaux[] = "Bordeaux";
    char train[] = "Train";
    char nom1[] = "TS1"; 
    TrajetSimple* TS1 = new TrajetSimple(nom1, 1, lyon, bordeaux, train);

    char paris[] = "Paris";
    char automobile[] = "Auto";
    char nom2[] = "TS3";
    TrajetSimple* TS3 = new TrajetSimple(nom2, 1, lyon, paris, automobile);

    char marseille[] = "Marseille";
    char bateau[] = "Bateau";
    char nom3[] = "TS2-1";
    char avion[] = "Avion";
    char nom4[] = "TS2-2";
    
    // Create array of TrajetSimple objects (not pointers)
    TrajetSimple ListeTS[2];
    ListeTS[0] = TrajetSimple(nom3, 1, lyon, marseille, bateau);
    ListeTS[1] = TrajetSimple(nom4, 1, marseille, paris, avion);

    char nom5[] = "TC2";
    TrajetCompose* TC2 = new TrajetCompose(nom5, 2, ListeTS);
    
    // Don't delete - they will leak but let's see if this fixes the double-free
    // delete TS2_1;
    // delete TS2_2;

    Catalogue Catalog;
    Catalog.AjouterTrajet(TS1);
    Catalog.AjouterTrajet(TS3);
    Catalog.AjouterTrajet(TC2);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    for(;;)
    {
        cout << "Bienvenue dans le catalogue, choisissez une option" << endl;
        cout << "0. Quitter" << endl;
        cout << "1. Voir le catalogue" << endl;
        cout << "2. Ajouter un trajet au catalogue" << endl;
        cout << "3. Recherche de trajet direct" << endl;
        cout << "4. Recherche avec escales" << endl;

        int choix;
        cin >> choix;
        switch(choix)
        {
            case 0:
            {
                cout << "au revoir" << endl;
                return 0;
            }
            case 1:
            {
                cout << "Voici le catalogue : " << endl;
                Catalog.AfficherCatalogue();
                cout << endl;
                break;
            }
            case 2:
            {
                int nbTrajets;
                cout << "Quelle est la longueur du trajet" << endl;
                cin >> nbTrajets;
                cin.ignore(1000, '\n'); // Nettoyer le buffer après la saisie du nombre
                
                bool trajetValide = false;
                while (!trajetValide)
                {
                    TrajetSimple* pointeurTS = new TrajetSimple[nbTrajets]; // pointeurTS remplie d'objets vides

                    char* tab_depart = new char[99];
                    char* tab_arrivee = new char[99];
                    char* tab_moyen = new char[99];
                    char* tab_nom = new char[99];
                    char arrivee_precedente[99];
                    bool premiere_iteration = true;

                    bool coherent = true;
                    for (int i = 0; i < nbTrajets; i++)
                    {
                        cout << "Quel est le départ du trajet N° " << i << endl;
                        cin.getline(tab_depart, 99);
                        
                        // Validation immédiate pour les trajets composés (à partir du 2ème sous-trajet)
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
                        cout << "Quel est le nom du trajet N° " << i << endl;
                        cin.getline(tab_nom, 99);

                        pointeurTS[i] = TrajetSimple(tab_nom, 1, tab_depart, tab_arrivee, tab_moyen);
                        
                        // Sauvegarder l'arrivée pour la validation du prochain trajet
                        strcpy(arrivee_precedente, tab_arrivee);
                        premiere_iteration = false;
                    }
                    
                    if (coherent)
                    {
                        if (nbTrajets > 1)
                        {
                            char* tab_nom_TC = new char[99];
                            cout << "Quel est le nom du trajet composé" << endl;
                            cin.getline(tab_nom_TC, 99);
                            TrajetCompose* TC = new TrajetCompose(tab_nom_TC, nbTrajets, pointeurTS); 
                            Catalog.AjouterTrajet(TC);
                            delete[] tab_nom_TC;
                        }
                        else
                        {
                            // Pour un trajet simple, créer une copie dynamique
                            TrajetSimple* TS = new TrajetSimple(pointeurTS[0]);
                            Catalog.AjouterTrajet(TS);
                        }
                        trajetValide = true;
                    }
                    
                    delete[] pointeurTS;
                    delete[] tab_depart;
                    delete[] tab_arrivee;
                    delete[] tab_moyen;
                    delete[] tab_nom;
                }
                break;
            }
            case 3:
            {
                char* tab_dep = new char[99];
                cout << "Quel est le départ du trajet recherché" << endl;
                cin.ignore(1000, '\n');
                cin.getline(tab_dep, 99);

                char* tab_arr = new char[99];
                cout << "Quelle est l'arrivée du trajet recherché" << endl;
                cin.getline(tab_arr, 99);

                Catalog.RechercheSimple(tab_dep, tab_arr);
                delete[] tab_dep;
                delete[] tab_arr;
                break;
            }
            case 4:
            {
                char* tab_dep = new char[99];
                cout << "Quel est le départ du trajet recherché" << endl;
                cin.ignore(1000, '\n');
                cin.getline(tab_dep, 99);

                char* tab_arr = new char[99];
                cout << "Quelle est l'arrivée du trajet recherché" << endl;
                cin.getline(tab_arr, 99);

                Catalog.RechercheComplexe(tab_dep, tab_arr);
                delete[] tab_dep;
                delete[] tab_arr;
                break;
            }
            default:
                cout << "Réessayer" << endl;
        }
    }
    
    return 0;
}