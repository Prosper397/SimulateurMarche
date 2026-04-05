// Simulateur de marché boursier :

// Directives #include(bibliothèques standart : header files)

#include <iostream> // ça équivaut à input/output stream et donne accès à : count(afficher), cin(saisir)
#include <vector>   //donne accès à "vector" : 1 tableau dynamique(ça peut grandir ou retrécir automatiqument)
#include <string>   // donne accès au type "string" pr stocker du texte
#include <iomanip>  // iomanip = input/output manipulation(ça donne accès à setw(), setprecision(), left, right, fixed)
// ces outils servent à bien aligfner les colonnes d'1 tableau
#include <cstdlib>  // "cstdlib" = C Standard Library, ça donne accès à rand() pr les nombres aléatoires et srand() : initialisation
#include <ctime>     // "ctime" = C Time, donne accès à time() : retourne l'heure actuelle en secondes depuis le 01/01/1970. c'est utilisé pr 
// pr rendre rand() vraiment aléatoire
#include <fstream>   // "fstream" = file stream
//donne accès à ofstream(écrire 1 fichier) et ifstream(lire 1 fichier)
#include <algorithm> // boite à outils pr les algos: sort(), find()...
#include <cmath>   // "cmath" = C Mathematics
// donne accès à abs() pr la valeur absolue, sqrt(), pow(), etc.

using namespace std;  // c'est pr éviter d'écrire :
/*std::count << "Bonjour";
std::string nom;
std::vector<int> tableau.
Avec cette ligne, on peut écrire simplmnt :
count <<"Bonjour";
string nom;
vector<int> tableau */

// Partie 1 : Les structures(struct)

/*1e structure(struct) est 1 moule qui regroupe +sieurs variables de types #ts sous 1 mm nom.
Analogie: 1e fiche d'info sur 1 produit ds 1e base de données */

// Structure "Action"
/*ça représente 1e action boursière(1e entreprise cotée en bourse)/
Chq variable à l'intérieur s'appelle 1 "membre" ou "champ" */

struct Action {
    string nom;  // Le nom complet de l'entreprise
    //ex: "TechCorp"
    string symbole;  // Le code court utilisé en bourse
    // ex : "TCH" pr TechCorp, "AAPL" pr Apple 
    double prix;  // le prix actuel en dollars
    //ex: 150.75 signifie 150 dollars et 75 cents
    double variation;  // variation de prix du jr(exprimé en %)
    //ex: +2.5 signifie que le prix a monté de 2.5% aujourd'hui
    // -1.3 signifie 1e baisse de 1.3%
}; // Le pt virgule est obligatoire après l'accolade pr 1e struct/class 

// Structure "LignePortefeuille"
/*ça représente 1e ligne ds le protefeuille de l'investisseur,
ie les infos sur 1e action qu'il possède*/
struct LignePortefeuille {
    string symbole; // Le code d'action qu'on possède
    int quantite;  // Le nbre d'actions qu'on possède
    //ex: 10 singifie "je possède 10 actions TCH"
    double prixAchat;  // prix moyen auquel on achète ces actions.
    /*Si on achète 5 actions à 100$ puis 5 autres à 110$,
    le prix moyen est (5*100 + 5*110) / 10 = 105$ */

};

// Partie 2 : Les classes(class)

/*1e class est comme 1e struct, mais + puissante.Elle peut contenir :
    -des données(variables membres): ce que l'objet sait
    -des fcts membres(méthodes) : ce que l'objet peut faire
*/

/* Classe Marche : ça représente le marché boursier ds son ensemble
Elle gère la liste des actions et leur évolution ds le tps
*/

class Marche {
    private: 
    vector<Action> actions;
    /*"vector<Action> : 1 tableau dynamique contenant des élts de type "Action"
    Le Le <Action> entre chevrons indique le type des élts stockés. C'est ce qu'on appelle 
    1 "template"(gabarit générique) en C++.
    Ce tableau va contenir ttes les actions dispos sur le marché. "*/

