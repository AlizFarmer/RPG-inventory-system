#pragma once
#include "Item.h"

// Armour that can be equipped to add its defence to the player's defence.
class Armour : public Item {
private:
    int defence;

protected:
    void printDetails(std::ostream& os) const override;

public:
    Armour(const std::string& name, double weight, int value, Rarity rarity, int defence);

    void use(Player& player) override;     // POLYMORPHISM: armour-specific behaviour
    ItemType getType() const override;
    Item* clone() const override;

    int getDefence() const;
};
