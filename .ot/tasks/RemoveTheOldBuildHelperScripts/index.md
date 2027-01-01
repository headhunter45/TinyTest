---
id: d57fef54-5dbf-42e7-a45d-1c7af7fbd9df
title: Remove the old build helper scripts
type: chore
status: planned
size: small
created_at: 2027-01-01T23:09:14.533125+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - chore
---

# Remove the old build helper scripts

`build_cmake`, `build_configs` and `verify_cmake` (`.sh` and `.bat`) predate CMake presets and CI, which now does all of their work. Replace them with a short `CMakePresets.json`, and simplify the `build` scripts in `examples/` the same way.
