#pragma once
#include "Item.h"

// A stackable item (e.g. a potion) that heals the player and is used up.
class Consumable : public Item {
private:
    int healing;    // HP restored per use
    int quantity;   // How many are in this stack

protected:
    void printDetails(std::ostream& os) const override;

public:
    Consumable(const std::string& name, double weight, int value, Rarity rarity,
               int healing, int quantity = 1);   // Default argument: one potion

    void use(Player& player) override;     // POLYMORPHISM: heals instead of attacking
    ItemType getType() const override;
    Item* clone() const override;
    bool isUsedUp() const override;
    double getWeight() const override;     // Whole stack weight

    int getHealing() const;
    int getQuantity() const;

    // OPERATOR OVERLOADING: merge another stack of the same potion into this one.
    Consumable& operator+=(const Consumable& other);
};
