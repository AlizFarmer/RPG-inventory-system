#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include "Player.h"
#include "Weapon.h"
#include "Armour.h"
#include "Consumable.h"
#include "Exceptions.h"

// FUNCTION POINTER TYPE for the menu: each option is a function taking a Player&.
using MenuAction = void (*)(Player&);

// ---------------------------------------------------------------------------
// Input helpers
// ---------------------------------------------------------------------------
static void checkInput() {
    if (std::cin.eof())
        throw std::runtime_error("Input closed.");
}

static int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::cout << prompt;
        int value;
        if (std::cin >> value && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        checkInput();
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Please enter a whole number from " << min << " to " << max << ".\n";
    }
}

static double readDouble(const std::string& prompt, double min, double max) {
    while (true) {
        std::cout << prompt;
        double value;
        if (std::cin >> value && value >= min && value <= max) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        checkInput();
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Please enter a number from " << min << " to " << max << ".\n";
    }
}

static std::string readLine(const std::string& prompt) {
    std::string text;
    while (text.empty()) {
        std::cout << prompt;
        std::getline(std::cin, text);
        checkInput();
    }
    return text;
}

// ---------------------------------------------------------------------------
// Menu actions (stored in an array of function pointers in main)
// ---------------------------------------------------------------------------
static void viewInventory(Player& player) {
    std::cout << "  1. Most recent first (linked list)\n  2. A-Z (tree)\n"
                 "  3. By value\n  4. By weight\n  5. By rarity\n";
    int choice = readInt("  View: ", 1, 5);
    const Inventory& inv = player.getInventory();

    // Array of function pointers to the static comparator functions
    ItemComparator sorters[] = { Inventory::byValue, Inventory::byWeight, Inventory::byRarity };
    const char* labels[] = { "value (high to low)", "weight (light to heavy)", "rarity (rarest first)" };

    if (choice == 1)      inv.display();
    else if (choice == 2) inv.displaySorted();
    else                  inv.displaySortedBy(sorters[choice - 3], labels[choice - 3]);
}

static void addItem(Player& player) {
    int type = readInt("  Type (1 Weapon, 2 Armour, 3 Consumable): ", 1, 3);
    std::string name = readLine("  Name: ");
    double weight = readDouble("  Weight (kg): ", 0.0, 1000.0);
    int value = readInt("  Value (gold): ", 0, 100000);
    int rarity = readInt("  Rarity (1 Common, 2 Uncommon, 3 Rare, 4 Epic, 5 Legendary): ", 1, 5);
    const char* statNames[] = { "  Damage: ", "  Defence: ", "  Healing: " };
    int stat = readInt(statNames[type - 1], 0, 1000);

    player.pickUp(static_cast<ItemType>(type - 1), name, weight, value,
                  static_cast<Rarity>(rarity - 1), stat);
}

static void removeItem(Player& player) {
    player.dropItem(readLine("  Item to drop: "));
}

static void equipItem(Player& player) {
    player.equipItem(readLine("  Item to equip: "));
}

static void unequipItem(Player& player) {
    int slot = readInt("  Unequip (1 Weapon, 2 Armour): ", 1, 2);
    player.unequip(slot == 1 ? ItemType::Weapon : ItemType::Armour);
}

static void useItem(Player& player) {
    player.useItem(readLine("  Item to use: "));
}

static void searchItem(Player& player) {
    int mode = readInt("  Search by (1 Name, 2 ID): ", 1, 2);
    const Inventory& inv = player.getInventory();
    Item* found = nullptr;
    if (mode == 1) {
        std::string name = readLine("  Name: ");
        found = inv.findItem(name);                       // Overload 1: tree search
        if (!found) throw ItemNotFoundException(name);
    } else {
        int id = readInt("  ID: ", 1, 1000000);
        found = inv.findItem(id);                         // Overload 2: list search
        if (!found) throw ItemNotFoundException(id);
    }
    std::cout << "  Found: " << *found << "\n";
}

