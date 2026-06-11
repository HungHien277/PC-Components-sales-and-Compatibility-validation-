#ifndef INVENTORY_H
#define INVENTORY_H

#include "struct.h"

void addComponent(void);
void editComponent(void);
void displayAllComponents(void);

int findComponentByID(const char id[], int count);
void inputCommonID(char *id, int size);
void inputID(char *id, int size, char *label);
void inputName(char *name, int size);
void inputPrice(long long *price);
void inputStock(int *stock);

#endif 