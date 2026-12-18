# Bhutanese Calendar

The Bhutanese calendar is different from the usual Gregorian calendar. In Bhutan, we use a lunisolar method to calculate the dates, months, and years.

New Year in Bhutan (Losar) does not have a set Gregorian date. Due to the lunisolar system, some lunar dates are repeated (*lhag*) and some are skipped (*chad*).

At the start of each Losar, a new name is given to the year.

This project allow users to enter a Gregorian date and then calculates the name of the Bhutanese year that the Gregorian date falls in.

The basic foundations that I am using to create this project are:

- **A 60-year-cycle naming system (`Element-Gender-Animal`)**
  - For example: 2026 (after Losar) is named Fire-Male-Horse year.
- **A look-up table** to keep track of the Losar (new year) dates.

**Fun fact** - The animal in the year-name also represents Bhutanese zodiac. I was born in 2008 so my 
zodiac sign is rat. (2008 - Earth Male Mouse Year)

![my_zodiac](my_zodiac.png)

---

## Project files
 
| File | Role |
|---|---|
| `animal_year.c` | The program: checks the input and calculates the year name |
| `Dockerfile` | Instructions that compile the C file and package it into a small image |
| `Job.yaml` | Kubernetes: one Job with 1 pod and one Job with 3 pods |
| `CronJob.yaml` | Kubernetes: runs the program on a schedule |
| `test.sh` | Bash tests that run the Docker image and check outputs and exit codes |
| `test-web.sh` | Bash tests that talk to the running web server with `curl` |
| `index.html` | The web page (front end) |
| `server.py` | Small Python web server (back end) that runs the Docker image |
| `.github/workflows/ci.yml` | Automation: lint, C tests, Docker tests, Kubernetes tests, publish |
| `.github/workflows/ci-website.yml` | Automation: starts the server and tests the website |
| `.gitignore` | Files that Git should not track (for example the compiled program) |
| `README.md` | This file |
 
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

Git is a version control system that saves every commit as a snapshot and allow users to go back if something breaks.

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
2. The **12 animals** repeat every 12 years.
3. For the exact same **Element-Gender pair** (10-year pattern) and **Animal** (12-year pattern) to match again, **60 years** must pass (which is the smallest number divisible by both 10 and 12).

In the code, I use 1984 (Wood Male Mouse Year) as reference.

Let's see how this code works for 2026:
1. Calculate the difference : `2026 - 1984 = 42`
2. Determine the element : `(42 / 2) % 5 = 21 % 5 = 1` = Fire
3. Determine the gender : `42 % 2 = 0` = Male
4. Determine the animal : `42 % 12 = 6` = Horse

2026 is Fire Male Horse Year.

For years before 1984 the difference is negative thus the code shifts it into the range 0 - 59 with `((diff % 60) + 60) % 60.`

### Step 3: Overview of the C Code

1. The `animal_year.c` program takes in a `year`, `month`, and `day` as command-line arguments (or just `year`).
   - I have included a lookup table with the New Year dates (Losar dates) for years ranging from `2020` to `2030` (with a February 15 approximation for years outside that range).

2. Then it determines which Bhutanese year the Gregorian date falls into and outputs the name of the year (`Element-Gender-Animal`).

3. The input is checked first:
   - `is_number` makes sure that the year, month and day contain only digits, so `abc`, `20x6` and `-5` are rejected.

   - `is_valid_date` makes sure that the date exists, including leap years (29 February exists in 2024 but not in 2026).

   - If something is wrong,the program exits with code `1`. If everything is fine, it exits with `0`. Docker, Kubernetes and the tests use these exit codes to decide if a run passed or failed.

**Note** : A date before Losar still belongs to the previous Bhutanese year.

#### Running the C file directly
 
```bash
gcc -Wall -Wextra -o animal_year animal_year.c
./animal_year 2026           # Fire Male Horse Year
./animal_year 2026 2 17      # Wood Female Snake Year (one day before Losar)
./animal_year 2026 2 18      # Fire Male Horse Year (the day of Losar)
./animal_year --test         # runs the built-in unit tests
```
---

## Part C : Docker

A container packs an application with everything that it needs to run so that it works the same on every machine. 

1. We need dockerfile to write instructions that tell docker how to build the image.
2. We need docker image to capture everything (libraries, dependencies, etc...) that the container needs to run. 
3. The container is the running instance of that image. 

The dockerfile here uses a multi-stage build:

1. Build stage (`FROM gcc:14.2`) : copies `animal_year.c` and compiles it statically meaning the binary includes all libraries that the container needs to run.

2. Final stage (`FROM scratch`): `scratch` is an empty image. Only the compiled binary is copied in, so the final image is tiny and has no shell or tools an attacker could use.

3. `USER 65534:65534` runs the program as the unprivileged user instead of root.

4. `ENTRYPOINT ["/animal_year"]` - makes the container behave like the program itself so any argument we enter after the image name are passed straight to it.

#### Docker commands to build and run the image
1. `docker build -t animal_year:1.0 .`
2. `docker run --rm animal_year:1.0 2026`

--rm deletes the container after it finishes so that old containers do not pile up.

![docker](docker.png)

---

## Part D : Kubernetes

Kubernetes is a container orchestration tool. It can manage multiple containers.

- A **pod** is the smallest unit in Kubernetes. It runs one or more containers.

- A **Job** runs one or more pods until they finish a task. It is for tasks that should complete and stop.

- A **CronJob** creates and runs a Job on a recurring schedule.

