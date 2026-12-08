# wbat

Native Linux audio plugin development.

Currently includes **PassThrough**, a minimal VST3 audio pass-through plugin built using the Steinberg VST3 SDK.

## Requirements

- Linux (tested on Fedora)
- GCC / G++
- CMake 3.25 or newer
- GNU Make
- Git

On Fedora, install the build tools:

```bash
sudo dnf install gcc-c++ cmake make git
```

## Clone

Clone the repository together with its VST3 SDK submodule:

```bash
git clone --recurse-submodules <repository-url>
cd wbat
```

If you have already cloned the repository without its submodules:

```bash
git submodule update --init --recursive
```

## Build

Configure a Release build:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

Compile:

```bash
cmake --build build --parallel
```

## Install for REAPER

Create the user VST3 directory if it doesn't exist:

```bash
mkdir -p ~/.vst3
```

Link the Release build directly into it:

```bash
ln -s "$(pwd)/build/VST3/Release/PassThrough.vst3" ~/.vst3/PassThrough.vst3
```

Restart REAPER or rescan its VST3 plugins.

The symbolic link means subsequent builds update the plugin without requiring another copy operation.

## Build output

The VST3 bundle is generated at:

```text
build/VST3/Release/PassThrough.vst3
```

The build directory is generated locally and is not tracked by Git.

## Validation

The Steinberg SDK validator is built as part of the SDK build. Its location can be found with:

```bash
find build -type f -name validator
```

Use it to validate the generated bundle:

```bash
path/to/validator build/VST3/Release/PassThrough.vst3
```

## Project structure

```text
wbat/
├── external/
│   └── vst3sdk/       # Steinberg VST3 SDK submodule
├── passthrough/
│   ├── include/
│   └── src/
├── CMakeLists.txt
└── README.md
```

## License

See the licenses and notices accompanying the Steinberg VST3 SDK. Project licensing is to be specified separately.
