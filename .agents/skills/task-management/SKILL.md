---
name: task-management
description: >-
  Create, find, read and update this project's tasks with Open Tasks (./oat). Use it
  whenever you read, add, prioritize or finish tasks, or find work that should be tracked.
---

# Task management

Tasks live in `.ot/tasks`, one folder each, and are committed with the code. Run `./oat` from the root of the repository (`oat.bat` on Windows).

```bash
./oat task list --status planned       # or --type bug
./oat task show 075920                 # short ID, UUID or title
./oat task create --no-edit --title "Short title" --type bug --status triage --size small --overview "What and why"
./oat task status 075920 in_progress
./oat task comment 075920 "What changed"
./oat check
```

- Types: `task`, `bug`, `feature`, `epic`, `spike`, `chore`. Sizes: `small`, `medium`, `large`.
- Statuses: `triage` (not decided yet), `planned`, `in_progress`, `blocked`, `completed`, `closed`.
- Put a task under an epic with `--parent <id>`.

## Watch out

- **Check `git status` after creating a task.** In Open Tasks 0.5.0, a new task silently replaces an existing one when the first six words of their titles match.
- `create` fills in a template. Replace its placeholder text in the new `index.md`.
- Run the project's `./oat`, not a global `ot`: older global launchers can pick the wrong version.
- New ideas start as `triage`. Only the project's owner moves them to `planned`.
