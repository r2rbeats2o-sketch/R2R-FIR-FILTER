# R2R FIR FILTER

A native Windows VST3 FIR equalization/filter plug-in built with JUCE.

## Features
- FIR low-pass, high-pass and band-pass modes
- Linear-phase, windowed-sinc FIR design
- Adjustable cutoff / band edges, filter length (quality), output gain and wet/dry
- Stereo processing with linked channel response
- Custom dark interface with red accents
- Windows x64 VST3 build through GitHub Actions

## Build
This project uses CMake and JUCE 8. GitHub Actions builds the VST3 on Windows and uploads the resulting plug-in as a workflow artifact.

For local builds, install Visual Studio 2022 with the Desktop development with C++ workload and CMake, then:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target R2RFIRFilter_VST3
```

The first build downloads JUCE from its official GitHub repository.

## Notes
The initial release implements linear-phase FIR processing. Minimum-phase conversion and advanced phase visualization are planned for a later update; they are not represented as working controls in this initial build.
