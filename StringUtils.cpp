#include "StringUtils.h"

int StringUtils::stringLength(const char* str) {
    int length = 0;
    while (str != nullptr && str[length] != '\0') {
        length++;
    }
    return length;
}

void StringUtils::stringCopy(char* dest, const char* src) {
    if (dest == nullptr || src == nullptr) return;
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int StringUtils::stringCompare(const char* str1, const char* str2) {
    if (str1 == nullptr && str2 == nullptr) return 0;
    if (str1 == nullptr) return -1;
    if (str2 == nullptr) return 1;

    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] < str2[i]) return -1;
        if (str1[i] > str2[i]) return 1;
        i++;
    }
    if (str1[i] == '\0' && str2[i] == '\0') return 0;
    if (str1[i] == '\0') return -1;
    return 1;
}

char StringUtils::toLowerCase(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

int StringUtils::stringCompareIgnoreCase(const char* str1, const char* str2) {
    if (str1 == nullptr && str2 == nullptr) return 0;
    if (str1 == nullptr) return -1;
    if (str2 == nullptr) return 1;

    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        char c1 = toLowerCase(str1[i]);
        char c2 = toLowerCase(str2[i]);
        if (c1 < c2) return -1;
        if (c1 > c2) return 1;
        i++;
    }
    if (str1[i] == '\0' && str2[i] == '\0') return 0;
    if (str1[i] == '\0') return -1;
    return 1;
}

void StringUtils::stringConcat(char* dest, const char* src) {
    if (dest == nullptr || src == nullptr) return;
    int i = stringLength(dest);
    int j = 0;
    while (src[j] != '\0') {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

int StringUtils::stringToInt(const char* str) {
    if (str == nullptr) return 0;
    int result = 0;
    int sign = 1;
    int i = 0;
    if (str[0] == '-') {
        sign = -1;
        i++;
    }
    while (str[i] != '\0') {
        if (str[i] >= '0' && str[i] <= '9') {
            result = result * 10 + (str[i] - '0');
        } else {
            break; // Stop at first non-digit
        }
        i++;
    }
    return result * sign;
}

float StringUtils::stringToFloat(const char* str) {
    if (str == nullptr) return 0.0f;
    float result = 0.0f;
    float fraction = 1.0f;
    int sign = 1;
    int i = 0;
    bool decimalPoint = false;

    if (str[0] == '-') {
        sign = -1;
        i++;
    }

    while (str[i] != '\0') {
        if (str[i] == '.') {
            decimalPoint = true;
        } else if (str[i] >= '0' && str[i] <= '9') {
            if (!decimalPoint) {
                result = result * 10.0f + (str[i] - '0');
            } else {
                fraction /= 10.0f;
                result += (str[i] - '0') * fraction;
            }
        } else {
            break;
        }
        i++;
    }
    return result * sign;
}

void StringUtils::intToString(int val, char* dest) {
    if (dest == nullptr) return;
    if (val == 0) {
        dest[0] = '0';
        dest[1] = '\0';
        return;
    }

    bool isNegative = false;
    if (val < 0) {
        isNegative = true;
        val = -val;
    }

    char temp[20];
    int i = 0;
    while (val > 0) {
        temp[i] = (val % 10) + '0';
        val /= 10;
        i++;
    }
    if (isNegative) {
        temp[i] = '-';
        i++;
    }

    int j = 0;
    while (i > 0) {
        i--;
        dest[j] = temp[i];
        j++;
    }
    dest[j] = '\0';
}

void StringUtils::floatToString(float val, char* dest) {
    if (dest == nullptr) return;
    int intPart = (int)val;
    float fracPart = val - (float)intPart;
    if (fracPart < 0) fracPart = -fracPart;

    intToString(intPart, dest);
    int len = stringLength(dest);
    dest[len] = '.';
    len++;

    // Print 2 decimal places
    int fracInt = (int)(fracPart * 100.0f + 0.5f);
    char fracStr[10];
    intToString(fracInt, fracStr);
    
    if (fracInt < 10 && fracInt > 0) {
        dest[len] = '0';
        len++;
    } else if (fracInt == 0) {
        dest[len] = '0';
        len++;
        dest[len] = '0';
        len++;
        dest[len] = '\0';
        return;
    }

    stringConcat(dest, fracStr);
}

char* StringUtils::stringTokenize(char* str, const char delimiter, char** context) {
    if (str != nullptr) {
        *context = str;
    }
    
    if (*context == nullptr || **context == '\0') {
        return nullptr;
    }

    char* start = *context;
    char* end = start;

    while (*end != '\0' && *end != delimiter) {
        end++;
    }

    if (*end == '\0') {
        *context = end;
    } else {
        *end = '\0';
        *context = end + 1;
    }

    return start;
}
