#pragma once

class Sale {
private:
	float amount;
	Sale* next;
public:
	Sale(float);
	~Sale();

	Sale* getNext();
	void setNext(Sale*);

	float getAmount();
};

