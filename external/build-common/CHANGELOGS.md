# Changelogs

## v0.1.12

The shared CI workflow now limits parallel compilation to the runner's CPU
count on Linux and macOS. A bare `--parallel` let make start every ready
compile job at once, which exhausted runner memory on large projects such as
byeol and killed or stalled their release builds.

- fix(ci): cap shared build parallelism at the runner's CPU count

## v0.1.11

+ feat: add common flag for CMake export compile commands
+ chore: add release packaging helper and shared CI workflow
