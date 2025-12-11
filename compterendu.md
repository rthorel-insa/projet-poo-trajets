# Compte Rendu - TP2 : Héritage et Polymorphisme

**Auteurs :** THOREL Romain et HAUSERMANN-PERNET Tristan  
**Date :** 12/12/2025  
**Module :** IF-3-POO1 - INSA Lyon

---

## A. Description simple des classes de l'application

### Graphe d'héritage

```
                    ┌─────────────┐
                    │   Trajet    │
                    │  (abstraite)│
                    └──────┬──────┘
                           │
                ┌──────────┴──────────┐
                │                     │
         ┌──────▼──────┐      ┌──────▼──────────┐
         │TrajetSimple │      │ TrajetComposé   │
         └─────────────┘      └─────────────────┘
         
         
         ┌─────────────┐
         │  Catalogue  │ ◄───── Gère une collection hétérogène
         └─────────────┘        de pointeurs Trajet*
```

### Justification de la conception

La classe `Catalogue` est indépendante de la hiérarchie d'héritage car son rôle réside dans la **gestion** des trajets. Elle utilise les objets de type `Trajet` pour effectuer les recherches et affichages associés sans avoir besoin de connaître leur type exact.

Notre application devait gérer deux types de trajets distincts : **trajets simples** et **trajets composés**. Ces deux types présentent des spécificités propres mais partagent également des caractéristiques communes. Afin de faciliter et généraliser leur gestion dans le catalogue, nous avons opté pour une approche polymorphique en ne manipulant que des objets de type `Trajet` sans spécification du type concret.

Pour cela, nous avons créé une **classe abstraite** `Trajet` rassemblant les points communs, puis deux classes dérivées (`TrajetSimple` et `TrajetCompose`) héritant de cette dernière. Cette architecture permet d'exploiter le **polymorphisme** pour traiter uniformément les deux types de trajets dans le catalogue.

---

### Classe `Trajet` (classe abstraite de base)

**Rôle :** Définir l'interface commune à tous les types de trajets et regrouper les attributs partagés.

**Attributs protégés :**
- `char* name` : Nom du trajet (tableau dynamique)
- `int nbSousTrajets` : Nombre de sous-trajets composant le trajet (1 pour un trajet simple, n pour un trajet composé)

**Méthodes publiques :**
- `char* GetName() const` : Accesseur pour le nom du trajet
- `int GetNbTrajets() const` : Accesseur pour le nombre de sous-trajets
- `virtual void AfficheTrajet() const = 0` : Méthode **purement virtuelle** pour afficher le trajet
- `virtual char* GetDepart() const = 0` : Méthode **purement virtuelle** retournant le lieu de départ
- `virtual char** GetArrivees() = 0` : Méthode **purement virtuelle** retournant la liste des arrivées

**Constructeurs et destructeur :**
- Constructeur paramétré : Alloue dynamiquement la mémoire pour `name` et effectue une copie avec `strcpy()`
- Constructeur par défaut : Permet l'initialisation d'un trajet vide, utile pour les tableaux d'objets
- Constructeur de copie : Réalise une copie profonde du nom
- `operator=` : Opérateur d'affectation avec copie profonde
- **Destructeur virtuel** : Libère la mémoire allouée pour `name` avec vérification préalable (protection contre les doubles libérations)

**Justification du destructeur virtuel :** Essentiel pour garantir l'appel des destructeurs des classes dérivées lors de la destruction polymorphique d'objets via un pointeur `Trajet*`.

---

### Classe `TrajetSimple` (classe dérivée)

**Rôle :** Représenter un trajet direct entre deux villes avec un moyen de transport unique.

**Attributs protégés :**
- `char* depart` : Ville de départ
- `char* arrivee` : Ville d'arrivée
- `char* moyen` : Moyen de transport (Train, Avion, Auto, Bateau)
- `char** listeArrivees` : Pointeur vers un tableau contenant l'adresse de `arrivee`