    public:  
    // Le constructeur pr défaut
    Marche(){
        srand((unsigned int)time(0)); /*"srand" = "seed random" = ça initialise
        le générateur de nbres aléatoires. Sans srand, rand() donnerait tjrs la mm séquence de nbres.
        time(0) retourne le nbre de secondes écoulées depuis le 01/01/1970
        Ce nbre change chq seconde, dc la séquence de rand()  sera #te à chq exécution du programme.
        "(unsigned int)" est 1 CAST : ns convertissons le résultat de time()(qui est de type "time_t") en "unsigned int" (entier non-signe)
        car c'est ce que srand() attend en paramètre.*/


        // Initalisons le vecteur "actions" avec 1e liste de valeurs
        actions = {
            // chq ligne crée 1 objet "Action" en remplissant ses 4 chps:
            // {nom, symbole, prix, variation}

            {"EnergiePlus", "ENP", 75.50, 0.0},
            {"BanqueMax","BMX", 230.00, 0.0},
            {"MineraIA", "MNA", 45.25, 0.0},
            {"SanteVie", "STV", 320.75, 0.0},
            {"AutoFuture", "AFT", 89.00, 0.0},
            {"AgroWorld", "AGW", 62.30, 0.0},
            {"CryptoBase", "CTB", 180.90, 0.0}
        };
    }

    // Méthode simulerJournee()
    /*ça simule l'écoulement d'1e journée boursière : chq action
    prend 1e valeur aléatoire de variation entre -5% et +5%*/

    void simulerJournee(){
        for(Action& a : actions) // Le "&" est crucial, c'est 1e référence
        /*Sans "&", "Action a" cree 1e copie de l'élt. Modifier 'a' ne modifie pas l'élt original ds le vecteur.
        Avec "&", "Action& a" est 1 alias direct vers l'élt original. Modifier 'a' modifie bien l'élt ds le vecteur. */
         {
            double variation = ((rand() % 1001) - 500) / 100.0; 
            /*rand() : ça gènère 1 entier aléatoire entre 0 et RAND_MAX(svt 32767)
            rand() % 1001 : nbre entre 0 et 1000 inclus
            1001 car 1000 % 1001 = 1000, mais 1001 % 1001 = 0
            ¨Pr avoir 1001 valeurs possibles : 0, 1, 2, ...., 1000
            Onn soustrait 500, dc le résultat va de -500 à +500.
            On divise par 100.0(Le ".0" pr forcer la division en nbre 
            décomal, pas en division entière !). */

            a.variation = variation;  // on stocke la variation calculée ds le chp
            // 'variation' de l'action

            a.prix = a.prix * (1.0 + variation / 100.0); // formule financière
            // nouveau_prix = ancien_prix *(1 + taux_variation)
            
            if(a.prix < 1.0) a.prix = 1.0;  /*le prix ne peut jamais tber 
            en dessous de 1$.*/

        }
    }

    // Méthode afficherCours()
    /*ça affiche 1 tableau formaté de ttes les actions et leurs prix.*/

