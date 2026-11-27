# Bhutanese Calendar

Bhutanese calendar is different from the usual Gregorian calendar. In Bhutan we use a lunisolar method to calculate the dates, months, and years.

New year in Bhutan (Losar) does not have a set date. Due to the lunisolar system, some dates are repeated (lhag) and some are skipped (chad). 

The basic foundation of Bhutanese calendar that I am using for this project are :

- #### a 60-year-cycle naming system (Element-Gender-Animal)
    - For example: 2026 is named Fire-Male-Horse year.
- #### a lunisolar moon-phase system to calculate months and days

## Part A : GitHub

1. Create a local repo on my computer
2. Run git init.
3. Create a .gitignore file to specify which files to exclude from my repo.
3. Create a remote repo in my github account and copy the url.
4. Run git remote add origin "url"
5. Add my README.md file git add README.md
6. Stage my file commit -m "first commit"
7. Push commits to my main branch

## Part B : Building the C file

### Step 1 : Understanding the System

Our naming system includes 12 animals, 5 elements, and 2 genders. 
1. The elements change once in every two years.
    - Elements : Wood, Fire, Earth, Iron, Water.

2. The gender alternates every year (e.g. if this year is male, next year will be female).
    - Gender : Male, Female.
3. The animals change every year sequentially. 
    - Animals : Mouse, Ox, Tiger, Hare, Dragon, Snake, Horse, Sheep, Monkey, Bird, Dog, Pig.


### Step 2 : Understanding the Math

The naming system repeats every 60 years because:

1. Combining **5 elements × 2 genders** creates a **10-year sub-cycle** (e.g., Wood-Male, Wood-Female, Fire-Male, Fire-Female...).

2. Meanwhile, the **12 animals** repeat every 12 years.

3. For the exact same **Element-Gender pair** (10-year pattern) and **Animal** (12-year pattern) to match again, **60 years** must pass (which is the smallest number divisible by both 10 and 12).

### Step 3 : Overview of the C code

1. The animal.c program takes in a year, month, and day as input.

    - I have included the lookup table with the new-year dates (losar dates) of years ranging from 2020 to 2030. 

 2. Then it computes which Bhutanese year the gregorian date falls in, and returns the name of the year.
