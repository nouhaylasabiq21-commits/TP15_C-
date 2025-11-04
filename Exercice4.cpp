#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>
using namespace std;

template <typename T>
class Pile {
private:
    vector<T> elements;
public:
    void empiler(T element) {
        elements.push_back(element);
    }
    T depiler() {
        if (estVide()) {
            throw runtime_error("Erreur : la pile est vide !");
        }
        T valeur = elements.back();
        elements.pop_back();
        return valeur;
    }
    T sommet() const {
        if (estVide()) {
            throw runtime_error("Erreur : la pile est vide !");
        }
        return elements.back();
    }
    bool estVide() const {
        return elements.empty();
    }
    void inverser() {
        reverse(elements.begin(), elements.end());
    }
    void afficher() const {
        for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
            cout << *it << " ";
        }
        cout << endl;
    }
};
int main() {
    try {
        Pile<int> pileInt;
        pileInt.empiler(10);
        pileInt.empiler(20);
        pileInt.empiler(30);
        cout << "Pile d entiers : ";
        pileInt.afficher();
        cout << "Sommet : " << pileInt.sommet() << endl;
        cout << "Depiler : " << pileInt.depiler() << endl;
        cout << "Apres depilement : ";
        pileInt.afficher();
        pileInt.inverser();
        cout << "Apres inversion : ";
        pileInt.afficher();
        Pile<string> pileStr;
        pileStr.empiler("Bonjour");
        pileStr.empiler("Monde");
        cout << "\nPile de chaines : ";
        pileStr.afficher();
        Pile<double> pileDouble;
        pileDouble.empiler(1.5);
        pileDouble.empiler(3.14);
        cout << "\nPile de doubles : ";
        pileDouble.afficher();
    } catch (const runtime_error& e) {
        cout << e.what() << endl;
    }
    return 0;
}
