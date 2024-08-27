#include "Employee.h"
#include <iostream>

Employee::Employee(std::string name) {
    this->name = name;
    this->totalSales = 0;
    this->next = nullptr;
    this->sale = nullptr;
}

Employee::~Employee() {

}

string Employee::getName() {
    return name;
}

int Employee::getTotalSales() {
    return totalSales;
}

Sale* Employee::getSale() {
    return sale;
}

Employee* Employee::getNext() {
    return next;
}


void Employee::setTotalSales(int newTotalSales) {
    totalSales = newTotalSales;
}

void Employee::setSale(Sale* newSale) {
    sale = newSale;
}

void Employee::setNext(Employee* newNext) {
    next = newNext;
}

void Employee::addSale(int amount) {
    Sale* newSale = new Sale(amount);
    totalSales += amount;

    if (sale == nullptr) {
        sale = newSale;
    }
    else {
        Sale* current = sale;
        Sale* previous = nullptr;

        while (current != nullptr && current->getAmount() < newSale->getAmount()) {
            previous = current;
            current = current->getNext();

        }
        if (previous == nullptr) {
            newSale->setNext(current);
            current = newSale;
        }
        if (current == nullptr) {
            previous->setNext(newSale);
        }
        else {
            previous->setNext(newSale);
            newSale->setNext(current);
        }
    }
}

void Employee::printSales() {
    Sale* current = sale;

    if (current == nullptr) {
        cout << "No hay ventas registradas." << endl;
        return;
    }

    cout << "Ventas del empleado " << this->name << ":" << endl;
    cout << "Ventas: ";

    while (current != nullptr) {
        cout << current->getAmount() << " Colones ";
        current = current->getNext();
    }
    cout << endl;
}

void Employee::deleteSales() {
    Sale* current = sale;
    Sale* nextSale;

    while (current != nullptr) {
        nextSale = current->getNext();
        delete current;
        current = nextSale;
    }

    sale = nullptr;
    totalSales = 0;
}
