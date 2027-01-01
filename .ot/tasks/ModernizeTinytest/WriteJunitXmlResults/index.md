---
id: 1b89bf97-5c8a-4b41-b96c-07da2da0a354
title: Write JUnit XML results
type: feature
status: triage
size: medium
created_at: 2027-01-01T23:09:13.162063+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Write JUnit XML results

`tinytest.cpp` has a TODO to aggregate results over several files under Bazel. Bazel is gone. CTest already aggregates by exit code, and JUnit XML gives CI the per-test detail.
