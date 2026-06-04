# peek

Personal command reference tool for the terminal.

## Usage

```bash
peek                        # show all categories
peek git                    # show only git commands
peek git files              # show multiple categories
peek -l                     # list all available categories
peek --config               # open config in $EDITOR
```

## Installation

```bash
git clone https://github.com/yourusername/peek.git
cd peek
sudo make install
```

This installs `peek` to `/usr/local/bin/` and copies the default config to `~/.config/peek.toml`.

## Configuration

Edit your config:

```bash
peek --config
```

Or directly at `~/.config/peek.toml`. Add your own categories:

```toml
[git]
color = "bright_green"
commands = [
    { name = "git status", description = "Show working tree status" },
    { name = "git log --oneline", description = "Compact commit history" },
]

[docker]
color = "bright_blue"
commands = [
    { name = "docker ps", description = "List running containers" },
]
```

### Available colors

`red`, `green`, `blue`, `yellow`, `cyan`, `magenta`, `white`,
`bright_red`, `bright_green`, `bright_blue`, `bright_yellow`, `bright_cyan`, `bright_magenta`

## Dependencies

- GCC
- [tomlc17](https://github.com/cktan/tomlc17) — included, MIT license
