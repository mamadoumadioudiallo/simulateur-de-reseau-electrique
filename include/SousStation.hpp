#pragma once
#include <iostream>
#include "Node.hpp"


namespace pg{
    class SousStation : public Node {
        public : 
            SousStation(int id, const std::string& name)//appelle le constructeur de la classe Node
            : Node(id, name) {

            }
            void afficher() const override {
                std::cout <<"je suis une sous station electrique" << std::endl;
            }
    };
}