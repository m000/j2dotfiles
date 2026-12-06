# j2dotfiles

A simple solution to keep track of your dot files and quickly deploy a uniform,
yet customizable environment on different hosts.

## How it works
j2dotfiles compiles the dot files from [Jinja2](http://jinja.pocoo.org/)
templates and host-specific configuration files.
Jinja2 is invoked via the [jj2](https://github.com/m000/jj2) command-line tool,
which [uv](https://docs.astral.sh/uv/) installs in a local environment.
The dot files templates are first rendered in a local directory
(default: `output`) and then copied to your home directory using
[rsync](https://rsync.samba.org/). This allows for inspection of
changes before overwritting your current set of dot files.
The process is automated using [GNU Make](https://www.gnu.org/software/make/).

## How to use it

### New host
uv
zsh
jq ?
git


TBA
```
apt-get install zsh git openssh-client jq make
curl -LsSf https://astral.sh/uv/install.sh | sh

ssh-keygen -t ed25519

make

vi config/...

make

install ohmyzsh

run
```


### Python environment
The Makefile runs jj2 with `uv run`. On the first run, uv creates a local
environment (`.venv`) with the versions in `uv.lock`; there is nothing to
activate. To update jj2 and its dependencies, change `pyproject.toml` and run
`uv lock --upgrade`.

### Common Makefile targets
* **all**: Compile all dot files in the output dir.
* **clean**: Remove the output dir and all its contents.
* **copy-dry**: See what files will be copied to your home directory.
* **copy-real**: Copy the generated files to your home directory.
* **diff**: See the differences between generated and installed dot files.

### Resources
* [Jinja2 Template Designer Documentation](http://jinja.pocoo.org/docs/dev/templates/)