    void afficherCours() const {
        /*const a la fin de la méthode garantit que cette méthode ne modifie
        aucune donnée membre de la classe*/

        cout << "\n"; /*cout: character output = sortie standard
        << est l'opérateur d'insertion : envoie la donnée vers cout*/

        cout << "+-------------------------------------------------------+\n";
        cout << "|          COURS DU MARCHE DU JOUR                      |\n"; // FIX: "count" -> "cout"
        cout << "+------+------------------+----------+-----------+------+\n";
        cout << "| CODE | ENTREPRISE       |    PRIX  | VARIATION |      |\n";
        cout << "+------+------------------+----------+-----------+------+\n";

        for(const Action& a : actions) {
            // const : on promet de ne pas modifier 'a'(c'est logique puisqu'on veut jst lire et afficher, pas modifier)
            // on utilise 1e référence pr éviter 1e copie inutile en mémoire(
            //optimisation)

            string signe = (a.variation >= 0) ? "+" : "";
            string tendance = (a.variation >= 0) ? " [UP] " : "[DOWN]"; // on choisit le texte à afficher 
            // selon la direction

            cout << "| " << left << setw(4) << a.symbole // FIX: "count" -> "cout"
            /*"left" aligne le texte à gauche ds la colonne
            "setw(4) : "set width définit la largeur de la prochaine valeur affichée à 4 
            caractères. Si TCH fait 3 caractères, 1 espace est ajoutée pr atteindre 4.
            setw() n'a d'effet que sur la prochiane valeur*/

            << " | " << setw(16) << a.nom // le nom de l'entreprise ds 1e colonne de 16 caractères
            << " | " << right << setw(7) << fixed << setprecision(2) << a.prix << "$"
            /*"right" aligne à droite(pr les nombres)
            "setw(7)" : colonne de 7 caractères
            "fixed" force la notation décimale fixe(pas scientifique)
            Sans fixe, 0.001 pourrait s'afficher "1e-3".
            Avec fixed, 0.001 s'affiche 0.00(2 décimales)
            "setprecision(1)" 1 chiffre après la virgule pr la variation*/

            << " | " << tendance << "|\n"; // fin de la ligne du tableau avc le saut de ligne

        }

        cout << "+------+------------------+----------+-----------+------+\n"; //pied du tableau

    }

    // Méthode "getPrix()": ça retourne le prix d'1e action pr son symbole

    double getPrix(const string& symbole) const {
        //"const string& symbole", le paramètre est 1e référence constante

        for (const Action& a : actions) // parcours de ttes les actions du tableau
        {
            if(a.symbole == symbole) return a.prix; /*Si le symbole de l'action 
            courante correspond à celui cherché, ns retournons immédiatement son prix*/ 
        }
        return -1.0;
        /*Si on sort de la boucle sans avoir trouvé le symbole, on retourne -1.0 comme valeur
        sentinelle signifiant "non trouvé"*/
    }

    // Méthode symboleExiste() : ça vérifie si 1 symbole est valide

    bool symboleExiste(const string& symbole) const {
        return getPrix(symbole) != -1.0;
    }

    // Méhtode getActions() : accesseur(getter) du vecteur actions

    const vector<Action>& getActions() const {
        // "const vetcor<Action>&" retourne 1e référence constante vers le vecteur
        return actions;
    }

};

// class Portefeuille : ça gère l'argent et les actions de l'investisseur

class Portefeuille {
    private:
    string nomInvestisseur;    // Le nom du joueur
    double solde;       // l'argent cash disponible en dollars
    vector<LignePortefeuille> positions;        // la liste des actions possédées
// chq élt = 1e ligne du portefeuille
    int nombreTransactions; //compteur d'achat + ventes effectuées
    public:
    //le constructeur (ça initialise le portefeuille)
    Portefeuille(const string& nom, double soldeInitial) {
        nomInvestisseur = nom; // on copie reçu ds la variable membre
        solde = soldeInitial;
        nombreTransactions = 0; // On commnence à 0 transaction. L'investisseur n'a rien encore fait
    } 

