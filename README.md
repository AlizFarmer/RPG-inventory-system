# RPG Inventory and Equipment Management System

A console-based C++ system that simulates the inventory behind an RPG, inspired by games such as Skyrim and Elden Ring. A player can collect, store, drop, equip, unequip, use and search for weapons, armour and consumables.

Coursework for **COM6023 Advanced Programming** (CW1).

![Class diagram](docs/ClassDiagram.png)

## Classes

| Class | Purpose |
| --- | --- |
| `Item` | Abstract base class holding the data every item shares |
| `Weapon` | Item with damage; adds to the player's attack when equipped |
| `Armour` | Item with defence; adds to the player's defence when equipped |
| `Consumable` | Stackable item (e.g. potions) that heals the player and is used up |
| `Player` | The character: health, stats, inventory and equipment |
| `Inventory` | Owns every item the player carries |
| `Equipment` | Tracks the equipped weapon and armour |

**Exception classes:** `InventoryException` (inherits from `std::exception`), `InventoryFullException`, `ItemNotFoundException`, `InvalidEquipException`, `DuplicateItemException`.

**Data structures** (adapted from the module's practical sessions):
- `LinkedList` / `Link` hold every item, newest first, and find or delete items by ID.
- `Tree` / `Node` form a binary search tree indexing the same items by name, for fast search and an A–Z listing.

## Concepts demonstrated

| # | Concept | Where |
| --- | --- | --- |
| 1 | Polymorphism (override) | `Item::use()` overridden in `Weapon`, `Armour`, `Consumable` |
| 2 | Overloading | `Inventory::findItem(name)` / `findItem(id)`, `addItem`, `Player::pickUp` |
| 3 | Friendship | `Equipment` is a friend of `Player`; `operator<<` is a friend of `Item` |
| 4 | Static members | `Item::nextId`, `Item::liveCount`, `Player::playerCount` |
| 5 | Constructors | Initialiser lists, copy constructor, delegating constructor |
| 6 | Pointers | `Item*` in the inventory; `Equipment` points at equipped items |
| 7 | Function pointers | Sort comparators (`ItemComparator`) and the menu action array |
| 8 | Memory management | `Inventory` destructor, deep copy with `clone()` (rule of three) |
| 9 | Exception handling | Custom exception hierarchy, thrown and caught in `main` |
| 10 | Operator overloading | `==`, `!=`, `<`, `>`, `<<`, `+=`, `-=` |

## How to run

**Visual Studio (Windows)**
1. File → New → Project From Existing Code → Visual C++.
2. Select the `src` folder, choose **Console application project**, then Finish.
3. Press **Ctrl + F5**.

**g++ (any platform)**
```bash
cd src
g++ -std=c++17 *.cpp -o rpg
./rpg
```

The program first runs a scripted demo showing each concept, then opens an interactive menu:

```
1. View Inventory
2. Add Item
3. Remove Item
4. Equip Item
5. Unequip Item
6. Use Item
7. Search Item
8. View Player Statistics
9. Exit
```

Sample output from the demo is in [`docs/sample_output.txt`](docs/sample_output.txt).
