#include "Armour.h"
#include "Player.h"
#include <stdexcept>

Armour::Armour(const std::string& name, double weight, int value, Rarity rarity, int defence)
    : Item(name, weight, value, rarity), defence(defence) {
    if (defence < 0)
        throw std::invalid_argument("Armour defence cannot be negative.");
}

void Armour::use(Player& player) {
    std::cout << "  " << player.getName() << " inspects the " << name
              << ". It blocks " << defence << " damage";
    if (player.getEquipment().getArmour() != this)
        std::cout << " once equipped";
    std::cout << ".\n";
}

ItemType Armour::getType() const { return ItemType::Armour; }

Item* Armour::clone() const { return new Armour(*this); }

int Armour::getDefence() const { return defence; }

void Armour::printDetails(std::ostream& os) const {
    os << "DEF " << defence;
}
