#include <iostream>
using namespace std;
class Noeud {
public:
    int valeur;
    Noeud* suivant;
    Noeud(int val) : valeur(val), suivant(nullptr) {}
};
class ListeChainee {
private:
    Noeud* tete;
public:
    ListeChainee() : tete(nullptr) {}
    ~ListeChainee() {
        Noeud* courant = tete;
        while (courant) {
            Noeud* temp = courant;
            courant = courant->suivant;
            delete temp;
        }
        tete = nullptr;
        cout << "Liste detruite avec succes.\n";
    }
    void ajouterDebut(int valeur) {
        Noeud* nouveau = new Noeud(valeur);
        nouveau->suivant = tete;
        tete = nouveau;
    }
    void ajouterFin(int valeur) {
        Noeud* nouveau = new Noeud(valeur);
        if (!tete) {
            tete = nouveau;
        } else {
            Noeud* courant = tete;
            while (courant->suivant)
                courant = courant->suivant;
            courant->suivant = nouveau;
        }
    }
    void supprimer(int valeur) {
        if (!tete) return;

        if (tete->valeur == valeur) {
            Noeud* temp = tete;
            tete = tete->suivant;
            delete temp;
            return;
        }

        Noeud* courant = tete;
        while (courant->suivant && courant->suivant->valeur != valeur) {
            courant = courant->suivant;
        }

        if (courant->suivant) {
            Noeud* temp = courant->suivant;
            courant->suivant = temp->suivant;
            delete temp;
        }
    }
    void afficher() const {
        Noeud* courant = tete;
        while (courant) {
            cout << courant->valeur << " -> ";
            courant = courant->suivant;
        }
        cout << "NULL" << endl;
    }
    int taille() const {
        int count = 0;
        Noeud* courant = tete;
        while (courant) {
            count++;
            courant = courant->suivant;
        }
        return count;
    }
    class Iterateur {
    private:
        Noeud* courant;
    public:
        Iterateur(Noeud* noeud) : courant(noeud) {}

        int operator*() const { return courant->valeur; }

        Iterateur& operator++() {
            if (courant) courant = courant->suivant;
            return *this;
        }

        bool operator!=(const Iterateur& autre) const {
            return courant != autre.courant;
        }
    };

    Iterateur begin() const { return Iterateur(tete); }
    Iterateur end() const { return Iterateur(nullptr); }
};
int main() {
    ListeChainee liste;

    liste.ajouterDebut(10);
    liste.ajouterDebut(5);
    liste.ajouterFin(20);
    liste.ajouterFin(30);

    cout << "Liste actuelle : ";
    liste.afficher();

    cout << "Taille : " << liste.taille() << endl;

    liste.supprimer(20);
    cout << "Apres suppression de 20 : ";
    liste.afficher();

    cout << "Parcours avec iterateur : ";
    for (auto it = liste.begin(); it != liste.end(); ++it)
        cout << *it << " ";
    cout << endl;

    return 0;
}
