#include "apli.h"
#include <iostream>
#include <limits>
#include <optional>

using namespace std;

int apli::lireEntier(const string& message) const {
    int valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        cout << "Erreur : veuillez entrer un nombre entier valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double apli::lireDouble(const string& message) const {
    double valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        cout << "Erreur : veuillez entrer un nombre valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


void apli::afficherMenuPrincipal() const {
    cout << "\n========================================\n"
         << "             MANGA MANAGER              \n"
         << "========================================\n"
         << "1. Afficher tous les mangas\n"
         << "2. Rechercher un manga\n"
         << "3. Top 5\n"
         << "4. Trier les mangas\n"
         << "5. Consulter les details\n"
         << "6. Ajouter / modifier / supprimer\n"
         << "9. Parametres\n"
         << "0. Quitter\n";
}

void apli::afficherSousMenuRecherche() const {
    cout << "\n--- SOUS-MENU : RECHERCHER ---\n"
         << "1. Rechercher par titre\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuTri() const {
    cout << "\n--- SOUS-MENU : TRIER ---\n"
         << "1. Trier par score\n"
         << "2. Trier par nombre de chapitres\n"
         << "3. Trier par titre\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuGestion() const {
    cout << "\n--- SOUS-MENU : GESTION ---\n"
         << "1. Ajouter un manga\n"
         << "2. Modifier un manga\n"
         << "3. Supprimer un manga (par ID)\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuParametres() const {
    cout << "\n--- SOUS-MENU : PARAMETRES ---\n"
         << "1. Recharger le fichier JSON (" << fichierSource << ")\n"
         << "0. Retour au menu principal\n";
}


void apli::traiterRecherche() {
    int choix;
    do {
        afficherSousMenuRecherche();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            string titreRecherche;
            cout << "Titre recherche : ";
            getline(cin, titreRecherche);

            const manga* m = biblio.rechercherParTitre(titreRecherche);
            if (m != nullptr) {
                cout << "---------------------------------\n";
                m->afficherInformations();
            }
        } else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterTri() {
    int choix;
    do {
        afficherSousMenuTri();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            biblio.trierParScore();
            cout << "Liste triee par score :\n";
            biblio.afficherTout();
        } else if (choix == 2) {
            biblio.trierParChapitres();
            cout << "Liste triee par chapitres :\n";
            biblio.afficherTout();
        } else if (choix == 3) {
            biblio.trierParTitre();
            cout << "Liste triee par titre :\n";
            biblio.afficherTout();
        } else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterDetails() {
    string titreRecherche;
    cout << "\nTitre exact du manga a consulter : ";
    getline(cin, titreRecherche);

    const manga* m = biblio.rechercherParTitre(titreRecherche);
    if (m != nullptr) {
        cout << "\n--- DETAILS DU MANGA ---\n";
        cout << "ID        : " << m->getId() << "\n";
        cout << "Titre     : " << m->getTitre() << "\n";
        cout << "Chapitres : " << (m->getChapitres().has_value() ? to_string(m->getChapitres().value()) : "Inconnu") << "\n";
        cout << "Score     : " << m->getScore() << "\n";
    } else {
        cout << "Manga introuvable.\n";
    }
}

void apli::traiterGestion() {
    int choix;
    do {
        afficherSousMenuGestion();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            int id = lireEntier("ID : ");
            string titre;
            
            cout << "Titre : ";
            getline(cin, titre);

            int chapInput = lireEntier("Chapitres (-1 si inconnu) : ");
            optional<int> chap = (chapInput < 0) ? nullopt : optional<int>(chapInput);
            double score = lireDouble("Score : ");

            biblio.ajoutermanga(manga(id, titre, chap, score));
            cout << "Manga ajoute.\n";
        } 
        else if (choix == 2) {
            string titreRecherche;
            cout << "Titre du manga a modifier : ";
            getline(cin, titreRecherche);
            const manga* m = biblio.rechercherParTitre(titreRecherche);
            if (m != nullptr) {
                cout << "Voici le manga recherche.\n";
                m->afficherInformations();
                cout << "---------------------------------\n";
                biblio.supprimermanga(m->getId());
                cout << "Entrez les nouvelles informations :\n";
               int id = lireEntier("ID : ");
            string titre;
            
            cout << "Titre : ";
            getline(cin, titre);

            int chapInput = lireEntier("Chapitres (-1 si inconnu) : ");
            optional<int> chap = (chapInput < 0) ? nullopt : optional<int>(chapInput);
            double score = lireDouble("Score : ");

            biblio.ajoutermanga(manga(id, titre, chap, score));
            cout << "Manga ajoute.\n";
            } else {
                cout << "Manga introuvable.\n";
            }
        } 
        else if (choix == 3) { // Supprimer
            int id = lireEntier("ID a supprimer : ");
            if (biblio.supprimermanga(id)) {
                cout << "Manga supprime.\n";
            } else {
                cout << "ID introuvable.\n";
            }
        } 
        else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterParametres() {
    int choix;
    do {
        afficherSousMenuParametres();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            if (biblio.chargerJSON(fichierSource)) {
                cout << "Fichier recharge avec succes.\n";
            }
        } else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}


void apli::executer() {
    biblio.chargerJSON(fichierSource);
    int choix = -1;

    while (choix != 0) {
        afficherMenuPrincipal();
        choix = lireEntier("Votre choix : ");

        switch (choix) {
            case 1:
                biblio.afficherTout();
                break;
            case 2:
                traiterRecherche();
                break;
            case 3:
                biblio.afficherTop5();
                break;
            case 4:
                traiterTri();
                break;
            case 5:
                traiterDetails();
                break;
            case 6:
                traiterGestion();
                break;
            case 9:
                traiterParametres();
                break;
            case 0:
                cout << "---------------------------------\n";
                cout << "Au revoir !\n";
                break;
            default:
                cout << "Choix invalide. Veuillez reessayer.\n";
                break;
        }
    }
}
