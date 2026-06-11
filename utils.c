#include "utils.h"
#include "struct.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>


int stringToInt(const char *str, int *out) {
	char *end;
	errno = 0;
	long val = strtol(str, &end, 10);

	if (end == str || *end != '\0') return 0;
	if (errno == ERANGE || val > INT_MAX || val < INT_MIN) return 0;

	*out = (int)val;
	return 1;
}

// Convert string to long long with validation
int stringToLongLong(const char *str, long long *out) {
    char *end;
    errno = 0;
    long long val = strtoll(str, &end, 10);
    if (end == str || *end != '\0') return 0;
    if (errno == ERANGE || val > LLONG_MAX || val < LLONG_MIN) return 0;
    *out = val;
    return 1;
}

int checkInputForOptions(int choice, int n, const char *s1, const char *s2) {
	if (!(choice >= 0 && choice <= n)) {
		printf("%s", s1);
		return 0;
	}
	printf("%s", s2);
	return 1;
}

// Validate integer range (e.g., choice, quantity, low stock threshold) - Hung Hien
int checkInputForIntRange(int value, const char *label, int min, int max) {
    if (value < min || value > max) {
        printf("  ❌  Invalid %s! Please enter a value between %d and %d!\n", label, min, max);
        return 0;
    }
    return 1;
}

// Validate long long range (e.g., prices) - Hung Hien
int checkInputForLongLongRange(long long value, const char *label, long long min, long long max) {
    if (value < min || value > max) {
        printf("  ❌  Invalid %s! Please enter a value between %lld and %lld!\n", label, min, max);
        return 0;
    }
    return 1;
}

// Validate yes/no input - Hung Hien
int checkInputForYesNo(const char *str) {
    if (strlen(str) != 1) {
        printf("❌ Please enter only Y or N.\n");
        return 0;
    }
    if (str[0] != 'Y' && str[0] != 'N') {
        printf("❌ Invalid choice! Please enter Y or N.\n");
        return 0;
    }
    return 1;
}

// Validate ID format: 'ID' followed by 6 digits
int checkInputForID(const char id[], const char *label) {
    if (strlen(id) != 6) {
        printf(" ❌  Invalid ID! Must be exactly 6 characters (e.g. %s001)\n", label);
        return 0;
    }
    if (strncmp(id, label, strlen(label)) != 0) {
        printf("  ❌  Invalid format! ID must be '%s' followed by 3 digits (e.g., %s001).\n", label, label);
        return 0;
    }
    for (int i = strlen(label); i < 6; i++) {
        if (!isdigit((unsigned char)id[i])) {
            printf("  ❌  Invalid format! ID must be '%s' followed by 3 digits (e.g., %s001).\n", label, label);
            return 0;
        }
    }
    return 1;
}

// Validate product/category name: only allow alphanumeric, space, and specific special characters - Hung Hien
int checkInputForName(const char name[], const char *label) {
    const char *validChars = "%()-.&";
    if (strlen(name) == 0) {
        printf("  ❌  %s cannot be empty!\n", label);
        return 0;
    }
    for (int i = 0; name[i]; i++) {
        if (!isalnum((unsigned char)name[i]) && !isspace((unsigned char)name[i]) && strchr(validChars, name[i]) == NULL) {
            printf("  ❌  Error: Character '%c' is not allowed!\n", name[i]);
            printf("Allowed characters: Alphanumeric, Space, and ( ) %% - . & \n");
            return 0;
        }
    }
    return 1;
}

// Validate common ID format: 'ID' followed by 3 digits
int checkInputForCommonID(const char id[]) {
    if (strlen(id) != 6) {
        printf(" ❌  Invalid ID! Must be exactly 6 characters (e.g. CPU001, GPU001, RAM001)\n");
        return 0;
    }
    if (strncmp(id, "CPU", 3) != 0 && 
        strncmp(id, "GPU", 3) != 0 && 
        strncmp(id, "RAM", 3) != 0 && 
        strncmp(id, "PSU", 3) != 0 &&
        strncmp(id, "MBD", 3) != 0 &&
        strncmp(id, "SSD", 3) != 0 &&
        strncmp(id, "COL", 3) != 0 &&
        strncmp(id, "CAS", 3) != 0
    ){
        printf("  ❌  Invalid format! ID must be one of 'CPU', 'GPU', 'RAM', 'PSU', 'MBD', 'SSD', 'COL', or 'CAS' followed by 3 digits (e.g., CPU001).\n");
        return 0;
    }
    for (int i = 3; i < 6; i++) {
        if (!isdigit((unsigned char)id[i])) {
            printf("  ❌  Invalid format! ID must be one of 'CPU', 'GPU', 'RAM', 'PSU', 'MBD', 'SSD', 'COL', or 'CAS' followed by 3 digits (e.g., CPU001).\n");
            return 0;
        }
    }
    return 1;
}

// Convert string to uppercase in-place - Hung Hien
void toUpperCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Convert string to lowercase in-place - Hung Hien
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Capitalize the first letter of each word in a string - Hung Hien
void capitalizeWords(char str[]) {
    int capitalize = 1;
    for (int i = 0; str[i]; i++) {
        if (capitalize && isalpha((unsigned char)str[i])) {
            str[i] = toupper((unsigned char)str[i]);
            capitalize = 0;
        } else if (str[i] == ' ') {
            capitalize = 1;
        }
    }
}

// Remove leading, trailing, and duplicate spaces from a string - Hung Hien
void normalizeSpaces(char str[]) {
    int i = 0, j = 0;
    int space = 0;
    while (isspace((unsigned char)str[i])) i++;
    for (; str[i]; i++) {
        if (isspace((unsigned char)str[i])) {
            if (!space) {
                str[j++] = ' ';
                space = 1;
            }
        } else {
            str[j++] = str[i];
            space = 0;
        }
    }
    if (j > 0 && str[j - 1] == ' ') j--;
    str[j] = '\0';
}

// Beautify product name: normalize spaces, lowercase, capitalize words - Hung Hien
void beautifyName(char name[]) {
    normalizeSpaces(name);
    toLowerCase(name);
    capitalizeWords(name);
}

// Ask user a yes/no question and return 1 for yes, 0 for no - Hung Hien
int askYesNo(const char *message) {
    char temp[20];
    while (1) {
        printf("%s", message);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        normalizeSpaces(temp);
        toUpperCase(temp);
        if (!checkInputForYesNo(temp))
            continue;
        return temp[0] == 'Y';
    }
}