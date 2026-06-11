#ifndef FILEIO_H
#define FILEIO_H

#include "struct.h"

void saveComponentData(char *s);
void loadComponentsData();
int countComponentsInFile();

int saveBuildHistory(
        BuildHistory *history,
        const char *filename);

int loadBuildHistory(
        BuildHistory *history,
        const char *filename);

int saveInvoices(
        InvoiceHistory *history,
        const char *filename);

int loadInvoices(
        InvoiceHistory *history,
        const char *filename);

#endif