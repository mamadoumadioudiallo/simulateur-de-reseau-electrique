#include <type_traits>
struct PowerTag {};
struct EnergyTag {};
struct DurationTag {};

template <typename Tag>
class Quantity {
    private:
        double value;

    public:
        Quantity(double v) : value(v) {} //le consutructeur
        double getValue() const  {
             return value; 
        } //le getter
    
    Quantity operator+(const Quantity& other) const {
        return Quantity(value + other.value);
    }
    Quantity operator-(const Quantity& other) const {
        return Quantity(value - other.value);
    }
    template <typename OtherTag>
        typename = std::enable_if_t<
            std::is_same_v<Tag, PowerTag> &&  //instruct permet de verifier si c'est la meme chose
            std::is_same_v<OtherTag, DurationTag> //ici encore
        >>
    Quantity<EnergyTag> operator*(const Quantity<OtherTag>& other) const {
        return Quantity<EnergyTag>(value * other.getValue());
    }
};
// j'ai utilsé using car il me permet de creer un alisa pour simplifier l'eciture
using Power = Quantity<PowerTag>;
using Energy = Quantity<EnergyTag>;
using Duration = Quantity<DurationTag>;