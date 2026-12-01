FROM gcc:14.2 AS build

# Create the folder /app and work inside it.
WORKDIR /app
COPY animal_year.c .

# Compile the code into a static program called animal_year.
RUN gcc -static -O2 -Wall -Wextra -o animal_year animal_year.c

FROM scratch
ARG VERSION=1.0
LABEL version="${VERSION}"
COPY --from=build /app/animal_year /animal_year

# Run as a non-root user (65534 = "nobody")
USER 65534:65534

# When the container starts, run /animal_year.
# Any arguments you pass to docker run like 2026 2 18 are handed to it.
ENTRYPOINT ["/animal_year"]
