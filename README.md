# Singularity Edit

> [!IMPORTANT]
> Report bugs and request features in the
> [Singularity Desktop tracker](https://github.com/singularityos-lab/singularity-desktop/issues/new/choose).

A text and code editor for the Singularity Desktop.

## Requirements

- Foundation SDK
- Meson and Ninja
- SIT and libsingularity

## Build and install

```sh
meson setup build
meson compile -C build
meson install -C build
```

The Foundation workspace is at the repository root. Meson builds the
`singularity-edit` and `singularity-edit-mcp` members by default. Distributors can
pass existing executables with `-Dfoundation_binary=/absolute/path/to/singularity-edit`
and `-Dfoundation_mcp_binary=/absolute/path/to/singularity-edit-mcp`.

## New applications

File, New App... creates the project of an application for Singularity Desktop: the program,
its icon and launcher entry, and the specification of its package. The Foundation tasks
check, build, run and test it. Package as SXI signs the built program with a publisher key
kept in `~/.local/share/singularity-edit/publisher`, made the first time, and writes the
package in `build/`.

## Tests

```sh
foundationc test projects --backend llvm
foundationc test singularity-edit --backend llvm
foundationc test singularity-edit-mcp --backend llvm
```

## Third-party code

- `vendor/tree-sitter`: the [tree-sitter](https://github.com/tree-sitter/tree-sitter) runtime, MIT License.
- `vendor/tree-sitter-go`, `vendor/tree-sitter-python`, `vendor/tree-sitter-rust`, `vendor/tree-sitter-typescript`: the [tree-sitter grammars](https://github.com/tree-sitter) for those languages, MIT License.
- `data/queries`: highlight queries from [nvim-treesitter](https://github.com/nvim-treesitter/nvim-treesitter), Apache License 2.0.

## License

GPL-3.0-only - see [LICENSE](LICENSE).

## Use of Generative AI

Maintainers may use generative AI tools as assistants while working on singularity-edit. Non-trivial assisted commits disclose the tool, model, and scope of the work.

AI tools may assist with code comments, documentation, repetitive code, and issue triage. Maintainers make project decisions and review every assisted change before it is merged.

Use these trailers for non-trivial assisted commits:

```plain
Assisted-by: <tool>:<model-version>
AI-Scope: <what the tool generated and the prompt or a short prompt summary>
```

Single-line completions, renames, and formatting changes do not need trailers.

Coding agents must also follow [AGENTS.md](AGENTS.md) before changing files,
creating commits, or opening pull requests.
