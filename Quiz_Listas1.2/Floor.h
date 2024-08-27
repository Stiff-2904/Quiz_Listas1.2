#pragma once
#include "Employee.h"
#include <string>

class Floor {
private:
    int floorNumber;
    float totalSale;
    Employee* employeeHead;
    Floor* up;
    Floor* down;
public:
    Floor(int);
    ~Floor();

    int getFloorNumber() const;
    Floor* getUp() const;
    void setUp(Floor*);

    Floor* getDown() const;
    void setDown(Floor*);

    Employee* getEmployee();
    void setEmployee(Employee*);

    float getTotalSales() const;
    void setTotalSales(float);

    void insertFloorBuilding(Floor*&);
    void insertEmployeeInFloor(Floor*&, Employee*,  int);
    Floor* searchFloors(Floor*&, int);
    void printAllFloors();
    void removeFloorAndMoveEmployees(int);

    Employee* searchEmployee(string);
    void sumsOfSalesTotal();
    void printTotalSales();
    void removeEmployeeFromFloor(string, int);
};
