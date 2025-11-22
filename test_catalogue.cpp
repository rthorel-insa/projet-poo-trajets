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
    char dep[] = "Valence";
    char arr[] = "Cherbourg";
    char moy[] = "Velo";

    char arr2[] = "Caen";
    char moy2[] = "Avion";

    char arr3[] = "Allez l'ASSE";
    char moy3[] = "Stassin";

    TrajetSimple TS1(dep, arr, moy);
    TrajetSimple TS2(arr, arr2, moy2);
    TrajetSimple TS3(arr2, arr3, moy3);

    int nb = 3;
    TrajetSimple listeTS[3] = {TS1, TS2, TS3}; // On ne peut pas faire liste[nb] car on ne peut pas mettre de variable en paramètre

    TrajetCompose TC1(listeTS, nb);

    // Création de trajets simples
    char dep4[] = "Strasbourg";
    char arr4[] = "Belfort";
    char moy4[] = "Voiture";

    TrajetSimple TS4(dep4, arr4, moy4);
    TrajetSimple TS5(dep, arr2, moy2);

    // Création du catalogue
    Catalogue Catalog; // sans () car sinon le compilo croit que c'est une fonction je crois

    // Ajout dans le catalogue
    Catalog.AjouterTrajet(&TC1);
    Catalog.AjouterTrajet(&TS4);
    Catalog.AjouterTrajet(&TS5);

    // Affichage du catalogue
    Catalog.AfficherCatalogue();
}