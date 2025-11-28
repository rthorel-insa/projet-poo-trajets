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
    char dep[] = "A";
    char arr[] = "B";
    char moy[] = "Velo";
    char name[] = "TS1";

    char arr2[] = "C";
    char moy2[] = "Avion";
    char name2[] = "TS2";

    char arr3[] = "D";
    char moy3[] = "Stassin";
    char name3[] = "TS3";

    TrajetSimple TS1(name, 1, dep, arr, moy);
    TrajetSimple TS2(name2, 1, arr, arr2, moy2);
    TrajetSimple TS3(name3, 1, arr2, arr3, moy3);

    int nb = 3;
    char name4[] = "TC1";
    TrajetSimple listeTS[3] = {TS1, TS2, TS3}; // On ne peut pas faire liste[nb] car on ne peut pas mettre de variable en paramètre

    TrajetCompose TC1(name4, nb, listeTS);

    // Création de trajets simples
    char dep4[] = "E";
    char arr4[] = "F";
    char arr5[] = "G";
    char arr6[] = "I";
    char moy4[] = "Voiture";
    char name5[] = "TS4";
    char name6[] = "TS5";

    TrajetSimple TS4(name5, 1, arr3, dep4, moy4);
    TrajetSimple TS5(name6, 1, arr5, arr6, moy2);

    // Création du catalogue
    Catalogue Catalog; // sans () car sinon le compilo croit que c'est une fonction je crois

    // Ajout dans le catalogue
    Catalog.AjouterTrajet(&TC1);
    Catalog.AjouterTrajet(&TS4);
    Catalog.AjouterTrajet(&TS5);

    // Affichage du catalogue
    Catalog.AfficherCatalogue();

    cout << endl;
    cout << "Voici les trajets correspondant à votre recherche simple" << endl;
    Catalog.RechercheSimple(dep, arr3);

    cout << "Voici les trajets correspondant à votre recherche complexe de " << dep << " à " << dep4 << endl;
    Catalog.RechercheComplexe(dep, dep4);
}