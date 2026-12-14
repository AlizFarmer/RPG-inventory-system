#include "Link.h"                   // Declaration of the Link class
#include "Item.h"                   // Full Item class, needed to print the item
#include <iostream>                 // std::cout

Link::Link(Item* data) {            // Constructor
    this->data = data;              // Store the item pointer ("this->" separates the member from the parameter)
    next = nullptr;                 // A new link is not yet connected to another link
}

void Link::Display() const {        // Print this link's item
    std::cout << "  " << *data << "\n";   // Dereference the pointer and use Item's overloaded operator<<
}
