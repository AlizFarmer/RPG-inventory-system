#include "Consumable.h"
#include "Player.h"
#include <stdexcept>

Consumable::Consumable(const std::string& name, double weight, int value, Rarity rarity,
                       int healing, int quantity)
    : Item(name, weight, value, rarity), healing(healing), quantity(quantity) {
    if (healing < 0 || quantity < 1)
        throw std::invalid_argument("Healing must be 0 or more and quantity at least 1.");
}

void Consumable::use(Player& player) {
    if (quantity <= 0)
        return;
    int restored = player.heal(healing);
    --quantity;
    std::cout << "  " << player.getName() << " drinks a " << name << " and restores "
              << restored << " HP (" << quantity << " left).\n";
}

ItemType Consumable::getType() const { return ItemType::Consumable; }

Item* Consumable::clone() const { return new Consumable(*this); }

bool Consumable::isUsedUp() const { return quantity <= 0; }

double Consumable::getWeight() const { return weight * quantity; }

int Consumable::getHealing() const { return healing; }
int Consumable::getQuantity() const { return quantity; }

Consumable& Consumable::operator+=(const Consumable& other) {
    quantity += other.quantity;
    return *this;   // Returning *this allows chaining: a += b += c
}

void Consumable::printDetails(std::ostream& os) const {
    os << "HEAL " << healing << "  x" << quantity;
}
