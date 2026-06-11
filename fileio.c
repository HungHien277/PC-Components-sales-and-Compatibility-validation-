#include <stdio.h>
#include "struct.h"
#include "fileio.h"


//======================================
// INVENTORY
//======================================

void saveComponentData(char *s) { 
    FILE *f = fopen("component.bin", "wb");
    if (f == NULL) {
        printf("  ❌  Error opening file\n");
        return;
    }
    
    fwrite(components, sizeof(Component), componentCount, f);
    fclose(f);

    printf("%s", s);
}



void loadComponentsData() {
	componentCount = countComponentsInFile();
	if (componentCount == 0) {
		return;
	}

	FILE *f = fopen("component.bin", "rb");
	if (f == NULL) {
		printf("Error opening file\n");
		return;
	}
	fread(components, sizeof(Component), componentCount, f);
	fclose(f);
}

int countComponentsInFile() {
	FILE *f = fopen("component.bin", "rb");
	if (f == NULL) {
		printf("Error opening file or file does not exist\n");
		return 0;
	}

	// Di chuyển con trỏ file đến cuối file
	fseek(f, 0, SEEK_END);

	// Lấy vị trí hiện tại (= kích thước file)
	long fileSize = ftell(f);

	// Tính số lượng sinh viên
	int count = fileSize / sizeof(Component);

	fclose(f);
	return count;
}

//======================================
// Build PC
//======================================

int saveBuildHistory(BuildHistory *history, const char *filename) {

    FILE *fp=fopen(
        filename,
        "wb"
    );

    if(fp==NULL)
        return 0;


    fwrite(
        &history->count,
        sizeof(int),
        1,
        fp
    );

    fwrite(
        history->builds,
        sizeof(Build),
        history->count,
        fp
    );

    fclose(fp);

    return 1;
}



int loadBuildHistory(BuildHistory *history, const char *filename) {

    FILE *fp=fopen(filename, "rb");

    if(fp==NULL) return 0;

    fread(&history->count, sizeof(int), 1, fp);

    fread(history->builds, sizeof(Build), history->count, fp);

    fclose(fp);

    return 1;
}

//======================================
// INVOICE HISTORY
//======================================

int saveInvoices(
        InvoiceHistory *history,
        const char *filename)
{

    FILE *fp=fopen(filename,"wb");

    if(fp==NULL)
    {
        return 0;
    }

    fwrite(
        &history->count,
        sizeof(int),
        1,
        fp
    );

    fwrite(
        history->invoices,
        sizeof(Invoice),
        history->count,
        fp
    );

    fclose(fp);

    return 1;
}



int loadInvoices(
        InvoiceHistory *history,
        const char *filename)
{

    FILE *fp=fopen(filename,"rb");

    if(fp==NULL)
    {
        return 0;
    }

    fread(
        &history->count,
        sizeof(int),
        1,
        fp
    );

    fread(
        history->invoices,
        sizeof(Invoice),
        history->count,
        fp
    );

    fclose(fp);

    return 1;
}


