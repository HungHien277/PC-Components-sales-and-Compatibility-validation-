#include "struct.h"
#include "utils.h"
#include "inventory.h"
#include "fileio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


// Forward declarations for generic input helpers
static int inputIntGeneric(const char *prompt, const char *label, int min, int max, int *out);
static int inputLongLongGeneric(const char *prompt, const char *label, long long min, long long max, long long *out);

// Find component index by ID, return -1 if not found
int findComponentByID(const char id[], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(components[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void inputCommonID(char *id, int size) {
    do {
        printf("🏷️ Enter component ID: ");
        fgets(id, size, stdin);
        id[strcspn(id, "\n")] = '\0';
        normalizeSpaces(id);
        toUpperCase(id);
    } while(!checkInputForCommonID(id));
}

void inputID(char *id, int size, char *label) {
    do {
        printf("🏷️ Enter component ID: ");
        fgets(id, size, stdin);
        id[strcspn(id, "\n")] = '\0';
        normalizeSpaces(id);
        toUpperCase(id);
    } while(!checkInputForID(id, label));
}

void inputName(char *name, int size) {
    do {
        printf("📝 Enter component name: ");
        fgets(name, size, stdin);
        name[strcspn(name, "\n")] = '\0';
        beautifyName(name);
    } while (!checkInputForName(name, "component name"));
}

void inputPrice(long long *price) {
    char temp[20];
    do {
        printf("💰 Enter price (in VND): ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        if (!stringToLongLong(temp, price)) {
            printf("  ❌  Invalid price! Please enter a valid number.\n");
            continue;
        }
    } while (!checkInputForLongLongRange(*price, "price", 0, 10000000000LL));
}

void inputStock(int *stock) {
    char temp[20];
    do {
        printf("📦 Enter stock quantity: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        if (!stringToInt(temp, stock)) {
            printf("  ❌  Invalid quantity! Please enter a valid number.\n");
            continue;
        }
    } while (!checkInputForIntRange(*stock, "stock quantity", 0, 1000000));
}

static void inputEnumOption(const EnumOption options[], int count, const char *prompt, int *outValue) {
    char temp[32];
    int choice;
    printf("%s\n", prompt);
    for (int i = 0; i < count; i++) {
        printf("  %d. %s\n", i + 1, options[i].name);
    }
    while (1) {
        printf("👉 Choose an option (1-%d): ", count);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        if (!stringToInt(temp, &choice) || !checkInputForIntRange(choice, "option", 1, count)) {
            continue;
        }
        *outValue = options[choice - 1].value;
        return;
    }
}

// Helper function to get enum option name by value
static const char* getEnumOptionName(const EnumOption *options, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (options[i].value == value) {
            return options[i].name;
        }
    }
    return "UNKNOWN";
}

// Reusable helpers to reduce duplication
static int inputIntGeneric(const char *prompt, const char *label, int min, int max, int *out) {
    char temp[64];
    int val;
    while (1) {
        printf("%s", prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        if (!stringToInt(temp, &val)) {
            printf("  ❌  Invalid %s! Please enter a number.\n", label);
            continue;
        }
        if (!checkInputForIntRange(val, label, min, max)) {
            continue;
        }
        *out = val;
        return 1;
    }
}

static int inputLongLongGeneric(const char *prompt, const char *label, long long min, long long max, long long *out) {
    char temp[64];
    long long val;
    while (1) {
        printf("%s", prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        if (!stringToLongLong(temp, &val)) {
            printf("  ❌  Invalid %s! Please enter a number.\n", label);
            continue;
        }
        if (!checkInputForLongLongRange(val, label, min, max)) {
            continue;
        }
        *out = val;
        return 1;
    }
}

static int inputDoubleGeneric(const char *prompt, const char *label, double min, double max, double *out) {
    char temp[64];
    double val;
    while (1) {
        printf("%s", prompt);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        char *end;
        val = strtod(temp, &end);
        if (end == temp || *end != '\0') {
            printf("  ❌  Invalid %s! Please enter a number.\n", label);
            continue;
        }
        if (val < min || val > max) {
            printf("  ❌  Invalid %s! Please enter a value between %.2f and %.2f.\n", label, min, max);
            continue;
        }
        *out = val;
        return 1;
    }
}

static void inputCommonFields(Component *c, const char *idLabel) {
    while (1) {
        inputID(c->id, MAX_ID, (char *)idLabel);
        if (findComponentByID(c->id, componentCount) != -1) {
            printf("  ❌  Component with this ID already exists! Please enter a unique ID.\n");
            continue;
        }
        break;
    }
    inputName(c->name, MAX_NAME);
    inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &c->price);
    inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &c->stock);
}

static int finishAdd(const char *msg) {
    saveComponentData((char *)msg);
    return askYesNo("➕ Do you want to add another component? (Y/N): ");
}


void addComponent(void) {
    if (componentCount >= MAX_COMPONENTS) {
        printf("Inventory is full. Cannot add more components.\n");
        return;
    }

    const char *types[] = {"CPU", "MAINBOARD", "RAM", "GPU", "PSU", "STORAGE", "COOLER", "CASE_PC"};
    const char *typeNotes[] = {
        "⚠️ For CPU, ID format: \"CPU\" followed by 6 digits (e.g., CPU001).\n",
        "⚠️ For Mainboard, ID format: \"MBD\" followed by 6 digits (e.g., MBD001).\n",
        "⚠️ For RAM, ID format: \"RAM\" followed by 6 digits (e.g., RAM001).\n",
        "⚠️ For GPU, ID format: \"GPU\" followed by 6 digits (e.g., GPU001).\n",
        "⚠️ For PSU, ID format: \"PSU\" followed by 6 digits (e.g., PSU001).\n",
        "⚠️ For Storage, ID format: \"SSD\" followed by 6 digits (e.g., SSD001).\n",
        "⚠️ For Cooler, ID format: \"COL\" followed by 6 digits (e.g., COL001).\n",
        "⚠️ For Case, ID format: \"CAS\" followed by 6 digits (e.g., CAS001).\n"
    };

    Component newComponent = {0};
    char temp[100];
    int choice;
    int size = sizeof(types) / sizeof(types[0]);

        ADD_COMPONENT_MENU:
        system("cls");
        printf("╔════════════════════════════════════════════╗\n");
        printf("║           📦  ADD NEW COMPONENT            ║\n");
        printf("╚════════════════════════════════════════════╝\n");
        inputEnumOption(componentTypeOptions, componentTypeOptionsCount, " 📂 Select Type:", (int *)&newComponent.type);
        
        system("cls");
        printf("╔════════════════════════════════════════════╗\n");
        printf("║           📦  ADD NEW COMPONENT            ║\n");
        printf("╚════════════════════════════════════════════╝\n");
        printf("📝 Please enter the %s details below.\n", componentTypeOptions[newComponent.type].name);
        printf("%s", typeNotes[newComponent.type]);
        printf("----------------------------------------\n");
        printf("🔢 Adding Component #%d!\n", componentCount + 1);
        printf("----------------------------------------\n");

        switch (newComponent.type) {
            case CPU:
                inputCommonFields(&newComponent, "CPU");
                inputEnumOption(socketTypeOptions, socketTypeOptionsCount, "🔌 Select CPU socket type:", &newComponent.specs[0]);
                inputIntGeneric("⚡ Enter CPU TDP in watts (e.g. 65): ", "TDP", 1, 300, &newComponent.specs[1]);
                inputEnumOption(ramTypeOptions, ramTypeOptionsCount, "🧠 Select RAM generation:", &newComponent.specs[2]);
                newComponent.specs[3] = askYesNo("🎮 Does the CPU have integrated graphics? (Y/N): ");
                components[componentCount++] = newComponent;
                if (finishAdd("✅ CPU added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case MAINBOARD:
                inputCommonFields(&newComponent, "MBD");
                inputEnumOption(socketTypeOptions, socketTypeOptionsCount, "🔌 Select CPU socket type:", &newComponent.specs[0]);
                inputEnumOption(ramTypeOptions, ramTypeOptionsCount, "🧠 Select RAM generation:", &newComponent.specs[1]);
                inputIntGeneric("💾 Enter number of RAM slots: ", "RAM slots", 1, 8, &newComponent.specs[2]);
                inputEnumOption(pcieGenerationOptions, pcieGenerationOptionsCount, "🔌 Select PCIe generation:", &newComponent.specs[3]);
                inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &newComponent.specs[4]);
                components[componentCount++] = newComponent;
                if (finishAdd("✅ Mainboard added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case RAM:
                inputCommonFields(&newComponent, "RAM");
                inputEnumOption(ramTypeOptions, ramTypeOptionsCount, "🧠 Select RAM generation:", &newComponent.specs[0]);
                inputIntGeneric("📦 Enter capacity (GB): ", "capacity", 1, 20000, &newComponent.specs[1]);
                inputIntGeneric("⚡ Enter RAM speed in MHz (e.g. 3200): ", "Speed", 1, 5000, &newComponent.specs[2]);
                inputIntGeneric("🔋 Enter RAM voltage in milivolts (e.g. 1350): ", "Millivoltage", 500, 2000, &newComponent.specs[3]);
                components[componentCount++] = newComponent;
                if (finishAdd("✅ RAM added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case GPU:
                inputCommonFields(&newComponent, "GPU");
                inputIntGeneric("⚡ Enter GPU power consumption in watts (e.g. 250): ", "Power", 1, 500, &newComponent.specs[0]);
                inputIntGeneric("📏 Enter GPU length in mm (e.g. 267): ", "Length", 1, 300, &newComponent.specs[1]);
                inputIntGeneric("💾 Enter VRAM capacity in GB (e.g. 8): ", "VRAM", 1, 16, &newComponent.specs[2]);
                inputEnumOption(pcieGenerationOptions, pcieGenerationOptionsCount, "🔌 Select PCIe generation:", &newComponent.specs[3]);
                components[componentCount++] = newComponent;
                if (finishAdd("✅ GPU added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case PSU:
                inputCommonFields(&newComponent, "PSU");
                inputIntGeneric("⚡ Enter PSU wattage (e.g. 650): ", "Wattage", 1, 1000, &newComponent.specs[0]);
                inputEnumOption(efficiencyRatingOptions, efficiencyRatingOptionsCount, "⚡ Select efficiency rating:", &newComponent.specs[1]);
                inputEnumOption(psuModularityOptions, psuModularityOptionsCount, "📦 Select modularity:", &newComponent.specs[2]);
                inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &newComponent.specs[3]);
                components[componentCount++] = newComponent;
                if (finishAdd("✅ PSU added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case STORAGE:
                inputCommonFields(&newComponent, "SSD");
                inputEnumOption(interfaceOptions, interfaceOptionsCount, "🔌 Select storage interface:", &newComponent.specs[0]);
                inputIntGeneric("📦 Enter capacity (GB): ", "capacity", 1, 20000, &newComponent.specs[1]);
                inputIntGeneric("⚡ Enter read speed in MB/s (e.g. 3500): ", "Read Speed", 1, 10000, &newComponent.specs[2]);
                inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &newComponent.specs[3]);
                components[componentCount++] = newComponent;
                if (finishAdd("✅ Storage added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case COOLER:
                inputCommonFields(&newComponent, "COL");
                inputEnumOption(socketTypeOptions, socketTypeOptionsCount, "🔌 Select supported socket:", &newComponent.specs[0]);
                inputIntGeneric("⚡ Enter supported TDP in watts (e.g. 120): ", "Supported TDP", 1, 300, &newComponent.specs[1]);
                inputIntGeneric("📏 Enter cooler height in mm (e.g. 120): ", "Height", 1, 200, &newComponent.specs[2]);
                newComponent.specs[3] = askYesNo("🌈 Does the Cooler have RGB lighting? (Y/N):");
                components[componentCount++] = newComponent;
                if (finishAdd("✅ Cooler added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            case CASE_PC:
                inputCommonFields(&newComponent, "CAS");
                inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &newComponent.specs[0]);
                inputIntGeneric("📏 Enter maximum GPU length in mm (e.g. 300): ", "Max GPU Length", 1, 500, &newComponent.specs[1]);
                inputIntGeneric("📏 Enter maximum cooler height in mm (e.g. 120): ", "Max Cooler Height", 1, 200, &newComponent.specs[2]);
                inputIntGeneric("💾 Enter number of fan slots: ", "Fan Slots", 1, 10, &newComponent.specs[3]);
                components[componentCount++] = newComponent;
                if (finishAdd("✅ PC Case added to inventory.\n")) goto ADD_COMPONENT_MENU;
                return;
            default:
                printf("Invalid component type!\n");
                break;
        }
}

void editComponent(void) {
    if (componentCount == 0) {
        printf("No components in inventory to edit.\n");
        return;
    }
    char temp[MAX_ID];
    int choice;

    MENU_EDIT:
    system("cls");
    printf("╔════════════════════════════════════════════╗\n");
    printf("║           📝   EDIT COMPONENT              ║\n");
    printf("╠════════════════════════════════════════════╣\n");
    
    while(1) {
        inputCommonID(temp, MAX_ID);
    int index = findComponentByID(temp, componentCount);
    if (index == -1) {
        printf("No component found with ID %s.\n", temp);
        continue;
    }
    Component *currentComponent = &components[index];
    const char *typeName = "UNKNOWN";
    if (currentComponent->type >= 0 && currentComponent->type < componentTypeOptionsCount) {
        typeName = componentTypeOptions[currentComponent->type].name;
    }
    while (1) {
        system("cls");
        printf("╔════════════════════════════════════════════════════════════╗\n");
        printf("║                ✏️  EDIT COMPONENT DETAILS                  ║\n");
        printf("╠════════════════════════════════════════════════════════════╣\n");
        printf("║  1. 📝 Name                 : %-28s ║\n", currentComponent->name);
        printf("║  2. 💰 Price                : %lld %-20s ║\n", currentComponent->price, "VND");
        printf("║  3. 📦 Stock                : %-28d ║\n", currentComponent->stock);

        switch(currentComponent->type) {
            case CPU:
                printf("║  4. 🔌 Socket               : %-28s ║\n", getEnumOptionName(socketTypeOptions, socketTypeOptionsCount, currentComponent->specs[0]));
                printf("║  5. ⚡ TDP                  : %d %-25s ║\n", currentComponent->specs[1], "W");
                printf("║  6. 🧠 RAM Generation       : %-28s ║\n", getEnumOptionName(ramTypeOptions, ramTypeOptionsCount, currentComponent->specs[2]));
                printf("║  7. 🎮 Integrated GPU       : %-28s ║\n", currentComponent->specs[3] ? "Yes" : "No");
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);

                do {
                    printf("👉 Enter the number of the field you want to edit (0 to return): ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputEnumOption(socketTypeOptions, socketTypeOptionsCount, "🔌 Select CPU socket type:", &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputIntGeneric("⚡ Enter CPU TDP in watts (e.g. 65): ", "TDP", 1, 300, &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputEnumOption(ramTypeOptions, ramTypeOptionsCount, "🧠 Select RAM generation:", &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        currentComponent->specs[3] = askYesNo("🎮 Does the CPU have integrated graphics? (Y/N): ");
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case MAINBOARD:
                printf("║  4. 🔌 Socket               : %-28s ║\n", getEnumOptionName(socketTypeOptions, socketTypeOptionsCount, currentComponent->specs[0]));
                printf("║  5. 🧠 RAM Generation       : %-28s ║\n", getEnumOptionName(ramTypeOptions, ramTypeOptionsCount, currentComponent->specs[1]));
                printf("║  6. 💾 RAM Slots            : %d %-25s ║\n", currentComponent->specs[2], "slots");
                printf("║  7. 🔌 PCIe Gen             : %-28s ║\n", getEnumOptionName(pcieGenerationOptions, pcieGenerationOptionsCount, currentComponent->specs[3]));
                printf("║  8. 📦 Form Factor          : %-28s ║\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, currentComponent->specs[4]));
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);

                do {
                    printf("👉 Enter the number of the field you want to edit (0 to return): ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 8));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputEnumOption(socketTypeOptions, socketTypeOptionsCount, "🔌 Select CPU socket type:", &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputEnumOption(ramTypeOptions, ramTypeOptionsCount, "🧠 Select RAM generation:", &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputIntGeneric("💾 Enter number of RAM slots: ", "RAM slots", 1, 8, &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        inputEnumOption(pcieGenerationOptions, pcieGenerationOptionsCount, "🔌 Select PCIe generation:", &currentComponent->specs[3]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 8:
                        inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &currentComponent->specs[4]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case RAM:
                printf("║  4. 🧠 Generation           : %-28s ║\n", getEnumOptionName(ramTypeOptions, ramTypeOptionsCount, currentComponent->specs[0]));
                printf("║  5. 💾 Capacity             : %d %-25s ║\n", currentComponent->specs[1], "GB");
                printf("║  6. ⚡ Speed                : %d %-25s ║\n", currentComponent->specs[2], "MHz");
                printf("║  7. 🔋 Voltage              : %d %-25s ║\n", currentComponent->specs[3], "mV");
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);
                
                do {
                    printf("👉 Enter the number of the field you want to edit (0 to return): ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputEnumOption(ramTypeOptions, ramTypeOptionsCount, "🧠 Select RAM generation:", &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputIntGeneric("💾 Enter capacity (GB): ", "capacity", 1, 20000, &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputIntGeneric("⚡ Enter RAM speed in MHz (e.g. 3200): ", "Speed", 1, 5000, &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        inputIntGeneric("🔋 Enter RAM voltage in milivolts (e.g. 1350): ", "Millivoltage", 500, 2000, &currentComponent->specs[3]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case GPU:
                printf("║  4. ⚡ Power Draw           : %d %-25s ║\n", currentComponent->specs[0], "W");
                printf("║  5. 📏 Length               : %d %-25s ║\n", currentComponent->specs[1], "mm");
                printf("║  6. 💾 VRAM                 : %d %-25s ║\n", currentComponent->specs[2], "GB");
                printf("║  7. 🔌 PCIe Gen             : %-28s ║\n", getEnumOptionName(pcieGenerationOptions, pcieGenerationOptionsCount, currentComponent->specs[3]));
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);

                do {
                    printf("👉 Enter the number [1-7] of the field you want to edit, or [0] to return: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputIntGeneric("⚡ Enter GPU power consumption in watts (e.g. 250): ", "Power", 1, 500, &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputIntGeneric("📏 Enter GPU length in mm (e.g. 267): ", "Length", 1, 500, &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputIntGeneric("💾 Enter VRAM capacity in GB (e.g. 8): ", "VRAM", 1, 100, &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        inputEnumOption(pcieGenerationOptions, pcieGenerationOptionsCount, "🔌 Select PCIe generation:", &currentComponent->specs[3]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case PSU:
                printf("║  4. 🔋 Wattage              : %d %-25s ║\n", currentComponent->specs[0], "W");
                printf("║  5. ⚡ Efficiency           : %-28s ║\n", getEnumOptionName(efficiencyRatingOptions, efficiencyRatingOptionsCount, currentComponent->specs[1]));
                printf("║  6. 📦 Modularity          : %-28s ║\n", getEnumOptionName(psuModularityOptions, psuModularityOptionsCount, currentComponent->specs[2]));
                printf("║  7. 📦 Form Factor          : %-28s ║\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, currentComponent->specs[3]));
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);

                do {
                    printf("👉 Enter the number [1-7] of the field you want to edit, or [0] to return: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputIntGeneric("🔋 Enter PSU wattage (e.g. 650): ", "Wattage", 1, 1000, &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputEnumOption(efficiencyRatingOptions, efficiencyRatingOptionsCount, "⚡ Select efficiency rating:", &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputEnumOption(psuModularityOptions, psuModularityOptionsCount, "📦 Select modularity:", &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &currentComponent->specs[3]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case STORAGE:
                printf("║  5. 🔌 Interface            : %-28s ║\n", getEnumOptionName(interfaceOptions, interfaceOptionsCount, currentComponent->specs[0]));
                printf("║  4. 📦 Capacity             : %d %-25s ║\n", currentComponent->specs[1], "GB");
                printf("║  6. ⚡ Read Speed           : %d %-25s ║\n", currentComponent->specs[2], "MB/s");
                printf("║  7. 📦 Form Factor          : %-28s ║\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, currentComponent->specs[3]));
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);
                
                do {
                    printf("👉 Enter the number [1-7] of the field you want to edit, or [0] to return: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputEnumOption(interfaceOptions, interfaceOptionsCount, "🔌 Select storage interface:", &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputIntGeneric("📦 Enter capacity (GB): ", "capacity", 1, 20000, &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputIntGeneric("⚡ Enter read speed in MB/s (e.g. 3500): ", "Read Speed", 1, 10000, &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &currentComponent->specs[3]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case COOLER:
                printf("║  4. 🔌 Supported Socket     : %-28s ║\n", getEnumOptionName(socketTypeOptions, socketTypeOptionsCount, currentComponent->specs[0]));
                printf("║  5. ⚡ Supported TDP        : %d %-25s ║\n", currentComponent->specs[1], "W");
                printf("║  6. 📏 Cooler Height        : %d %-25s ║\n", currentComponent->specs[2], "mm");
                printf("║  7. 🌈 RGB Lighting Support : %-28s ║\n", currentComponent->specs[3] ? "Yes" : "No");
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);
                
                do {
                    printf("👉 Enter the number [1-7] of the field you want to edit, or [0] to return: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputEnumOption(socketTypeOptions, socketTypeOptionsCount, "🔌 Select supported socket:", &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputIntGeneric("⚡ Enter supported TDP in watts (e.g. 120): ", "Supported TDP", 1, 300, &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputIntGeneric("📏 Enter cooler height in mm (e.g. 120): ", "Height", 1, 200, &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        currentComponent->specs[3] = askYesNo("🌈 Does the Cooler have RGB lighting? (Y/N):");
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }
                break;
            case CASE_PC:
                printf("║  4. 📦 Form Factor          : %-28s ║\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, currentComponent->specs[0]));
                printf("║  5. 📏 Max GPU Length       : %d %-25s ║\n", currentComponent->specs[1], "mm");
                printf("║  6. 📏 Max Cooler Height    : %d %-25s ║\n", currentComponent->specs[2], "mm");
                printf("║  7. 💾 Fan Slots            : %d %-25s ║\n", currentComponent->specs[3], "slots");
                printf("║  0. 🔙 Return to Main Menu                                 ║\n");
                printf("╚════════════════════════════════════════════════════════════╝\n");
                printf("✅ Found component: %s (%s)\n", currentComponent->id, typeName);

                do {
                    printf("👉 Enter the number [1-7] of the field you want to edit, or [0] to return: ");
                    fgets(temp, sizeof(temp), stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                    normalizeSpaces(temp);
                    if (!stringToInt(temp, &choice)) {
                        choice = -1; // Invalid choice
                        continue;
                    }
                } while (!checkInputForIntRange(choice, "field number", 0, 7));

                switch (choice) {
                    case 0:
                        if (askYesNo("💾 Do you want to edit another component? (Y/N): ")) {
                            goto MENU_EDIT;
                        }
                        return;
                    case 1:
                        inputName(currentComponent->name, MAX_NAME);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 2:
                        inputLongLongGeneric("💰 Enter price (in VND): ", "price", 0, 10000000000LL, &currentComponent->price);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 3:
                        inputIntGeneric("📦 Enter stock quantity: ", "stock quantity", 0, 1000000, &currentComponent->stock);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 4:
                        inputEnumOption(formFactorOptions, formFactorOptionsCount, "📦 Select form factor:", &currentComponent->specs[0]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 5:
                        inputIntGeneric("📏 Enter maximum GPU length in mm (e.g. 300): ", "Max GPU Length", 1, 500, &currentComponent->specs[1]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 6:
                        inputIntGeneric("📏 Enter maximum cooler height in mm (e.g. 120): ", "Max Cooler Height", 1, 200, &currentComponent->specs[2]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    case 7:
                        inputIntGeneric("💾 Enter number of fan slots: ", "Fan Slots", 1, 10, &currentComponent->specs[3]);
                        saveComponentData("  ✅ Component updated successfully!\n");
                        break;
                    default:
                        printf("  ❌  Invalid choice! Please select a valid field number.\n");
                        break;
                }                
                break;
            default:
                break;
            }
        }
    }
    
}

void displayAllComponents(void) {
    char temp[MAX_ID];
    if (componentCount == 0) {
        printf("No components in inventory.\n");
        return;
    }
    DISPLAY_MENU:
    while(1) {
        system("cls");
        printf("====================================================================================\n");
        printf("%-8s %-25s %-12s %-10s %-10s\n",
            "ID", "Name", "Type", "Price", "Stock");
        printf("====================================================================================\n");

        for(int i = 0; i < componentCount; i++) {
            const char *typeName = "UNKNOWN";
            if (components[i].type >= 0 && components[i].type < componentTypeOptionsCount) {
                typeName = componentTypeOptions[components[i].type].name;
            }
            printf("%-8s %-25s %-12s %-10lld %-10d\n",
                components[i].id,
                components[i].name,
                typeName,
                components[i].price,
                components[i].stock);
        }
        printf("====================================================================================\n");

        if (!askYesNo("➕ Do you want to see more details about a component? (Y/N): ")) {
            printf("👋 Returning to main menu...\n");
            return;
        }
        
        while(1) {
            inputCommonID(temp, MAX_ID);
            int index = findComponentByID(temp, componentCount);
            if (index == -1) {
                printf("  ❌  No component found with ID %s.\n", temp);
                continue;
            }
        
            Component *c = &components[index];

            system("cls");
            printf("\n╔════════════════════════════════════════════╗\n");
            printf("║         📋 COMPONENT DETAILS               ║\n");
            printf("╚════════════════════════════════════════════╝\n\n");
            
            printf("📌 Basic Information:\n");
            printf("   🏷️ ID:    %s\n", c->id);
            printf("   📝 Name:  %s\n", c->name);
            printf("   💰 Price: %lld VND\n", c->price);
            printf("   📦 Stock: %d units\n\n", c->stock);
            printf("⚙️  Specifications:\n");

            switch(c->type) {
                case CPU:
                    printf("   🔌 Socket:           %s\n", getEnumOptionName(socketTypeOptions, socketTypeOptionsCount, c->specs[0]));
                    printf("   ⚡ TDP:              %d W\n", c->specs[1]);
                    printf("   🧠 RAM Generation:   %s\n", getEnumOptionName(ramTypeOptions, ramTypeOptionsCount, c->specs[2]));
                    printf("   🎮 Integrated GPU:   %s\n", c->specs[3] ? "Yes" : "No");
                    break;
                case MAINBOARD:
                    printf("   🔌 Socket:           %s\n", getEnumOptionName(socketTypeOptions, socketTypeOptionsCount, c->specs[0]));
                    printf("   🧠 RAM Generation:   %s\n", getEnumOptionName(ramTypeOptions, ramTypeOptionsCount, c->specs[1]));
                    printf("   💾 RAM Slots:        %d\n", c->specs[2]);
                    printf("   🔌 PCIe Gen:         %s\n", getEnumOptionName(pcieGenerationOptions, pcieGenerationOptionsCount, c->specs[3]));
                    printf("   📦 Form Factor:      %s\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, c->specs[4]));
                    break;
                case RAM:
                    printf("   🧠 Generation:       %s\n", getEnumOptionName(ramTypeOptions, ramTypeOptionsCount, c->specs[0]));
                    printf("   💾 Capacity:         %d GB\n", c->specs[1]);
                    printf("   ⚡ Speed:            %d MHz\n", c->specs[2]);
                    printf("   🔋 Voltage:          %d mV\n", c->specs[3]);
                    break;
                case GPU:
                    printf("   ⚡ Power Draw:        %d W\n", c->specs[0]);
                    printf("   📏 Length:           %d mm\n", c->specs[1]);
                    printf("   💾 VRAM:             %d GB\n", c->specs[2]);
                    printf("   🔌 PCIe Gen:         %s\n", getEnumOptionName(pcieGenerationOptions, pcieGenerationOptionsCount, c->specs[3]));
                    break;
                case PSU:
                    printf("   🔋 Wattage:          %d W\n", c->specs[0]);
                    printf("   ⚡ Efficiency:       %s\n", getEnumOptionName(efficiencyRatingOptions, efficiencyRatingOptionsCount, c->specs[1]));
                    printf("   📦 Modularity:      %s\n", getEnumOptionName(psuModularityOptions, psuModularityOptionsCount, c->specs[2]));
                    printf("   📦 Form Factor:      %s\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, c->specs[3]));
                    break;
                case STORAGE:
                    printf("   🔌 Interface:        %s\n", getEnumOptionName(interfaceOptions, interfaceOptionsCount, c->specs[0]));
                    printf("   💾 Capacity:         %d GB\n", c->specs[1]);
                    printf("   ⚡ Read Speed:        %d MB/s\n", c->specs[2]);
                    printf("   📦 Form Factor:      %s\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, c->specs[3]));
                    break;
                case COOLER:
                    printf("   🔌 Socket:           %s\n", getEnumOptionName(socketTypeOptions, socketTypeOptionsCount, c->specs[0]));
                    printf("   ⚡ Max TDP:           %d W\n", c->specs[1]);
                    printf("   📏 Height:           %d mm\n", c->specs[2]);
                    printf("   🌈 RGB Lighting Support:   %s\n", c->specs[3] ? "Yes" : "No");
                    break;
                case CASE_PC:
                    printf("   📦 Form Factor:      %s\n", getEnumOptionName(formFactorOptions, formFactorOptionsCount, c->specs[0]));
                    printf("   📏 Max GPU Length:   %d mm\n", c->specs[1]);
                    printf("   📏 Max Cooler Height:%d mm\n", c->specs[2]);
                    printf("   🌀 Fan Slots:        %d\n", c->specs[3]);
                    break;
                default:
                    printf("   ⚠️  Unknown component type\n");
                    break;
            }
            system("pause");
            goto DISPLAY_MENU;
        }
    }
}