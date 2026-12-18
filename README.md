# neslib

Library of useful NES engine code and utilities, written in 6502 assembly.

## Requirements

- [cc65](https://cc65.github.io/getting-started.html)

## Usage

Each module includes a `.inc` include file as well as the `.s` source. Both files should be copied into your project. `.include` the include file for any file that needs to use the module, then assemble and link the `.s` as well.

Use `make` rules to download the files. For example:

```make
lib/neslib/input.inc:
    curl -fsSL -o $@ https://raw.githubusercontent.com/spencerjbeckwith/neslib/main/src/input/input.inc

lib/neslib/input.s:
    curl -fsSL -o $@ https://raw.githubusercontent.com/spencerjbeckwith/neslib/main/src/input/input.s
```

Or, using pattern rules:

```make
lib/neslib/%.inc:
    curl -fsSL -o $@ https://raw.githubusercontent.com/spencerjbeckwith/neslib/main/src/$*/$*.inc

lib/neslib/%.s:
    curl -fsSL -o $@ https://raw.githubusercontent.com/spencerjbeckwith/neslib/main/src/$*/$*.s
```

Configuration is provided to each module via `-D` defines, and expects your linker config to have specific segments for the module's zeropage, RAM, and code. See each include file for more information.

All neslib modules expect the same named segments: `NESLIB_ZP`, `NESLIB_RAM`, and `NESLIB_CODE`.

See [the example project ROM](./example) for a sample Makefile and config.

```sh
cd example
make
```

## Testing

To run tests for a module, run `test.sh` from that module's directory. For example:

```sh
cd src/event
./test.sh
```

A 0 exit code indicates tests passed. These checks are run automatically in GitHub Actions.

## See Also

- [Pixelorama](https://github.com/Orama-Interactive/Pixelorama?tab=readme-ov-file) for graphics
- [neschr](https://github.com/spencerjbeckwith/neschr) for graphics conversion
- [FamiStudio](https://famistudio.org/) for audio
