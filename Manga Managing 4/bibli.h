#ifndef BIBLI_H
#define BIBLI_H

#include <vector>
#include <string>
#include "manga.h"

using namespace std;

class bibli {
private:
    vector<manga> mangas;

public:
    bool chargerJSON(const string& nomFichier);
    void ajoutermanga(const manga& m);
    bool supprimermanga(int id);
    const manga* rechercherParTitre(const string& titre) const;
    void trierParScore();
    void trierParTitre();
    void trierParChapitres();
    void afficherTop5();
    void afficherTout() const;
};

#endif
