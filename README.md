# shellbtw

`shellbtw` is a small Unix shell written in C as a systems programming learning project.

The project is intentionally narrow: implement one shell feature at a time, understand the underlying syscalls, and keep the code small enough to reason about without hiding complexity behind large abstractions.

## Current Status

Right now the shell supports:

- launching external programs with `fork()` + `execvp()`
- waiting for foreground children with `waitpid()`
- built-in `cd`
- built-in `exit`
- input redirection with `<`
- output redirection with `>`
- a prompt that shows the current working directory and last exit status

The current implementation lives in a single file: [shell.c](./shell.c).

## Why This Project Is Good For Learning

This is a strong early-stage systems project because it already forces you to work with:

- process creation and replacement
- parent/child control flow
- file descriptors
- redirection via `open()` and `dup2()`
- synchronous child reaping
- shell built-ins that must execute in the parent process

That makes it a good bridge between basic C and real Unix process semantics.

## What It Does Well

- The scope is disciplined. You are not trying to build a full shell too early.
- The code path from parsing to `fork()` to `execvp()` is short and readable.
- `cd` is correctly handled as a built-in instead of being delegated to a child.
- Redirection is implemented in the right place: inside the child before `execvp()`.
- Tracking the last exit status in the prompt is a good touch because it mirrors real shell behavior and introduces process-status handling early.

## Current Limitations

These are not failures of the project, but they are the boundaries of the current stage:

- Parsing is whitespace-only and does not support quoting or escaping.
- Redirection handling only supports one operator at a time and stops after the first match.
- There is no pipeline support yet, so descriptor flow across multiple children is not exercised.
- There is no signal strategy yet, which becomes important as soon as foreground and background jobs exist.
- There is no environment variable expansion, so token processing is still very shallow.
- The implementation currently targets a typical Linux/glibc setup rather than strict portable C compilation.

## Planned Next Steps

The next features are the right ones for a step-by-step shell:

1. Pipes
2. `sigaction()`-based signal handling
3. Background execution with `&`
4. Environment variable expansion with `$VAR`

That sequence makes sense because each step unlocks the next layer of real shell behavior:

- Pipes force you to manage multiple children and multiple file descriptors correctly.
- Proper signal handling becomes much more important once the shell owns foreground process control.
- Background jobs introduce child reaping problems, signal delivery questions, and job lifecycle tracking.
- Variable expansion pushes parsing beyond naive token splitting and starts moving the shell toward real command preprocessing.

## Suggested Learning Order

If the goal is to maximize systems-programming value, this is the order I would use:

1. Improve parsing just enough to represent operators like `|`, `<`, `>`, and `&` cleanly.
2. Implement pipes.
3. Add `sigaction()` and make an explicit decision about how the shell and children handle `SIGINT` and `SIGCHLD`.
4. Implement background execution with `&`.
5. Add environment variable expansion.

Reason: pipes, signals, and background jobs are tightly coupled around process control. Variable expansion matters, but it is more of a command-processing layer than a process-model layer.

## Build

This project is currently aimed at Linux:

```sh
cc shell.c -o shellbtw
```

Run it with:

```sh
./shellbtw
```

## Example Session

```sh
$ ./shellbtw
[✔ 0] at ~/dev/shellbtw shellbtw>$ pwd
/home/user/dev/shellbtw
[✔ 0] at ~/dev/shellbtw shellbtw>$ echo hello > out.txt
[✔ 0] at ~/dev/shellbtw shellbtw>$ cat < out.txt
hello
```

## What I Want To Learn Next

As this project grows, the main learning targets are:

- multi-process coordination
- signal-safe shell behavior
- job control fundamentals
- shell parsing beyond `strtok()`
- environment and execution semantics

## Roadmap

- [x] command execution
- [x] built-ins: `cd`, `exit`
- [x] basic input/output redirection
- [ ] pipes
- [ ] signal handling with `sigaction()`
- [ ] background job execution with `&`
- [ ] environment variable expansion
- [ ] improved parsing for quotes and escapes
- [ ] append redirection with `>>`
- [ ] basic job tracking

