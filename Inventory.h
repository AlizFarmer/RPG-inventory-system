#pragma once
#include <string>
#include "Item.h"
#include "LinkedList.h"
#include "Tree.h"

// FUNCTION POINTER TYPE: any function taking two items and returning bool.
using ItemComparator = bool (*)(const Item*, const Item*);

// Owns every item the player carries.
//  - LinkedList holds every item, most recently picked up first, and
//    supports lookup by item ID.
//  - Tree indexes the same items by name for fast searching and
//    alphabetical listing.
class Inventory {
private:
    LinkedList items;                               // Holds the items (most recent first)
    Tree index;                                     // Index: lower-case name -> Item*
    int capacity;                                   // Maximum number of item slots
    double maxWeight;                               // Maximum carry weight in kg

    static std::string makeKey(const std::string& name);   // Lower-case key for case-insensitive search
    void copyFrom(const Inventory& other);                 // Deep-copy helper

public:
    Inventory(int capacity = 20, double maxWeight = 100.0);
    Inventory(const Inventory& other);              // Deep copy (clones every item)
    Inventory& operator=(const Inventory& other);   // Deep-copy assignment
    ~Inventory();                                   // Deletes every item it owns

    // OVERLOADING: two ways to add an item. The inventory takes ownership of the pointer.
    void addItem(Item* item);
    void addItem(ItemType type, const std::string& name, double weight, int value,
                 Rarity rarity, int stat);

    void removeItem(const std::string& name);

    // OVERLOADING: search by name (tree, fast) or by ID (list, linear).
    Item* findItem(const std::string& name) const;
    Item* findItem(int id) const;

    void display(const std::string& title = "Inventory") const;   // Pickup order
    void displaySorted() const;                                   // A-Z using the tree
    void displaySortedBy(ItemComparator compare, const std::string& label) const;

    int getCount() const;
    int getCapacity() const;
    double getTotalWeight() const;
    double getMaxWeight() const;
    int getIndexHeight() const;
    void clear();

    // OPERATOR OVERLOADING
    Inventory& operator+=(Item* item);               // inventory += new Weapon(...);
    Inventory& operator-=(const std::string& name);  // inventory -= "Iron Sword";

    // STATIC comparator functions, passed around as function pointers.
    static bool byValue(const Item* a, const Item* b);
    static bool byWeight(const Item* a, const Item* b);
    static bool byRarity(const Item* a, const Item* b);
};
