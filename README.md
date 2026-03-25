# 🚄 Gestion de Catalogue de Trajets (C++)

Ce projet consiste en une application de gestion de catalogue de transports permettant de stocker, rechercher et sauvegarder des trajets simples ou composés. Il a été développé dans le cadre de la formation d'ingénieur à l'**INSA Lyon**.

---

## 📝 Description du Projet

L'application permet de manipuler deux types de trajets via un menu interactif :
* **Trajet Simple :** Un voyage direct entre une ville de départ et une ville d'arrivée avec un moyen de transport donné (ex: Train, Avion, Auto).
* **Trajet Composé :** Une succession de trajets simples où l'arrivée du trajet $n$ correspond obligatoirement au départ du trajet $n+1$.

Le cœur du projet repose sur l'utilisation du **polymorphisme** en C++ pour traiter uniformément les différents types de trajets au sein d'une structure de données dynamique (liste chaînée de pointeurs).

---

## 🚀 Fonctionnalités Principales

1. **Gestion du Catalogue :** Ajout dynamique de trajets simples et complexes avec vérification stricte de la cohérence des escales lors de la saisie.
2. **Affichage :** Consultation de l'ensemble des itinéraires disponibles dans le catalogue.
3. **Recherche Simple :** Trouve les trajets directs (sans escale) correspondant exactement à une ville de départ et une ville d'arrivée.
4. **Recherche Complexe :** Algorithme récursif avec *backtracking* permettant de trouver des itinéraires combinant plusieurs trajets du catalogue pour relier deux villes.
5. **Persistance des données :** * Sauvegarde du catalogue dans un fichier `.csv` (totale, par type ou par ville).
   * Reconstruction (rechargement) automatique du catalogue à partir du fichier `catalogue.csv` au lancement du programme.

---

## 🏗️ Architecture Technique

Le projet suit une conception orientée objet rigoureuse avec une gestion manuelle de la mémoire (allocation dynamique) :

* **`Trajet` :** Classe de base abstraite définissant l'interface commune (`AfficheTrajet`, `GetDepart`, `GetArrivees`, etc.).
* **`TrajetSimple` :** Classe dérivée gérant un segment unique de voyage.
* **`TrajetCompose` :** Classe dérivée contenant une liste chaînée de `TrajetSimple`.
* **`Catalogue` :** Gère une liste chaînée (`CelluleTrajet`) de pointeurs de type `Trajet*`, exploitant la résolution dynamique des liens.

---

## 🛠️ Compilation et Exécution

### Prérequis
* Un compilateur C++ (GCC/MinGW, Clang ou MSVC).
* (Optionnel) `make` si vous utilisez un Makefile.

### Compilation manuelle
Placez-vous dans le répertoire du projet et exécutez la commande suivante :
```bash
g++ -std=c++11 -Wall -Wextra -o gestion_trajets main.cpp Catalogue.cpp Trajet.cpp TrajetSimple.cpp TrajetCompose.cpp
