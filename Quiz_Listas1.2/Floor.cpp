#include "Floor.h"
#include <iostream>

using namespace std;

Floor::Floor(int floorNumber) {
    this->floorNumber = floorNumber;
    this->totalSale = 0;
    this->employeeHead = nullptr;
    this->up = nullptr;
    this->down = nullptr;
}

Floor::~Floor() {

}

int Floor::getFloorNumber() const {
    return this->floorNumber;
}

Floor* Floor::getUp() const {
    return this->up;
}

void Floor::setUp(Floor* up) {
    this->up = up;
}

Floor* Floor::getDown() const {
    return this->down;
}

void Floor::setDown(Floor* down) {
    this->down = down;
}

Employee* Floor::getEmployee() {
    return this->employeeHead;
}

void Floor::setEmployee(Employee* employeeHead) {
    this->employeeHead = employeeHead;
}

float Floor::getTotalSales() const {
    return this->totalSale;
}

void Floor::setTotalSales(float totalSale) {
    this->totalSale = totalSale;
}

void Floor::insertFloorBuilding(Floor*& firstFloor) {
    if (firstFloor == nullptr) {
        firstFloor = this;
    }
    else {
        Floor* current = firstFloor;

        while (current->getUp() != nullptr && current->getUp()->getFloorNumber() < this->getFloorNumber()) {
            current = current->getUp();
        }

        this->setUp(current->getUp());
        if (current->getUp() != nullptr) {
            current->getUp()->setDown(this);
        }
        current->setUp(this);
        this->setDown(current);
    }
}

void Floor::insertEmployeeInFloor(Floor*& firstFloor, Employee* newEmployee, int numberFloor) {

    Floor* currentFloor = searchFloors(firstFloor, numberFloor);

    Employee* currentEmployee = currentFloor->getEmployee();
    Employee* previous = nullptr;

    if (currentEmployee == nullptr) {
        currentFloor->employeeHead = newEmployee;
        return;
    }

    while (currentEmployee != nullptr && currentEmployee->getName() < newEmployee->getName()) {
        previous = currentEmployee;
        currentEmployee = currentEmployee->getNext();
    }
    if (previous == nullptr) {

        newEmployee->setNext(currentEmployee);
        currentFloor->employeeHead = newEmployee;
        return;
    }
    if (currentEmployee == nullptr) {
        previous->setNext(newEmployee);
    }
    else { 
        previous->setNext(newEmployee);
        newEmployee->setNext(currentEmployee);
    }

    cout << "Empleado " << newEmployee->getName() << " agregado al piso " << numberFloor << ".\n";
}

Floor* Floor::searchFloors(Floor*& firstFloor, int numberFloorSelected) {
    Floor* currentFloor = firstFloor;

    while (currentFloor != nullptr && currentFloor->floorNumber != numberFloorSelected) {
        currentFloor = currentFloor->getUp();
    }

    if (currentFloor == nullptr) {
        cout << "No se encontró un piso con el número " << numberFloorSelected
            << ". Agregue el piso primero para poder agregar empleados.\n";
        return nullptr;
    }
    else {
        return currentFloor;
    }
}

void Floor::printAllFloors() {
    Floor* current = this;

    if (current == nullptr) {
        cout << "No hay pisos insertados." << endl;
        return;
    }

    while (current != nullptr) {
        cout << "Piso: " << current->getFloorNumber() << endl;
        Employee* employee = current->getEmployee();

        if (employee == nullptr) {
            cout << "El piso " << current->getFloorNumber() << " no tiene empleados.\n";
        }
        else {
            while (employee != nullptr) {
                if (employee->getTotalSales() == 0) {
                    cout << "El vago de " << employee->getName() << " no pudo hacer ventas." << endl;
                }
                else {
                    cout << "  Empleado: " << employee->getName() << " - Ventas Totales: " << employee->getTotalSales() << endl;
                    employee->printSales();
                }
                employee = employee->getNext();
            }
        }

        current = current->getUp();
    }
}

