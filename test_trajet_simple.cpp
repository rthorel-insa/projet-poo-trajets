#include <iostream>
using namespace std;
#include "TrajetSimple.h"
#include "Trajet.h"

int main()
{
#ifdef MAP
    cout << "=== Début du programme de test ===" << endl;
#endif

    char dep[] = "Valence";
    char arr[] = "Cherbourg";
    char moy[] = "Velo";
    char name[] = "TS1";

    TrajetSimple TS1(name, 1, dep,arr,moy);

    cout << TS1.GetDepart() << endl;
    cout << *(TS1.GetArrivees()) << endl;
    cout << TS1.GetMoyen() << endl;
    TS1.AfficheTrajet();

}