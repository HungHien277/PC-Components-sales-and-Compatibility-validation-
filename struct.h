#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_COMPONENTS 100
#define MAX_NAME 50
#define MAX_ID 20
#define MAX_SPECS 5

//======================================
// ENUMS
//======================================

// Component types

#define COMPONENT_TYPE_LIST \
    X(CPU, "CPU") \
    X(MAINBOARD, "Mainboard") \
    X(RAM, "RAM") \
    X(GPU, "GPU") \
    X(PSU, "PSU") \
    X(STORAGE, "Storage") \
    X(COOLER, "Cooler") \
    X(CASE_PC, "PC Case")

typedef enum {
#define X(id, label) id,
    COMPONENT_TYPE_LIST
#undef X
} ComponentType;

// Socket types

#define SOCKET_TYPE_LIST \
    X(SOCKET_AM4, "AM4") \
    X(SOCKET_AM5, "AM5") \
    X(SOCKET_LGA1700, "LGA1700") \
    X(SOCKET_LGA1200, "LGA1200") 

typedef enum {
#define X(id, label) id,
    SOCKET_TYPE_LIST
#undef X
} SocketType;


// RAM generation

#define RAM_TYPE_LIST \
    X(DDR4_5, "DDR4/DDR5") \
    X(DDR4, "DDR4") \
    X(DDR5, "DDR5")

typedef enum {
#define X(id, label) id,
    RAM_TYPE_LIST
#undef X
} RAMType;


// Form factor

#define FORM_FACTOR_LIST \
    X(MINI_ITX, "Mini-ITX") \
    X(MICRO_ATX, "Micro-ATX") \
    X(ATX, "ATX")

typedef enum {
#define X(id, label) id,
    FORM_FACTOR_LIST
#undef X
} FormFactor;

// PCIe generation

#define PCIE_GENERATION_LIST \
    X(PCIE_GEN1, "PCIe Gen 1") \
    X(PCIE_GEN2, "PCIe Gen 2") \
    X(PCIE_GEN3, "PCIe Gen 3") \
    X(PCIE_GEN4, "PCIe Gen 4") \
    X(PCIE_GEN5, "PCIe Gen 5")

typedef enum {
#define X(id, label) id,
    PCIE_GENERATION_LIST
#undef X
} PCIeGeneration;

// Efficiency rating

#define EFFICIENCY_RATING_LIST \
    X(EFF_80_PLUS, "80 Plus") \
    X(EFF_80_PLUS_BRONZE, "80 Plus Bronze") \
    X(EFF_80_PLUS_SILVER, "80 Plus Silver") \
    X(EFF_80_PLUS_GOLD, "80 Plus Gold") \
    X(EFF_80_PLUS_PLATINUM, "80 Plus Platinum") \
    X(EFF_80_PLUS_TITANIUM, "80 Plus Titanium")

typedef enum {
#define X(id, label) id,
    EFFICIENCY_RATING_LIST
#undef X
} EfficiencyRating;

// Modular of PSU

#define PSU_MODULARITY_LIST \
    X(NON_MODULAR, "Non-Modular") \
    X(PARTIALLY_MODULAR, "Partially Modular") \
    X(FULLY_MODULAR, "Fully Modular")

typedef enum {
#define X(id, label) id,
    PSU_MODULARITY_LIST
#undef X
} PSUModularity;

typedef struct {
    int value;
    const char *name;
} EnumOption;

extern const EnumOption componentTypeOptions[];
extern const int componentTypeOptionsCount;
extern const EnumOption socketTypeOptions[];
extern const int socketTypeOptionsCount;
extern const EnumOption ramTypeOptions[];
extern const int ramTypeOptionsCount;
extern const EnumOption formFactorOptions[];
extern const int formFactorOptionsCount;
extern const EnumOption pcieGenerationOptions[];
extern const int pcieGenerationOptionsCount;
extern const EnumOption efficiencyRatingOptions[];
extern const int efficiencyRatingOptionsCount;
extern const EnumOption psuModularityOptions[];
extern const int psuModularityOptionsCount;

// Storage interface

#define STORAGE_INTERFACE_LIST \
    X(SATA, "SATA") \
    X(M2_NVME, "M.2 NVMe")

typedef enum {
#define X(id, label) id,
    STORAGE_INTERFACE_LIST
#undef X
} StorageInterface;

extern const EnumOption interfaceOptions[];
extern const int interfaceOptionsCount;


//======================================
// COMPONENT STRUCT
//======================================

typedef struct {

    char id[MAX_ID];
    char name[MAX_NAME];
    long long price;
    int stock;
    ComponentType type;
    int specs[MAX_SPECS];

} Component;

extern Component components[MAX_COMPONENTS];
extern int componentCount;


//======================================
// BUILD STRUCT
//======================================

typedef struct {

    char cpuID[MAX_ID];
    char mainboardID[MAX_ID];
    char ramID[MAX_ID];
    char gpuID[MAX_ID];
    char psuID[MAX_ID];
    char storageID[MAX_ID];
    char coolerID[MAX_ID];
    char caseID[MAX_ID];

    int totalTDP;
    long long totalPrice;

    int isValid;

} Build;


typedef struct {

    Build builds[MAX_COMPONENTS];

    int count;

} BuildHistory;

//======================================
// INVOICE
//======================================

typedef struct {

    char invoiceID[MAX_ID];

    Build build;

    long long subtotal;
    long long vat;
    long long total;

} Invoice;




//======================================
// INVOICE HISTORY
//======================================

typedef struct {

    Invoice invoices[MAX_COMPONENTS];

    int count;

} InvoiceHistory;


#endif