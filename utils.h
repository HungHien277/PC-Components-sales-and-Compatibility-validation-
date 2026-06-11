#ifndef UTILS_H
#define UTILS_H

int stringToInt(const char *str, int *out);
int stringToLongLong(const char *str, long long *out);

int checkInputForOptions(int choice, int n, const char *s1, const char *s2);
int checkInputForIntRange(int value, const char *label, int min, int max);
int checkInputForLongLongRange(long long value, const char *label, long long min, long long max);
int checkInputForYesNo(const char *str);
int checkInputForID(const char *id, const char *label);
int checkInputForName(const char *name, const char *label);
int checkInputForCommonID(const char id[]);

void toUpperCase(char str[]);
void normalizeSpaces(char str[]);
void toLowerCase(char str[]);
void capitalizeWords(char str[]);
void beautifyName(char name[]);

int askYesNo(const char *message);

#endif