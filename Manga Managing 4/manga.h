#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <optional>

using namespace std;

class manga {
private:
    int id;
    string titre;
    optional<int> chapitres;
    double score;

public:
    manga();
    manga(int id, const string& titre, optional<int> chapitres, double score);

    int getId() const;
    string getTitre() const;
    optional<int> getChapitres() const;
    double getScore() const;

    void setTitre(const string& titre);
    void setChapitres(optional<int> chapitres);
    void setScore(double score);

    void afficherInformations() const;
    void afficherDetailsComplet() const;
};

#endif
