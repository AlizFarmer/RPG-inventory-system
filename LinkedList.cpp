#include "LinkedList.h"                             // Declaration of the LinkedList class
#include "Item.h"                                   // Full Item class, needed to call getId()

LinkedList::LinkedList() {                          // Constructor
    first = nullptr;                                // No links yet, so there is no first link
    count = 0;                                      // The list starts with zero links
}

LinkedList::~LinkedList() {                         // Destructor
    while (!IsEmpty()) {                            // Repeat until every link is gone
        delete Delete();                            // Unlink the first link and free its memory (the Item is freed by Inventory)
    }
}

bool LinkedList::IsEmpty() const {                  // Is the list empty?
    return first == nullptr;                        // Empty when there is no first link
}

void LinkedList::Insert(Link* newLink) {            // Add a link to the front of the list
    newLink->next = first;                          // New link points to the current first link
    first = newLink;                                // New link becomes the first link
    ++count;                                        // One more link in the list
}

void LinkedList::Display() const {                  // Print every item in list order
    Link* current = first;                          // Start at the first link
    while (current != nullptr) {                    // Stop after the last link
        current->Display();                         // Print this link's item
        current = current->next;                    // Move on to the next link
    }
}

// Practical version crashed on an empty list (it read first->data before checking for nullptr).
Link* LinkedList::Find(int key) const {             // Search for an item by its ID
    Link* current = first;                          // Start at the first link
    while (current != nullptr && current->data->getId() != key) {   // Keep going while there are links and this one is not a match
        current = current->next;                    // Move on to the next link
    }
    return current;                                 // The matching link, or nullptr if the end was reached
}

// Practical version also crashed on an empty list; this version checks first.
Link* LinkedList::Delete(int key) {                 // Remove the link whose item has this ID
    Link* current = first;                          // Link being checked
    Link* previous = first;                         // Link before current, needed to re-connect the chain
    while (current != nullptr && current->data->getId() != key) {   // Search for the matching link
        previous = current;                         // Remember this link as the previous one
        current = current->next;                    // Move on to the next link
    }
    if (current == nullptr) {                       // Reached the end without a match
        return nullptr;                             // Nothing was removed
    }
    if (current == first) {                         // The match is the first link
        first = first->next;                        // The second link becomes the first
    } else {                                        // The match is further down the list
        previous->next = current->next;             // Skip over the matching link
    }
    current->next = nullptr;                        // Fully detach the removed link from the list
    --count;                                        // One fewer link in the list
    return current;                                 // Hand the link back; the caller deletes it
}

Link* LinkedList::Delete() {                        // Remove the first link
    if (first == nullptr) {                         // Practical version crashed here on an empty list
        return nullptr;                             // Nothing to remove
    }
    Link* temp = first;                             // Remember the first link
    first = first->next;                            // The second link becomes the first
    temp->next = nullptr;                           // Detach the removed link
    --count;                                        // One fewer link in the list
    return temp;                                    // Hand the link back; the caller deletes it
}

Link* LinkedList::GetFirst() const {                // Read access to the start of the list
    return first;                                   // Callers follow ->next to walk the list
}

int LinkedList::Count() const {                     // Number of links
    return count;                                   // Kept up to date by Insert and Delete
}