- A **Deployment** is for long running applications (like a webserver). It always keeps a certain number of pods running.

The YAML files are declarative, meaning we can describe what we want and Kubernetes can make it happen. 

Here I use minikube to start a small Kubernetes cluster on my computer.

```bash
minikube start
minikube image load animal_year:1.0     # copies my local image into the cluster
```

### `Job.yaml`: one pod and multiple pods
 
My `Job.yaml` has two Jobs (separated by `---`):
- `animal-job` creates **one pod** that runs `2026 2 18` and prints `Fire Male Horse Year`.
- `animal-job-multi` creates **three pods** that run at the same time with `2026 2 17` and each prints `Wood Female Snake Year`. `completions: 3` means that 3 pods must finish successfully, and `parallelism: 3` means that up to 3 may run at the same time.
 
### `CronJob.yaml`: scheduled run
 
My CronJob runs every 5 minutes (`*/5 * * * *`) with `2024 2 29` and prints `Wood Male Dragon Year`. It keeps the last 3 successful Jobs so that I can still read their logs.

After the Jobs finish, we should clean with `kubectl delete -f Job.yaml -f CronJob.yaml` so that finished pods don't clutter the cluster.

---

## Part E : Testing

I test the project on three levels. 

| Level | File | What it tests? |
|---|---|---|
| Unit tests | `animal_year.c` (`--test`) | Individual functions with `assert` |
| Container tests | `test.sh` | The Docker image from outside: output and exit codes |
| System tests | `test-web.sh` | HTTP client (curl) to server to Docker to C program |

**C unit tests** cover :
   - the reference year 1984 is valid
   - the 60-year cycle (2044 equals 1984) is calculated correctly
   - the day before Losar gives the old name
   - the day of Losar gives the new name
   - years before 1984 are made to its corresponding positive index
   - years outside the lookup table are given an approximation
   - leap years are handled correctly
   - impossible dates such as 30 February and 31 April are rejected
   - non numeric texts are rejected.

**`test.sh`** checks valid inputs and ensures that invalid ones make the container exit with an error. Its first check runs --test inside the container, so the C unit tests also run inside Docker.

**`test-web.sh`** needs the server running and checks if the page loads. It checks for valid calculations and invalid requests.

---

## Part F : The web interface
 
This uses the **client-server** architecture: the browser is the client and `server.py` is the server.

- `index.html` (frontend) provides inputs for year, month, and day. When submitted, it send the values to server.py and displays the returned year name.

- `server.py` (backend) serves the index.html and answers `/calculate` requests by running the Docker image and returning the result.

```bash
docker build -t animal_year:1.0 .
python3 server.py
# open http://localhost:8000
```

## Part G : Github Actions (CI)

*Continuous Integration* automatically builds and tests the code on every push, so mistakes are found immediately and not at the last minute. A workflow is a YAML file in `.github/workflows/` made of *jobs*, which are made of *steps*.

### `ci.yml`: five jobs
 
1. **`lint`**: Hadolint reads the Dockerfile and points out bad practices without running anything.
 
2. **`c-test`**: compiles the C file and runs `./animal_year --test`.
 
3. **`build-and-test`** (needs `lint` and `c-test`): builds the Docker image and runs `test.sh`.
 
4. **`kubernetes-test`** (needs `build-and-test`): downloads the image, starts minikube and loads the image. It runs the one-pod Job and checks the answer, then runs the three-pod Job and checks that exactly 3 pods ran and printed the right answer. Finally it creates the CronJob and starts one run by hand (so the pipeline does not wait 5 minutes). If a step fails, the state of the cluster is printed for debugging.
 
5. **`publish`**: only runs on `main` and only if the earlier jobs passed. It logs in to GitHub's container registry and uploads the image.
 
`ci.yml` runs on every push to `main` and on pull requests. It can also be started by hand from the Actions tab (`workflow_dispatch`).

### `ci-website.yml`

The ci-website.yml does the following
1. builds the image
2. starts `server.py` in the background, waits until it answers
3. then runs `test-web.sh`
4. uploads the test results as an artifact

It runs on every push to  `main` and on pull requests.

If a job fails, the jobs after it are skipped so that nothing broken gets published.

---

## Running everything (summary)!!
 
```bash
# 1. C directly
gcc -Wall -Wextra -o animal_year animal_year.c && ./animal_year --test && ./animal_year 2026 2 18
 
# 2. Docker
docker build -t animal_year:1.0 .
docker run --rm animal_year:1.0 2026 2 18
sh test.sh
 
# 3. Kubernetes
minikube start
minikube image load animal_year:1.0
kubectl apply -f Job.yaml -f CronJob.yaml
kubectl logs job/animal-job
 
# 4. Website
python3 server.py            # open http://localhost:8000, run in a second terminal: sh test-web.sh
```

## Limitations and ideas

- In the project, I compute the Losar dates via a lookup table for 2020-2030 and use a fixed 15 February approximation for years outside this range. 

- I look forward to adding a full implementation that could convert a Gregorian date to a Bhutanese date. This would require me to find an algorithm to calculate the repeated (*lhag*) and skipped (*chad*) days mentioned above so that the date shown is accurate.

## References:

1. I used Professor Dr. Macedo's [exponential calculator](https://github.com/HABITS-Lab-MMacedo/HarderExponentialCalculation_DockerKubernetesGitActionsJenkins) project as a template.

2. I referenced [W3 School's](https://www.w3schools.com/html/) html tutorial to modify my `index.html` file.

3. I used Gemini to help me understand the syntax of YAML files.
