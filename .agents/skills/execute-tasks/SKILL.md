---
name: execute-tasks
description: >-
  Work through a given list of this project's tasks, one at a time. Use it when asked to
  do, implement or finish specific tasks, such as "do tasks 075920 and 29ba55".
---

# Execute tasks

Do the tasks one at a time, in the order given. See the `task-management` skill for the commands.

1. **Check the status.** `planned` and `in_progress` are ready. For any other status, say so and ask before starting.
2. **Start it.** `./oat task status <id> in_progress`
3. **Do the work**, on a branch from `develop`, never on `develop` or `main`.
4. **Test it.**

   ```bash
   cmake -S . -B build
   cmake --build build --config Debug
   ctest --test-dir build -C Debug --output-on-failure
   ./oat check
   ```

5. **Update the docs**: a line in `CHANGELOG.md`, plus `README.md` and `docs/` where they changed.
6. **Finish it.** Comment on what changed, then `./oat task status <id> completed`.
7. **Record what you found** but did not do as new `triage` tasks.
8. **Commit** the code, docs and `.ot/` together: one commit per task, with its ID in the message.