    // Méthode acheter(): achète des actions
    bool acheter(const string& symbole, int quantite, double prix) {
        double coutTotal = prix * quantite;
        if(coutTotal > solde) // A-t-on assez d'argent?(si le cout dépasse le solde, l'achat est impossible)
         {
            cout << "\n[ERREUR] Fonds insuffisants !\n";
            cout << "  Coût total : " << fixed << setprecision(2) << coutTotal << "$\n";
            cout << "  Votre solde : " << solde << "$\n";
            cout << "  Manquant  : " << (coutTotal - solde) << "$\n";
            return false;
        }
        solde -= coutTotal; // on déduit le cout de l'achat du solde disponible
        nombreTransactions++;
        for(LignePortefeuille& pos : positions) // on parcourt ttes les positions existantes pr voir si l'invesisseur possède déja cette action
        {
            if(pos.symbole == symbole)  // si Oui, on ne crée pas 1e nouvelle ligne, on met ç jr l'existante
            {
                double totalAncien = pos.prixAchat * pos.quantite; // FIX: variable manquante ajoutée
                double totalNouveau = prix * quantite;  
                pos.quantite += quantite;
                pos.prixAchat = (totalAncien + totalNouveau) / pos.quantite; /*Formule du prix moyen pondéré :
                valeur_totale_ancienne + valeur_totale_nouvelle* / quantite_totale*/

                cout << "\n[OK] Achat réussi ! +" << quantite << " " << symbole
                << " à " << fixed << setprecision(2) << prix << "$)\n";

                return true;
            }
        }

        LignePortefeuille nouvelle;
        nouvelle.symbole = symbole;
        nouvelle.quantite = quantite;
        nouvelle.prixAchat = prix;

        positions.push_back(nouvelle); /*Le push_back ajoute 1 élt à la fin
        du vecteur. Le vecteur grandit automatiquement pr accueillir le nouvel élt.
        Pas besoin de gérer la mémoire manuellement.
        */

        cout << "\n[OK] Achat réussi ! +" << quantite << " " << symbole // FIX: "count" -> "cout"
              << " a " << fixed << setprecision(2) << prix << "$\n";
        cout << "  Coout : " << coutTotal << "$ | Solde restant : " << solde << "$\n"; // FIX: "count" -> "cout"
        return true; // l'achat a réussi      
    }

    // Méthode vendre() : vend des actions du portefeuille

    bool vendre(const string& symbole, int quantite, double prix) {
        for(int i = 0; i < (int)positions.size(); i++)  // (int) est 1 cast : positions.size() rteourn e1 "size_t"(entzier non-signé), on le convertit en 
        // int pr éviter 1 avertissemnt du compilateur lors de la comparaison avec "i" (int signe)
        {
            if(positions[i].symbole == symbole){
                if(positions[i].quantite < quantite) // possède-t-on assez d'actions à vendre?
                {
                    cout << "\n[ERREUR] Vous n'avez que "
                         << positions[i].quantite <<  " actions " << symbole << " !\n";
                         return false;
                }

                double recette = prix * quantite; // argent reçu de la vente : prix_de_vente * nombre_vendu
                double coutAchat = positions[i].prixAchat * quantite; // ce qu'on avait payé à l'origine pr ces actions

                double profit = recette - coutAchat; // calcul du profit/perte
                /*Si recette > coutAchat, on a gagné de l'argent(plus-value)
                Si recette < coutAchat, on a perdu de l'argent(moins-value)*/
                solde += recette; // l'argent de la vente revient ds notre compte
                positions[i].quantite -= quantite; // on retire les actions vendues d enotre portefeuille
                nombreTransactions++; // 1e vente est aussi 1e transaction
                if(positions[i].quantite == 0) //si on a vendu ttes nos actions de ce type
                {
                    positions.erase(positions.begin() + i); /*erase supprime 1 élt du vecteur
                    psoitions.begin() retourne 1 itérateur (pointeur) vers le debut du vecteur
                    "+ i" décale cet itérateu rde i positions, pointant ainsi vers l'élt i*
                    Après erase, le vecteur se "referme" : tous les élts suivants 
                    sont décalés d'1e postion vers la gauche.*/
                }
                cout << "\n[OK] Vente réussie ! -" << quantite << " " << symbole
                     << " a " << fixed << setprecision(2) << prix << "$\n";

                if (profit >= 0)
                    cout << "  Profit  : +" << profit << "$ [GAIN]\n";
                else
                    cout << "  Résultat: " << profit << "$ [PERTE]\n"; /*Si profit < 0, il s'affiche avec son "-" naturel.*/

                cout << "  Nouveau solde : " << solde << "$\n";
                return true;   // Vente réussie
            }

        }
        // si on arrive ici, c'est qu'on n'a pas trouvé l'action ds le portefeuille
        cout << "\n[ERREUR] Vous ne possedez pas d'actions " << symbole << " ! \n";
        return false;
    } 

