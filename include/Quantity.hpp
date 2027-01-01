#include <iostream>
#include <type_traits>
#include <stdexcept>
namespace pg {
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
    Quantity& operator+=(const Quantity& other) {
        value +=other.value;
        return *this;//permet de retourner une ref vers l'object courant
    }
    Quantity& operator-=(const Quantity& other) {
        value-=other.value;
        return *this;
    }
    Quantity& operator*=(double factor) {
        value *= factor;
        return *this;
    }
    Quantity& operator/=(double divisor) {
    if (divisor == 0) {
        throw std::runtime_error("Impossible, Division par 0");
    }
        value /= divisor;
        return *this;
    }
    bool operator==(const Quantity& other) const {
    return value == other.value;
    }
    bool operator!=(const Quantity& other) const {
    return value != other.value;
    }
    bool operator<(const Quantity& other) const {
    return value < other.value;
    }
    bool operator>(const Quantity& other) const {
    return value > other.value;
    }
    bool operator<=(const Quantity& other) const {
    return value <= other.value;
    }
    bool operator>=(const Quantity& other) const {
    return value >= other.value;
    }
    template <typename OtherTag,
        typename = std::enable_if_t<
            std::is_same_v<Tag, PowerTag> &&  //instruct permet de verifier si c'est la meme chose
            std::is_same_v<OtherTag, DurationTag> //ici encore
        >>
    Quantity<EnergyTag> operator*(const Quantity<OtherTag>& other) const {
        return Quantity<EnergyTag>(value * other.getValue());
    }
    template <typename OtherTag,
        typename = std::enable_if_t<
            std::is_same_v<Tag, EnergyTag> &&
            std::is_same_v<OtherTag, DurationTag>
        >>
    Quantity<PowerTag> operator/(const Quantity<OtherTag>& other) const {
        if (other.getValue() == 0) {
            throw std::runtime_error("Impossible, Division par 0");
        } //cette condition est la pour empecher de diviser par 0
        return Quantity<PowerTag>(value / other.getValue());
    }
    Quantity& operator*=(double facteur) {
        value *= facteur;
        return *this;
    }

};
template <typename Tag>
std::ostream& operator<<(std::ostream& os, const Quantity<Tag>& quantity) {
    os << quantity.getValue();
    return os;
}
template <typename Tag>
Quantity<Tag> operator*(Quantity<Tag> quantite, double facteur) {
    quantite *= facteur;
    return quantite;
}
// j'ai utilsé using car il me permet de creer un alisa pour simplifier l'eciture
using Power = Quantity<PowerTag>;
using Energy = Quantity<EnergyTag>;
using Duration = Quantity<DurationTag>;

} //namespace pg