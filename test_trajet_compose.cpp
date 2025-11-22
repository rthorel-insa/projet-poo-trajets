#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"
#include "TrajetCompose.h"

int main()
{
#ifdef MAP
    cout << "=== Début du programme de test ===" << endl;
#endif

    char dep[] = "Valence";
    char arr[] = "Cherbourg";
    char moy[] = "Velo";

    char arr2[] = "Caen";
    char moy2[] = "Avion";

    char arr3[] = "Allez l'ASSE";
    char moy3[] = "Stassin";

    TrajetSimple TS1(dep,arr,moy);
    TrajetSimple TS2(arr, arr2, moy2);
    TrajetSimple TS3(arr2, arr3, moy3);

    int nb = 3;
    TrajetSimple* listeTS[nb] = {TS1, TS2, TS3};

    TrajetCompose TC1(listeTS, nb);

    TC1.afficheTrajet();
}