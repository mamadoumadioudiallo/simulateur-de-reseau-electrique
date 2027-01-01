#pragma once
#include <iostream>
#include "Node.hpp"
#include "Quantity.hpp"

namespace pg{

    class Centrale : public Node { // l'heritage de la classe Node
        private : 
            Power puissance;
        public : 
            Centrale(int id, const std::string& name, Power puissance) //e constructeur de la centrale
                : Node(id, name), puissance(puissance) { //appelle le constructeur de la class mere
                    
                }
            Power getPuissance() const {//le getter
                return puissance;
            }

            void afficher() const override {
                std::cout << "Centrale :  " << getName()
                          << " Puissance : " << puissance.getValue() 
                          << std::endl;
            }
    };
}