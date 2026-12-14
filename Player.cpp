#include "Player.h"
#include "Exceptions.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

int Player::playerCount = 0;

// Delegating constructor: reuses the full constructor with default stats.
Player::Player(const std::string& name) : Player(name, 100, 10, 5) {}

Player::Player(const std::string& name, int maxHealth, int baseAttack, int baseDefence)
    : name(name), health(maxHealth), maxHealth(maxHealth),
      baseAttack(baseAttack), baseDefence(baseDefence),
      attackBonus(0), defenceBonus(0),
      inventory(20, 120.0),     // 20 slots, 120 kg
      equipment(this) {         // Equipment keeps a pointer back to this player
    ++playerCount;
}

Item* Player::requireItem(const std::string& itemName) const {
    Item* item = inventory.findItem(itemName);
    if (item == nullptr)
        throw ItemNotFoundException(itemName);
    return item;
}

void Player::pickUp(Item* item) {
    std::string itemName = item ? item->getName() : "";   // Copy: the item may be merged and deleted
    inventory += item;                                    // Inventory::operator+=
    std::cout << "  " << name << " picked up " << itemName << ".\n";
}

void Player::pickUp(ItemType type, const std::string& itemName, double weight, int value,
                    Rarity rarity, int stat) {
    inventory.addItem(type, itemName, weight, value, rarity, stat);
    std::cout << "  " << name << " picked up " << itemName << ".\n";
}

void Player::dropItem(const std::string& itemName) {
    Item* item = requireItem(itemName);
    std::string realName = item->getName();
    equipment.releaseIfEquipped(item);   // Never leave Equipment pointing at deleted memory
    inventory -= realName;               // Inventory::operator-= deletes the item
    std::cout << "  " << name << " dropped " << realName << ".\n";
}

void Player::equipItem(const std::string& itemName) {
    Item* item = requireItem(itemName);
    equipment.equip(item);
    std::cout << "  " << name << " equipped " << item->getName() << ".\n";
}

void Player::unequip(ItemType slot) {
    equipment.unequip(slot);
    std::cout << "  " << name << " unequipped their " << itemTypeToString(slot) << ".\n";
}

void Player::useItem(const std::string& itemName) {
    Item* item = requireItem(itemName);
    item->use(*this);                    // POLYMORPHISM: runs Weapon/Armour/Consumable::use
    if (item->isUsedUp()) {
        std::string realName = item->getName();
        equipment.releaseIfEquipped(item);
        inventory -= realName;
        std::cout << "  The last " << realName << " was used up and removed.\n";
    }
}

int Player::heal(int amount) {
    int before = health;
    health = std::min(maxHealth, health + amount);
    return health - before;
}

int Player::takeDamage(int rawDamage) {
    int damage = std::max(1, rawDamage - getDefence());   // Always take at least 1 damage
    health = std::max(0, health - damage);
    return damage;
}

const std::string& Player::getName() const { return name; }
int Player::getHealth() const { return health; }
int Player::getMaxHealth() const { return maxHealth; }
int Player::getAttack() const { return baseAttack + attackBonus; }
int Player::getDefence() const { return baseDefence + defenceBonus; }
const Inventory& Player::getInventory() const { return inventory; }
const Equipment& Player::getEquipment() const { return equipment; }
int Player::getPlayerCount() { return playerCount; }

void Player::showStats() const {
    std::cout << "\n-- " << name << " --\n"
              << "  HP      : " << health << " / " << maxHealth << "\n"
              << "  Attack  : " << baseAttack << " base + " << attackBonus
              << " weapon = " << getAttack() << "\n"
              << "  Defence : " << baseDefence << " base + " << defenceBonus
              << " armour = " << getDefence() << "\n"
              << "  Carrying: " << inventory.getCount() << " items, "
              << std::fixed << std::setprecision(1) << inventory.getTotalWeight()
              << " / " << inventory.getMaxWeight() << " kg\n";
    equipment.display();
}
