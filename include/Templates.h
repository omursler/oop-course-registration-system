/*
 * 20/12/2026
 * Written by Omurhan Isler
 *
 */

#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <vector>
#include <iostream>

template<typename T> T* findByID(const std::vector<T*>& items, int id);
template<typename T> bool containsID(const std::vector<T*>& items, int id);
template<typename T> void printAll(const std::vector<T*>& items, std::ostream& os = std::cout);

template<typename T> 
T* findByID(const std::vector<T*>& items, int id) {
    for (T* item : items) {
       if (item != nullptr && item->getID() == id) {
           return item;
       } 
    }
    return nullptr;
}

template<typename T>
bool containsID(const std::vector<T*>& items, int id) {
    return findByID(items, id) != nullptr;
}

template<typename T> 
void printAll(const std::vector<T*>& items, std::ostream& os) {
    for (const T* item: items) {
        if (item != nullptr) {
            item->printProperties(os);
        }
    }
}

#endif // end TEMPLATES_H 
