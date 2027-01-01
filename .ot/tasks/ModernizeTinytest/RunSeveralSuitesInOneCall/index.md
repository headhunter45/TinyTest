---
id: 1041f4f7-7ca5-45fc-af73-36164c71bd91
title: Run several suites in one call
type: feature
status: planned
size: medium
created_at: 2027-01-01T23:09:12.475308+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Run several suites in one call

Proposed names today: `MakeSingleSuite` and `ExecuteSuites`, matching the current naming.

## From GitHub issue 1

[Add a way to run multiple single item suites easier.](https://github.com/headhunter45/TinyTest/issues/1)

When you have a bunch of functions you only need to execute once or twice there should be an easier way than making a separate suite for each one with only one or two tests in them. Maybe something that lets you declare the suite name in each test.
Something like this would be ideal. It could just call execute_suite for each item in the initializer list.
```c++
string no_errors = "no errors";
auto fn1 = []()->string{...};
auto fn2 = [](int i, int j)->string{...};
auto fn3 = []()->string{...};
return execute_suites({
  make_single_suite("MyApp::MyClass::fn1()", fn1, "should ...", no_errors, make_tuple()),
  make_test_suite("MyApp::MyClass::fn2(int, int)", fn2, {
    make_test("should get -1 if the first is bigger", -1, make_tuple(3, 2)),
    make_test("should get 0 if they are the same", 0, make_tuple(2,2)),
    make_test("should get 1 if the first is smaller", 1, make_tuple(2, 3)),
  }),
  make_single_suite("MyApp::MyClass::fn2(int, int)", fn2, "should ...", no_errors, make_tuple(3, 2)),
  make_single_suite("MyApp::MyClass::fn3()", fn3, "should ...", no_errors, make_tuple()),
});
```
