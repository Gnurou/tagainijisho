# Agent Guidelines

Build instructions and project overview are in `README.md`.

## Commit Messages

- Prefix the subject line with the affected module (e.g., `core:`, `gui:`,
  `sqlite:`, `pack:`, `github:`) unless a root file or multiple modules are
  affected.
- Keep commit messages short and descriptive, avoiding bullet points unless
  they clearly improve readability.
- Wrap commit body lines at 72 characters.
- Include a `Co-developed-by:` trailer crediting the agent and model, e.g.:

  ```text
  Co-developed-by: Antigravity (Gemini 4 Neon)
  ```

## Code Style

- Follow `.clang-format` (LLVM style, 4-space indent, 100-column limit).
- The codebase dates back to 2008; prefer safe, modern C++17 and Qt6 idioms
  when modifying legacy code, especially when doing so simplifies or shrinks
  it.