**Justification de `listeArrivees` :** Cet attribut peut sembler redondant pour un trajet simple, mais il est **nécessaire pour la généralisation polymorphique** dans le catalogue. En effet, la méthode virtuelle `GetArrivees()` doit retourner le même type (`char**`) pour tous les types de trajets. Pour un trajet simple, ce tableau contient un seul élément : l'adresse de `arrivee`.

**Méthodes publiques (implémentation des méthodes virtuelles) :**
- `char* GetDepart() const` : Retourne simplement `depart`
- `char** GetArrivees()` : Assigne `&arrivee` à `listeArrivees` et retourne ce tableau
- `char* GetMoyen() const` : Retourne le moyen de transport
- `void AfficheTrajet() const` : Affiche au format "nom = de départ à arrivée en moyen"

**Note sur `const` :** Toutes les méthodes sont `const` sauf `GetArrivees()` car cette dernière effectue l'assignation de `listeArrivees`.

**Constructeurs et destructeur :**
- Constructeur paramétré : Alloue et copie dynamiquement `depart`, `arrivee` et `moyen`
- Constructeur par défaut : Initialise tous les pointeurs à `NULL`
- Constructeur de copie : Réalise une copie profonde de tous les attributs
- Destructeur : Libère la mémoire allouée pour `depart`, `arrivee` et `moyen`

---

### Classe `TrajetCompose` (classe dérivée)

**Rôle :** Représenter un trajet complexe composé d'une succession de trajets simples cohérents.

**Attributs protégés :**
- `CelluleTrajetSimple* ensembleTrajetsSimples` : Pointeur vers la tête d'une **liste chaînée** de trajets simples
- `char** listeArrivees` : Tableau dynamique contenant les adresses de toutes les arrivées des sous-trajets

**Structure `CelluleTrajetSimple` :**
```cpp
typedef struct CelluleTrajetSimple {
    TrajetSimple* trajet;
    struct CelluleTrajetSimple* suivant;
} CelluleTrajetSimple;
```

**Justification de la liste chaînée :** Cette structure permet de gérer un nombre variable de sous-trajets de manière dynamique et facilite les opérations de parcours.

**Méthodes publiques :**
- `char* GetDepart() const` : Retourne le départ du premier sous-trajet (tête de liste)
- `char** GetArrivees()` : Parcourt la liste chaînée et remplit `listeArrivees` avec toutes les arrivées
- `void AfficheTrajet() const` : Parcourt la liste chaînée et affiche chaque segment avec séparateurs

**Constructeurs et destructeur :**
- **Constructeur paramétré** : 
  - Alloue `listeArrivees` avec la taille appropriée
  - Construit la liste chaînée en effectuant une **copie profonde** de chaque `TrajetSimple`
  - **Validation de cohérence** : Vérifie que l'arrivée du trajet i correspond au départ du trajet i+1
  - Si incohérence détectée : affichage d'un message d'erreur et arrêt de la construction
- Constructeur de copie : Copie profonde de toute la liste chaînée
- `operator=` : Libère la mémoire existante puis copie profonde
- **Destructeur** : Parcourt et détruit toutes les cellules ainsi que les objets `TrajetSimple` associés

---

### Classe `Catalogue`

**Rôle :** Gérer une collection hétérogène de trajets (simples et composés) et fournir les services de recherche.

**Attributs protégés :**
- `CelluleTrajet* ensembleTrajets` : Pointeur vers la tête d'une **liste chaînée** de trajets
- `int nbTrajets` : Compteur du nombre de trajets (utile pour les statistiques)

**Structure `CelluleTrajet` :**
```cpp
typedef struct CelluleTrajet {
    Trajet* trajet;              // Polymorphisme : peut pointer vers TrajetSimple ou TrajetCompose
    struct CelluleTrajet* suivant;
} CelluleTrajet;
```

**Méthodes publiques :**

