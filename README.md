# Faderhaus Design System

Shared look of all Faderhaus products: colours, font, radii, icons and JUCE look-and-feel.

Part of [Faderhaus](https://github.com/Faderhaus-vst), the free open-source plugin suite for Windows.

## Build

Requirements: Windows 10/11, Visual Studio 2022 (Desktop development with C++), CMake 3.22 or newer, Git.

```
git clone --recursive https://github.com/Faderhaus-vst/design-system.git
cd design-system
cmake -S . -B build -A x64
cmake --build build --config Release
```

The `--recursive` matters: JUCE come in as git submodules. The built files land under `build\..._artefacts\Release\`.

This repo builds a small demo app. `design/` is what the products use: `sync.ps1` copies it into the product folders next to this one.

## License

Faderhaus Design System is licensed under the [GNU Affero General Public License v3.0](LICENSE).

Third-party code:

- [JUCE](https://github.com/juce-framework/JUCE) (AGPLv3 / commercial dual licence) as a git submodule in `libs/JUCE`. JUCE bundles the Steinberg VST3 SDK (MIT).

## Contributing

Issues welcome; this repo is maintained by the owner, pull requests may not be merged.
