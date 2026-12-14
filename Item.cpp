#include "Item.h"
#include <iomanip>
#include <stdexcept>

// Static members are defined once, outside the class.
int Item::nextId = 1;
int Item::liveCount = 0;

std::string rarityToString(Rarity rarity) {
    switch (rarity) {
    case Rarity::Common:    return "Common";
    case Rarity::Uncommon:  return "Uncommon";
    case Rarity::Rare:      return "Rare";
    case Rarity::Epic:      return "Epic";
    case Rarity::Legendary: return "Legendary";
    }
    return "Unknown";
}

std::string itemTypeToString(ItemType type) {
    switch (type) {
    case ItemType::Weapon:     return "Weapon";
    case ItemType::Armour:     return "Armour";
    case ItemType::Consumable: return "Consumable";
    }
    return "Unknown";
}

// CONSTRUCTOR: the initialiser list sets the members before the body runs.
Item::Item(const std::string& name, double weight, int value, Rarity rarity)
    : id(nextId++), name(name), weight(weight), value(value), rarity(rarity) {
    if (name.empty())
        throw std::invalid_argument("An item must have a name.");
    if (weight < 0 || value < 0)
        throw std::invalid_argument("Weight and value cannot be negative.");
    ++liveCount;
}

// COPY CONSTRUCTOR: copies the stats but takes a fresh ID, so every object stays unique.
Item::Item(const Item& other)
    : id(nextId++), name(other.name), weight(other.weight), value(other.value), rarity(other.rarity) {
    ++liveCount;
}

Item::~Item() {
    --liveCount;
}

void Item::printDetails(std::ostream&) const {}

bool Item::isUsedUp() const { return false; }
double Item::getWeight() const { return weight; }
int Item::getId() const { return id; }
const std::string& Item::getName() const { return name; }
int Item::getValue() const { return value; }
Rarity Item::getRarity() const { return rarity; }

int Item::getLiveCount() { return liveCount; }
int Item::getTotalCreated() { return nextId - 1; }

bool Item::operator==(const Item& other) const {
    return getType() == other.getType() && name == other.name;
}

bool Item::operator!=(const Item& other) const {
    return !(*this == other);
}

bool Item::operator<(const Item& other) const {
    return value < other.value;
}

bool Item::operator>(const Item& other) const {
    return other < *this;
}

// Friend function: reads the protected id, name and rarity directly, then calls the
// protected virtual printDetails(), which runs the subclass version (polymorphism).
std::ostream& operator<<(std::ostream& os, const Item& item) {
    std::ios savedFormat(nullptr);
    savedFormat.copyfmt(os);   // Remember the stream's formatting so we can restore it

    os << "[#" << std::setw(2) << item.id << "] "
       << std::left << std::setw(20) << item.name
       << std::setw(11) << itemTypeToString(item.getType())
       << std::setw(10) << rarityToString(item.rarity)
       << std::right << std::fixed << std::setprecision(1)
       << std::setw(6) << item.getWeight() << " kg "
       << std::setw(5) << item.value << "g  ";
    item.printDetails(os);

    os.copyfmt(savedFormat);
    return os;
}