    // Méthode afficherportefeuille() : ça affiche l'état du portefeuille
    void afficherPortefeuille(const Marche& marche) const {
        double valeurTotaleActions = 0.0; /*variable accumulatrice : on va y ajouter la valeur de chq actions 
        possedée*/
        cout << "\n";
        cout << "+-----------------------------------------------------------+\n"; // FIX: << manquant
        cout << "| PORTEFEUILLE DE : " << left << setw(42) << nomInvestisseur << "|\n";
        /*left aligne le nom à gauche*/
        cout << "+-----------------------------------------------------------+\n";
        cout << "| Solde disponible : " << right << setw(10) << fixed << setprecision(2) << solde // FIX: "rigth" -> "right"
            << " $                          |\n";
        cout << "+------+------+----------+----------+----------+------------+\n";
        cout << "| CODE | QTE  | ACH.MOY. | PRIX ACT.| VALEUR   | PROFIT/PERTE|\n";
        cout << "+------+------+----------+----------+----------+------------+\n";

        if (positions.empty()) /*empty() retourne true si le vecteur est vode*/
        {
            cout << "| Aucune action en portefeuille                             |\n";
        }
        else {
            for(const LignePortefeuille& pos : positions)
            {
                double prixActuel = marche.getPrix(pos.symbole); // on intérroge me marché pr avoir le prix actuel de cette action
                double valeur = prixActuel * pos.quantite; // valeur actuelle de cette position
                double plv = (prixActuel - pos.prixAchat) * pos.quantite; 
                /*plv = Plus-Value / Moins-Value(profit ou perte latent)
                C'est latent car on n'a pas encore vendu(c'est jst théorique)*/
                valeurTotaleActions += valeur;
                string etat = (plv >= 0) ? " [+] " : " [-] "; /*Indicateur visuel: [+] si en gain et [-] si en perte*/
                cout << "| " << left << setw(4) << pos.symbole
                     << " | " << right << setw(4) << pos.quantite 
                     << " | " << setw(7) << fixed << setprecision(2) << pos.prixAchat << "$"
                     << " | " << setw(7) << prixActuel << "$"
                     << " | " << setw(7) << valeur << "$"
                     << " | " << etat << setw(6) << plv << "$ |\n";
            }
        }

        double patrimoine = solde + valeurTotaleActions; /*patrimoine = argent cash + valeur de ttes les actions
        , C'est la richesse totale de l'investisseur à cet instant*/
        cout << "+------+------+----------+----------+----------+------------+\n";
        cout << "| Valeur actions   : " << right << setw(10) << valeurTotaleActions 
             << " $                          |\n";
        cout << "| PATRIMOINE TOTAL : " << right << setw(10) << patrimoine 
             << " $                          |\n";
        cout << "| Transactions     : " << right << setw(10) << nombreTransactions
             << "                            |\n";
        cout << "+-----------------------------------------------------------+\n";               


    }
    // Méthode sauvegarder() : ça écrit le portefeuille ds 1 fichier texte
    void sauvegarder(const Marche& marche) const {
        ofstream fichier("portefeuille_sauvegarde.txt");
        /*ofstream = Output File Stream =  Flux de sortie vers 1 fichier
        On crée 1 objet "fichier" qui ouvre (ou crée) le fichier indiqué.
        Si le fichier n'existe pas, il est créé automatiquement,
        si le fichier existe déja, son contenu est remplacé ou écrasé*/

        if(!fichier)
         {
            cout << "\n[ERREUR] Impossible de sauvegarder !\n";
            return; // on quitte la fct sans rien faire;
        }
        fichier << "=== SAUVEGARDE PORTEFEUILLE ===\n"; /*écrit ds le fichier au lieu d'afficher ds le terminal.*/
        fichier << "Investisseur : " << nomInvestisseur << "\n";
        fichier << "Solde        : " << fixed << setprecision(2) << solde << "$\n";
        fichier << "Transactions : " << nombreTransactions << "\n\n"; // 2 sauts de lignes insérés
        fichier << "--- POSITIONS ---\n";

        for(const LignePortefeuille& pos : positions)
        //parcours de chq position pr écrire ds le fichier
         {
            double prixActuel = marche.getPrix(pos.symbole); // prix actuel de l'action(issu du marché)
            double plv = (prixActuel - pos.prixAchat) * pos.quantite; //Plus/Moins-value actuelle

            fichier << pos.symbole
                    << " | Qte: " << pos.quantite
                    << " | Achat: " << pos.prixAchat << "$"
                    << " | Actuel: " << prixActuel << "$"
                    << " | +/-: " << plv << "$\n";  // c'est le "chainning" qu'on a fait ici
        }
        fichier.close(); // ferme proprement le fichier
        /*Sans close(), les données peuvent ne pas être écrites(elles restent en mémoire tampon et ne
        sont pas "vidées" ds le fichier)*/
        cout << "\n[OK] Sauvegarde dans 'portefeuille_sauvegarde.txt'\n";
    }

