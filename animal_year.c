#include <stdio.h>
#include <stdlib.h>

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

// Calculates and prints Element-Gender-Animal (Stage 1)
void print_year_name(int current_year) {
    const char *elements[] = {"Wood", "Fire", "Earth", "Iron", "Water"};
    const char *genders[]  = {"Male", "Female"};
    const char *animals[]  = {
        "Mouse", "Ox", "Tiger", "Hare", "Dragon", "Snake",
        "Horse", "Sheep", "Monkey", "Bird", "Dog", "Pig"
    };

    // We will use 1984 as the reference year which was Wood-Male-Mouse year
    int diff = current_year - 1984;
    int cycle_index = ((diff % 60) + 60) % 60;

    int element_index = (cycle_index / 2) % 5; // Each element lasts 2 years
    int gender_index  = cycle_index % 2;       // 0 = Male (even), 1 = Female (odd)
    int animal_index  = cycle_index % 12;      // Cycles through 12 animals

    printf("%s %s %s %s\n", elements[element_index], genders[gender_index], animals[animal_index], "Year");
}

int main(int argc, char *argv[]) {
    if (argc != 2 && argc != 4) {
        fprintf(stderr, "Usage: %s <year> [<month> <day>]\n", argv[0]);
        return 1;
    }

    int year = atoi(argv[1]);
    int current_year = year;

    if (argc == 4) {
        int month = atoi(argv[2]);
        int day = atoi(argv[3]);

        if (month < 1 || month > 12 || day < 1 || day > 31) {
            fprintf(stderr, "Error: Invalid month or day.\n");
            return 1;
        }
        current_year = get_bhutanese_year(year, month, day);
    }

    print_year_name(current_year);
    return 0;
}