void Floor::removeFloorAndMoveEmployees(int floorNumberToRemove) {
    Floor* head = this;
    Floor* current = searchFloors(head, floorNumberToRemove);

    Floor* downFloor = current->getDown();

    if (downFloor == nullptr) {
        cout << "No hay piso debajo para mover los empleados. Elimina manualmente el piso o modifica el programa." << endl;
        return;
    }

    Employee* employee = current->getEmployee();
    while (employee != nullptr) {
        Employee* nextEmployee = employee->getNext();
        downFloor->insertEmployeeInFloor(head, employee, downFloor->getFloorNumber());
        employee = nextEmployee;
    }

    downFloor->setTotalSales(downFloor->getTotalSales() + current->getTotalSales());

    if (current->getDown() != nullptr) {
        current->getDown()->setUp(current->getUp());
    }

    if (current->getUp() != nullptr) {
        current->getUp()->setDown(current->getDown());
    }

    if (current == head) {
        head = current->getUp();
    }

    delete current;

    cout << "Piso " << floorNumberToRemove << " eliminado, y sus empleados han sido movidos al piso " << downFloor->getFloorNumber() << "." << endl;
}

Employee* Floor::searchEmployee(string nameEmployee) {
    Floor* currentFloor = this;

    while (currentFloor != nullptr && currentFloor->getEmployee()->getName() != nameEmployee) {
        currentFloor = currentFloor->getUp();
    }

    return currentFloor->getEmployee();
}

void Floor::sumsOfSalesTotal() {
    Floor* currentFloor = this;
    Employee* currentEmployee = currentFloor->getEmployee();
    Sale* currentSale = currentEmployee->getSale();

    while (currentFloor != nullptr) {

        while (currentEmployee != nullptr) {

            while (currentSale != nullptr) {
                currentEmployee->setTotalSales(currentEmployee->getTotalSales() + currentSale->getAmount());
                currentSale = currentSale->getNext();
            }
            currentEmployee = currentEmployee->getNext();
        }
        currentFloor->setTotalSales(currentFloor->getTotalSales() + currentEmployee->getTotalSales());
        currentFloor = currentFloor->getUp();
        currentEmployee = currentFloor->getEmployee();
        currentSale = currentEmployee->getSale();
    }
}

void Floor::printTotalSales() {
    Floor* currentFloor = this;

    while (currentFloor != nullptr) {
        cout << "Piso " << currentFloor->getFloorNumber() << ":\n";
        Employee* currentEmployee = currentFloor->getEmployee();

        while (currentEmployee != nullptr) {
            cout << "  Empleado: " << currentEmployee->getName() << "\n";

            Sale* currentSale = currentEmployee->getSale();
            float employeeTotalSales = 0.0;

            while (currentSale != nullptr) {
                cout << "    Venta: $" << currentSale->getAmount() << endl;
                employeeTotalSales += currentSale->getAmount();
                currentSale = currentSale->getNext();
            }

            cout << "  Total de ventas para " << currentEmployee->getName() << ": $" << employeeTotalSales << endl;
            currentEmployee = currentEmployee->getNext();
        }

        cout << "Total de ventas para el Piso " << currentFloor->getTotalSales() << ": $" << currentFloor->getTotalSales() << endl;
        cout << "-----------------------------------\n";
        currentFloor = currentFloor->getUp();
    }
}

void Floor::removeEmployeeFromFloor(string nameEmployee, int floorNumber) {
    // Buscar el piso especificado
    Floor* head = this;
    Floor* floor = searchFloors(head, floorNumber);

    if (floor == nullptr) {
        cout << "No se encontro el piso " << floorNumber << "." << endl;
        return;
    }

    Employee* current = floor->getEmployee();
    Employee* previous = nullptr;

    while (current != nullptr && current->getName() != nameEmployee) {
        previous = current;
        current = current->getNext();
    }

    if (current == nullptr) {
        cout << "No se encontro el empleado " << nameEmployee << " en el piso " << floorNumber << "." << endl;
        return;
    }

    if (previous == nullptr) {
        floor->setEmployee(current->getNext());
    }
    else {
        previous->setNext(current->getNext());
    }

    delete current;

    cout << "El empleado " << nameEmployee << " ha sido eliminado del piso " << floorNumber << "." << endl;
}
