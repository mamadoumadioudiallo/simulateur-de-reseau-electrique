#pragma once
#include <iostream>
#include "Node.hpp"
#include "Quantity.hpp"

namespace pg{

    class Consommateur : public Node {
        private :
            Power demande;
        
        public :
            Consommateur(int id, const std::string& name, Power demande)//le constructeur
                : Node(id, name), demande(demande) {

                }
            Power getDemande() const {
            return demande;
            }
            
            void afficher() const override {
                std::cout <<" Je suis un consommateur : " << getName() << " avec une demande de : " << demande.getValue() << " MW" << std::endl;
            }

            
    };
}