static void viewStats(Player& player) {
    player.showStats();
    std::cout << "  Items in memory: " << Item::getLiveCount()
              << " | Items ever created: " << Item::getTotalCreated() << "\n";
}

// ---------------------------------------------------------------------------
// Scripted demo: shows every concept so the console output can be screenshotted
// ---------------------------------------------------------------------------
static void section(const std::string& title) {
    std::cout << "\n========== " << title << " ==========\n";
}

// Runs one action and reports any exception it throws.
template <typename Action>
static void attempt(const std::string& description, Action action) {
    std::cout << "\n> " << description << "\n";
    try {
        action();
        std::cout << "  (no error)\n";
    } catch (const ItemNotFoundException& e) {      // Most specific types first
        std::cout << "  ItemNotFoundException: " << e.what() << "\n";
    } catch (const InventoryFullException& e) {
        std::cout << "  InventoryFullException: " << e.what() << "\n";
    } catch (const InvalidEquipException& e) {
        std::cout << "  InvalidEquipException: " << e.what() << "\n";
    } catch (const DuplicateItemException& e) {
        std::cout << "  DuplicateItemException: " << e.what() << "\n";
    } catch (const std::exception& e) {             // Anything else, e.g. std::invalid_argument
        std::cout << "  std::exception: " << e.what() << "\n";
    }
}

static void runDemo(Player& hero) {
    section("1. Constructors, pointers and loot");
    std::cout << "Items in memory before looting: " << Item::getLiveCount() << "\n";
    hero.pickUp(new Weapon("Iron Sword", 9.0, 25, Rarity::Common, 12));
    hero.pickUp(new Weapon("Moonveil Katana", 6.5, 900, Rarity::Legendary, 38));
    hero.pickUp(new Armour("Steel Plate", 30.0, 300, Rarity::Rare, 20));
    hero.pickUp(new Consumable("Health Potion", 0.5, 30, Rarity::Common, 40, 2));
    hero.pickUp(ItemType::Armour, "Leather Hood", 2.0, 15, Rarity::Uncommon, 4);   // Overloaded pickUp
    hero.pickUp(new Consumable("Health Potion", 0.5, 30, Rarity::Common, 40, 1));  // Stacks with the first
    std::cout << "Items in memory now: " << Item::getLiveCount()
              << " (the second potion was merged into the stack and deleted)\n";

    section("2. Linked List vs Tree");
    hero.getInventory().display("Inventory, most recent first (linked list)");
    hero.getInventory().displaySorted();
    std::cout << "  Tree height: " << hero.getInventory().getIndexHeight()
              << " for " << hero.getInventory().getCount() << " items\n";

    section("3. Function pointers: choosing how to sort");
    hero.getInventory().displaySortedBy(Inventory::byValue, "value (high to low)");
    hero.getInventory().displaySortedBy(Inventory::byRarity, "rarity (rarest first)");

    section("4. Polymorphism: same call, different behaviour");
    Item* sword = hero.getInventory().findItem("iron sword");    // Case-insensitive tree search
    Item* plate = hero.getInventory().findItem("Steel Plate");
    Item* lootPile[] = { sword, plate };                        // Array of base-class pointers
    for (Item* item : lootPile)
        item->use(hero);                                        // Weapon::use, then Armour::use

    section("5. Operator overloading");
    Item* katana = hero.getInventory().findItem("Moonveil Katana");
    std::cout << "  operator<< : " << *katana << "\n";
    std::cout << "  Katana > Iron Sword (by value)? " << (*katana > *sword ? "Yes" : "No") << "\n";
    Item* swordCopy = sword->clone();                           // Copy constructor via clone()
    std::cout << "  Copy of Iron Sword has ID #" << swordCopy->getId()
              << "; copy == original? " << (*swordCopy == *sword ? "Yes" : "No")
              << "; katana != sword? " << (*katana != *sword ? "Yes" : "No") << "\n";
    delete swordCopy;                                           // We made it with new, so we delete it

    section("6. Friendship: Equipment changes Player's private stats");
    hero.showStats();
    hero.equipItem("Moonveil Katana");
    hero.equipItem("Steel Plate");
    hero.showStats();

    section("7. Taking damage and using a consumable");
    std::cout << "  A troll hits " << hero.getName() << " for "
              << hero.takeDamage(110) << " damage (after defence).\n";
    hero.useItem("Health Potion");
    hero.useItem("Health Potion");
    hero.useItem("Health Potion");                              // Third use empties the stack

    section("8. Exception handling");
    attempt("Equip something that is not a weapon or armour",
            [&] { hero.pickUp(new Consumable("Stamina Draught", 0.5, 20, Rarity::Common, 15));
                  hero.equipItem("Stamina Draught"); });
    attempt("Drop an item we do not have",      [&] { hero.dropItem("Excalibur"); });
    attempt("Pick up a second Iron Sword",      [&] { hero.pickUp(new Weapon("Iron Sword", 9, 25, Rarity::Common, 12)); });
    attempt("Pick up a 200 kg anvil",           [&] { hero.pickUp(new Armour("Giant's Anvil", 200, 5, Rarity::Common, 1)); });
    attempt("Search for item ID 999",           [&] { if (!hero.getInventory().findItem(999)) throw ItemNotFoundException(999); });
    attempt("Create an item with no name",      [&] { Weapon broken("", 1, 1, Rarity::Common, 1); });
    attempt("Drop the equipped katana safely",  [&] { hero.dropItem("Moonveil Katana"); });
    hero.showStats();

    section("9. Memory management: deep-copying a loot chest");
    {
        Inventory chest(3, 50.0);
        chest += new Weapon("Rusty Dagger", 1.5, 5, Rarity::Common, 4);
        chest += new Consumable("Elixir", 0.3, 120, Rarity::Epic, 100, 3);
        Inventory copy(chest);          // Copy constructor: clones every item
        copy -= "Rusty Dagger";         // Changing the copy does not touch the original
        chest.display("Original chest");
        copy.display("Copied chest (dagger removed)");
        std::cout << "  Items in memory inside this block: " << Item::getLiveCount() << "\n";
    }   // Both chests go out of scope here; their destructors delete their items
    std::cout << "  Items in memory after the chests are destroyed: " << Item::getLiveCount() << "\n";

    section("10. Static members");
    std::cout << "  Item::getTotalCreated() = " << Item::getTotalCreated() << "\n"
              << "  Item::getLiveCount()    = " << Item::getLiveCount() << "\n"
              << "  Player::getPlayerCount() = " << Player::getPlayerCount() << "\n";
}

