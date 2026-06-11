#include <windows.h>
#include "utils.h"
#include "fileio.h"
#include "inventory.h"
#include "struct.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

Component components[MAX_COMPONENTS] = {0};
int componentCount = 0;

BuildHistory buildHistory = {0};
InvoiceHistory invoiceHistory = {0};

int main() {

	SetConsoleOutputCP(65001);

	componentCount = countComponentsInFile();
	loadComponentsData();

	loadBuildHistory(
		&buildHistory,
		"build.dat"
	);

	loadInvoices(
		&invoiceHistory,
		"invoices.dat"
	);

	char temp[10];
	int choice;
	do {
		system("cls"); 
		printf("╔═════════════════════════════════════════════════════╗\n");
		printf("║ 🧩 PC COMPONENTS SALES & COMPATIBILITY VALIDATION   ║\n");
		printf("╠═════════════════════════════════════════════════════╣\n");
		printf("║    1. 📦 Inventory Subsystem                        ║\n");
		printf("║    2. 🛠️ Build Subsystem                            ║\n");
		printf("║    3. 💰 Sales Subsystem                            ║\n");
		printf("║    0. 🚪 Exit                                       ║\n");
		printf("╚═════════════════════════════════════════════════════╝\n");
		do {
			printf("👉 Choose your options (0-3): ");
			fgets(temp, sizeof(temp), stdin);
			temp[strcspn(temp, "\n")] = '\0';
			normalizeSpaces(temp);
			if (!stringToInt(temp, &choice)) {
				choice = -1;
				continue;
			}
		} while (!checkInputForOptions(choice, 3, "  ❌  Invalid Number. The number requires in (0-3)\n", "  ✅   Valid Number"));

		switch (choice) {
			case 1: {
				char temp1[10];
				int choice1;
				do {
					system("cls");
					printf("╔════════════════════════════════════════════╗\n");
					printf("║          📦 INVENTORY SUBSYSTEM            ║\n");
					printf("╠════════════════════════════════════════════╣\n");
					printf("║    1. ➕ Add New Component                 ║\n");
					printf("║    2. ✏️ Edit Component                    ║\n");
					printf("║    3. 🗑️ Delete Component                  ║\n");
					printf("║    4. 🔍 Search Component                  ║\n");
					printf("║    5. 📋 Display All Components            ║\n");
					printf("║    0. 🔙 Back                              ║\n");
					printf("╚════════════════════════════════════════════╝\n");

					do {
						printf("👉 Choose your options (0-5): ");
						fgets(temp1, sizeof(temp1), stdin);
						temp1[strcspn(temp1, "\n")] = '\0';
						normalizeSpaces(temp1);
						if (!stringToInt(temp1, &choice1)) {
							choice1 = -1;
							continue;
						}
					} while (!checkInputForOptions(choice1, 5, "  ❌  Invalid Number. The number requires in (0-5)\n", "  ✅  Valid Number\n"));

					switch (choice1) {
						case 1:
							addComponent();
							system("pause");
							break;
						case 2:
							editComponent();
							system("pause");
							break;
						case 3:
							printf("Coming soon...");
							system("pause");
							break;
						case 4:
							printf("Coming soon...");
							break;
						case 5:
							displayAllComponents();
							system("pause");
							break;
						case 0:
							printf("\n🔙 Going back to Main Menu...\n\n");
							break;
						default:
							printf("\n  ❌  Invalid choice! Please try again!\n\n");
							break;
					}
				} while (choice1 != 0);
				break;
			}
			case 2: {
				char temp2[10];
				int choice2;
				do {
					system("cls");
					printf("╔════════════════════════════════════════════╗\n");
					printf("║           🛠️ BUILD SUBSYSTEM               ║\n");
					printf("╠════════════════════════════════════════════╣\n");
					printf("║    1. 🆕 Create a new PC build             ║\n");
					printf("║    2. ➕ Add components to PC              ║\n");
					printf("║    3. ➖ Remove components from PC         ║\n");
					printf("║    4. 📺 Display current PC                ║\n");
					printf("║    5. ✅ Validate current PC               ║\n");
					printf("║    6. 🔍 Find Compatible Components        ║\n");
					printf("║    0. 🔙 Back                              ║\n");
					printf("╚════════════════════════════════════════════╝\n");

					do {
						printf("👉 Choose your options (0-6): ");
						fgets(temp2, sizeof(temp2), stdin);
						temp2[strcspn(temp2, "\n")] = '\0';
						normalizeSpaces(temp2);
						if (!stringToInt(temp2, &choice2)) {
							choice2 = -1;
							continue;
						}
					} while (!checkInputForOptions(choice2, 6, "  ❌  Invalid Number. The number requires in (0-6)\n", "  ✅  Valid Number\n"));

					switch (choice2) {
						case 1:
							printf("Coming soon...");
							system("pause");
							break;
						case 2:
							printf("Coming soon...");
							system("pause");
							break;
						case 3:
							printf("Coming soon...");
							system("pause");
							break;
						case 4:
							printf("Coming soon...");
							system("pause");
							break;
						case 5:
							printf("Coming soon...");
							system("pause");
							break;
						case 6:
							printf("Coming soon...");
							system("pause");
							break;
						case 0:
							printf("\n🔙 Going back to Main Menu...\n\n");
							break;
						default:
							printf("\n  ❌  Invalid choice! Please try again!\n\n");
							break;
					}
				} while (choice2 != 0);
				break;
			}
			case 3: {
				char temp3[10];
				int choice3;
				do {
					system("cls");
					printf("╔════════════════════════════════════════════╗\n");
					printf("║           💰 SALES SUBSYSTEM               ║\n");
					printf("╠════════════════════════════════════════════╣\n");
					printf("║    1. 🧾 Execute Checkout                  ║\n");
					printf("║    2. 📄 Display Invoice                   ║\n");
					printf("║    3. 📤 Export Report to .txt             ║\n");
					printf("║    0. 🔙 Back                              ║\n");
					printf("╚════════════════════════════════════════════╝\n");

					do {
						printf("👉 Choose your options (0-3): ");
						fgets(temp3, sizeof(temp3), stdin);
						temp3[strcspn(temp3, "\n")] = '\0';
						normalizeSpaces(temp3);
						if (!stringToInt(temp3, &choice3)) {
							choice3 = -1;
							continue;
						}
					} while (!checkInputForOptions(choice3, 3, "  ❌  Invalid Number. The number requires in (0-3)\n", "  ✅  Valid Number\n"));
					switch (choice3) {
						case 1:
							printf("Coming soon...");
							system("pause");
							break;
						case 2:
							printf("Coming soon...");
							system("pause");
							break;
						case 3:
							printf("Coming soon...");
							system("pause");
							break;
						case 0:
							printf("\n🔙 Going back to Main Menu...\n\n");
							break;
						default:
							printf("\n  ❌  Invalid choice! Please try again!\n\n");
							break;
					}
				} while (choice3 != 0);
				break;
			}
			case 0:
				printf("\n  👋  Exited Successfully! ✨\n");
				printf("\n  👋  Goodbye! See you next time!\n");
				break;
			default:
				printf("\n  ⚠ Invalid Options!\n");
				break;
		}
	} while (choice != 0);

	return 0;
}