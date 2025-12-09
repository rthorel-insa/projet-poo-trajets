#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"
#include "TrajetCompose.h"
#include "Catalogue.h"

int main()
{
#ifdef MAP
    cout << "=== Début du programme de test ===" << endl;
#endif

    // Création du premier trajet complexe
    char A[] = "A";
    char B[] = "B";
    char moy[] = "Velo";
    char name[] = "TS1";

    char C[] = "C";
    char moy2[] = "Avion";
    char name2[] = "TS2";

    char D[] = "D";
    char moy3[] = "Stassin";
    char name3[] = "TS3";

    TrajetSimple TS1(name, 1, A, B, moy);
    TrajetSimple TS2(name2, 1, B, C, moy2);
    TrajetSimple TS3(name3, 1, C, D, moy3);

    int nb = 3;
    char name4[] = "TC1";
    TrajetSimple listeTS[3] = {TS1, TS2, TS3}; // On ne peut pas faire liste[nb] car on ne peut pas mettre de variable en paramètre

    TrajetCompose TC1(name4, nb, listeTS);

    // Création de trajets simples
    char E[] = "E";
    char F[] = "F";
    char G[] = "G";
    char I[] = "I";
    char moy4[] = "Voiture";
    char name5[] = "TS4";
    char name6[] = "TS5";
    char name7[] = "TS6";

    TrajetSimple TS4(name5, 1, D, E, moy4);
    TrajetSimple TS5(name6, 1, G, I, moy2);
    TrajetSimple TS6(name7, 1, E, G, moy4);

    // Création du catalogue
    Catalogue Catalog; // sans () car sinon le compilo croit que c'est une fonction je crois

    // Ajout dans le catalogue
    Catalog.AjouterTrajet(&TC1);
    Catalog.AjouterTrajet(&TS4);
    Catalog.AjouterTrajet(&TS5);
    Catalog.AjouterTrajet(&TS6);

    // Affichage du catalogue
    Catalog.AfficherCatalogue();

    cout << endl;
    cout << "Voici les trajets correspondant à votre recherche simple" << endl;
    Catalog.RechercheSimple(E, G);

    cout << "Voici les trajets correspondant à votre recherche complexe de " << D << " à " << I << endl;
    Catalog.RechercheComplexe(D, I);
}