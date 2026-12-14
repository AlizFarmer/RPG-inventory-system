#pragma once
#include <string>
#include <iostream>

class Player;   // Forward declaration: Item::use() needs a Player, but Player.h includes Item.h

enum class Rarity { Common, Uncommon, Rare, Epic, Legendary };
enum class ItemType { Weapon, Armour, Consumable };

std::string rarityToString(Rarity rarity);
std::string itemTypeToString(ItemType type);

// Abstract base class for everything the player can carry.
// Holds the data every item shares; subclasses add their own stats and behaviour.
class Item {
private:
    static int nextId;      // STATIC: shared counter used to give every item a unique ID
    static int liveCount;   // STATIC: how many Item objects currently exist in memory

protected:
    const int id;           // Unique ID, set once in the constructor
    std::string name;
    double weight;          // Weight of one item, in kg
    int value;              // Value of one item, in gold
    Rarity rarity;

    // Prints the subclass-specific stats. Protected, so outside code cannot call it,
    // but operator<< can, because it is a friend of Item.
    virtual void printDetails(std::ostream& os) const;

public:
    Item(const std::string& name, double weight, int value, Rarity rarity);
    Item(const Item& other);                 // Copy constructor: same stats, new ID
    Item& operator=(const Item&) = delete;   // IDs are const, so assignment is not allowed
    virtual ~Item();                         // Virtual so deleting through Item* calls the right destructor

    // Pure virtual functions make Item abstract. Each subclass overrides them.
    virtual void use(Player& player) = 0;
    virtual ItemType getType() const = 0;
    virtual Item* clone() const = 0;         // Polymorphic copy, used for deep-copying an Inventory

    virtual bool isUsedUp() const;           // Only consumables can be used up
    virtual double getWeight() const;        // Consumables override this (weight x quantity)

    int getId() const;
    const std::string& getName() const;
    int getValue() const;
    Rarity getRarity() const;

    static int getLiveCount();               // STATIC member functions: called as Item::getLiveCount()
    static int getTotalCreated();

    // OPERATOR OVERLOADING
    bool operator==(const Item& other) const;   // Same name and same type
    bool operator!=(const Item& other) const;
    bool operator<(const Item& other) const;    // Compares gold value
    bool operator>(const Item& other) const;

    // FRIENDSHIP: operator<< is not a member, but can read protected members.
    friend std::ostream& operator<<(std::ostream& os, const Item& item);
};
