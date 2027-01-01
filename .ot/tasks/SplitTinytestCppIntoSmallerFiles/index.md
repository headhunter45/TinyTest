---
id: d6722c2e-fb21-4ca6-b359-e43ab91ceb9a
title: Split tinytest.cpp into smaller files
type: chore
status: triage
size: small
created_at: 2027-01-01T23:09:14.306573+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - chore
---

# Split tinytest.cpp into smaller files

TODO in `tinytest.cpp`: separate files for suites, tests and results. The pretty printing part of the TODO is done: it lives in cpp-utils. `tinytest.h` stays as the one header users include.
