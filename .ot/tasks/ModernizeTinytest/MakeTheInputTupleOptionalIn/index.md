---
id: 22960c01-f00f-47ad-8bf2-cbb287a54347
title: Make the input tuple optional in MakeTest
type: feature
status: completed
size: small
created_at: 2027-01-01T23:09:12.246536+00:00
updated_at: 2027-01-02T01:15:02.529596+00:00
parent: b368b886-03dc-44c6-9c60-8d83a2b17567
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Make the input tuple optional in MakeTest

A test of a function without parameters should not need `make_tuple()`.

## From GitHub issue 2

[Make the input params tuple optional in make_test.](https://github.com/headhunter45/TinyTest/issues/2)

It's annoying to keep typing `, make_tuple()` for a bunch of one off tests. Try to find a way to make it optional.

## Comments

### Comment by Tom Hicks <headhunter3@gmail.com> on 2027-01-02T01:15:02.359149+00:00
<!-- comment-id: 61d2d842-7a4e-48c3-96c2-8c09ffcd66f9 -->

Done in https://github.com/headhunter45/TinyTest/pull/4.
