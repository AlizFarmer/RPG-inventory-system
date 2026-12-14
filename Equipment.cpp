#include "Equipment.h"
#include "Player.h"
#include "Weapon.h"
#include "Armour.h"
#include "Exceptions.h"

Equipment::Equipment(Player* owner) : owner(owner), weapon(nullptr), armour(nullptr) {}

void Equipment::equip(Item* item) {
    if (item == nullptr)
        throw InventoryException("There is nothing to equip.");

    // dynamic_cast returns nullptr if the Item* is not really that subclass.
    if (Weapon* w = dynamic_cast<Weapon*>(item)) {
        weapon = w;
    } else if (Armour* a = dynamic_cast<Armour*>(item)) {
        armour = a;
    } else {
        throw InvalidEquipException(item->getName());
    }
    updateOwnerStats();
}

void Equipment::unequip(ItemType slot) {
    if (slot == ItemType::Weapon) {
        if (weapon == nullptr)
            throw InventoryException("No weapon is equipped.");
        weapon = nullptr;
    } else if (slot == ItemType::Armour) {
        if (armour == nullptr)
            throw InventoryException("No armour is equipped.");
        armour = nullptr;
    } else {
        throw InventoryException("Consumables cannot be equipped or unequipped.");
    }
    updateOwnerStats();
}

void Equipment::releaseIfEquipped(const Item* item) {
    if (weapon == item) weapon = nullptr;
    if (armour == item) armour = nullptr;
    updateOwnerStats();
}

bool Equipment::isEquipped(const Item* item) const {
    return item != nullptr && (weapon == item || armour == item);
}

// FRIENDSHIP: Player declares "friend class Equipment;", so we can set
// attackBonus and defenceBonus even though they are private.
void Equipment::updateOwnerStats() {
    owner->attackBonus = weapon ? weapon->getDamage() : 0;
    owner->defenceBonus = armour ? armour->getDefence() : 0;
}

Weapon* Equipment::getWeapon() const { return weapon; }
Armour* Equipment::getArmour() const { return armour; }

void Equipment::display() const {
    std::cout << "  Weapon  : " << (weapon ? weapon->getName() : "(none)") << "\n";
    std::cout << "  Armour  : " << (armour ? armour->getName() : "(none)") << "\n";
}
