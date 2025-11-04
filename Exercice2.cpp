#include <iostream>
#include <stdexcept>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;

    Noeud(int v) : valeur(v), suivant(nullptr) {}
};
class File {
private:
    Noeud* debut;
    Noeud* fin;
public:
    File() : debut(nullptr), fin(nullptr) {}
    ~File() {
        while (!estVide()) {
            defiler();
        }
    }
    void enfiler(int valeur) {
        Noeud* nouveau = new Noeud(valeur);
        if (estVide()) {
            debut = fin = nouveau;
        } else {
            fin->suivant = nouveau;
            fin = nouveau;
        }
    }
    int defiler() {
        if (estVide()) {
            throw runtime_error("Erreur : la file est vide !");
        }
        Noeud* temp = debut;
        int valeur = temp->valeur;
        debut = debut->suivant;
        delete temp;
        if (debut == nullptr) fin = nullptr;
        return valeur;
    }

    bool estVide() const {
        return debut == nullptr;
    }

    bool estPleine() const {
        return false;
    }

    void afficher() const {
        Noeud* courant = debut;
        while (courant != nullptr) {
            cout << courant->valeur << " <- ";
            courant = courant->suivant;
        }
        cout << "Fin" << endl;
    }
};
int main() {
    File file;
    int choix, valeur;
    do {
        cout << "\n  FILE D'ATTENTE \n";
        cout << "1. Enfiler\n";
        cout << "2. Defiler\n";
        cout << "3. Afficher\n";
        cout << "4. Verifier si vide\n";
        cout << "0. Quitter\n";
        cout << "Votre choix : ";
        cin >> choix;

        try {
            switch (choix) {
                case 1:
                    cout << "Entrer une valeur : ";
                    cin >> valeur;
                    file.enfiler(valeur);
                    break;
                case 2:
                    cout << "Valeur retiree : " << file.defiler() << endl;
                    break;
                case 3:
                    file.afficher();
                    break;
                case 4:
                    cout << (file.estVide() ? "La file est vide.\n" : "La file n est pas vide.\n");
                    break;
                case 0:
                    cout << "Fin du programme.\n";
                    break;
                default:
                    cout << "Choix invalide.\n";
            }
        } catch (const runtime_error& e) {
            cout << e.what() << endl;
        }

    } while (choix != 0);

    return 0;
}