1. **`void AfficherCatalogue() const`**  
   Parcourt la liste chaînée et appelle la méthode polymorphique `AfficheTrajet()` pour chaque trajet.

2. **`void AjouterTrajet(Trajet* traj)`**  
   Insertion en queue de liste chaînée. Le trajet passé en paramètre est déjà alloué dynamiquement (allocation effectuée dans `main.cpp` lors de la saisie utilisateur).

3. **`void RechercheSimple(char* depart, char* arrivee) const`**  
   Parcourt tous les trajets et compare leurs départs et arrivées avec la recherche demandée en utilisant les méthodes polymorphiques `GetDepart()` et `GetArrivees()`.

4. **`void RechercheComplexe(char* depart, char* arrivee, int garde_fou = 3) const`**  
   Lance la recherche récursive pour trouver tous les chemins possibles avec escales.

**Méthodes protégées (auxiliaires) :**

- **`void RechercheComplexeRecursive(char* depart, char* arrivee, int garde_fou, int profondeur) const`**  
  Fonction récursive implémentant un algorithme de **backtracking** :
  
  - **Paramètre `garde_fou`** : Limite le nombre maximum de trajets composant une solution (protection contre les cycles et explosion combinatoire)
  - **Paramètre `profondeur`** : Niveau actuel dans l'arbre de recherche (utilisé pour l'indentation de l'affichage)
  
  **Conditions d'arrêt :**
  1. `garde_fou == 0` : Profondeur maximale atteinte
  2. La destination finale est trouvée dans le trajet courant
  
  **Cas général :**
  - Pour chaque trajet partant du lieu `depart` :
    - Si le trajet contient directement `arrivee` → Affichage du trajet
    - Sinon → Appel récursif avec comme nouveau départ la dernière arrivée du trajet actuel
  
- **`bool ContientDestination(Trajet* trajet, char* destination) const`**  
  Vérifie si une destination est présente dans les arrivées d'un trajet.

