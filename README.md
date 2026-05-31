# shirley_ai_agent

A local C++ CLI agent project.

## Implemented Features

1. **Interactive CLI loop** with built-in commands:
   `help`, `status`, `time`, `history`, `reset`, `name`, `name <value>`, `exit`.
2. **Prompt handling + session history**: non-command input is treated as agent input, echoed deterministically, and stored in history.
3. **Single prompt mode**: run once with `--prompt "<text>"` for scripting/automation.
4. **Cross-platform build setup** via CMake or SCons.

## Build (CMake)

```bash
cmake -S . -B build
cmake --build build
```

## Build (SCons)

```bash
scons
```

The binary will be generated at:

```bash
./build_scons/shirley_ai_agent
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

## Run

```bash
./build/shirley_ai_agent
```

If you built with SCons:

```bash
./build_scons/shirley_ai_agent
```

### Single prompt mode

```bash
./build/shirley_ai_agent --prompt "hello from script"
```

Or with the SCons build:

```bash
./build_scons/shirley_ai_agent --prompt "hello from script"
```

## Example

```text
$ ./build/shirley_ai_agent
shirley_ai_agent started. Type 'help' for commands.
> status
Agent status: ready (local deterministic mode).
Agent name: agent
Prompt history size: 0
> hello
[agent] I heard: hello
> history
1. hello
> name Shirley
Agent name updated: Shirley
> hi again
[Shirley] I heard: hi again
> time
Local time: 2026-05-31 08:00:00
> exit
Goodbye.
```
