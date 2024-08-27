#include "Sale.h"

Sale::Sale(float amount) {
	this->amount = amount;
	this->next = nullptr;
}

Sale::~Sale() {
}

Sale* Sale::getNext() {
	return this->next;
}

void Sale::setNext(Sale* nextSale) {
	next = nextSale;
}

float Sale::getAmount() {
	return this->amount;
}