    // les accesseurs (getters) : Ils donnent accès en lecture seulle aux données privées(encapsulation)
    double getSolde() const {
        return solde;
    }

    int getNombrePositions() const {
        return (int)positions.size();
    }
};

// Fonctions utilies(elles st globales et servent à organiser l'affichage)

// Fct afficherMenu() : affiche le menu preincipal

void afficherMenu() {
    cout << "\n"; // pr aérer l'affichage
    cout << "+-------------------------------------+\n"; // FIX: << manquant
    cout << "|          MENU PRINCIPAL             |\n"; // FIX: << manquant
    cout << "+-------------------------------------+\n"; // FIX: << manquant
    cout << "|  1. Voir les cours du marche        |\n";
    cout << "|  2. Voir mon portefeuille           |\n";
    cout << "|  3. Acheter des actions             |\n";
    cout << "|  4. Vendre des actions              |\n";
    cout << "|  5. Simuler une nouvelle journee    |\n";
    cout << "|  6. Sauvegarder                     |\n";
    cout << "|  7. Aide et conseils                |\n";
    cout << "|  0. Quitter                         |\n";
    cout << "+-------------------------------------+\n";
    cout << "  Votre choix : "; // FIX: << manquant
}

// fct afficherAide() : affiche les conseils financiers

void afficherAide() {
    cout << "\n"; // FIX: << manquant
    cout << "+------------------------------------------------------+\n";
    cout << "|           GUIDE DU DEBUTANT EN TRADING               |\n";
    cout << "+------------------------------------------------------+\n";
    cout << "|                                                      |\n";
    cout << "| CONCEPT 1 : Acheter bas, vendre haut                |\n";
    cout << "|   Attendez qu'une action baisse pour acheter,       |\n";
    cout << "|   puis vendez quand elle remonte.                   |\n";
    cout << "|                                                      |\n";
    cout << "| CONCEPT 2 : Diversifier son portefeuille            |\n";
    cout << "|   Ne mettez pas tout l'argent sur une seule action !|\n";
    cout << "|   Repartissez le risque sur plusieurs actions.      |\n";
    cout << "|                                                      |\n";
    cout << "| CONCEPT 3 : Plus-Value et Moins-Value               |\n";
    cout << "|   Profit = (Prix vente - Prix achat) x Quantite     |\n";
    cout << "|   Si Profit > 0 : vous gagnez [GAIN]                |\n";
    cout << "|   Si Profit < 0 : vous perdez [PERTE]               |\n";
    cout << "|                                                      |\n";
    cout << "| CONCEPT 4 : Le prix moyen d'achat                   |\n";
    cout << "|   Si vous achetez plusieurs fois la meme action,    |\n";
    cout << "|   le simulateur calcule votre prix moyen.           |\n";
    cout << "|                                                      |\n";
    cout << "| STRATEGIE POUR DEBUTER :                            |\n";
    cout << "|   - Achetez 4-5 actions differentes                 |\n";
    cout << "|   - Simulez 10 a 20 journées                        |\n";
    cout << "|   - Vendez celles en profit [+]                     |\n";
    cout << "|   - Observez l'evolution de votre patrimoine        |\n";
    cout << "|                                                      |\n";
    cout << "| SYMBOLES DISPONIBLES :                              |\n";
    cout << "|   ENP  BMX  MNA  STV  AFT  AGW  CTB                |\n"; // FIX: "TCH" retiré (n'existe pas)
    cout << "+------------------------------------------------------+\n";
}

