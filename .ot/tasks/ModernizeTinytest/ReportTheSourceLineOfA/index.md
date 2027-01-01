---
id: 939fd0af-83e6-44d9-a66f-baec9c33a1ef
title: Report the source line of a failing test
type: feature
status: planned
size: small
created_at: 2027-01-01T23:09:12.703615+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Report the source line of a failing test

A failure names the suite and test but not the file and line. `MakeTest` can record them with `__builtin_FILE()` and `__builtin_LINE()` as default arguments, which GCC, Clang and MSVC 2019 16.6 or later support in C++17.

`MakeTest` already has trailing default arguments, so the location goes after them.
