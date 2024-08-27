#pragma once
#include "Sale.h"
#include <string>

using namespace std;

class Employee {
private:
    string name;
    float totalSales;
    Sale* sale;
    Employee* next;
public:
    Employee(string);
    ~Employee();

    string getName();
    int getTotalSales();
    Sale* getSale();
    Employee* getNext();


    void setTotalSales(int);
    void setSale(Sale*);
    void setNext(Employee*);

    void addSale(int);
    void printSales();
    void deleteSales();
};

