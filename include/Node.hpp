#pragma once
#include <string>

namespace pg {
class Node {
    private :
        int id;
        std::string name;
    
    public : 
        Node (int id, const std::string& name)//le construceur; //ils recoivent l'id et le nom
        : id(id), name(name){//initialise les attributs avec les valeurs recus
        }
        int getId() const {//methode getters pour aceder aux infos de chaque noeud
            return id;
        }
        const std::string& getName() const {
            return name;
        }
        virtual ~Node() = default;//ce mot virtual garantit que quand on detruit un obj derivé via un *, le destruct de la classe
        //derivé sera call egalement et default  indique au compilateur de generer automatikm le destructeru
        virtual void afficher() const = 0;//=0 indique que c'est une methode virtuelle pure
        //une classe qui possede au moins une methode virtuelle pure devient automatiquement une classe abstaite


    
};

}