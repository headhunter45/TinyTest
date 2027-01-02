---
id: 763a55f6-ceb1-44f4-9615-f9e965b163cb
title: Fix InterceptCout for functions returning void
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:13.852881+00:00
updated_at: 2027-01-02T05:30:04.633712+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Fix InterceptCout for functions returning void

Ten TODOs in `tinytest_test.cpp` say to remove a wrapper function once `InterceptCout` works properly with functions that return void.

## Acceptance Criteria

- [x] `InterceptCout` accepts void functions with and without arguments.
- [x] It restores `std::cout` when the function throws.
- [x] The ten wrappers are gone.
