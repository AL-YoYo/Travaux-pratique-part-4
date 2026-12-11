#include "bibli.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

bool bibli::chargerJSON(const string& nomFichier) {
    ifstream fichier(nomFichier);
    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir " << nomFichier << "\n";
        return false;
    }

    json j;
    try {
        j = json::parse(fichier);
    } catch (const json::parse_error& e) {
        cerr << "Erreur JSON : " << e.what() << "\n";
        return false;
    }

    if (!j.contains("data") || !j["data"].is_array()) {
        return false;
    }

    mangas.clear();
    for (const auto& item : j["data"]) {
        if (!item.is_object() || !item.contains("mal_id") || !item["mal_id"].is_number_integer()) {
            continue;
        }

        int id = item["mal_id"].get<int>();
        string titre = (item.contains("title") && item["title"].is_string())
                            ? item["title"].get<string>() : "Titre inconnu";

        optional<int> chapitres = nullopt;
        if (item.contains("chapters") && item["chapters"].is_number_integer()) {
            chapitres = item["chapters"].get<int>();
        }

        double score = (item.contains("score") && item["score"].is_number())
                       ? item["score"].get<double>() : 0.0;

        ajoutermanga(manga(id, titre, chapitres, score));
    }
    return true;
}

void bibli::ajoutermanga(const manga& m) {
    mangas.push_back(m);
}

bool bibli::supprimermanga(int id) {
    auto it = remove_if(mangas.begin(), mangas.end(), [id](const manga& m) {
        return m.getId() == id;
    });
    if (it != mangas.end()) {
        mangas.erase(it, mangas.end());
        return true;
    }
    return false;
}

const manga* bibli::rechercherParTitre(const string& titre) const {
    for (const auto& m : mangas) {
        if (m.getTitre() == titre) {
            return &m;
        }
    }

    cout << endl;
    cout << "---------------------------------\n";
    cout << "\nmanga introuvable ou Titre non valide.\n";
    return nullptr;
}


void bibli::trierParScore() {
    for(int i = 0; i < mangas.size(); ++i) {
        for(int j = i + 1; j < mangas.size(); ++j) {
            if (mangas[i].getScore() < mangas[j].getScore()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}

void bibli::trierParChapitres() {
    for(int i = 0; i < mangas.size(); ++i) {
        for(int j = i + 1; j < mangas.size(); ++j) {
            //if (mangas[i].getChapitres().value_or(0) == -1) {
               // swap(mangas[i], mangas[j]);
            //}
            if (mangas[i].getChapitres().value_or(0) < mangas[j].getChapitres().value_or(0)) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}
void bibli::trierParTitre() {
    for(int i = 0; i < mangas.size(); ++i) {
        for(int j = i + 1; j < mangas.size(); ++j) {
            if (mangas[i].getTitre() > mangas[j].getTitre()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}


void bibli::afficherTop5() {
    for(int i = 0; i < 6; ++i) {
        for(int j = i + 1; j < mangas.size(); ++j) {
            if (mangas[i].getScore() < mangas[j].getScore()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
    cout << left << " TOP 5 MANGAS PAR SCORE\n";
    cout << left
              << setw(8) << "ID"
              << setw(38) << "Titre"
              << setw(10) << "Chap."
              << "Score\n"
              << string(66, '-') << "\n";
for (int i = 0; i < 5 && i < mangas.size(); ++i) {
        mangas[i].afficherInformations();
    }
}



void bibli::afficherTout() const {
    cout << left
              << setw(8) << "ID"
              << setw(38) << "Titre"
              << setw(10) << "Chap."
              << "Score\n"
              << string(66, '-') << "\n";

    for (const auto& m : mangas) {
        m.afficherInformations();
    }
    cout << "\nTotal : " << mangas.size() << " mangas.\n";
}
