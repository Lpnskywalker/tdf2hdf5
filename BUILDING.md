# Building and validating TDF2HDF5

## Prerequisites

- Visual Studio 2019 or Visual Studio Build Tools 2019 with the **Desktop development with C++** workload.
- The MSVC v142 x64 toolset.
- A Windows 10 SDK containing the Direct3D 11, DXGI, and D3DCompiler headers and libraries.

The TDFIO headers, x64 import library, and runtime DLL are already included under `tdfio`.
CUDA is not required.

## Release build

From a Visual Studio developer command prompt:

```bat
msbuild TDF2HDF5.vcxproj /m /p:Configuration=Release /p:Platform=x64
```

The executable and copied TDFIO runtime DLL are written to:

```text
bin\x64\Release\
```

The Release post-build step also publishes these runnable files directly beside this
document:

```text
TDF2HDF5.exe
tdfiodll.dll
```

## Running on a computer without build permissions

The compiler is required only to create the executable. Build the x64 Release
configuration on a permitted Windows build computer, then copy `TDF2HDF5.exe` and
`tdfiodll.dll` into this folder. No GPU SDK or CUDA installation is required on the
computer that runs the converter; GPU acceleration uses Windows Direct3D 11.

From PowerShell in this folder:

```powershell
.\TDF2HDF5.exe --gpu-info
.\TDF2HDF5.exe --gpu=off --no-pause "C:\path\to\input.tdf"
.\TDF2HDF5.exe --gpu=auto --no-pause "C:\path\to\input.tdf"
```

`--gpu=off` is the baseline correctness run. `--gpu=auto` selects a compatible GPU
only when the workload is large enough and falls back safely to the CPU. The converted
text file is created as `<input.tdf>2HDF5.txt` beside the input file.

## Basic validation

```bat
bin\x64\Release\TDF2HDF5.exe --gpu-info
bin\x64\Release\TDF2HDF5.exe --gpu=off --no-pause <input.tdf>
bin\x64\Release\TDF2HDF5.exe --gpu=on --no-pause <input.tdf>
```

For output-equivalence testing, run CPU and GPU modes on separate copies of the same TDF input.
The output's creation-time line will differ and should be excluded from a byte-for-byte comparison.
The console timing summary can be used to compare read, extraction, reduction, and write stages.

## Deployment

Place `tdfiodll.dll` beside `TDF2HDF5.exe`. The project does this automatically after a
successful build. Target machines also need the Microsoft Visual C++ runtime required by
the supplied TDFIO DLL.
