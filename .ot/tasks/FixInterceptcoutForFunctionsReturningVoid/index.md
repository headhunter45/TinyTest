---
id: 763a55f6-ceb1-44f4-9615-f9e965b163cb
title: Fix InterceptCout for functions returning void
type: bug
status: planned
size: small
created_at: 2027-01-01T23:09:13.852881+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Fix InterceptCout for functions returning void

Ten TODOs in `tinytest_test.cpp` say to remove a wrapper function once `InterceptCout` works properly with functions that return void.

## Acceptance Criteria

- [ ] `InterceptCout` accepts void functions with and without arguments.
- [ ] It restores `std::cout` when the function throws.
- [ ] The ten wrappers are gone.
