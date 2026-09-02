# Changelog

## 2026-09-02

### Project integration

- Ported the accelerated converter into the complete `tdf2hdf5-main` Visual Studio project.
- Replaced machine-specific `C:\TEMP\VS2019\...` include and library paths with paths relative to `$(ProjectDir)`.
- Restricted the project configurations to x64 because the supplied TDFIO DLL and import library are x64 binaries.
- Added explicit Direct3D 11, DXGI, D3DCompiler, and TDFIO linker dependencies.
- Added a Release post-build publish step that places `TDF2HDF5.exe` and `tdfiodll.dll` directly in the project folder while retaining the normal `bin\x64\Release` build output.
- Documented the no-administrator deployment workflow: compile on a permitted Windows build host, then copy the executable and runtime DLL to the target computer.
- Added a manually triggered GitHub Actions workflow for an MSVC v143 Windows x64 build and downloadable two-file runtime artifact.
- Added repository ignore rules for local build products, TDF inputs, and generated converter output.
- Standardized both configurations on C++17 and enabled multiprocess compilation.
- Configured Release for maximum-speed optimization and portable `bin`/`obj` output directories.
- Uses TDFIO's bulk `elementTemperaturesFace()` API to retrieve each selected thermal time step in one call.
- CPU and GPU part reductions now use `TdfElement::area()` weights, matching the area-averaged semantics documented by TDFIO.
- Keeps mean apparent-temperature conversion on TDFIO while accelerating its accompanying area-averaged radiance; averaging facet apparent temperatures would not be mathematically equivalent.

## 2026-09-01

### Added

- Optional cross-vendor GPU acceleration for bulk part-temperature and radiance reductions using Direct3D 11 compute shaders.
- GPU selection modes:
  - `--gpu=auto` uses the preferred hardware adapter for sufficiently large workloads and is the default.
  - `--gpu=on` requests GPU processing regardless of workload size.
  - `--gpu=off` disables GPU use while retaining the parallel CPU batch path.
  - `--gpu` and `--no-gpu` are shortcuts for `--gpu=on` and `--gpu=off`.
- `--gpu-info` to list detected graphics adapters, dedicated and shared memory, vendor/device IDs, and the reported user-mode driver version.
- `--no-pause` for unattended and bulk conversions.
- Per-stage elapsed-time reporting and a final timing summary.
- An 8 MiB output-stream buffer.
- A memory-bounded facet-metric cache. The cache is limited to one third of currently available physical memory or 2 GiB, whichever is smaller.
- Parallel CPU reductions as a fallback when GPU acceleration is disabled, unavailable, unsuitable for the workload, or rejected by validation.
- Runtime validation of sampled accelerated part averages against TDFIO library results. Acceleration is rejected automatically if its averaging semantics do not match TDFIO.
- Output flush/error verification before reporting a successful conversion.

### Performance

- Replaced per-line `std::endl` operations with newline writes, removing forced disk flushes from high-volume loops.
- Configured floating-point output formatting once instead of repeatedly applying stream manipulators.
- Throttled console progress refreshes to approximately 100 updates per section.
- Replaced the part loop's full facet rescan with a single-pass part-to-facet index, changing this work from `O(parts * facets)` to `O(parts + facets)`.
- Reuses facet temperature and radiance values collected during facet export for batched part reductions.

### Fixed

- Part physical temperatures now use the filtered source index from `useTimeStepInds`, matching the facet-temperature path. Previously the part path used the reduced loop index directly.
- Replaced the bitwise paint-condition test (`~paintUsed()`) with the intended logical negation (`!paintUsed()`).
- Part facet counts are now written from the valid indexed facet list. A warning is displayed if this differs from `partNumberOfElements()`.
- Removed unreachable reference/example code after the successful return.

### Compatibility and fallback behavior

- The exported text layout, numeric precision, and output filename suffix remain unchanged.
- GPU support does not require CUDA and can use compatible NVIDIA, AMD, or Intel Direct3D 11 hardware.
- GPU errors never abort a conversion. The converter falls back to parallel CPU batching and then to the original TDFIO part-average calls if necessary.
- If the bulk cache would exceed its safe memory budget, conversion continues using the original scalar TDFIO path.
- The converter remains Windows-specific and now requires the Windows SDK Direct3D 11, DXGI, and D3DCompiler libraries when linking. Library dependencies are declared with `#pragma comment(lib, ...)` in the source.

### Usage

```text
TDF2HDF5.exe [--gpu=auto|on|off] [--no-pause] <input.tdf>
TDF2HDF5.exe --gpu-info
```

Drag-and-drop conversion remains supported and uses `--gpu=auto` behavior.

### Validation status

- Source-level structural checks and an independent Shader Model 5.0 compilation were completed successfully.
- TDFIO method signatures and documented area-averaging behavior were checked against the supplied headers.
- The complete project now includes the TDFIO headers, x64 import library/runtime DLL, Visual Studio project, and a representative `.tdf` test file in the surrounding workspace.
- A full executable build and output-equivalence benchmark remain pending because this machine does not have the MSVC C++ build targets/compiler or Windows SDK installed. The legacy .NET Framework MSBuild cannot build a Visual C++ project by itself.
