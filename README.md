# Bhutanese Calendar

The Bhutanese calendar is different from the usual Gregorian calendar. In Bhutan, we use a lunisolar method to calculate the dates, months, and years.

New Year in Bhutan (Losar) does not have a set Gregorian date. Due to the lunisolar system, some lunar dates are repeated (*lhag*) and some are skipped (*chad*).

The basic foundations of the Bhutanese calendar that I am using for this project are:

- **A 60-year-cycle naming system (`Element-Gender-Animal`)**
  - For example: 2026 (after Losar) is named Fire-Male-Horse year.
- **A lunisolar moon-phase system** to understand how new year works.

**Fun fact** - The animal also represents Bhutanese zodiac. I was born in 2008 so my 
zodiac sign is rat. (2008 - Earth Male Mouse Year)

![my_zodiac](my_zodiac.png)

---

## Part A: GitHub

1. Create a local directory on my computer.
2. Run `git init` to initialize a local repository.
3. Create a `.gitignore` file to specify which files to exclude from my repository.
4. Create a remote repository on my GitHub account and copy the URL.
5. Run `git remote add origin "<url>"` to link the local repository to my GitHub.
6. Stage my `README.md` file using `git add README.md`.
7. Commit my staged file using `git commit -m "first commit"`.
8. Push commits to my main branch using `git push -u origin main`.
---

## Part B: Building the C File

### Step 1: Understanding the System

Our naming system includes 12 animals, 5 elements, and 2 genders:

1. The elements change once every two years.
   - Elements: Wood, Fire, Earth, Iron, Water.
2. The gender alternates every year (e.g., if this year is Male, next year will be Female).
   - Gender: Male, Female.
3. The animals change every year sequentially.
   - Animals: Mouse, Ox, Tiger, Hare, Dragon, Snake, Horse, Sheep, Monkey, Bird, Dog, Pig.

### Step 2: Understanding the Math

The naming system repeats every 60 years because:

1. Combining **5 elements × 2 genders** creates a **10-year sub-cycle** (e.g., Wood-Male, Wood-Female, Fire-Male, Fire-Female...).
2. Meanwhile, the **12 animals** repeat every 12 years.
3. For the exact same **Element-Gender pair** (10-year pattern) and **Animal** (12-year pattern) to match again, **60 years** must pass (which is the smallest number divisible by both 10 and 12).

In the code, I use 1984 (Wood Male Mouse Year) as reference.

Let's see how this code works for 2026:
1. Calculate the difference : `2026 - 1984 = 42`
2. Determine the element : `(42 / 2)/5 = 1` = Fire
3. Determine the gender : `42 % 2 = 0` = Male
4. Determine the animal : `42 % 12 = 6` = Horse

2026 is Fire Male Horse Year.

### Step 3: Overview of the C Code

1. The `animal_year.c` program takes in a `year`, `month`, and `day` as command-line arguments (or just `year`).
   - I have included a lookup table with the New Year dates (Losar dates) for years ranging from `2020` to `2030` (with a February 15 approximation for years outside that range).
2. Then it determines which Bhutanese year the Gregorian date falls into and outputs the name of the year (`Element-Gender-Animal`).
---

## Part C : Docker

A container packs an application with everything that it needs to run so that it works the same on every machine. 

1. We need dockerfile to write instructions that tell docker how to build the image.
2. We need docker image to capture everything that the container needs to run. 
3. The container is the running instance of that image. 

The dockerfile uses a multi-stage build:

1. Build stage (`FROM gcc:14.2`) : copies `animal_year.c` and compiles it meaning the binary includes all libraries that the container needs to run.

2. Final stage (`FROM scratch`): `scratch` is an empty image. Only the compiled binary is copied in, so the final image is tiny and has no shell or tools an attacker could use.

3. `USER 65534:65534` runs the program as the unprivileged user "nobody" instead of root (least privilege).

4. `ENTRYPOINT ["/animal_year"]`  - 
---

## Part D : Kubernetes

Kubernetes is a container orchestration tool. It can manage multiple containers.

It can manage containers in three different ways: 

Jobs - runs once and finishes

CronJobs - runs in a scheduled manner

Deployment - runs forever