// ---------------------------------------------------------------------------
static void printMenu() {
    std::cout << "\n================================\n"
                 "RPG INVENTORY SYSTEM\n"
                 "1. View Inventory\n"
                 "2. Add Item\n"
                 "3. Remove Item\n"
                 "4. Equip Item\n"
                 "5. Unequip Item\n"
                 "6. Use Item\n"
                 "7. Search Item\n"
                 "8. View Player Statistics\n"
                 "9. Exit\n";
}

int main() {
    Player hero("Tarnished", 100, 10, 5);

    try {
        runDemo(hero);
    } catch (const std::exception& e) {
        std::cout << "Demo stopped unexpectedly: " << e.what() << "\n";
    }

    // FUNCTION POINTER ARRAY: menu option n calls actions[n - 1].
    MenuAction actions[] = { viewInventory, addItem, removeItem, equipItem,
                             unequipItem, useItem, searchItem, viewStats };
    const int exitOption = sizeof(actions) / sizeof(actions[0]) + 1;

    while (true) {
        try {
            printMenu();
            int choice = readInt("Select an option: ", 1, exitOption);
            if (choice == exitOption)
                break;
            actions[choice - 1](hero);           // Call through the function pointer
        } catch (const InventoryException& e) {  // Catches all custom exceptions via the base class
            std::cout << "  [Inventory] " << e.what() << "\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "  [Invalid item] " << e.what() << "\n";
        } catch (const std::runtime_error&) {    // Input closed
            break;
        }
    }

    std::cout << "\nFarewell, " << hero.getName() << ".\n";
    return 0;
}
