#include "manga.h"
#include <iostream>
#include <iomanip>
using namespace std;

manga::manga() : id(0), titre("Inconnu"), chapitres(nullopt), score(0.0) {}

manga::manga(int id, const string& titre, optional<int> chapitres, double score)
    : id(id), titre(titre), chapitres(chapitres), score(score) {}



int manga::getId() const { return id; }

string manga::getTitre() const { return titre; }

optional<int> manga::getChapitres() const { return chapitres; }

double manga::getScore() const { return score; }




void manga::setTitre(const string& titre) { this->titre = titre; }

void manga::setChapitres(optional<int> chapitres) { this->chapitres = chapitres; }

void manga::setScore(double score) { this->score = score; }





void manga::afficherInformations() const {

    string titreAffiche = (titre.size() > 35) ? titre.substr(0, 32) + "..." : titre;

    string chapAffiche = chapitres.has_value() ? to_string(chapitres.value()) : "?";

    cout << left
              << setw(8) << id
              << setw(38) << titreAffiche
              << setw(10) << chapAffiche
              << fixed << setprecision(2) << score << "\n";
}
void manga::afficherDetailsComplet() const {
    cout << "\n--- DETAILS DU MANGA ---\n";
    cout << "ID        : " << id << "\n";
    cout << "Titre     : " << titre << "\n";
    cout << "Chapitres : " << (chapitres.has_value() ? to_string(chapitres.value()) : "Inconnu") << "\n";
    cout << "Score     : " << fixed << setprecision(2) << score << " / 10\n";
    cout << "------------------------\n";
}
