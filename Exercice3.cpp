#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class TableHachage {
private:
    int tailleTable;
    vector<list<pair<int, string>>> table;
    int hachage(int cle) const {
        return cle % tailleTable;
    }
public:
    TableHachage(int taille) : tailleTable(taille) {
        table.resize(taille);
    }
    void inserer(int cle, const string& valeur) {
        int index = hachage(cle);
        table[index].push_back({cle, valeur});
    }
    string rechercher(int cle) const {
        int index = hachage(cle);
        for (const auto& paire : table[index]) {
            if (paire.first == cle)
                return paire.second;
        }
        return "Cle introuvable";
    }
    void supprimer(int cle) {
        int index = hachage(cle);
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->first == cle) {
                table[index].erase(it);
                return;
            }
        }
    }
    void afficher() const {
        for (int i = 0; i < tailleTable; ++i) {
            cout << "[" << i << "] : ";
            for (const auto& paire : table[i]) {
                cout << "(" << paire.first << ", " << paire.second << ") -> ";
            }
            cout << "Null" << endl;
        }
    }
};
int main() {
    TableHachage table(5);

    table.inserer(1, "Adam");
    table.inserer(6, "Badre");
    table.inserer(11, "Chahd");

    cout << "Contenu de la table\n";
    table.afficher();

    cout << "\nRecherche de la cle 6 : " << table.rechercher(6) << endl;

    table.supprimer(6);
    cout << "\nApres suppression de la cle 6 :\n";
    table.afficher();

    return 0;
}
