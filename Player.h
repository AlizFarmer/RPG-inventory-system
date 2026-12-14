#pragma once
#include <string>
#include "Inventory.h"
#include "Equipment.h"

// The player character. Owns an Inventory and an Equipment object (composition).
class Player {
    friend class Equipment;   // FRIENDSHIP: Equipment may change the private stat bonuses

private:
    std::string name;
    int health;
    int maxHealth;
    int baseAttack;
    int baseDefence;
    int attackBonus;     // Set by Equipment from the equipped weapon
    int defenceBonus;    // Set by Equipment from the equipped armour
    Inventory inventory;
    Equipment equipment;

    static int playerCount;   // STATIC: number of Player objects created

    Item* requireItem(const std::string& itemName) const;   // Find or throw

public:
    // OVERLOADED CONSTRUCTORS
    explicit Player(const std::string& name);
    Player(const std::string& name, int maxHealth, int baseAttack, int baseDefence);
    Player(const Player&) = delete;              // Equipment points at this exact player
    Player& operator=(const Player&) = delete;

    // OVERLOADING: pick up an existing item, or build one from its stats
    void pickUp(Item* item);
    void pickUp(ItemType type, const std::string& itemName, double weight, int value,
                Rarity rarity, int stat);

    void dropItem(const std::string& itemName);
    void equipItem(const std::string& itemName);
    void unequip(ItemType slot);
    void useItem(const std::string& itemName);

    int heal(int amount);          // Returns HP actually restored
    int takeDamage(int rawDamage); // Returns damage taken after defence

    const std::string& getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttack() const;
    int getDefence() const;
    const Inventory& getInventory() const;   // Read-only: changes go through Player methods
    const Equipment& getEquipment() const;

    void showStats() const;
    static int getPlayerCount();
};
