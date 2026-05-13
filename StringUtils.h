#ifndef STRING_UTILS_H
#define STRING_UTILS_H

class StringUtils {
public:
    static int stringLength(const char* str);
    static void stringCopy(char* dest, const char* src);
    static int stringCompare(const char* str1, const char* str2);
    static int stringCompareIgnoreCase(const char* str1, const char* str2);
    static char toLowerCase(char c);
    static void stringConcat(char* dest, const char* src);
    static int stringToInt(const char* str);
    static float stringToFloat(const char* str);
    static void intToString(int val, char* dest);
    static void floatToString(float val, char* dest);
    // Custom strtok equivalent. Modifies str, keeps internal state if str == nullptr.
    // However, keeping internal state in static is not thread-safe and can be tricky.
    // Better to pass a char** context pointer.
    static char* stringTokenize(char* str, const char delimiter, char** context);
};

#endif
