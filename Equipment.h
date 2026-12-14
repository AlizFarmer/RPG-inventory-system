#pragma once
#include "Item.h"

class Player;
class Weapon;
class Armour;

// Tracks which weapon and armour the player has equipped.
// It does NOT own the items (the Inventory does); it only points at them.
class Equipment {
private:
    Player* owner;     // POINTER back to the player who wears this equipment
    Weapon* weapon;    // nullptr when no weapon is equipped
    Armour* armour;    // nullptr when no armour is equipped

    void updateOwnerStats();   // Writes Player's private bonuses (allowed through friendship)

public:
    explicit Equipment(Player* owner);
    Equipment(const Equipment&) = delete;              // Copying would point at the wrong player
    Equipment& operator=(const Equipment&) = delete;

    void equip(Item* item);                     // Throws InvalidEquipException for consumables
    void unequip(ItemType slot);
    void releaseIfEquipped(const Item* item);   // Called before an item is deleted
    bool isEquipped(const Item* item) const;

    Weapon* getWeapon() const;
    Armour* getArmour() const;
    void display() const;
};
