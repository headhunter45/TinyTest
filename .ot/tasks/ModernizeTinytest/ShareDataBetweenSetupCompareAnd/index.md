---
id: 8c3e5c77-800e-4dbd-acd8-5b8f7df1f308
title: Share data between setup, compare and teardown
type: feature
status: triage
size: medium
created_at: 2027-01-01T23:09:13.392678+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Share data between setup, compare and teardown

TODOs in `tinytest.cpp`: add `TShared (*)(string test_name, UUID test_run_id)` to the test tuple, returned by setup and passed to compare and teardown. Much of this is possible by capturing in lambdas, so first decide whether it is still worth a type parameter.
