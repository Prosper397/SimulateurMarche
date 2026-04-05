# 📈 Simulateur de Marché Boursier — C++

> Simulateur de marché boursier en C++ — projet d'apprentissage couvrant les structs, classes, vecteurs, fichiers et algorithmes de base. Permet d'acheter/vendre des actions, simuler des journées boursières et sauvegarder son portefeuille.

---

## 🎯 Objectif du projet

Ce projet a été conçu comme exercice d'apprentissage du C++. Il simule un marché boursier fictif où l'investisseur peut gérer un portefeuille d'actions sans risquer de vrai argent.

---

## 🚀 Fonctionnalités

- Affichage des cours du marché en temps réel (simulé)
- Achat et vente d'actions avec calcul du prix moyen pondéré
- Simulation de journées boursières avec variations aléatoires (entre -5% et +5%)
- Affichage du portefeuille avec plus-values / moins-values latentes
- Calcul du patrimoine total (solde + valeur des actions)
- Sauvegarde du portefeuille dans un fichier texte
- Guide du débutant intégré

---

## 🏦 Actions disponibles

| Code | Entreprise   | Prix initial |
|------|-------------|-------------|
| ENP  | EnergiePlus  | 75.50 $     |
| BMX  | BanqueMax    | 230.00 $    |
| MNA  | MineraIA     | 45.25 $     |
| STV  | SanteVie     | 320.75 $    |
| AFT  | AutoFuture   | 89.00 $     |
| AGW  | AgroWorld    | 62.30 $     |
| CTB  | CryptoBase   | 180.90 $    |

---

## 🛠️ Concepts C++ couverts

- **Structs** — `Action`, `LignePortefeuille`
- **Classes** — `Marche`, `Portefeuille` avec encapsulation (public/private)
- **Vecteurs** — `vector<Action>`, `vector<LignePortefeuille>`
- **Références** — passage par référence (`&`) pour modifier les objets
- **Constructeurs** — initialisation des objets
- **Méthodes const** — méthodes en lecture seule
- **Fichiers** — sauvegarde avec `ofstream`
- **Aléatoire** — `rand()` et `srand()` pour les variations de prix
- **Formatage** — `setw()`, `setprecision()`, `fixed`, `left`, `right`
- **Gestion d'erreurs** — `try/catch`, validation des entrées

---

## ⚙️ Compilation et exécution

### Prérequis
- Compilateur g++ (GCC)

### Compiler
```bash
g++ simul.cpp -o simul
```

### Exécuter
```bash
./simul.exe        # Windows
./simul            # Linux / Mac
```

---

## 📁 Structure du projet

```
SimulateurMarche/
├── simul.cpp                       # Code source principal
└── portefeuille_sauvegarde.txt     # Généré après une sauvegarde (option 6)
```

---

## 📸 Aperçu

```
+=======================================================+
|   SIMULATEUR DE MARCHE BOURSIER - DEBUTANT C++       |
|   Apprenez le trading sans risquer de vrai argent !  |
+=======================================================+

+-------------------------------------+
|          MENU PRINCIPAL             |
+-------------------------------------+
|  1. Voir les cours du marche        |
|  2. Voir mon portefeuille           |
|  3. Acheter des actions             |
|  4. Vendre des actions              |
|  5. Simuler une nouvelle journee    |
|  6. Sauvegarder                     |
|  7. Aide et conseils                |
|  0. Quitter                         |
+-------------------------------------+
```

---

## 👤 Auteur

**Prosper** — Étudiant en informatique, projet d'apprentissage C++
