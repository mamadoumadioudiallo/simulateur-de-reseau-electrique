#pragma once
#include <iostream>
#include "Node.hpp"
#include "Quantity.hpp"
#include <stdexcept>

namespace pg{

    class Batterie : public Node {
        private:
            Power puissanceMax;
            Energy capaciteMax;
            double rendement;
            Energy energieActuelle;

        public:
            Batterie(int id, const std::string& name, Power puissanceMax, Energy capaciteMax, double rendement, Energy energieActuelle)
                : Node(id, name), puissanceMax(puissanceMax), capaciteMax(capaciteMax), rendement(rendement), energieActuelle(energieActuelle){
                if (rendement <= 0 || rendement > 1) {
                    throw std::invalid_argument("le rendement doit etre compris entre 0 et 1"); // throw permet declencher une erreur
                }

                if(energieActuelle.getValue() < 0 || energieActuelle.getValue()  > capaciteMax.getValue()) {
                    throw std::invalid_argument("L'energie actuelle est invalide");
                }
                if(puissanceMax.getValue() <= 0 || capaciteMax.getValue() <= 0) {
                    throw std::invalid_argument("la puissance et la capacite doivent etre positives (> 0)");
                }
                                
            }
        Energy getEnergieDisponible() const{
            return capaciteMax - energieActuelle;
        }
        
        void afficher() const override {
            std::cout << "Je suis une batterie : " << getName() << " avec une puissance maximale de : " << puissanceMax.getValue() << " MW" << " et une capacite d'energie de stockage de : " 
            << capaciteMax.getValue() << " MWh" << " et un rendement de : " << rendement * 100 << " %" << " . L'energie actuelle est de  : " << energieActuelle.getValue() << " MWh"
            << std::endl;
            //rendement * 100 parce que le rendement est de type decimal d'apres votre sujet Monsieur
        }
        void charger(Energy energie){  // cette methode me permet de recharger la batteirie
            if(energie.getValue() <= 0) {// throw ici me permet d'afficher si le chargement est -
                throw std::invalid_argument("l'energie a charger doit etre positif"); 
            }
            Energy energieStocke = energie * rendement; 

            if (energieActuelle.getValue() + energieStocke.getValue() > capaciteMax.getValue()) {
                throw std::invalid_argument("La batterie ne peut pas depasser sa capacite maximale");
            }
            energieActuelle += energieStocke;
        }
    };
} // namespace pg
