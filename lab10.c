#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

// ------------------------------------------------------------
// Task A: Debug recursive palindrome checker
// ------------------------------------------------------------
// Returns true if str[left..right] is a palindrome, ignoring case.
bool is_palindrome_recursive(const char *str, int left, int right) {
    if (left >= right)
        return true;

    // Convert both characters to lowercase for case‑insensitive comparison
    char c1 = tolower(str[left]);
    char c2 = tolower(str[right]);

    if (c1 != c2)
        return false;

    return is_palindrome_recursive(str, left + 1, right - 1);
}

// ------------------------------------------------------------
// Task B: Recursive in‑place string reversal
// ------------------------------------------------------------
void reverse_string_recursive(char *str, int left, int right) {
    if (left >= right) {
        return;
    }

    char temp = str[left];
    str[left] = str[right];
    str[right] = temp;

    reverse_string_recursive(str, left + 1, right - 1);
}

// ------------------------------------------------------------
// Task C: Function pointers for string array processing
// ------------------------------------------------------------
void apply_to_strings(char *arr[], int n, void (*transform)(char *)) {
    for (int i = 0; i < n; i++) {
        transform(arr[i]);
    }
}

void remove_spaces(char *str) {
    int i = 0;
    int j = 0;

    while (str[i] != '\0') {
        if (str[i] != ' ') {
            str[j] = str[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

// ------------------------------------------------------------
// Provided: main() and helper to print string array
// ------------------------------------------------------------
void print_string_array(char *arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("  [%d] \"%s\"\n", i, arr[i]);
}

int main() {
    // --------------------------------------------------------
    // Task A tests
    // --------------------------------------------------------
    printf("--- Testing Palindrome Checker ---\n");
    const char *test_strs[] = {"racecar", "hello", "abca", "", "a"};
    for (int i = 0; i < 5; i++) {
        int len = strlen(test_strs[i]);
        bool result = is_palindrome_recursive(test_strs[i], 0, len - 1);
        printf("%s -> %s (expected %s)\n",
               test_strs[i],
               result ? "true" : "false",
               (i == 0 || i == 3 || i == 4) ? "true" : "false");
    }

    // --------------------------------------------------------
    // Task B tests
    // --------------------------------------------------------
    printf("\n--- Testing Recursive Reverse ---\n");
    char str1[] = "hello";
    char str2[] = "recursion";
    char str3[] = "a";
    char str4[] = "";

    reverse_string_recursive(str1, 0, strlen(str1) - 1);
    reverse_string_recursive(str2, 0, strlen(str2) - 1);
    reverse_string_recursive(str3, 0, strlen(str3) - 1);
    reverse_string_recursive(str4, 0, strlen(str4) - 1);

    printf("Original: \"hello\"      -> Reversed: \"%s\"\n", str1);
    printf("Original: \"recursion\"  -> Reversed: \"%s\"\n", str2);
    printf("Original: \"a\"          -> Reversed: \"%s\"\n", str3);
    printf("Original: \"\"           -> Reversed: \"%s\"\n", str4);

    // --------------------------------------------------------
    // Task C tests
    // --------------------------------------------------------
    printf("\n--- Testing Function Pointers ---\n");


    char str5[] = "Hello World";
    char str6[] = "C Programming";
    char str7[] = "Lab 14";
    char *words[] = {str5, str6, str7};
    int n = 3;

    printf("Original array:\n");
    print_string_array(words, n);


    apply_to_strings(words, n, remove_spaces);
    printf("\nAfter remove_spaces (on a fresh copy):\n");
    print_string_array(words, n);

    return 0;
}