#pragma once // ce code m'evite que le fichier soir inclus + de fois
#include <stdexcept> 


namespace pg {
    template <typename T>
    class DynamicArray  {
        private :
            T* data;//le pointeur qui conserve l'adrese du 1er element du tableau
            int size; //le nbr de size stockés
            int capacity;

        public : 
            DynamicArray() { //le constructeur;
                data = nullptr; //nullptr(point vers aucune valeur)
                size = 0;
                capacity =0;
            }
            DynamicArray(const DynamicArray& other) {//ce construct permet de faire une copie profonde
                size = other.size;
                capacity = other.capacity;
                data = new T[capacity];

                for (int i = 0; i<size ; i++){
                    data[i] = other.data[i];
                }
            }
            DynamicArray& operator=(const DynamicArray& other) {
                if (this == &other) {//evite de copie un tableau sur lui meme
                    return *this; 
                } //this : represente l'adresse de l'object actu, *this l'object actu lui meme et &other l'adreesse du tableau source

                delete[] data;

                size = other.size;
                capacity = other.capacity;

                data = new T[capacity];

                for (int i = 0; i<size; i++) {
                    data[i] = other.data[i];
                }

                return *this;//return le tabl actuel
            }

            ~DynamicArray() {//  le destructeur
                delete[] data;
            }

            int getSize() const{ //cette methode me permet de savoir le nbre d'elements actu presnt dans le tab
                return size;
            }
            bool isEmpty() const {//cette methode permet de savoir si le tab est vide
                return size == 0;
            }
            void push_back(const T& value) {// cette methode me permet d'augmenter la capacité si elle est atteinte
                if (size == capacity) {
                    int newCapacity = (capacity == 0) ? 1: capacity *2; //si capacité == 0 on add 1 sinon on multiple par 2
                    T* newData = new T[newCapacity]; //cree un nouv pointeur et reserv un new space memoir pouvant contenir
                    for (int i = 0; i < size; i++) {
                        newData[i] = data[i];
                    }
                    delete[] data;
                    data = newData;//update le data
                    capacity = newCapacity; //permet de prendre la nouvelle valeur
                }
                data[size] = value;
                size ++;
            }
            T& operator[](int index) {// operateur permettant d'acceder au a n'importe quel  elem en fonction de son indice sans  call une methode comme getElements
                if (index <0 || index >= size) {
                    throw std::out_of_range("indice hors limit"); //declece une except si l'indice est invalide
                }
                return data[index];
            }
    };

}//namespace pg