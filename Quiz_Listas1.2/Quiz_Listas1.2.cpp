#include <iostream>
#include <string>
#include "Floor.h"
#include "Employee.h"
#include "Sale.h"

using namespace std;

Floor* INI = nullptr;

void menu() {
    cout << "|======= MENU DE OPCIONES =======|" << endl;
    cout << "|================================|" << endl;
    cout << "|       Seccion de pisos         |" << endl;
    cout << "|================================|" << endl;
    cout << "| 1. Insertar varios pisos     1 |" << endl;
    cout << "| 2. Insertar un piso          2 |" << endl;
    cout << "| 3. Mostrar pisos creados     3 |" << endl;
    cout << "| 4. Eliminar un piso          4 |" << endl;
    cout << "|================================|" << endl;

    cout << "|================================|" << endl;
    cout << "|      Seccion de empleados      |" << endl;
    cout << "|================================|" << endl;
    cout << "| 5. Ingresar empleados        5 |" << endl;
    cout << "| 6. Eliminar empleado         6 |" << endl;
    cout << "|================================|" << endl;

    cout << "|================================|" << endl;
    cout << "|       Seccion de ventas        |" << endl;
    cout << "|================================|" << endl;
    cout << "| 7. Ingresar venta en empleado 7|" << endl;
    cout << "| 8. Eliminar venta             8|" << endl;
    cout << "| 9. Total de ventas            9|" << endl;
    cout << "|================================|" << endl;

    cout << "|================================|" << endl;
    cout << "|             Salida             |" << endl;
    cout << "|================================|" << endl;
    cout << "| 0. Salir                      0|" << endl;
    cout << "|================================|" << endl;

    cout << endl;
    cout << "Seleccione una opcion: ";
}

void createFloors(int sizeFloorsNumbers) {
    int numberFloor = 1;
    while (sizeFloorsNumbers > 0) {
        Floor* floor = new Floor(numberFloor);
        floor->insertFloorBuilding(INI);
        sizeFloorsNumbers--;
        numberFloor++;
    }
}

int main() {
    int option;

    do {
        system("cls");
        menu();

        cin >> option;

        system("cls");

        if (option == 1) {
            int floorsNumbers;
            cout << "Ingrese el numero de pisos que quiere crear: ";
            cin >> floorsNumbers;

            createFloors(floorsNumbers);
            cout << "Pisos insertados correctamente." << endl;

            system("pause");
        }
        else if (option == 2) {
            int floorNumber;

            cout << "Ingrese el numero de piso que quiere crear: ";
            cin >> floorNumber;

            Floor* floor = new Floor(floorNumber);
            floor->insertFloorBuilding(INI);

            system("pause");
        }
        else if (option == 3) {
            Floor* floorHead = INI;
            floorHead->printAllFloors();

            system("pause");
        }
        else if (option == 4) {
            int floorNumber;
            cout << "Ingrese el numero de piso que desea eliminar: ";
            cin >> floorNumber;
            INI->removeFloorAndMoveEmployees(floorNumber);

            system("pause");
        }
        else if (option == 5) {
            int numberFloor;
            string nameEmployee;

            cout << "Ingrese el numero de piso al que quiere agregar al empleado: ";
            cin >> numberFloor;

            cout << "Ingrese el nombre del empleado: ";
            cin >> nameEmployee;

            Floor* floorSelected = INI;
            Employee* employee = new Employee(nameEmployee);

            floorSelected->insertEmployeeInFloor(INI, employee, numberFloor);

            system("pause");
        }
        else if (option == 6) {
            int numberFloor;
            string nameEmployee;

            cout << "Ingrese el numero de piso del que desea eliminar al empleado: ";
            cin >> numberFloor;

            cout << "Ingrese el nombre del empleado: ";
            cin >> nameEmployee;

            Floor* floorSelected = INI;
            floorSelected->removeEmployeeFromFloor(nameEmployee, numberFloor);

            system("pause");
        }
        else if (option == 7) {
            string nameEmployee;
            double saleAmount;

            cout << "Ingrese el nombre del empleado: ";
            cin >> nameEmployee;

            cout << "Ingrese el monto de la venta: ";
            cin >> saleAmount;

            Floor* head = INI;
            Employee* employeeSelected = head->searchEmployee(nameEmployee);
            employeeSelected->addSale(saleAmount);

            system("pause");
        }
        else if (option == 8) {
            string nameEmployee;

            cout << "Ingrese el nombre del empleado: ";
            cin >> nameEmployee;

            Floor* head = INI;
            Employee* employeeSelected = head->searchEmployee(nameEmployee);
            employeeSelected->deleteSales();

            system("pause");
        }
        else if (option == 9) {
            Floor* floor = INI;
            floor->sumsOfSalesTotal();
            floor->printTotalSales();

            system("pause");
        }
        else if (option == 0) {
            cout << "Saliendo del programa..." << endl;
        }
        else {
            cout << "Opcion no valida. Intente de nuevo." << endl;
            system("pause");
        }
        cout << endl;
    } while (option != 0);

    return 0;
}