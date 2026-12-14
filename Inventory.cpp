#include "Inventory.h"
#include "Weapon.h"
#include "Armour.h"
#include "Consumable.h"
#include "Exceptions.h"
#include <cctype>
#include <iomanip>

Inventory::Inventory(int capacity, double maxWeight)
    : capacity(capacity), maxWeight(maxWeight) {}

Inventory::Inventory(const Inventory& other)
    : capacity(other.capacity), maxWeight(other.maxWeight) {
    copyFrom(other);
}

Inventory& Inventory::operator=(const Inventory& other) {
    if (this != &other) {        // Guard against self-assignment (a = a)
        clear();                 // Free our current items first
        capacity = other.capacity;
        maxWeight = other.maxWeight;
        copyFrom(other);
    }
    return *this;
}

// MEMORY MANAGEMENT: the Inventory owns its items, so it must delete them.
Inventory::~Inventory() {
    clear();
}

void Inventory::clear() {
    while (!items.IsEmpty()) {
        Link* link = items.Delete();   // LinkedList::Delete() removes the first link
        delete link->data;             // Free the Item
        delete link;                   // Free the Link
    }
    index.Clear();                     // Free the tree nodes
}

// Deep copy: clone() creates a new object of the correct subclass, so the two
// inventories never share (and never double-delete) an item.
void Inventory::copyFrom(const Inventory& other) {
    int n = other.items.Count();
    Item** originals = new Item*[n];
    int i = 0;
    for (Link* link = other.items.GetFirst(); link != nullptr; link = link->next)
        originals[i++] = link->data;

    // Insert adds to the front, so copy from the back to keep the same order.
    for (int j = n - 1; j >= 0; --j) {
        Item* copy = originals[j]->clone();
        items.Insert(new Link(copy));
        index.Insert(makeKey(copy->getName()), copy);
    }
    delete[] originals;
}

std::string Inventory::makeKey(const std::string& name) {
    std::string key = name;
    for (char& c : key)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return key;
}

void Inventory::addItem(Item* item) {
    if (item == nullptr)
        throw InventoryException("Cannot add an empty item.");

    std::string itemName = item->getName();   // Copy now: item may be deleted below
    std::string key = makeKey(itemName);

    // Already carrying something with this name?
    if (Node* existing = index.Find(key)) {
        Consumable* stack = dynamic_cast<Consumable*>(existing->data);
        Consumable* incoming = dynamic_cast<Consumable*>(item);
        if (stack && incoming) {
            if (getTotalWeight() + incoming->getWeight() > maxWeight) {
                delete item;
                throw InventoryFullException(itemName, "too heavy");
            }
            *stack += *incoming;   // Consumable::operator+= merges the stacks
            delete item;           // The merged object is no longer needed
            return;
        }
        delete item;               // We take ownership, so we clean up before throwing
        throw DuplicateItemException(itemName);
    }

    if (items.Count() >= capacity) {
        delete item;
        throw InventoryFullException(itemName, "no free slots");
    }
    if (getTotalWeight() + item->getWeight() > maxWeight) {
        delete item;
        throw InventoryFullException(itemName, "too heavy");
    }

    items.Insert(new Link(item));  // List: holds the item
    index.Insert(key, item);       // Tree: fast lookup by name
}

// Overload: builds the right subclass, then reuses addItem(Item*).
void Inventory::addItem(ItemType type, const std::string& name, double weight, int value,
                        Rarity rarity, int stat) {
    Item* item = nullptr;
    switch (type) {
    case ItemType::Weapon:     item = new Weapon(name, weight, value, rarity, stat); break;
    case ItemType::Armour:     item = new Armour(name, weight, value, rarity, stat); break;
    case ItemType::Consumable: item = new Consumable(name, weight, value, rarity, stat); break;
    }
    addItem(item);
}

void Inventory::removeItem(const std::string& name) {
    std::string key = makeKey(name);
    Node* node = index.Find(key);             // Tree finds the item by name
    if (node == nullptr)
        throw ItemNotFoundException(name);

    Item* item = node->data;                  // Save the pointer before the node is deleted
    Link* link = items.Delete(item->getId()); // List removes it by ID
    index.Delete(key);                        // Tree removes it by name
    delete link;
    delete item;
}

Item* Inventory::findItem(const std::string& name) const {
    Node* node = index.Find(makeKey(name));   // O(log n) on average
    return node ? node->data : nullptr;
}

Item* Inventory::findItem(int id) const {
    Link* link = items.Find(id);              // O(n)
    return link ? link->data : nullptr;
}

void Inventory::display(const std::string& title) const {
    std::cout << "\n-- " << title << " (" << items.Count() << "/" << capacity << " slots, "
              << std::fixed << std::setprecision(1) << getTotalWeight() << "/" << maxWeight
              << " kg) --\n";
    if (items.IsEmpty())
        std::cout << "  (empty)\n";
    else
        items.Display();
}

void Inventory::displaySorted() const {
    std::cout << "\n-- Inventory A-Z (tree in-order traversal) --\n";
    if (index.IsEmpty())
        std::cout << "  (empty)\n";
    else
        index.DisplayInOrder();
}

// FUNCTION POINTERS: compare is called through a pointer, so the caller
// decides how to sort without this function needing to know.
void Inventory::displaySortedBy(ItemComparator compare, const std::string& label) const {
    std::cout << "\n-- Inventory sorted by " << label << " --\n";
    int n = items.Count();
    if (n == 0) {
        std::cout << "  (empty)\n";
        return;
    }

    Item** sorted = new Item*[n];   // Dynamic array of pointers (the items are not copied)
    int i = 0;
    for (Link* link = items.GetFirst(); link != nullptr; link = link->next)
        sorted[i++] = link->data;

    // Insertion sort using the comparator passed in
    for (int j = 1; j < n; ++j) {
        Item* current = sorted[j];
        int k = j - 1;
        while (k >= 0 && compare(current, sorted[k])) {
            sorted[k + 1] = sorted[k];
            --k;
        }
        sorted[k + 1] = current;
    }

    for (int j = 0; j < n; ++j)
        std::cout << "  " << *sorted[j] << "\n";

    delete[] sorted;                // Arrays made with new[] must be freed with delete[]
}

int Inventory::getCount() const { return items.Count(); }
int Inventory::getCapacity() const { return capacity; }
double Inventory::getMaxWeight() const { return maxWeight; }
int Inventory::getIndexHeight() const { return index.Height(); }

double Inventory::getTotalWeight() const {
    double total = 0.0;
    for (Link* link = items.GetFirst(); link != nullptr; link = link->next)
        total += link->data->getWeight();
    return total;
}

Inventory& Inventory::operator+=(Item* item) {
    addItem(item);
    return *this;
}

Inventory& Inventory::operator-=(const std::string& name) {
    removeItem(name);
    return *this;
}

bool Inventory::byValue(const Item* a, const Item* b)  { return *a > *b; }   // Uses Item::operator>
bool Inventory::byWeight(const Item* a, const Item* b) { return a->getWeight() < b->getWeight(); }
bool Inventory::byRarity(const Item* a, const Item* b) { return a->getRarity() > b->getRarity(); }