- **`bool CheminExiste(char* depart, char* arrivee, int garde_fou) const`**  
  Optimisation pour `RechercheComplexe` : vérifie récursivement s'il existe un chemin avant d'afficher (évite d'afficher des chemins incomplets).

**Constructeurs et destructeur :**
- Constructeur par défaut : Initialise un catalogue vide
- Constructeur de copie : Copie profonde avec gestion polymorphique (utilise `dynamic_cast` pour déterminer le type réel)
- `operator=` : Libère puis copie profonde
- Destructeur : Parcourt la liste et détruit tous les trajets et cellules

---

## B. Description détaillée de la structure de données

### Architecture de la collection

Le catalogue utilise une **liste chaînée hétérogène** de pointeurs `Trajet*`, permettant de stocker indifféremment des `TrajetSimple` et des `TrajetCompose` grâce au polymorphisme.

### Structure mémoire pour le jeu d'essai

**Jeu d'essai :**
- **TS1** : Trajet simple "Lyon → Bordeaux en Train"
- **TC2** : Trajet composé de deux segments :
  - TS2-1 : "Lyon → Marseille en Bateau"
  - TS2-2 : "Marseille → Paris en Avion"
- **TS3** : Trajet simple "Lyon → Paris en Auto"

### Dessin précis de la mémoire

```
CATALOGUE
┌──────────────────────────┐
│ nbTrajets = 3            │
│ ensembleTrajets ────────┐│
└─────────────────────────┼┘
                          │
                          ▼
    ┌─────────────────────────────┐
    │ CelluleTrajet #1            │
    │  trajet ──────────┐         │
    │  suivant ────────┐│         │
    └──────────────────┼┼─────────┘
                       ││
        ┌──────────────┘│
        │               │
        ▼               ▼
   ┌─────────────────────────────┐
   │ TrajetSimple "TS1"          │
   │  Trajet (classe de base):   │
   │   - name = "TS1"            │
   │   - nbSousTrajets = 1       │
   │  TrajetSimple:              │
   │   - depart = "Lyon"         │
   │   - arrivee = "Bordeaux"    │
   │   - moyen = "Train"         │
   │   - listeArrivees ─────┐    │
   └────────────────────────┼────┘
                            │
                            └──► [&arrivee]
                            
                                 ┌─────────────────────────────┐
                                 │ CelluleTrajet #2            │
                                 │  trajet ──────────┐         │
                                 │  suivant ────────┐│         │
                                 └──────────────────┼┼─────────┘
                                                    ││
                                     ┌──────────────┘│
                                     │               │
                                     ▼               ▼
                                ┌─────────────────────────────────────────┐
                                │ TrajetCompose "TC2"                     │
                                │  Trajet (classe de base):               │
                                │   - name = "TC2"                        │
                                │   - nbSousTrajets = 2                   │
                                │  TrajetCompose:                         │
                                │   - listeArrivees ───┐                  │
                                │   - ensembleTrajets ─┼──┐               │
                                └──────────────────────┼──┼───────────────┘
                                                       │  │
                                           ["Marseille"│  │"Paris"]
                                                       │  │
                                                       │  ▼
                                        ┌──────────────┼──────────────────┐
                                        │ CelluleTS #1 │                  │
                                        │  trajet ─────┼──┐               │
                                        │  suivant ───┐│  │               │
                                        └─────────────┼┼──┼───────────────┘
                                                      ││  │
                                                      ││  ▼
                                                      ││ ┌──────────────────────────┐
                                                      ││ │ TrajetSimple "TS2-1"     │
                                                      ││ │  - depart = "Lyon"       │
                                                      ││ │  - arrivee = "Marseille" │
                                                      ││ │  - moyen = "Bateau"      │
                                                      ││ └──────────────────────────┘
                                                      │▼
                                        ┌─────────────────────────────┐
                                        │ CelluleTS #2                │
                                        │  trajet ──────┐             │
                                        │  suivant = NULL             │
                                        └───────────────┼─────────────┘
                                                        │
                                                        ▼
                                               ┌──────────────────────────┐
                                               │ TrajetSimple "TS2-2"     │
                                               │  - depart = "Marseille"  │
                                               │  - arrivee = "Paris"     │
                                               │  - moyen = "Avion"       │
                                               └──────────────────────────┘

                                                        ┌─────────────────────────────┐
                                                        │ CelluleTrajet #3            │
                                                        │  trajet ──────────┐         │
                                                        │  suivant = NULL   │         │
                                                        └───────────────────┼─────────┘
                                                                            │
                                                                            ▼
                                                                       ┌─────────────────────┐
                                                                       │ TrajetSimple "TS3"  │
                                                                       │  - depart = "Lyon"  │
                                                                       │  - arrivee = "Paris"│
                                                                       │  - moyen = "Auto"   │
                                                                       └─────────────────────┘
```

### Explications de la structure

1. **Liste chaînée principale (Catalogue)** :  
   Chaque cellule contient un pointeur `Trajet*` qui peut pointer vers un `TrajetSimple` ou un `TrajetCompose`.

2. **TrajetSimple (TS1, TS3)** :  
   - Stockage direct des attributs `depart`, `arrivee`, `moyen`
   - `listeArrivees` pointe vers l'adresse de `arrivee` pour uniformiser l'interface

3. **TrajetCompose (TC2)** :  
   - Contient sa propre liste chaînée de `TrajetSimple*`
   - `listeArrivees` est un tableau dynamique contenant les adresses de toutes les arrivées
   - Chaque sous-trajet est copié en profondeur (pas de partage de mémoire)

4. **Gestion polymorphique** :  
   Le catalogue ne connaît que le type `Trajet*`, mais grâce au mécanisme de liaison dynamique (vtable), l'appel à `AfficheTrajet()` ou `GetDepart()` exécute la bonne version selon le type réel de l'objet.

### Justification des choix structurels

- **Liste chaînée vs tableau dynamique** : La liste chaînée permet une insertion en temps constant (O(1)) en queue et une taille illimitée sans réallocation. Étant donné que nous n'avons pas besoin d'accès indexé rapide et que l'ordre d'insertion doit être préservé, c'est le choix optimal.

- **Copie profonde systématique** : Tous les constructeurs de copie et opérateurs d'affectation réalisent des copies profondes pour garantir l'indépendance des objets et éviter les doubles libérations. Cela respecte la **forme canonique de Coplien**.

- **Validation de cohérence dans TrajetCompose** : Le constructeur vérifie que l'arrivée du trajet i correspond au départ du trajet i+1, garantissant ainsi la validité sémantique du trajet composé.

---

## C. Réflexion sur les problèmes principaux rencontrés

### 1. Gestion du polymorphisme et uniformisation de l'interface

**Problématique :**  
Le catalogue doit manipuler les trajets de manière uniforme sans connaître leur type concret. Or, `TrajetSimple` et `TrajetCompose` présentent des différences structurelles fondamentales :
- `TrajetSimple` décrit directement les caractéristiques d'un trajet élémentaire
- `TrajetCompose` est une **collection** de `TrajetSimple`

**Solution adoptée :**  
Nous avons défini des **méthodes virtuelles pures** dans la classe de base `Trajet` :
- `AfficheTrajet()` : Chaque type implémente son propre affichage
- `GetDepart()` : Retour direct pour `TrajetSimple`, accès à la tête de liste pour `TrajetCompose`
- `GetArrivees()` : Point critique nécessitant une adaptation

**Difficulté spécifique avec `GetArrivees()` :**  
Initialement, nous avions envisagé un type de retour `char*` pour `TrajetSimple`, mais cela brisait le polymorphisme. Pour uniformiser l'interface, nous avons opté pour un retour `char**` pour tous les types :
- **TrajetSimple** : `listeArrivees` contient un seul élément (adresse de `arrivee`)
- **TrajetCompose** : `listeArrivees` contient toutes les adresses des arrivées des sous-trajets

**Conséquence sur l'utilisation :**
```cpp
// Départ (uniforme pour tous les types)
char* depart = trajet->GetDepart();

// Arrivée d'un trajet simple (nécessite déréférencement)
char* arriveeSimple = *(trajet->GetArrivees());

// Arrivées d'un trajet composé (parcours du tableau)
char** arrivees = trajet->GetArrivees();
for (int i = 0; i < trajet->GetNbTrajets(); i++) {
    cout << arrivees[i];
}
```

Cette solution, bien qu'asymétrique, préserve le polymorphisme et permet une gestion uniforme dans le catalogue.

---

### 2. Implémentation de la recherche complexe

**Problématique :**  
La recherche complexe doit trouver **tous les chemins possibles** entre deux villes, potentiellement avec plusieurs escales. Cela implique :
- Exploration exhaustive des combinaisons de trajets
- Gestion des cycles potentiels (éviter les boucles infinies)
- Affichage hiérarchique pour distinguer les niveaux d'escales

**Approches envisagées :**

1. **Approche initiale (graphe + BFS/DFS)** :  
   Construire un graphe où les nœuds sont les villes et les arêtes sont les trajets, puis appliquer un parcours en largeur (BFS) ou en profondeur (DFS).
   
   **Abandon de cette approche :**
   - Complexité de construction du graphe
   - Surconsommation mémoire pour représenter toutes les connexions
   - Nécessité de structures supplémentaires (listes d'adjacence, file/pile)
   - Non adapté aux contraintes du TP (pas de STL)

2. **Approche finale (backtracking récursif direct)** :  
   Parcours récursif de la liste de trajets avec backtracking :
   
   ```
   RechercheComplexeRecursive(depart, arrivee, garde_fou, profondeur):
       SI garde_fou == 0:
           RETOURNER (limite atteinte)
       
       POUR CHAQUE trajet dans le catalogue:
           SI trajet.depart == depart:
               SI arrivee ∈ trajet.arrivees:
                   AFFICHER trajet (solution trouvée)
               SINON:
                   derniereArrivee ← trajet.arrivees[nbSousTrajets - 1]
                   SI CheminExiste(derniereArrivee, arrivee, garde_fou - 1):
                       AFFICHER trajet
                       RechercheComplexeRecursive(derniereArrivee, arrivee, 
                                                  garde_fou - 1, profondeur + 1)
   ```

**Rôle du `garde_fou` :**  
Paramètre crucial limitant la profondeur de recherche. Si `garde_fou = 3`, un chemin peut comporter au maximum 3 trajets individuels. Cela évite :
- Les cycles infinis (A → B → A → B...)
- L'explosion combinatoire dans un catalogue dense
- Les chemins absurdes trop longs

**Optimisation avec `CheminExiste()` :**  
Avant d'afficher un trajet intermédiaire et de continuer la récursion, nous vérifions qu'il existe bien un chemin depuis la dernière arrivée vers la destination finale. Cela évite d'afficher des trajets qui ne mènent nulle part.

**Gestion de l'affichage hiérarchique :**  
Le paramètre `profondeur` permet d'indenter l'affichage en fonction du niveau de récursion, rendant visuellement explicite la structure des chemins avec escales.

---

### 3. Gestion mémoire et forme canonique de Coplien

**Problématique :**  
Avec l'allocation dynamique intensive (listes chaînées, tableaux de `char*`), nous devions garantir l'absence de fuites mémoire et de doubles libérations.

**Solution : Respect strict de la forme canonique de Coplien**

Pour toutes les classes gérant de la mémoire dynamique :

1. **Destructeur** : Libération systématique de toute la mémoire allouée
2. **Constructeur de copie** : Copie profonde de tous les attributs dynamiques
3. **Opérateur d'affectation** : Libération de la mémoire existante, puis copie profonde
4. **Destructeur virtuel dans Trajet** : Indispensable pour la destruction polymorphique

**Tests avec Valgrind :**  
L'utilisation de Valgrind a permis de détecter et corriger plusieurs problèmes :
- Oubli de libération de `listeArrivees` dans `TrajetCompose`
- Doubles libérations lors de l'affectation
- Fuites dans les listes chaînées (oubli de libérer les cellules)

---

### 4. Contraintes du TP (pas de STL, char* uniquement)

**Problématique :**  
L'interdiction d'utiliser la STL (sauf `iostream`) nous a obligés à réimplémenter manuellement toutes les structures de données.

**Conséquences :**
- Gestion manuelle des chaînes de caractères avec `char*`, `strcpy()`, `strcmp()`
- Implémentation manuelle des listes chaînées (pas de `std::list`)
- Gestion explicite de toute l'allocation/libération (pas de `std::unique_ptr`)

**Avantages pédagogiques :**
- Compréhension approfondie de la gestion mémoire
- Maîtrise des pointeurs et de l'indirection
- Appréciation de la valeur ajoutée de la STL moderne

---

## Conclusion

Ce TP nous a permis de mettre en pratique les concepts fondamentaux de la programmation orientée objet :
- **Héritage** : Factorisation du code commun dans une classe de base
- **Polymorphisme** : Manipulation uniforme d'objets hétérogènes via des méthodes virtuelles
- **Encapsulation** : Séparation claire entre interface publique et implémentation privée/protégée
- **Gestion mémoire** : Allocation dynamique, forme canonique de Coplien, destructeurs virtuels

Les principales difficultés rencontrées (uniformisation de l'interface, recherche récursive, gestion mémoire) ont été résolues par une conception rigoureuse et des choix d'implémentation réfléchis. Le respect des contraintes du TP (pas de STL) nous a contraints à une gestion bas niveau enrichissante sur le plan pédagogique.
