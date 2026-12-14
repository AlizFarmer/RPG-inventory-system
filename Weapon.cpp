#include "Weapon.h"
#include "Player.h"
#include <stdexcept>

// Calls the Item base constructor first, then sets its own member.
Weapon::Weapon(const std::string& name, double weight, int value, Rarity rarity, int damage)
    : Item(name, weight, value, rarity), damage(damage) {
    if (damage < 0)
        throw std::invalid_argument("Weapon damage cannot be negative.");
}

void Weapon::use(Player& player) {
    std::cout << "  " << player.getName() << " swings the " << name
              << " for " << damage << " damage";
    if (player.getEquipment().getWeapon() != this)
        std::cout << " (equip it to add this to your attack)";
    std::cout << ".\n";
}

ItemType Weapon::getType() const { return ItemType::Weapon; }

// new Weapon(*this) uses the copy constructor; the caller owns the result.
Item* Weapon::clone() const { return new Weapon(*this); }

int Weapon::getDamage() const { return damage; }

void Weapon::printDetails(std::ostream& os) const {
    os << "DMG " << damage;
}
