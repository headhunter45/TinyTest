---
id: a2f50405-2ec6-42fb-9396-8967b85af003
title: Generate a main function for test files
type: feature
status: triage
size: medium
created_at: 2027-01-01T23:09:12.931776+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Generate a main function for test files

TODO in `tinytest.cpp`: find a way to generate a `main` that runs every suite in a file. Suites have to register themselves first. Put this in a separate `TinyTest::main` target so that existing tests with their own `main` keep working.
