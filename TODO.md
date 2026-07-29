# Minishell TODO

## Core Display & Execution (`src/shell/`, `src/commands/`)
- [x] Display a prompt when waiting for a new command
- [x] Have a working history
- [x] Search and launch the right executable (PATH, relative, absolute)

## Signal Handling & Globals (`src/main.c`)
- [x] Use at most one global variable for signal numbers only
- [x] Handle `ctrl-C` (display new prompt on a new line)
- [x] Handle `ctrl-D` (exit the shell)
- [x] Handle `ctrl-\` (only clears the currently written input, like bash)

## Quotes & Parsing (`src/token_handler.c`, `src/commands/`)
- [x] Do not interpret unclosed quotes
- [x] Do not interpret unnecessary special characters (e.g., `\`, `;`)
- [x] Handle `'` (single quote) - no meta-character interpretation inside
- [x] Handle `"` (double quote) - will interpret only `$`, ignore everything else

## Variables & Expansion (`src/commands/`)
- [x] Handle environment variables (`$VAR` -> value)
- [x] Handle `$?` (exit status of the latest foreground pipeline)

## Redirections (`src/commands/`, `src/builtin/`)
- [x] `<` redirect input
- [x] `>` redirect output
- [x] `<<` here-document (read until delimiter, no history update)
- [x] `>>` redirect output in append mode

## Pipelines (`src/commands/`)
- [x] Implement `|` (output of command N connected to input of command N+1)

## Built-ins (`src/builtin/`)
- [x] `echo` with option `-n`
- [x] `cd` (relative/absolute path)
- [x] `pwd` (no options)
- [x] `export` (no options)
- [x] `unset` (no options)
- [x] `env` (no options or arguments)
- [x] `exit` (no options, must print exit to stderr upon it being called)

## Memory Management (Overall)
- [x] Ensure no memory leaks in personal code
