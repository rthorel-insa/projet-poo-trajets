#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"
#include "TrajetCompose.h"
#include "Catalogue.h"

int main()
{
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
    
    // Create individual TrajetSimple objects
    TrajetSimple* TS2_1 = new TrajetSimple(nom3, 1, lyon, marseille, bateau);
    TrajetSimple* TS2_2 = new TrajetSimple(nom4, 1, marseille, paris, avion);
    
    // Create array of pointers (not objects)
    TrajetSimple* ListeTS[2] = {TS2_1, TS2_2};

    char nom5[] = "TC2";
    TrajetCompose* TC2 = new TrajetCompose(nom5, 2, ListeTS[0]);  // Pass the first element
    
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
                TrajetSimple* pointeurTS = new TrajetSimple[nbTrajets]; // pointeurTS remplie d'objets vides

                char* tab_depart = new char[99];
                char* tab_arrivee = new char[99];
                char* tab_moyen = new char[99];
                char* tab_nom = new char[99];

                for (int i = 0; i < nbTrajets; i++)
                {
                    cout << "Quel est le départ du trajet N° " << i << endl;
                    cin >> tab_depart;
                    cout << "Quelle est l'arrivée du trajet N° " << i << endl;
                    cin >> tab_arrivee;
                    cout << "Quel est le moyen du trajet N° " << i << endl;
                    cin >> tab_moyen;
                    cout << "Quel est le nom du trajet N° " << i << endl;
                    cin >> tab_nom;

                    pointeurTS[i] = TrajetSimple(tab_nom, nbTrajets, tab_depart, tab_arrivee, tab_moyen);
                }
                if (nbTrajets == 1)
                {
                    Catalog.AjouterTrajet(pointeurTS); 
                }
                else
                {
                    char* tab_nom_TC = new char[99];
                    cin >> tab_nom_TC;
                    TrajetCompose TC(tab_nom_TC, nbTrajets, pointeurTS); 
                    Catalog.AjouterTrajet(&TC);
                    delete[] tab_nom_TC;
                }
                delete[] tab_depart;
                delete[] tab_arrivee;
                delete[] tab_moyen;
                delete[] tab_nom;
                break;
            }
            case 3:
            {
                char* tab_dep = new char[99];
                cout << "Quel est le départ du trajet recherché" << endl;
                cin >> tab_dep;

                char* tab_arr = new char[99];
                cout << "Quelle est l'arrivée du trajet recherché" << endl;
                cin >> tab_arr;

                Catalog.RechercheSimple(tab_dep, tab_arr);
                delete[] tab_dep;
                delete[] tab_arr;
                break;
            }
            case 4:
            {
                char* tab_dep = new char[99];
                cout << "Quel est le départ du trajet recherché" << endl;
                cin >> tab_dep;

                char* tab_arr = new char[99];
                cout << "Quelle est l'arrivée du trajet recherché" << endl;
                cin >> tab_arr;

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