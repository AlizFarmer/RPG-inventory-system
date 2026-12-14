#pragma once
#include <exception>
#include <string>

// Base class for every inventory-related error.
// Inherits from std::exception so it can be caught as a standard exception too.
class InventoryException : public std::exception {
protected:
    std::string message;   // Human-readable description of the error
public:
    explicit InventoryException(const std::string& message);
    const char* what() const noexcept override;   // Overrides std::exception::what()
};

// Thrown when the inventory has no free slots or the item would make it too heavy.
class InventoryFullException : public InventoryException {
public:
    InventoryFullException(const std::string& itemName, const std::string& reason);
};

// Thrown when a search, drop, equip or use refers to an item the player does not have.
class ItemNotFoundException : public InventoryException {
public:
    explicit ItemNotFoundException(const std::string& itemName);  // Search by name
    explicit ItemNotFoundException(int id);                       // Overloaded: search by ID
};

// Thrown when the player tries to equip something that is not a weapon or armour.
class InvalidEquipException : public InventoryException {
public:
    explicit InvalidEquipException(const std::string& itemName);
};

// Thrown when the player picks up a second copy of a non-stackable item.
class DuplicateItemException : public InventoryException {
public:
    explicit DuplicateItemException(const std::string& itemName);
};
