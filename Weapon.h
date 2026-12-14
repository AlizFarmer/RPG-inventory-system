#pragma once
#include "Item.h"

// A weapon that can be equipped to add its damage to the player's attack.
class Weapon : public Item {
private:
    int damage;

protected:
    void printDetails(std::ostream& os) const override;

public:
    Weapon(const std::string& name, double weight, int value, Rarity rarity, int damage);

    void use(Player& player) override;     // POLYMORPHISM: weapon-specific behaviour
    ItemType getType() const override;
    Item* clone() const override;

    int getDamage() const;
};
