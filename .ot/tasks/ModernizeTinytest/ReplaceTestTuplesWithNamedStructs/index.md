---
id: 2d4e4a6a-49d9-4fce-9638-4afc9ccdf109
title: Replace test tuples with named structs
type: feature
status: completed
size: medium
created_at: 2027-01-01T23:09:13.623925+00:00
updated_at: 2027-01-02T02:50:03.171909+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Replace test tuples with named structs

`TestTuple` and `TestSuite` are `std::tuple`s with seven or so elements, so the code is full of `std::get<5>`. Structs with the same fields read better and give better compiler errors. This breaks code that builds the tuples by hand, so it needs a new 0.x version and a changelog entry.

Look at the TODO in `tinytest.h` at the same time: const references for the name or expected output break the build, and nobody has worked out why.

## Decision

- `TestTuple` becomes the struct `TestCase`. The old name is not kept, because code that used it relied on `std::get`.
- The suite functions are called `before_all` and `after_all`, because they run once per suite.
- The TODO: the expected output is stored, and its type is also deduced from the function and the compare function. With a reference in one place and a value in another, the types do not match. So the type is always a value, and a reference gives a readable compiler error. Functions that take and return references can be tested.