// Fct principale main()

int main() {
    ios::sync_with_stdio(true);
    cout.flush();
    cout << "\n";
    cout << "+=======================================================+\n";
    cout << "|   SIMULATEUR DE MARCHE BOURSIER - DEBUTANT C++       |\n";
    cout << "|   Apprenez le trading sans risquer de vrai argent !  |\n";
    cout << "+=======================================================+\n";

    // Saisie du nom de l'investisseur
    cout <<  "\n  Entrez votre nom d'investisseur : ";
    string nom;
    getline(cin, nom); /*"getline(cin, nom)" lit 1e ligne entière depuis la saisie clavier.
    "cin >> nom" qui s'arrête à chq espace*/

    if(nom.empty()) nom = "Investisseur"; // Si l'user a juste appuyé Entrée
    //, on utilise 1 nom par défaut

    // Saisie du capital de départ
    cout << "Capital de depart en $ (Entree = 10000) : ";
    string saisieCapital;
    getline(cin, saisieCapital);
    double capitalDepart = 10000.0; // Valeur pr défaut si l'user de saisit rien

    if(!saisieCapital.empty()) {
        // si la saisie n'est pas vide, essaie de convertir le texte en nbre
        try {
            capitalDepart = stod(saisieCapital); /*stod = string to double*/
        } catch(...)
        /*"catch(...)" attrape ttes les exceptions(le "..." est 1 jocker)*/
        {
            capitalDepart = 10000.0;
        }
    }
    if(capitalDepart < 100) capitalDepart = 100; // sécurité : capital de 100$ pr que le jeu soit jouable

    // Création des objets principaux

    Marche marche;

    Portefeuille portefeuille(nom, capitalDepart);
    int jour = 1; // compteur de journées simulées
    // message de bienvenu
    cout << "\n[OK] Bienvenue " << nom << " !\n"; // FIX: chaîne mal fermée corrigée
    cout << "     Capital de depart : " << fixed << setprecision(2) // FIX: << manquant
    << capitalDepart << "$\n";
    cout << "     Tapez '7' pour voir les conseils et les symboles disponibles.\n";

    // Boucle principale du programme
    int choix = - 1; // ça stocke le choix du menu saisi par l'utilisateur

    while(choix != 0) {
        /*tant que choix est différent de 0, continuer. Le programme boucle indéfiniment jusqu'à ce que l'utilisateur tape 0(Quitter).C'est
        ce qu'on appelle 1e boucle de jeu ou event loop*/

        afficherMenu();

        if(!(cin >> choix)) /*"cin >> choix" lit 1 entier depuis le clavier*/
         {
            cin.clear(); /*"clear()" remet cin ds 1 état norma après 1e erreur*/
            cin.ignore(1000, '\n'); /*ignore(N, delimiteur) jette les N prochains caractères du buffer*/
            cout << "\n[ERREUR] Entrée invalide, entrez un chiffre.\n";
            continue; //continue saute le reste du corps de la boucle et recommence
            //directement à l'évaluation de la condition(while choix != 0)
        }

        cin.ignore(); //le retour à la ligne reste ds le buffer

        // Traitement du choix : Switch

        switch (choix) {
            case 1 :
                cout << "\n  --- Jour " << jour << " du marche ---";
                marche.afficherCours();
                break;
            case 2 :
                 portefeuille.afficherPortefeuille(marche); /*On passe "marche" en argument
                 car le portefeuille a besoin des prix actuels du marché pr calculer les valeurs*/
                 break;
            case 3 : //Sans les {}, le compilateur se plaindrait de déclarations ds 1 switch
            {
                marche.afficherCours(); //afficher les cours pr aider l'utilisateur à choisir
                cout << "\n  Symbole de l'action a acheter : ";

                string symbole;
                getline(cin, symbole); // ça lit le symbole tapé pr l'utilisateur

                for(char& c : symbole) c = toupper((unsigned char)c); /*Conversion en majuscules
                pr que "tch", "Tch", "TCH" fonctionnent tous. On parcourt chq caractère 'c' du string */

                if(!marche.symboleExiste(symbole)) {
                    cout << "\n[ERREUR] Symbole '" << symbole << "' introuvable !\n";
                    cout << "  Symboles valides : ENP BMX MNA STV AFT AGW CTB\n"; // FIX: "TCH" retiré
                    break; // On sort du switch sans faire d'achat
                }
                double prix = marche.getPrix(symbole); // on récupère le prix actuel de l'action choisie
                cout << "  Prix actuel de " << symbole << " : "
                     << fixed << setprecision(2) << prix << "$\n";
                cout << "  Votre solde    : " << portefeuille.getSolde() << "$\n";
                int maxPossible = (int)(portefeuille.getSolde() / prix); // le nbre max d'actions que l'utilisateur 
                // peut se payer
                cout <<  "  Vous pouvez acheter jusqu'a " << maxPossible << " action(s).\n";
                cout << "  Nombre d'actions à acheter : ";

                int qte;
                if(!(cin >> qte)) {
                    cin.clear(); cin.ignore(1000, '\n'); // FIX: "cin<;" -> "cin."
                    cout << "\n[ERREUR] Nombre invalide.\n";
                    break;
                }
                cin.ignore(); // Nettoyer le '\n' du buffer

                if(qte <= 0) {
                    cout << "\n[ERREUR] Quantite invalide !\n";
                    break;
                }
                portefeuille.acheter(symbole, qte, prix);
                break;

            }   
            case 4: // vente d'actions
            {
                portefeuille.afficherPortefeuille(marche); // afficher d'abord le portefeuille pr voir qw vendre
                if(portefeuille.getNombrePositions() == 0){
                    cout << "\n  Vous n'avez aucune action à vendre.\n";
                    // pas besosin de continuer si le portefeuille est vide
                    break;
                }
                cout << "\n  Symbole de l'action à vendre : "; // FIX: << manquant
                string symbole;
                getline(cin, symbole);
                for (char& c : symbole) c = toupper((unsigned char)c);
                double prix = marche.getPrix(symbole);
                if(prix < 0){
                    cout << "\n[ERREUR] Symbole '" << symbole << "' introuvable !\n";
                    break;
                }
                cout << "  Prix actuel : " << fixed << setprecision(2) << prix << "$\n";
                cout << "  Nombre d'actions à vendre : ";
                int qte;
                if(!(cin >> qte)) {
                    cin.clear(); cin.ignore(1000, '\n');
                    cout << "\n[ERREUR] Nombre invalide.\n";
                    break;
                }
                cin.ignore();
                if(qte <= 0) {
                    cout << "\n[ERREUR] Quantite invalide !\n";
                    break;
                }
                portefeuille.vendre(symbole, qte, prix);
                break;
            }     
            case 5 : // Simuler 1e nouvelle journée
                marche.simulerJournee(); //le marché recalcule aléatoirement les prix
                jour++; // nbre de jrs incrémenté
                cout << "\n  [OK] Journée " << jour << " simulée ! Les cours ont changé.\n"; // FIX: << manquant
                marche.afficherCours();
                break;
            case 6 : // Sauvegarder
                portefeuille.sauvegarder(marche);
                break;
            case 7 : // afficher l'aide
                afficherAide();
                break;
            case 0 : // Quitter le programme
                cout << "\n  === RECAPITULATIF FINAL ===\n";
                portefeuille.afficherPortefeuille(marche); // on affiche l'état final avt de quitter
                cout << "\n  Merci d'avoir utilisé le Simulateur Boursier !\n";
                cout << "  Bonne continuation dans votre apprentissage C++ !\n\n";
                break;
            default : // FIX: "default ;" -> "default :"
                cout << "\n  Option invalide, réessayez (0 a 7).\n";
        }
    }

    return 0;  
}