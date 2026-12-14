#include "Exceptions.h"

InventoryException::InventoryException(const std::string& message) : message(message) {}

const char* InventoryException::what() const noexcept {
    return message.c_str();
}

InventoryFullException::InventoryFullException(const std::string& itemName, const std::string& reason)
    : InventoryException("Cannot carry '" + itemName + "': " + reason + ".") {}

ItemNotFoundException::ItemNotFoundException(const std::string& itemName)
    : InventoryException("No item called '" + itemName + "' in the inventory.") {}

ItemNotFoundException::ItemNotFoundException(int id)
    : InventoryException("No item with ID #" + std::to_string(id) + " in the inventory.") {}

InvalidEquipException::InvalidEquipException(const std::string& itemName)
    : InventoryException("'" + itemName + "' cannot be equipped - only weapons and armour can.") {}

DuplicateItemException::DuplicateItemException(const std::string& itemName)
    : InventoryException("You already carry '" + itemName + "'. Only consumables can stack.") {}
