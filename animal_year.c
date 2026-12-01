#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct {
    int year;
    int month;
    int day;
} LosarDate;

// Lookup table for Losar (meaning new year) dates
const LosarDate LOSAR_TABLE[] = {
    {2020, 2, 24},
    {2021, 2, 12},
    {2022, 3,  3},
    {2023, 2, 21},
    {2024, 2, 10},
    {2025, 2, 28},
    {2026, 2, 18},
    {2027, 2,  7},
    {2028, 2, 26},
    {2029, 2, 14},
    {2030, 3,  4}
};

const int TABLE_SIZE = sizeof(LOSAR_TABLE) / sizeof(LOSAR_TABLE[0]);

// This checks if the given year is a gregorian leap year
// returns 1 if leap year and 0 if not leap year
int is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Returns 1 if the text is only digits (1 to 9 of them), 0 otherwise
// so abc, 20x6, -5 and "" are rejected
int is_number(const char *text) {
    if (text[0] == '\0' || strlen(text) > 9) {
        return 0;                       // empty or too long
    }
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;                   // found something that is not a digit
        }
    }
    return 1;
}

// This ensures that the user enters the correct date
int is_valid_date(int year, int month, int day) {
    if (month < 1 || month > 12 || day < 1) {
        return 0;
    }

    int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (is_leap_year(year)) {
        days_in_month[2] = 29;
    }

    return day <= days_in_month[month];
}

// If the gregorian date falls before the losar of that year, it subtracts the year by 1
int get_bhutanese_year(int year, int month, int day) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (LOSAR_TABLE[i].year == year) {
            if (month < LOSAR_TABLE[i].month ||
               (month == LOSAR_TABLE[i].month && day < LOSAR_TABLE[i].day)) {
                return year - 1;
            }
            return year;
        }
    }

    // For years outside the lookup table set losar date to Feb 15 and return the year
    if (month < 2 || (month == 2 && day < 15)) {
        return year - 1;
    }
    return year;
}

// Calculates element, gender, and animal and stores it in output
void get_year_name(int current_year, char *output, size_t size) {
    const char *elements[] = {"Wood", "Fire", "Earth", "Iron", "Water"};
    const char *genders[]  = {"Male", "Female"};
    const char *animals[]  = {
        "Mouse", "Ox", "Tiger", "Hare", "Dragon", "Snake",
        "Horse", "Sheep", "Monkey", "Bird", "Dog", "Pig"
    };

    // We will use 1984 as the reference year which was Wood-Male-Mouse year
    int diff = current_year - 1984;
    // This ensures that years before 1984 are shifted to positive range
    int cycle_index = ((diff % 60) + 60) % 60;

    int elem_index = (cycle_index / 2) % 5; // Each element lasts 2 years
    int gen_index  = cycle_index % 2;       // even means male and odd means female
    int ani_index  = cycle_index % 12;      // Cycles through the 12 animals

    snprintf(output, size, "%s %s %s %s", elements[elem_index], genders[gen_index], animals[ani_index], "Year");
}

// Prints the final Element-Gender-Animal Year string
void print_year_name(int current_year) {
    char result[64];
    get_year_name(current_year, result, sizeof(result));
    printf("%s\n", result);
}

// Runs 9 unit tests
void run_tests() {
    char result[64];

    // 1: The reference year 1984 should give Wood Male Mouse Year
    get_year_name(get_bhutanese_year(1984, 5, 1), result, sizeof(result));
    assert(strcmp(result, "Wood Male Mouse Year") == 0);

    // 2: Testing if the 60 year cycles match (2044 should match 1984)
    get_year_name(get_bhutanese_year(2044, 6, 10), result, sizeof(result));
    assert(strcmp(result, "Wood Male Mouse Year") == 0);

    // 3: One day before 2026 losar (Feb 17) should still return 2025 year name
    get_year_name(get_bhutanese_year(2026, 2, 17), result, sizeof(result));
    assert(strcmp(result, "Wood Female Snake Year") == 0);

    // 4: The exact day of 2026 losar which was Feb 18 should return 2026 year name
    get_year_name(get_bhutanese_year(2026, 2, 18), result, sizeof(result));
    assert(strcmp(result, "Fire Male Horse Year") == 0);

    // 5: If user enter 1983, which is before 1984 it should wrap around to Water Female Pig Year
    get_year_name(get_bhutanese_year(1983, 6, 15), result, sizeof(result));
    assert(strcmp(result, "Water Female Pig Year") == 0);

    // 6: years outside lookup table (e.g. 2035 Jan 10) uses Feb 15 as approximate losar date
    get_year_name(get_bhutanese_year(2035, 1, 10), result, sizeof(result));
    assert(strcmp(result, "Wood Male Tiger Year") == 0);

    // 7: Leap year check (Feb 29 exists in 2024 but does not exist in 2026)
    assert(is_valid_date(2024, 2, 29) == 1);
    assert(is_valid_date(2026, 2, 29) == 0);

    // 8: Invalid calendar dates (Feb 30 and April 31) are rejected
    assert(is_valid_date(2026, 2, 30) == 0);
    assert(is_valid_date(2026, 4, 31) == 0);

    // 9: is_number accepts digits only
    assert(is_number("2026") == 1);
    assert(is_number("abc") == 0);
    assert(is_number("20x6") == 0);
    assert(is_number("") == 0);

    printf("All 9 C unit tests passed!\n");
}

int main(int argc, char *argv[]) {
    // Runs internal unit tests if --test flag is given
    if (argc == 2 && strcmp(argv[1], "--test") == 0) {
        run_tests();
        return 0;
    }

    // ensures that the correct number of arguments are entered
    if (argc != 2 && argc != 4) {
        fprintf(stderr, "Usage: %s <year> [<month> <day>] | --test\n", argv[0]);
        return 1;
    }

    if (!is_number(argv[1]) || atoi(argv[1]) < 1) {
        fprintf(stderr, "Error: Year must be a positive whole number.\n");
        return 1;
    }
    int year = atoi(argv[1]);
    int current_year = year;

    if (argc == 4) {
        if (!is_number(argv[2]) || !is_number(argv[3])) {
            fprintf(stderr, "Error: Month and day must be whole numbers.\n");
            return 1;
        }

        int month = atoi(argv[2]);
        int day = atoi(argv[3]);

        if (!is_valid_date(year, month, day)) {
            fprintf(stderr, "Error: Invalid calendar date.\n");
            return 1;
        }
        current_year = get_bhutanese_year(year, month, day);
    }

    print_year_name(current_year);
    return 0;
}