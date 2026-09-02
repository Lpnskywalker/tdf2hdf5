// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// TDF2HDF5.cpp
// Author: Bryan Britt
// Company: Signature Solutions, Inc.
// Original Creation Date: 2025/03/05
// 
// This program converts a ThermoAnalytics MuSES TDF file supplied by drag-and-drop or the
// command line and creates an HDF5-format text file (*.txt) beside the input file. Optional
// Direct3D 11 GPU acceleration is available for validated bulk part reductions.
// This HDF5 format is defined separately in the 'TDF to HDF5 File Format Description.pdf' file
// that should be delivered with this executable, as well as below in comments in a more
// programming way for use and reference within the code.
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

// TDF2HDF5.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
// Output HDF5 Format:
// ~~~~~~~~~~~~
//  1.0 Header
// ~~~~~~~~~~~~
// Line 1: Input TDF File name - char
// Line 2: Date File created YYYYMMDD HH:mm:SS - char
// Line 3: Model dimensions X Y Z (meters) - float *3
// Line 4: Model extents -X -Y -Z +X +Y +Z (meters) - float *6
// Line 5: Scenario heading (deg) - float *1
// ~~~~~~~~~~~~~~~~~~~~~~~~
//  2.0 Environmental Data
// ~~~~~~~~~~~~~~~~~~~~~~~~
// ~~ 2.1 Radiance Bands & Time Steps ~~
// Line 1: Number of Time Steps, nTimeSteps - int *1
// Following section is repeated for nTimeSteps
//     Line 2: Time Step YYYYMMDD HH:mm:SS
// Line 3: Number of Radiance Bands in Model, nRadBands - int *1
// Following section is repeated for nRadBands
//     Line 4: radBandIndex lowerWaveLength (microns) upperWaveLength (microns) - float *3
//     Line 5: Number of Signature Time Steps in this Radiance Band, nSigTimeSteps - int *1
//     Following section is repeated for nSigTimeSteps (which can very per radiance band)
//         Line 6: Time Step YYYYMMDD HH:mm:SS
// ~~ 2.2 Material Data ~~
// Line 1: Number of Materials in Model, nMaterials - int *1
// Following section is repeated for nMaterials
//     Line 2:  Material ID - int *1
//     Line 3:  Material name - char
//     Line 4:  Material Type - int *1
//     Line 5:  Conductivity (W/m-K) - float *1
//     Line 6:  Vertical Conductivity (W/m-K) - float *1
//     Line 7:  Principle Lateral Conductivity (W/m-K) - float *1
//     Line 8:  Density (kg/m^3) - float *1
//     Line 9:  Specific Heat (J/kg-K) - float *1
//     Line 10: Viscosity (kg/m-s) - float *1
//     Line 11: Thickness (meters) - float *1
//     Line 12: Porosity (ratio, unitless) - float *1
//     Line 13: Transmittance (% 0-1, unitless) - float *1
//     Line 14: Reflectance (% 0-1, unitless) - float *1
// ~~ 2.3 Paint & Spectral Paint Data ~~
// Line 1: Number of Paints in Model, nPaints
// Following section is repeated for nPaints
//     Line 2:  Paint ID - int *1
//     Line 3:  Paint Name - char
//     Line 4:  Min Wavelength (microns) - float *1
//     Line 5:  Max Wavelength (microns) - float *1
//     Line 6:  Fresnel Coefficient (units not specified) - float *1
//     Line 7:  Spectral Lobe Width (units not specified) - float *1
//     Line 8:  Solar Absorptivity (units not specified) - float *1
//     Line 9:  Thermal Emissivity (units not specified) - float *1
//     Line 10: Thermal Conductance (W/m-K) - float *1
//     Line 11: Number of Spectral Data Points, nSpectralDataPoints - int *1
//     Following section is repeated for nSpectralDataPoints
//         Line 12: Wavelength (microns) - float *1
//         Line 13: Diffuse Reflectance (units not specified) - float *1
//         Line 14: Spectral Emissivity (units not specified) - float *1
// ~~ 2.4 Surface Conditions ~~
// Line 1: Number of Surface Conditions, nSurfaceConditions - int *1
// Following section is repeated for nSurfaceConditions
//     Line 2: Surface Condition ID - int *1
//     Line 3: Surface Condition Name - char
//     Line 4: Surface Type - int *1
//     Line 5: Emissivity (units not specified) - float *1
//     Line 6: Absorptivity (units not specified) - float *1
// ~~~~~~~~~~~~~~~~~~~
//  3.0 Geometry Data
// ~~~~~~~~~~~~~~~~~~~
// ~~ 3.1 Vertex Data ~~
// Line 1: Number of Vertices in Model, nVerts - int *1
// Following section is repeated for nVerts
//     Line 2: vertexID X Y Z (meters) - float *4
// ~~ 3.2 UVW Texture Data ~~
// Line 1: Number of UVW Coordinates in Model, nTexVerts - int *1
// Following section is repeated for nTexVerts
//     Line 2: uvwCoordinateID U V W (meters) - float *4
// ~~ 3.3 Normal Data ~~
// Line 1: Number of Normals in Model, nNormals - int *1
// Following section is repeated for nNormals
//     Line 2: vertexNormalID X Y Z (meters) - float *4
// ~~ 3.4 Facet Data (TdfElement) ~~
// Line 1: Number of Facets in Model, nFacets - int *1
// Following section is repeated for nFacets
//     Line 2: facetID - int *1
//     Line 3: partID, index of which TdfPart this facet is associated with - int *1
//     Line 4: Number of Vertices for Facet, nVerts
//     Line 5: ind1 ind2 ind3 <ind4> - vertex IDs for facet equal to nVerts - int *3-4
//     Line 6: Number of UVW Coordinates for Facet, nTexCoords
//     Line 7: ind1 ind2 <ind3> <ind4> - uvw texture coordinates for facet equal to nTexCoords - int *2-4
//     Line 8: Number of Normals for Facet, nNormals
//     Line 9: ind1 <ind2> <ind3> <ind4> - normals for facet equal to nNormals - int *1-4
//     Line 10: Number of Physical Temps for this facet, nTimeSteps - int *1
//     Following section is repeated for nTimeSteps
//         Line 11: Physical Temperature (K) - float *1
//     Line 12: Number of Radiance Bands, nRadBands - int *1
//     Following section is repeated for nRadBands
//         Line 13: Number of Time Steps for this Radiance Band, nTimeSteps - int *1
//         Following section is repeated for nTimeSteps
//             Line 14: apparentTemperature (K) radiance (W/m^2-Sr) - float *2
// ~~ 3.5 Part Data (TdfPart) ~~
// Line 1: Number of Parts in Model, nParts
// Following section is repeated for nParts
//     Line 2:  partID - int *1
//     Line 3:  Part Name - char
//     Line 4:  Part Type - int *1
//     Line 5:  Number of Layers in Part, nLayers - int *1
//     Line 6:  Material ID (-999 if n/a) - int *1
//     Line 7:  Surface Condition ID (-999 if n/a) - int *1
//     Line 8:  Paint ID (-999 if n/a) - int *1
//     Line 9:  Part Dimensions X Y Z (meters) - float *3
//     Line 10: Part Extents -X -Y -Z +X +Y +Z (meters) - float *6
//     Line 11: Thickness (meters) - float *1
//     Line 12: Number of Facets associated with this part, nFacets
//     Following section is repeated for nFacets
//         Line 13: facet ID - int *1
//     Line 14: Number of Physical Temperatures, nTimeSteps
//     Following section is repeated for nTimeSteps
//         Line 15: Mean Part Physical Temperature (K) - float *1
//     Line 16: Number of Radiance Bands, nRadBands
//     Following section is repeated for nRadBands
//         Line 17: Number of Time Steps for this Radiance Band, nTimeSteps - int *1
//         Following section is repeated for nTimeSteps
//             Line 18: Mean Part Apparent Temperature (K) Mean Part Radiance (W/m^2-Sr) - float *2

#define NOMINMAX
#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <new>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
//#include <H5Cpp.h>
#include "tdfio/include/tdfio.h"
#include "tdfio/include/tdfenvironment.h"
#include "tdfio/include/tdftime.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;

namespace {

using SteadyClock = std::chrono::steady_clock;

constexpr size_t kOutputBufferBytes = 8ULL * 1024ULL * 1024ULL;
constexpr size_t kAutoGpuMinimumValues = 250000ULL;

enum class GpuMode {
    Auto,
    On,
    Off
};

enum class MetricKind {
    PhysicalTemperature,
    Radiance
};

struct MetricDescriptor {
    MetricKind kind;
    int timeIndex;
    int radianceBand;
    int signatureTimeIndex;
};

struct ProgramOptions {
    std::string inputFilePath;
    GpuMode gpuMode = GpuMode::Auto;
    bool showGpuInfoOnly = false;
    bool pauseAtExit = true;
};

struct TimingEntry {
    std::string name;
    double seconds;
};

class StageProfiler {
public:
    StageProfiler() : totalStart_(SteadyClock::now()) {}

    SteadyClock::time_point startStage() const {
        return SteadyClock::now();
    }

    void finishStage(const std::string& name, SteadyClock::time_point start) {
        const double seconds = std::chrono::duration<double>(SteadyClock::now() - start).count();
        entries_.push_back({ name, seconds });
        std::cout << "[Timing] " << name << ": " << std::fixed << std::setprecision(3)
                  << seconds << " s\n";
    }

    void printSummary() const {
        const double totalSeconds =
            std::chrono::duration<double>(SteadyClock::now() - totalStart_).count();
        std::cout << "\nTiming summary:\n";
        for (const TimingEntry& entry : entries_) {
            const double percentage = totalSeconds > 0.0 ? (entry.seconds / totalSeconds) * 100.0 : 0.0;
            std::cout << "  " << std::left << std::setw(32) << entry.name
                      << std::right << std::fixed << std::setprecision(3) << entry.seconds
                      << " s  (" << std::setprecision(1) << percentage << "%)\n";
        }
        std::cout << "  " << std::left << std::setw(32) << "Total"
                  << std::right << std::fixed << std::setprecision(3) << totalSeconds << " s\n";
    }

private:
    SteadyClock::time_point totalStart_;
    std::vector<TimingEntry> entries_;
};

struct GpuAdapterInfo {
    ComPtr<IDXGIAdapter1> adapter;
    std::string name;
    std::string driverVersion;
    size_t dedicatedVideoMemory = 0;
    size_t sharedSystemMemory = 0;
    UINT vendorId = 0;
    UINT deviceId = 0;
    bool software = false;
};

std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return text;
}

const char* gpuModeName(GpuMode mode) {
    switch (mode) {
    case GpuMode::On:
        return "on";
    case GpuMode::Off:
        return "off";
    default:
        return "auto";
    }
}

void printUsage() {
    std::cout
        << "Usage: TDF2HDF5.exe [--gpu=auto|on|off] [--no-pause] <input.tdf>\n"
        << "       TDF2HDF5.exe --gpu-info\n\n"
        << "  --gpu=auto  Use a compatible GPU for sufficiently large bulk reductions (default).\n"
        << "  --gpu=on    Request GPU reductions; fall back safely if unavailable or validation fails.\n"
        << "  --gpu=off   Disable GPU use. Parallel CPU batching remains available.\n"
        << "  --gpu-info  List detected graphics adapters and exit.\n"
        << "  --no-pause  Do not wait for Enter before exiting (recommended for batch jobs).\n";
}

bool parseOptions(int argc, char* argv[], ProgramOptions& options, std::string& error) {
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        const std::string lowerArgument = toLower(argument);
        if (lowerArgument == "--help" || lowerArgument == "-h" || lowerArgument == "/?") {
            printUsage();
            return false;
        }
        if (lowerArgument == "--gpu-info") {
            options.showGpuInfoOnly = true;
            options.pauseAtExit = false;
            continue;
        }
        if (lowerArgument == "--no-pause") {
            options.pauseAtExit = false;
            continue;
        }
        if (lowerArgument == "--gpu") {
            options.gpuMode = GpuMode::On;
            continue;
        }
        if (lowerArgument == "--no-gpu") {
            options.gpuMode = GpuMode::Off;
            continue;
        }
        if (lowerArgument.rfind("--gpu=", 0) == 0) {
            const std::string value = lowerArgument.substr(6);
            if (value == "auto") {
                options.gpuMode = GpuMode::Auto;
            }
            else if (value == "on") {
                options.gpuMode = GpuMode::On;
            }
            else if (value == "off") {
                options.gpuMode = GpuMode::Off;
            }
            else {
                error = "Invalid GPU mode: " + value;
                return false;
            }
            continue;
        }
        if (!argument.empty() && argument[0] == '-') {
            error = "Unknown option: " + argument;
            return false;
        }
        if (!options.inputFilePath.empty()) {
            error = "Only one input TDF file can be converted at a time.";
            return false;
        }
        options.inputFilePath = argument;
    }

    if (!options.showGpuInfoOnly && options.inputFilePath.empty()) {
        error = "No input TDF file was provided.";
        return false;
    }
    return true;
}

std::string wideToUtf8(const wchar_t* value) {
    if (value == nullptr || *value == L'\0') {
        return {};
    }
    const int size = WideCharToMultiByte(CP_UTF8, 0, value, -1, nullptr, 0, nullptr, nullptr);
    if (size <= 1) {
        return {};
    }
    std::string result(static_cast<size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value, -1, &result[0], size, nullptr, nullptr);
    result.pop_back();
    return result;
}

std::string formatBytes(size_t bytes) {
    const double gib = static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(gib >= 10.0 ? 1 : 2) << gib << " GiB";
    return stream.str();
}

std::string getDriverVersion(IDXGIAdapter1* adapter) {
    LARGE_INTEGER version = {};
    if (adapter == nullptr || FAILED(adapter->CheckInterfaceSupport(__uuidof(IDXGIDevice), &version))) {
        return "unavailable";
    }
    std::ostringstream stream;
    stream << HIWORD(version.HighPart) << '.' << LOWORD(version.HighPart) << '.'
           << HIWORD(version.LowPart) << '.' << LOWORD(version.LowPart);
    return stream.str();
}

std::vector<GpuAdapterInfo> enumerateGpuAdapters(std::string& error) {
    std::vector<GpuAdapterInfo> adapters;
    ComPtr<IDXGIFactory1> factory;
    const HRESULT factoryResult = CreateDXGIFactory1(IID_PPV_ARGS(factory.GetAddressOf()));
    if (FAILED(factoryResult)) {
        std::ostringstream stream;
        stream << "CreateDXGIFactory1 failed (HRESULT 0x" << std::hex << factoryResult << ')';
        error = stream.str();
        return adapters;
    }

    for (UINT adapterIndex = 0;; ++adapterIndex) {
        ComPtr<IDXGIAdapter1> adapter;
        const HRESULT result = factory->EnumAdapters1(adapterIndex, adapter.GetAddressOf());
        if (result == DXGI_ERROR_NOT_FOUND) {
            break;
        }
        if (FAILED(result)) {
            continue;
        }

        DXGI_ADAPTER_DESC1 description = {};
        if (FAILED(adapter->GetDesc1(&description))) {
            continue;
        }

        GpuAdapterInfo info;
        info.adapter = adapter;
        info.name = wideToUtf8(description.Description);
        info.driverVersion = getDriverVersion(adapter.Get());
        info.dedicatedVideoMemory = description.DedicatedVideoMemory;
        info.sharedSystemMemory = description.SharedSystemMemory;
        info.vendorId = description.VendorId;
        info.deviceId = description.DeviceId;
        info.software = (description.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) != 0;
        adapters.push_back(std::move(info));
    }
    return adapters;
}

void printGpuAdapters(const std::vector<GpuAdapterInfo>& adapters, const std::string& enumerationError) {
    std::cout << "Graphics adapters:\n";
    if (adapters.empty()) {
        std::cout << "  None detected";
        if (!enumerationError.empty()) {
            std::cout << " (" << enumerationError << ')';
        }
        std::cout << "\n";
        return;
    }

    for (size_t index = 0; index < adapters.size(); ++index) {
        const GpuAdapterInfo& adapter = adapters[index];
        std::cout << "  [" << index << "] " << adapter.name
                  << (adapter.software ? " (software)" : "") << "\n"
                  << "      Dedicated VRAM: " << formatBytes(adapter.dedicatedVideoMemory)
                  << ", shared memory: " << formatBytes(adapter.sharedSystemMemory) << "\n"
                  << "      Vendor/Device: 0x" << std::hex << std::uppercase << adapter.vendorId
                  << "/0x" << adapter.deviceId << std::dec << std::nouppercase
                  << ", driver: " << adapter.driverVersion << "\n";
    }
}

const GpuAdapterInfo* selectGpuAdapter(const std::vector<GpuAdapterInfo>& adapters) {
    const GpuAdapterInfo* selected = nullptr;
    for (const GpuAdapterInfo& adapter : adapters) {
        if (adapter.software) {
            continue;
        }
        if (selected == nullptr || adapter.dedicatedVideoMemory > selected->dedicatedVideoMemory) {
            selected = &adapter;
        }
    }
    return selected;
}

bool checkedProduct(size_t left, size_t right, size_t& result) {
    if (left != 0 && right > std::numeric_limits<size_t>::max() / left) {
        return false;
    }
    result = left * right;
    return true;
}

size_t batchMemoryLimit() {
    MEMORYSTATUSEX memoryStatus = {};
    memoryStatus.dwLength = sizeof(memoryStatus);
    if (!GlobalMemoryStatusEx(&memoryStatus)) {
        return 512ULL * 1024ULL * 1024ULL;
    }
    const size_t oneThirdAvailable = static_cast<size_t>(memoryStatus.ullAvailPhys / 3ULL);
    return std::min<size_t>(oneThirdAvailable, 2ULL * 1024ULL * 1024ULL * 1024ULL);
}

void computePartMeansCpuParallel(
    const std::vector<float>& facetValues,
    const std::vector<float>& facetAreas,
    size_t metricCount,
    const std::vector<uint32_t>& partOffsets,
    const std::vector<uint32_t>& partFacetIndices,
    std::vector<float>& means) {
    const size_t partCount = partOffsets.empty() ? 0 : partOffsets.size() - 1;
    size_t outputCount = 0;
    if (!checkedProduct(partCount, metricCount, outputCount)) {
        means.clear();
        return;
    }
    means.assign(outputCount, std::numeric_limits<float>::quiet_NaN());
    if (outputCount == 0) {
        return;
    }

    std::atomic<size_t> nextOutput{ 0 };
    const unsigned int hardwareThreads = std::max(1U, std::thread::hardware_concurrency());
    const unsigned int threadCount = static_cast<unsigned int>(
        std::min<size_t>(hardwareThreads, outputCount));
    std::vector<std::thread> workers;
    workers.reserve(threadCount);
    for (unsigned int threadIndex = 0; threadIndex < threadCount; ++threadIndex) {
        workers.emplace_back([&]() {
            constexpr size_t chunkSize = 32;
            for (;;) {
                const size_t chunkBegin = nextOutput.fetch_add(chunkSize);
                if (chunkBegin >= outputCount) {
                    break;
                }
                const size_t chunkEnd = std::min(outputCount, chunkBegin + chunkSize);
                for (size_t outputIndex = chunkBegin; outputIndex < chunkEnd; ++outputIndex) {
                    const size_t partIndex = outputIndex / metricCount;
                    const size_t metricIndex = outputIndex % metricCount;
                    double weightedSum = 0.0;
                    double areaSum = 0.0;
                    for (uint32_t offset = partOffsets[partIndex];
                         offset < partOffsets[partIndex + 1]; ++offset) {
                        const size_t facetIndex = partFacetIndices[offset];
                        const float value = facetValues[facetIndex * metricCount + metricIndex];
                        const float area = facetAreas[facetIndex];
                        if (std::isfinite(value) && value >= 0.0f &&
                            std::isfinite(area) && area > 0.0f) {
                            weightedSum += static_cast<double>(value) * static_cast<double>(area);
                            areaSum += static_cast<double>(area);
                        }
                    }
                    if (areaSum > 0.0) {
                        means[outputIndex] = static_cast<float>(weightedSum / areaSum);
                    }
                }
            }
        });
    }
    for (std::thread& worker : workers) {
        worker.join();
    }
}

bool createStructuredBuffer(
    ID3D11Device* device,
    const void* initialData,
    size_t byteCount,
    UINT elementStride,
    UINT bindFlags,
    ComPtr<ID3D11Buffer>& buffer,
    std::string& error) {
    if (byteCount == 0 || byteCount > static_cast<size_t>(std::numeric_limits<UINT>::max())) {
        error = "GPU buffer size is zero or exceeds the Direct3D 11 limit.";
        return false;
    }
    D3D11_BUFFER_DESC description = {};
    description.ByteWidth = static_cast<UINT>(byteCount);
    description.Usage = D3D11_USAGE_DEFAULT;
    description.BindFlags = bindFlags;
    description.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    description.StructureByteStride = elementStride;
    D3D11_SUBRESOURCE_DATA data = {};
    data.pSysMem = initialData;
    const HRESULT result = device->CreateBuffer(
        &description, initialData == nullptr ? nullptr : &data, buffer.GetAddressOf());
    if (FAILED(result)) {
        std::ostringstream stream;
        stream << "CreateBuffer failed (HRESULT 0x" << std::hex << result << ')';
        error = stream.str();
        return false;
    }
    return true;
}

bool computePartMeansGpu(
    const GpuAdapterInfo& adapter,
    const std::vector<float>& facetValues,
    const std::vector<float>& facetAreas,
    size_t metricCount,
    const std::vector<uint32_t>& partOffsets,
    const std::vector<uint32_t>& partFacetIndices,
    std::vector<float>& means,
    std::string& error) {
    const size_t partCount = partOffsets.empty() ? 0 : partOffsets.size() - 1;
    size_t outputCount = 0;
    if (!checkedProduct(partCount, metricCount, outputCount) || outputCount == 0 ||
        facetAreas.size() != facetValues.size() / metricCount) {
        error = "There are no bulk values to process on the GPU.";
        return false;
    }
    if (facetValues.size() > std::numeric_limits<UINT>::max() / sizeof(float) ||
        facetAreas.size() > std::numeric_limits<UINT>::max() / sizeof(float) ||
        partOffsets.size() > std::numeric_limits<UINT>::max() / sizeof(uint32_t) ||
        outputCount > std::numeric_limits<UINT>::max() / sizeof(float)) {
        error = "The bulk dataset exceeds the Direct3D 11 single-buffer limit.";
        return false;
    }

    const D3D_FEATURE_LEVEL requestedLevels[] = {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0
    };
    D3D_FEATURE_LEVEL createdLevel = D3D_FEATURE_LEVEL_11_0;
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    HRESULT result = D3D11CreateDevice(
        adapter.adapter.Get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr, 0,
        requestedLevels, static_cast<UINT>(sizeof(requestedLevels) / sizeof(requestedLevels[0])),
        D3D11_SDK_VERSION,
        device.GetAddressOf(), &createdLevel, context.GetAddressOf());
    if (result == E_INVALIDARG) {
        result = D3D11CreateDevice(
            adapter.adapter.Get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr, 0,
            &requestedLevels[1], 1, D3D11_SDK_VERSION,
            device.GetAddressOf(), &createdLevel, context.GetAddressOf());
    }
    if (FAILED(result) || createdLevel < D3D_FEATURE_LEVEL_11_0) {
        std::ostringstream stream;
        stream << "Direct3D 11 compute device creation failed (HRESULT 0x" << std::hex << result << ')';
        error = stream.str();
        return false;
    }

    static constexpr char shaderSource[] = R"HLSL(
cbuffer Parameters : register(b0)
{
    uint facetCount;
    uint metricCount;
    uint partCount;
    uint baseIndex;
};

StructuredBuffer<float> FacetValues : register(t0);
StructuredBuffer<float> FacetAreas : register(t1);
StructuredBuffer<uint> PartOffsets : register(t2);
StructuredBuffer<uint> PartFacetIndices : register(t3);
RWStructuredBuffer<float> PartMeans : register(u0);

[numthreads(64, 1, 1)]
void main(uint3 dispatchThreadId : SV_DispatchThreadID)
{
    uint outputIndex = baseIndex + dispatchThreadId.x;
    uint outputCount = partCount * metricCount;
    if (outputIndex >= outputCount)
        return;

    uint partIndex = outputIndex / metricCount;
    uint metricIndex = outputIndex % metricCount;
    uint beginOffset = PartOffsets[partIndex];
    uint endOffset = PartOffsets[partIndex + 1];
    float weightedSum = 0.0f;
    float areaSum = 0.0f;
    for (uint offset = beginOffset; offset < endOffset; ++offset)
    {
        uint facetIndex = PartFacetIndices[offset];
        if (facetIndex >= facetCount)
            continue;
        float value = FacetValues[facetIndex * metricCount + metricIndex];
        float area = FacetAreas[facetIndex];
        if (!isnan(value) && !isinf(value) && value >= 0.0f &&
            !isnan(area) && !isinf(area) && area > 0.0f)
        {
            weightedSum += value * area;
            areaSum += area;
        }
    }
    PartMeans[outputIndex] = areaSum <= 0.0f ? asfloat(0x7fc00000) : weightedSum / areaSum;
}
)HLSL";

    ComPtr<ID3DBlob> shaderBlob;
    ComPtr<ID3DBlob> errorBlob;
    result = D3DCompile(
        shaderSource, sizeof(shaderSource) - 1, "TDF2HDF5_BulkMeans", nullptr, nullptr,
        "main", "cs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0,
        shaderBlob.GetAddressOf(), errorBlob.GetAddressOf());
    if (FAILED(result)) {
        error = "Compute shader compilation failed";
        if (errorBlob != nullptr) {
            error += ": ";
            error.append(static_cast<const char*>(errorBlob->GetBufferPointer()), errorBlob->GetBufferSize());
        }
        return false;
    }

    ComPtr<ID3D11ComputeShader> shader;
    result = device->CreateComputeShader(
        shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), nullptr, shader.GetAddressOf());
    if (FAILED(result)) {
        error = "Unable to create the Direct3D compute shader.";
        return false;
    }

    const uint32_t dummyFacetIndex = 0;
    const void* facetIndexData = partFacetIndices.empty()
        ? static_cast<const void*>(&dummyFacetIndex)
        : static_cast<const void*>(partFacetIndices.data());
    const size_t facetIndexCount = std::max<size_t>(1, partFacetIndices.size());
    ComPtr<ID3D11Buffer> valuesBuffer;
    ComPtr<ID3D11Buffer> areasBuffer;
    ComPtr<ID3D11Buffer> offsetsBuffer;
    ComPtr<ID3D11Buffer> indicesBuffer;
    ComPtr<ID3D11Buffer> outputBuffer;
    if (!createStructuredBuffer(device.Get(), facetValues.data(), facetValues.size() * sizeof(float),
            sizeof(float), D3D11_BIND_SHADER_RESOURCE, valuesBuffer, error) ||
        !createStructuredBuffer(device.Get(), facetAreas.data(), facetAreas.size() * sizeof(float),
            sizeof(float), D3D11_BIND_SHADER_RESOURCE, areasBuffer, error) ||
        !createStructuredBuffer(device.Get(), partOffsets.data(), partOffsets.size() * sizeof(uint32_t),
            sizeof(uint32_t), D3D11_BIND_SHADER_RESOURCE, offsetsBuffer, error) ||
        !createStructuredBuffer(device.Get(), facetIndexData, facetIndexCount * sizeof(uint32_t),
            sizeof(uint32_t), D3D11_BIND_SHADER_RESOURCE, indicesBuffer, error) ||
        !createStructuredBuffer(device.Get(), nullptr, outputCount * sizeof(float),
            sizeof(float), D3D11_BIND_UNORDERED_ACCESS, outputBuffer, error)) {
        return false;
    }

    auto createSrv = [&](ID3D11Buffer* buffer, UINT elementCount, ComPtr<ID3D11ShaderResourceView>& view) {
        D3D11_SHADER_RESOURCE_VIEW_DESC description = {};
        description.Format = DXGI_FORMAT_UNKNOWN;
        description.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        description.Buffer.FirstElement = 0;
        description.Buffer.NumElements = elementCount;
        return device->CreateShaderResourceView(buffer, &description, view.GetAddressOf());
    };

    ComPtr<ID3D11ShaderResourceView> valuesView;
    ComPtr<ID3D11ShaderResourceView> areasView;
    ComPtr<ID3D11ShaderResourceView> offsetsView;
    ComPtr<ID3D11ShaderResourceView> indicesView;
    if (FAILED(createSrv(valuesBuffer.Get(), static_cast<UINT>(facetValues.size()), valuesView)) ||
        FAILED(createSrv(areasBuffer.Get(), static_cast<UINT>(facetAreas.size()), areasView)) ||
        FAILED(createSrv(offsetsBuffer.Get(), static_cast<UINT>(partOffsets.size()), offsetsView)) ||
        FAILED(createSrv(indicesBuffer.Get(), static_cast<UINT>(facetIndexCount), indicesView))) {
        error = "Unable to create GPU input views.";
        return false;
    }

    D3D11_UNORDERED_ACCESS_VIEW_DESC outputViewDescription = {};
    outputViewDescription.Format = DXGI_FORMAT_UNKNOWN;
    outputViewDescription.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
    outputViewDescription.Buffer.FirstElement = 0;
    outputViewDescription.Buffer.NumElements = static_cast<UINT>(outputCount);
    ComPtr<ID3D11UnorderedAccessView> outputView;
    if (FAILED(device->CreateUnorderedAccessView(
            outputBuffer.Get(), &outputViewDescription, outputView.GetAddressOf()))) {
        error = "Unable to create the GPU output view.";
        return false;
    }

    struct ShaderParameters {
        uint32_t facetCount;
        uint32_t metricCount;
        uint32_t partCount;
        uint32_t baseIndex;
    };
    D3D11_BUFFER_DESC parameterDescription = {};
    parameterDescription.ByteWidth = sizeof(ShaderParameters);
    parameterDescription.Usage = D3D11_USAGE_DEFAULT;
    parameterDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    ComPtr<ID3D11Buffer> parameterBuffer;
    if (FAILED(device->CreateBuffer(&parameterDescription, nullptr, parameterBuffer.GetAddressOf()))) {
        error = "Unable to create the GPU parameter buffer.";
        return false;
    }

    ID3D11ShaderResourceView* inputViews[] = {
        valuesView.Get(), areasView.Get(), offsetsView.Get(), indicesView.Get()
    };
    ID3D11UnorderedAccessView* unorderedViews[] = { outputView.Get() };
    ID3D11Buffer* constantBuffers[] = { parameterBuffer.Get() };
    context->CSSetShader(shader.Get(), nullptr, 0);
    context->CSSetShaderResources(
        0, static_cast<UINT>(sizeof(inputViews) / sizeof(inputViews[0])), inputViews);
    context->CSSetUnorderedAccessViews(0, 1, unorderedViews, nullptr);
    context->CSSetConstantBuffers(0, 1, constantBuffers);

    constexpr uint32_t threadsPerGroup = 64;
    constexpr uint32_t maxGroupsPerDispatch = 65535;
    constexpr uint32_t maxOutputsPerDispatch = threadsPerGroup * maxGroupsPerDispatch;
    size_t baseIndex = 0;
    while (baseIndex < outputCount) {
        const uint32_t remaining = static_cast<uint32_t>(
            std::min<size_t>(outputCount - baseIndex, maxOutputsPerDispatch));
        const ShaderParameters parameters = {
            static_cast<uint32_t>(facetValues.size() / metricCount),
            static_cast<uint32_t>(metricCount),
            static_cast<uint32_t>(partCount),
            static_cast<uint32_t>(baseIndex)
        };
        context->UpdateSubresource(parameterBuffer.Get(), 0, nullptr, &parameters, 0, 0);
        context->Dispatch((remaining + threadsPerGroup - 1) / threadsPerGroup, 1, 1);
        baseIndex += remaining;
    }

    ID3D11ShaderResourceView* nullInputViews[] = { nullptr, nullptr, nullptr, nullptr };
    ID3D11UnorderedAccessView* nullOutputViews[] = { nullptr };
    context->CSSetShaderResources(0, 4, nullInputViews);
    context->CSSetUnorderedAccessViews(0, 1, nullOutputViews, nullptr);

    D3D11_BUFFER_DESC stagingDescription = {};
    outputBuffer->GetDesc(&stagingDescription);
    stagingDescription.Usage = D3D11_USAGE_STAGING;
    stagingDescription.BindFlags = 0;
    stagingDescription.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    stagingDescription.MiscFlags = 0;
    stagingDescription.StructureByteStride = 0;
    ComPtr<ID3D11Buffer> stagingBuffer;
    if (FAILED(device->CreateBuffer(&stagingDescription, nullptr, stagingBuffer.GetAddressOf()))) {
        error = "Unable to create the GPU readback buffer.";
        return false;
    }
    context->CopyResource(stagingBuffer.Get(), outputBuffer.Get());

    D3D11_MAPPED_SUBRESOURCE mapped = {};
    result = context->Map(stagingBuffer.Get(), 0, D3D11_MAP_READ, 0, &mapped);
    if (FAILED(result)) {
        error = "Unable to read the GPU results.";
        return false;
    }
    means.resize(outputCount);
    std::memcpy(means.data(), mapped.pData, outputCount * sizeof(float));
    context->Unmap(stagingBuffer.Get(), 0);
    return true;
}

bool nearlyEqual(float actual, float expected) {
    if (std::isnan(actual) || std::isnan(expected)) {
        return std::isnan(actual) && std::isnan(expected);
    }
    if (!std::isfinite(actual) || !std::isfinite(expected)) {
        return actual == expected;
    }
    const float scale = std::max(1.0f, std::abs(expected));
    return std::abs(actual - expected) <= 1.0e-5f * scale;
}

float referencePartMetric(
    TdfIO* tdfData,
    int partId,
    const MetricDescriptor& metric) {
    switch (metric.kind) {
    case MetricKind::PhysicalTemperature:
        return tdfData->averagePartTemperatureFace(partId, metric.timeIndex, TDF::Front);
    case MetricKind::Radiance:
        return tdfData->averagePartRadiance(
            partId, metric.radianceBand, metric.signatureTimeIndex, TDF::Front);
    }
    return std::numeric_limits<float>::quiet_NaN();
}

bool validateBulkMeans(
    TdfIO* tdfData,
    const std::vector<int>& partIds,
    const std::vector<uint32_t>& partOffsets,
    const std::vector<MetricDescriptor>& metrics,
    const std::vector<float>& means,
    std::string& error) {
    if (metrics.empty() || partIds.empty()) {
        return true;
    }

    size_t expectedMeanCount = 0;
    if (!checkedProduct(partIds.size(), metrics.size(), expectedMeanCount) ||
        means.size() != expectedMeanCount || partOffsets.size() != partIds.size() + 1ULL) {
        error = "bulk mean result dimensions are invalid";
        return false;
    }

    std::vector<size_t> metricSamples = {
        0,
        metrics.size() / 4,
        metrics.size() / 2,
        (metrics.size() * 3) / 4,
        metrics.size() - 1
    };
    std::sort(metricSamples.begin(), metricSamples.end());
    metricSamples.erase(std::unique(metricSamples.begin(), metricSamples.end()), metricSamples.end());

    std::vector<std::pair<size_t, size_t>> partCandidates;
    partCandidates.reserve(partIds.size());
    for (size_t partIndex = 0; partIndex < partIds.size(); ++partIndex) {
        const size_t facetCount = partOffsets[partIndex + 1] - partOffsets[partIndex];
        if (facetCount != 0 && tdfData->validPartID(partIds[partIndex])) {
            partCandidates.emplace_back(facetCount, partIndex);
        }
    }
    std::sort(partCandidates.begin(), partCandidates.end(),
        [](const std::pair<size_t, size_t>& left, const std::pair<size_t, size_t>& right) {
            return left.first > right.first;
        });

    const size_t checkedPartCount = std::min<size_t>(3, partCandidates.size());
    for (size_t candidateIndex = 0; candidateIndex < checkedPartCount; ++candidateIndex) {
        const size_t partIndex = partCandidates[candidateIndex].second;
        if (!tdfData->partHasGeometry(partIds[partIndex])) {
            continue;
        }
        for (size_t metricIndex : metricSamples) {
            const float expected = referencePartMetric(tdfData, partIds[partIndex], metrics[metricIndex]);
            const float actual = means[partIndex * metrics.size() + metricIndex];
            if (!nearlyEqual(actual, expected)) {
                std::ostringstream stream;
                stream << "bulk mean validation differed for part " << partIds[partIndex]
                       << ", metric " << metricIndex << " (bulk=" << actual
                       << ", TDFIO=" << expected << ')';
                error = stream.str();
                return false;
            }
        }
    }
    return true;
}

bool shouldReportProgress(int index, int total) {
    if (total <= 0) {
        return false;
    }
    const int interval = std::max(1, total / 100);
    return index % interval == 0;
}

void pauseIfRequested(bool pauseAtExit) {
    if (!pauseAtExit) {
        return;
    }
    std::cout << "Press enter to exit...\n";
    std::cin.get();
}

} // namespace

int main(int argc, char* argv[]) {
    std::ios_base::sync_with_stdio(false);
    StageProfiler profiler;
    ProgramOptions options;
    std::string optionError;
    if (!parseOptions(argc, argv, options, optionError)) {
        if (!optionError.empty()) {
            std::cerr << optionError << "\n\n";
            printUsage();
            return 1;
        }
        return 0;
    }

    std::string gpuEnumerationError;
    const std::vector<GpuAdapterInfo> gpuAdapters = enumerateGpuAdapters(gpuEnumerationError);
    printGpuAdapters(gpuAdapters, gpuEnumerationError);
    if (options.showGpuInfoOnly) {
        return gpuAdapters.empty() ? 1 : 0;
    }
    const GpuAdapterInfo* selectedGpu = selectGpuAdapter(gpuAdapters);
    std::cout << "GPU acceleration mode: " << gpuModeName(options.gpuMode) << "\n";
    if (selectedGpu != nullptr) {
        std::cout << "Preferred compute adapter: " << selectedGpu->name << "\n";
    }
    else {
        std::cout << "Preferred compute adapter: none; CPU fallback will be used\n";
    }

    const std::string inputFilePath = options.inputFilePath;
    std::cout << "Processing file: " << inputFilePath << "\n";

    // Preserve the construction pattern required by the existing proprietary TDFIO API.
    TdfIO* tdfData = new TdfIO;

    // Attempt to read input file
    auto stageStart = profiler.startStage();
    TDF::TdfStatus status = tdfData->readFile(inputFilePath.c_str());
    profiler.finishStage("Read TDF structure", stageStart);

    // Check status to see if reading was successful
    if (status != TDF::Success) {
        std::cout << "TDFIO Library failed on readFile call, nothing read, exiting\n";
        pauseIfRequested(options.pauseAtExit);
        return 2;
    }

    // To read needed data from TDF file, need to clear and read the environmental resuts and signature results 
    //  (not really sure why, or what this does tbh, holdover from Jody code)
    stageStart = profiler.startStage();
    tdfData->clearResults();
    tdfData->clearSignatureResults();
    status = tdfData->readResults();
    if (status != TDF::Success) {
        std::cout << "TDFIO Library failed on readResults call, nothing read, exiting\n";
        pauseIfRequested(options.pauseAtExit);
        return 3;
    }
    status = tdfData->readSignatureResults();
    if (status != TDF::Success) {
        std::cout << "TDFIO Library failed on readSignatureResults call, nothing read, exiting\n";
        pauseIfRequested(options.pauseAtExit);
        return 4;
    }
    profiler.finishStage("Read TDF result arrays", stageStart);

    // Attempt to create and open output text file
    //size_t pos = inputFilePath.find_last_of("\\/");
    //std::string directory = (pos == std::string::npos) ? "" : inputFilePath.substr(0, pos);
    //std::string directory = getDirectory(inputFilename);
    //std::string outputFilePath = directory + "\\output.txt"; // Combine directory with output.txt
    std::string outputFile = inputFilePath + "2HDF5.txt";
    // Install a large user buffer before opening the text stream to reduce small writes.
    std::vector<char> outputBuffer(kOutputBufferBytes);
    std::ofstream fid;
    fid.rdbuf()->pubsetbuf(outputBuffer.data(), static_cast<std::streamsize>(outputBuffer.size()));
    fid.open(outputFile, std::ios::out);
    if (!fid.is_open()) {
        std::cout << "Error opening output file: " << outputFile << "\n";
        pauseIfRequested(options.pauseAtExit);
        return 5;
    }

    // Suppress output from TDFIO library to stderr by redirecting it to /dev/null
    // This is done because some functions in the Tdfio library (for us specifically, averagePartRadiance)
    // have no way to check if they will succeed or fail before calling them, and print
    // error messages to our terminal window when they fail
    FILE* errorFile = nullptr;
    if (freopen_s(&errorFile, "error_log.txt", "w", stderr) != 0) {
        std::cout << "Failed to redirect stderr to file\n";
        pauseIfRequested(options.pauseAtExit);
        return 1;
    }
    
    // Variables to control output formatting
    std::streamsize usePrecision = 7;
    float defFloatReturn = 0;
    int percentage;
    fid << std::fixed << std::setprecision(usePrecision);
    stageStart = profiler.startStage();

    // BB 8/25/2025 - At Richard's request, want to only write out time steps and physical temps per facet
    //  for time steps that align with signature time steps. The rationale is that when they run MuSES, they
    //  might have time steps every 15 minutes for many hours to review how things look, but then they only
    //  pick a few times for signatures out of those times, so those chosen signature times are the only
    //  ones that they will ever care about the data for.
    // To make this is easy as posible, times are all pulled as floating point values regardless of environment
    // so just going to pull all time steps and all signature time steps and compare them with rounding to see
    // which time steps line up with signature times, and build a deck of those time indexes and then just only
    // operate on those indices in the existing loops below
    // ~~~~~~~~~~~~~~~~~~~~~
    // Time Step Comparison
    // ~~~~~~~~~~~~~~~~~~~~~
    // Pull normal time steps
    int basenTimeSteps = tdfData->timeStepCount();
    if (basenTimeSteps < 1) {
        std::cout << "TDFIO reports that there are no time steps in the TDF file, exiting" << '\n';
        fid.close();
        pauseIfRequested(options.pauseAtExit);
        return 6;
    }
    std::vector<double> baseTimeSteps;
    for (auto j = 0; j < basenTimeSteps; j++) {
        baseTimeSteps.push_back(tdfData->time(j));
    }
    // Pull radiance bands and signature time steps
    int nRadBands = tdfData->radianceBandCount();
    int nSigTimeSteps;
    std::vector<int> nSigTimesPerRadBand;
    std::vector<double> sigTimeSteps;
    if (nRadBands < 1) {
        std::cout << "TDFIO reports that there are no radiance bands in the TDF file, exiting" << '\n';
        fid.close();
        pauseIfRequested(options.pauseAtExit);
        return 7;
    }
    for (auto j = 0; j < nRadBands; j++) {
        nSigTimeSteps = tdfData->signatureTimeStepCount(j);
        nSigTimesPerRadBand.push_back(nSigTimeSteps);
        if (nSigTimeSteps >= 1) {
            for (auto k = 0; k < nSigTimeSteps; k++) {
                sigTimeSteps.push_back(tdfData->signatureTime(j, k));
            }
        }
    }
    // Create a set of rounded values from sigTimeSteps for 0(1) lookup
    double roundPrecision = 1000.0;
    std::unordered_set<double> sigSet;
    for (const double& value : sigTimeSteps) {
        // Round to 4 decimals by multiplying and dividing by 1E3 (1k)
        sigSet.insert(std::round(value * roundPrecision) / roundPrecision);
    }
    /* below modifies baseTimeSteps to only contain entries that match sigTimeSteps rounded to 4 decimals, but we actually want the indices that match instead
    // Use remove_if with erase to filter baseTimeSteps
    baseTimeSteps.erase(
        std::remove_if(baseTimeSteps.begin(), baseTimeSteps.end(),
            [&sigSet](const double& value) {
                return sigSet.find(std::round(value * roundPrecision) / roundPrecision) == sigSet.end();
            }),
        baseTimeSteps.end()
    );*/
    std::vector<int> useTimeStepInds;
    for (int j = 0; j < static_cast<int>(baseTimeSteps.size()); j++) {
        if (sigSet.find(std::round(baseTimeSteps[j] * roundPrecision) / roundPrecision) != sigSet.end()) {
            useTimeStepInds.push_back(j);
        }
    }
    int nTimeSteps = static_cast<int>(useTimeStepInds.size());
    std::vector<MetricDescriptor> metricLayout;
    metricLayout.reserve(static_cast<size_t>(nTimeSteps) + sigTimeSteps.size());
    for (int timeIndex : useTimeStepInds) {
        metricLayout.push_back({ MetricKind::PhysicalTemperature, timeIndex, -1, -1 });
    }
    std::vector<size_t> signatureMetricBase(static_cast<size_t>(nRadBands));
    for (int bandIndex = 0; bandIndex < nRadBands; ++bandIndex) {
        signatureMetricBase[bandIndex] = metricLayout.size();
        for (int signatureIndex = 0; signatureIndex < nSigTimesPerRadBand[bandIndex]; ++signatureIndex) {
            metricLayout.push_back({ MetricKind::Radiance, -1, bandIndex, signatureIndex });
        }
    }
    // Write update to console
    std::cout << "# Signature Time Steps: " << sigTimeSteps.size() << '\n';
    std::cout << "Time Steps reduced from " << basenTimeSteps << " to " << nTimeSteps << '\n';
    std::cout << "Bulk metric width: " << metricLayout.size() << " values per facet\n";
    profiler.finishStage("Match output time steps", stageStart);
    stageStart = profiler.startStage();

    // ~~~~~~~~~~~~
    //  1.0 Header
    // ~~~~~~~~~~~~
    // Write progress to console
    std::cout << "Writing 1.0 Header data" << '\n';
    std::flush(std::cout);
    // Line 1: Input TDF File name - char
    fid << inputFilePath << '\n';
    // Line 2: Date File created YYYYMMDD HH:mm:SS - char
    // Get current time as a system time point
    auto now = std::chrono::system_clock::now();
    // Convert to time_t (C-style time)
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    // Conver to tm structure (local time)
    std::tm now_tm;
    if (localtime_s(&now_tm, &now_time) != 0) {
        // Failed to convert
        fid << "Failed to create local time" << '\n';
    }
    else {
        // Use a stringstream to format the time
        std::ostringstream oss;
        oss << std::put_time(&now_tm, "%Y%m%d %H:%M:%S"); // Format as "YYYYMMDD HH:mm:ss"
        // Write out to file
        fid << oss.str() << '\n';
    }
    // Line 3: Model dimensions X Y Z (meters) - float *3
    float x, y, z;
    status = tdfData->modelDimensions(x, y, z);
    if (status == TDF::Success) {
        fid << x << " " << y << " " << z << '\n';
    }
    else {
        fid << defFloatReturn << " " << defFloatReturn << " " << defFloatReturn << '\n';
    }
    // Line 4: Model extents -X -Y -Z +X +Y +Z (meters) - float *6
    float xMin, yMin, zMin, xMax, yMax, zMax;
    status = tdfData->modelExtents(xMin, xMax, yMin, yMax, zMin, zMax);
    if (status == TDF::Success) {
        fid << xMin << " " << yMin << " " << zMin << " " << xMax << " " << yMax << " " << zMax << '\n';
    }
    else {
        fid << defFloatReturn << " " << defFloatReturn << " " << defFloatReturn << " " << defFloatReturn << " " << defFloatReturn << " " << defFloatReturn << '\n';
    }
    // Line 5: Scenario heading
    TdfScenario tScenario;
    TdfProperty tProperty;
    float heading;
    status = tdfData->scenario(tScenario);
    if (status == TDF::Success) {
        status = tScenario.heading(tProperty);
        if (status == TDF::Success) {
            status = tProperty.value(heading);
            if (status == TDF::Success) {
                fid << heading << '\n';
            }
            else {
                fid << defFloatReturn << '\n';
            }
        }
        else {
            fid << defFloatReturn << '\n';
        }
    }
    else {
        fid << defFloatReturn << '\n';
    }
    // ~~~~~~~~~~~~~~~~~~~~~~~~
    //  2.0 Environmental Data
    // ~~~~~~~~~~~~~~~~~~~~~~~~
    // Write progress to console
    std::cout << "Writing 2.0 Environmental Data" << '\n';
    std::flush(std::cout);
    // ~~ 2.1 Radiance Bands & Time Steps ~~
    // Need to define a point in time 12:00:00 noon, December 31, 1899 GMT for calculating times below
    std::tm tm = {};
    // For whatever reason, the year is off by 70, hour off by 6, and seconds off by 1. In MuSES Richard has 2020/12/07 06:00:00, tool is spitting out 2090/12/07 11:59:59
    // Year has no explanation, just assume that MuSES documentation is wrong about the defined time point
    // IMPORTANT NOTES:
    // std::tm doesn't work for time before 1900
    // mktime doesn't work for time berfore 1970
    // so will have to back-calculate for the offset after the conversion and calculations
    tm.tm_year = 0; // Years since 1900
    tm.tm_mon = 11;  // months since January [0, 11]
    tm.tm_mday = 31; // day of the month [1, 31] 
    tm.tm_hour = 12; // hours since midnight [0, 23]
    tm.tm_min = 0;   // minutes after the hour [0, 59]
    tm.tm_sec = 0;   // seconds after the minute [0, 60] (including leap second)
    // tm.tm_isdst // Daylight savings time flag (true/false)
    // Convert tm structure to time_t, assuming GMT
    std::time_t time_t_reference = std::mktime(&tm);
    // Convert time_t to system_clock time_point
    std::chrono::system_clock::time_point refTimePoint = std::chrono::system_clock::from_time_t(time_t_reference);
    std::chrono::system_clock::time_point targetTime;
    std::time_t localTime;
    std::tm localTm;
    long long roundedSeconds;
    TdfEnvironment envData;
    double tTime;
    bool isNaturalEnvironment;
    float timeZoneOffset;
    // Get environment data to determine if natural or bounding box environment to determine what time steps mean
    // For natural environment, time steps are number of seconds since 12:00:00 noon, December 31, 1899 GMT
    // For bounding box environment, time steps are number of seconds since beginning of the current simulation
    status = tdfData->environment(envData);
    if (status == TDF::Success) {
        if (envData.environmentType() == TdfEnvironment::Natural) {
            isNaturalEnvironment = true;
        }
        else {
            isNaturalEnvironment = false;
        }
    } // got environment successfully
    else {
        // if no environment, default to bounding box and print seconds
        isNaturalEnvironment = false;
    } // did not get environment successfully
    // Pull time zone as float that represents number of hours offset from UTC (GMT)
    // according to Richard they enter this number as positive and MuSES subtracts it
    status = envData.timeZone(timeZoneOffset);
    if (status == TDF::Success) {
        // Time zone still appears to be off by 1 hour
        timeZoneOffset = -1.0f * (timeZoneOffset - 1.0f) * 3600.0f; // Invert and convert to seconds (1h = 60m = 3600s)
    }
    else {
        timeZoneOffset = 0.0f;
    }

    // Line 1: Number of Time Steps, nTimeSteps - int *1
    /* being moved to time comparison section above
    int nTimeSteps = tdfData->timeStepCount();
    if (nTimeSteps < 1) {
        std::cout << "TDFIO reports that there are no time steps in the TDF file, exiting" << '\n';
        fid.close();
        std::cout << "Press enter to exit..." << '\n';
        std::cin.get();
        return 6;
    }*/
    fid << nTimeSteps << '\n';
    if (nTimeSteps >= 1) {
        // Following section is repeated for nTimeSteps
        for (auto j = 0; j < nTimeSteps; j++) {
            // Write progress to console
            if (shouldReportProgress(j, nTimeSteps)) {
                percentage = static_cast<int>((static_cast<double>(j) / nTimeSteps) * 100);
                std::cout << "Writing Time Step data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Line 2: Time Step YYYYMMDD HH:mm:SS if natural environment, float if bounding box
            tTime = tdfData->time(useTimeStepInds[j]);
            if (isNaturalEnvironment) {
                // Round the seconds to the nearest integer
                roundedSeconds = static_cast<long long>(std::round(tTime + timeZoneOffset + 1.0));
                // Add number of seconds to the reference point
                targetTime = refTimePoint + std::chrono::seconds(roundedSeconds);
                // Convert the time to a time_t for local time conversion
                localTime = std::chrono::system_clock::to_time_t(targetTime);
                // Convert to local time to tm structure
                if (localtime_s(&localTm, &localTime) != 0) {
                    // Failed to convert to local time
                    fid << tTime << '\n';
                }
                else {
                    // Try to subtract back out the 70 year offset from 1970 mktime to intended tm
                    localTm.tm_year = localTm.tm_year - 70;
                    // Print local time with formatting to YYYYMMDD HH:mm:ss
                    fid << std::put_time(&localTm, "%Y%m%d %H:%M:%S") << '\n';
                }
            } // natural environment
            else {
                fid << tTime << '\n';
            } // bounding box environment
        } // for each time step
        std::cout << "Writing Time Step data, Progress: 100%" << '\n';
    } // If has time steps
    float loWave, hiWave;
    /* moved to the time comparison section above
    int nRadBands = tdfData->radianceBandCount();
    int nSigTimeSteps;
    std::vector<int> nSigTimesPerRadBand;
    if (nRadBands < 1) {
        std::cout << "TDFIO reports that there are no radiance bands in the TDF file, exiting" << '\n';
        fid.close();
        std::cout << "Press enter to exit..." << '\n';
        std::cin.get();
        return 7;
    } */
    // Line 3: Number of Radiance Bands in Model, nRadBands - int *1
    fid << nRadBands << '\n';
    if (nRadBands >= 1) {
        // Following section is repeated for nRadBands
        for (auto j = 0; j < nRadBands; j++) {
            // Write progress to console
            if (shouldReportProgress(j, nRadBands)) {
                percentage = static_cast<int>((static_cast<double>(j) / nRadBands) * 100);
                std::cout << "Writing Radiance band and Signature Time Step data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Line 4: radBandIndex lowerWaveLength (microns) upperWaveLength (microns) - float *3
            status = tdfData->radianceBand(j, loWave, hiWave);
            if (status == TDF::Success) {
                fid << j << " " << loWave << " " << hiWave << '\n';
                // Line 5: Number of Time Steps in this Radiance Band, nTimeSteps - int *1
                nSigTimeSteps = tdfData->signatureTimeStepCount(j);
                //nSigTimesPerRadBand.push_back(nSigTimeSteps);
                fid << nSigTimeSteps << '\n';
                if (nSigTimeSteps >= 1) {
                    // Following section is repeated for nTimeSteps (which can very per radiance band)
                    for (auto k = 0; k < nSigTimeSteps; k++) {
                        // Line 6: Time Step YYYYMMDD HH:mm:SS for natural environment, float for bounding box environment
                        tTime = tdfData->signatureTime(j, k);
                        if (isNaturalEnvironment) {
                            // For natural environment, TDF time steps are a double defining the number of seconds from 12:00:00 noon, December 31, 1899 GMT
                            // Round the seconds to the nearest integer
                            roundedSeconds = static_cast<long long>(std::round(tTime + timeZoneOffset + 1.0));
                            // Add number of seconds to the reference point
                            targetTime = refTimePoint + std::chrono::seconds(roundedSeconds);
                            // Convert the time to a time_t for local time conversion
                            localTime = std::chrono::system_clock::to_time_t(targetTime);
                            // Convert to local time tm structure
                            if (localtime_s(&localTm, &localTime) != 0) {
                                // Failed to convert to local time
                                fid << "Failed to create local time" << '\n';
                            }
                            else {
                                // Try to subtract back out the 70 year offset from 1970 mktime to intended tm
                                localTm.tm_year = localTm.tm_year - 70;
                                // Print local time with formatting to YYYYMMDD HH:mm:ss
                                fid << std::put_time(&localTm, "%Y%m%d %H:%M:%S") << '\n';
                            }
                        } // if natural environment
                        else {
                            // For bounding box environment, TDF time steps are a double defining the number of seconds from the start of the solution (relative time)
                            fid << tTime << '\n';
                        } // if bounding box environment
                    } // for each time step
                } // has time steps
            } // if valid radiance band
            else {
                fid << "n/a n/a n/a" << '\n';
                // Line 5: Number of Time Steps in this Radiance Band, nTimeSteps - int *1
                fid << "0" << '\n';
            } // not valid radiance band
        } // for radiance bands
        std::cout << "Writing Radiance band and Signature Time Step data, Progress: 100%" << '\n';
    } // has radiance bands
    // ~~ 2.2 Material Data ~~
    // Line 1: Number of Materials in Model, nMaterials - int *1
    int nMaterials = tdfData->numberOfMaterials();
    fid << nMaterials << '\n';
    int materialID;
    TdfMaterial tMaterial;
    TDF::TdfDataType tType;
    float tFloat;
    // Following section is repeated for nMaterials
    if (nMaterials >= 1) {
        for (auto j = 0; j < nMaterials; j++) {
            // Write progress to console
            if (shouldReportProgress(j, nMaterials)) {
                percentage = static_cast<int>((static_cast<double>(j) / nMaterials) * 100);
                std::cout << "Writing Materials data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Convert index j to material ID
            materialID = tdfData->materialID(j);
            // Verify material ID is valid
            if (tdfData->validMaterialID(materialID)) {
                // Pull material
                status = tdfData->material(materialID, tMaterial);
                // Only write this material data if succesfully pull a material
                if (status == TDF::Success) {
                    // Line 2:  Material ID - int *1
                    fid << materialID << '\n';
                    // Line 3:  Material name - char
                    fid << tMaterial.name() << '\n';
                    // Line 4:  Material Type - int *1
                    fid << tMaterial.type() << '\n'; // TdfMaterial::TdfMaterialType is an enum, so this prints an int
                    // Line 5:  Conductivity (W/m-K) - float *1
                    // Need to check conductivity type, we aren't handling curves of data for these fields at this time
                    tType = tMaterial.conductivityType();
                    if (tType != TDF::CurveTypeData) {
                        tMaterial.conductivity(tFloat);
                        fid << tFloat << '\n';
                    }
                    else {
                        // Can't handle curve, default -1
                        fid << -1 << '\n';
                    }
                    // Line 6:  Vertical Conductivity (W/m-K) - float *1
                    tType = tMaterial.verticalConductivityType();
                    if (tType != TDF::CurveTypeData) {
                        tMaterial.verticalConductivity(tFloat);
                        fid << tFloat << '\n';
                    }
                    else {
                        // Can't handle curve, default -1
                        fid << -1 << '\n';
                    }
                    // Line 7:  Principle Lateral Conductivity (W/m-K) - float *1
                    tType = tMaterial.principalLateralConductivityType();
                    if (tType != TDF::CurveTypeData) {
                        tMaterial.principalLateralConductivity(tFloat);
                        fid << tFloat << '\n';
                    }
                    else {
                        // Can't handle curve, default -1
                        fid << -1 << '\n';
                    }
                    // Line 8:  Density (kg/m^3) - float *1
                    tType = tMaterial.densityType();
                    if (tType != TDF::CurveTypeData) {
                        tMaterial.density(tFloat);
                        fid << tFloat << '\n';
                    }
                    else {
                        // Can't handle curve, default -1
                        fid << -1 << '\n';
                    }
                    // Line 9:  Specific Heat (J/kg-K) - float *1
                    tType = tMaterial.specificHeatType();
                    if (tType != TDF::CurveTypeData) {
                        tMaterial.specificHeat(tFloat);
                        fid << tFloat << '\n';
                    }
                    else {
                        // Can't handle curve, default -1
                        fid << -1 << '\n';
                    }
                    // Line 10: Viscosity (kg/m-s) - float *1
                    status = tMaterial.viscosity(tFloat);
                    if (status == TDF::Success) {
                        fid << tFloat << '\n';
                    }
                    else {
                        // Default -1
                        fid << -1 << '\n';
                    }
                    // Line 11: Thickness (meters) - float *1
                    status = tMaterial.thickness(tFloat);
                    if (status == TDF::Success) {
                        fid << tFloat << '\n';
                    }
                    else {
                        // Default -1
                        fid << -1 << '\n';
                    }
                    // Line 12: Porosity (ratio, unitless) - float *1
                    status = tMaterial.porosity(tFloat);
                    if (status == TDF::Success) {
                        fid << tFloat << '\n';
                    }
                    else {
                        // Default -1
                        fid << -1 << '\n';
                    }
                    // Line 13: Transmittance (% 0-1, unitless) - float *1
                    status = tMaterial.transmittance(tFloat);
                    if (status == TDF::Success) {
                        fid << tFloat << '\n';
                    }
                    else {
                        // Default -1
                        fid << -1 << '\n';
                    }
                    // Line 14: Reflectance (% 0-1, unitless) - float *1
                    status = tMaterial.reflectance(tFloat);
                    if (status == TDF::Success) {
                        fid << tFloat << '\n';
                    }
                    else {
                        // Default -1
                        fid << -1 << '\n';
                    }
                } // If valid material
                else {
                    // Line 2:  Material ID - int *1
                    fid << -1 << '\n';
                    // Line 3:  Material name - char
                    fid << "Invalid material" << '\n';
                    // Line 4:  Material Type - int *1
                    fid << -1 << '\n';
                    // Line 5:  Conductivity (W/m-K) - float *1
                    fid << -1 << '\n';
                    // Line 6:  Vertical Conductivity (W/m-K) - float *1
                    fid << -1 << '\n';
                    // Line 7:  Principle Lateral Conductivity (W/m-K) - float *1
                    fid << -1 << '\n';
                    // Line 8:  Density (kg/m^3) - float *1
                    fid << -1 << '\n';
                    // Line 9:  Specific Heat (J/kg-K) - float *1
                    fid << -1 << '\n';
                    // Line 10: Viscosity (kg/m-s) - float *1
                    fid << -1 << '\n';
                    // Line 11: Thickness (meters) - float *1
                    fid << -1 << '\n';
                    // Line 12: Porosity (ratio, unitless) - float *1
                    fid << -1 << '\n';
                    // Line 13: Transmittance (% 0-1, unitless) - float *1
                    fid << -1 << '\n';
                    // Line 14: Reflectance (% 0-1, unitless) - float *1
                    fid << -1 << '\n';
                } // not valid material
            } // If valid material ID
            else {
                // Line 2:  Material ID - int *1
                fid << -1 << '\n';
                // Line 3:  Material name - char
                fid << "Invalid material ID" << '\n';
                // Line 4:  Material Type - int *1
                fid << -1 << '\n';
                // Line 5:  Conductivity (W/m-K) - float *1
                fid << -1 << '\n';
                // Line 6:  Vertical Conductivity (W/m-K) - float *1
                fid << -1 << '\n';
                // Line 7:  Principle Lateral Conductivity (W/m-K) - float *1
                fid << -1 << '\n';
                // Line 8:  Density (kg/m^3) - float *1
                fid << -1 << '\n';
                // Line 9:  Specific Heat (J/kg-K) - float *1
                fid << -1 << '\n';
                // Line 10: Viscosity (kg/m-s) - float *1
                fid << -1 << '\n';
                // Line 11: Thickness (meters) - float *1
                fid << -1 << '\n';
                // Line 12: Porosity (ratio, unitless) - float *1
                fid << -1 << '\n';
                // Line 13: Transmittance (% 0-1, unitless) - float *1
                fid << -1 << '\n';
                // Line 14: Reflectance (% 0-1, unitless) - float *1
                fid << -1 << '\n';
            }
        } // For each material
        std::cout << "Writing Materials data, Progress: 100%" << '\n';
    } // If materials 
    else {
        std::cout << "TDFIO reports that there are no materials in the TDF file" << '\n';
    } // not materials
    // ~~ 2.3 Paint & Spectral Paint Data ~~
    // Line 1: Number of Paints in Model, nPaints
    int nPaints = tdfData->numberOfPaints();
    int paintID, nSpectralDataPoints;
    TdfPaint tPaint;
    float waveLen, refl, emiss;
    fid << nPaints << '\n';
    if (nPaints >= 1) {
        // Following section is repeated for nPaints
        for (auto j = 0; j < nPaints; j++) {
            // Write progress to console
            if (shouldReportProgress(j, nPaints)) {
                percentage = static_cast<int>((static_cast<double>(j) / nPaints) * 100);
                std::cout << "Writing Paint data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Convert index j to paintID
            paintID = tdfData->paintID(j);
            // Verify it is valid
            if (tdfData->validPaintID(paintID)) {
                status = tdfData->paint(paintID, tPaint);
                if (status == TDF::Success) {
                    // Line 2:  Paint ID - int *1
                    fid << paintID << '\n';
                    // Line 3:  Paint Name - char
                    fid << tPaint.name() << '\n';
                    // Line 4:  Min Wavelength (microns) - float *1
                    fid << tPaint.minWaveLength() << '\n';
                    // Line 5:  Max Wavelength (microns) - float *1
                    fid << tPaint.maxWaveLength() << '\n';
                    // Line 6:  Fresnel Coefficient (units not specified) - float *1
                    fid << tPaint.fresnelCoefficient() << '\n';
                    // Line 7:  Spectral Lobe Width (units not specified) - float *1
                    fid << tPaint.spectralLobeWidth() << '\n';
                    // Line 8:  Solar Absorptivity (units not specified) - float *1
                    fid << tPaint.solarAbsorptivity() << '\n';
                    // Line 9:  Thermal Emissivity (units not specified) - float *1
                    fid << tPaint.thermalEmissivity() << '\n';
                    // Line 10: Thermal Conductance (W/m-K) - float *1
                    fid << tPaint.thermalConductance() << '\n';
                    // Line 11: Number of Spectral Data Points, nSpectralDataPoints - int *1
                    nSpectralDataPoints = tPaint.numberOfSpectralDataPoints();
                    fid << nSpectralDataPoints << '\n';
                    if (nSpectralDataPoints >= 1) {
                        // Following section is repeated for nSpectralDataPoints
                        for (auto k = 0; k < nSpectralDataPoints; k++) {
                            status = tPaint.spectralData(k, waveLen, refl, emiss);
                            if (status == TDF::Success) {
                                // Line 12: Wavelength (microns) - float *1
                                fid << waveLen << '\n';
                                // Line 13: Diffuse Reflectance (units not specified) - float *1
                                fid << refl << '\n';
                                // Line 14: Spectral Emissivity (units not specified) - float *1
                                fid << emiss << '\n';
                            }
                            else {
                                // Write default 0's
                                fid << 0 << '\n';
                                fid << 0 << '\n';
                                fid << 0 << '\n';
                            }
                        }
                    }
                } // If successfully get paint
                else {
                    // Line 2:  Paint ID - int *1
                    fid << -1 << '\n';
                    // Line 3:  Paint Name - char
                    fid << "Invalid paint" << '\n';
                    // Line 4:  Min Wavelength (microns) - float *1
                    fid << -1 << '\n';
                    // Line 5:  Max Wavelength (microns) - float *1
                    fid << -1 << '\n';
                    // Line 6:  Fresnel Coefficient (units not specified) - float *1
                    fid << -1 << '\n';
                    // Line 7:  Spectral Lobe Width (units not specified) - float *1
                    fid << -1 << '\n';
                    // Line 8:  Solar Absorptivity (units not specified) - float *1
                    fid << -1 << '\n';
                    // Line 9:  Thermal Emissivity (units not specified) - float *1
                    fid << -1 << '\n';
                    // Line 10: Thermal Conductance (W/m-K) - float *1
                    fid << -1 << '\n';
                    // Line 11: Number of Spectral Data Points, nSpectralDataPoints - int *1
                    fid << 0 << '\n';
                } // not valid paint
            } // If valid paint ID
            else {
                // Line 2:  Paint ID - int *1
                fid << -1 << '\n';
                // Line 3:  Paint Name - char
                fid << "Invalid paint ID" << '\n';
                // Line 4:  Min Wavelength (microns) - float *1
                fid << -1 << '\n';
                // Line 5:  Max Wavelength (microns) - float *1
                fid << -1 << '\n';
                // Line 6:  Fresnel Coefficient (units not specified) - float *1
                fid << -1 << '\n';
                // Line 7:  Spectral Lobe Width (units not specified) - float *1
                fid << -1 << '\n';
                // Line 8:  Solar Absorptivity (units not specified) - float *1
                fid << -1 << '\n';
                // Line 9:  Thermal Emissivity (units not specified) - float *1
                fid << -1 << '\n';
                // Line 10: Thermal Conductance (W/m-K) - float *1
                fid << -1 << '\n';
                // Line 11: Number of Spectral Data Points, nSpectralDataPoints - int *1
                fid << 0 << '\n';
            }
        } // For each paint
        std::cout << "Writing Paint data, Progress: 100%" << '\n';
    } // If paints
    else {
        std::cout << "TDFIO reports that there are no paints or spectral paint data in the TDF file" << '\n';
    } // not paints
    // ~~ 2.4 Surface Conditions ~~
    // Line 1: Number of Surface Conditions, nSurfaceConditions - int *1
    int nSurfaceConditions = tdfData->numberOfSurfaceConditions();
    int surfCondId;
    TdfSurfaceCondition tSc;
    fid << nSurfaceConditions << '\n';
    if (nSurfaceConditions >= 1) {
        // Following section is repeated for nSurfaceConditions
        for (auto j = 0; j < nSurfaceConditions; j++) {
            // Write progress to console
            if (shouldReportProgress(j, nSurfaceConditions)) {
                percentage = static_cast<int>((static_cast<double>(j) / nSurfaceConditions) * 100);
                std::cout << "Writing Surface Conditions data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Convert index j to surface condition ID
            surfCondId = tdfData->surfaceConditionID(j);
            if (tdfData->validSurfaceConditionID(surfCondId)) {
                status = tdfData->surfaceCondition(surfCondId, tSc);
                if (status == TDF::Success) {
                    // Line 2: Surface Condition ID - int *1
                    fid << surfCondId << '\n';
                    // Line 3: Surface Condition Name - char
                    fid << tSc.name() << '\n';
                    // Line 4: Surface Type - int *1
                    fid << tSc.type() << '\n'; // TdfSurfaceCondition::TdfSurfaceType enum, prints int
                    // Line 5: Emissivity (units not specified) - float *1
                    tType = tSc.emissivityType();
                    if (tType == TDF::ValueTypeData) {
                        status = tSc.emissivity(tFloat);
                        if (status == TDF::Success) {
                            fid << tFloat << '\n';
                        }
                        else {
                            fid << -1 << '\n';
                        }
                    } // if value emissivity type
                    else {
                        fid << -1 << '\n';
                    } // not value emissivity type
                    // Line 6: Absorptivity (units not specified) - float *1
                    tType = tSc.absorptivityType();
                    if (tType == TDF::ValueTypeData) {
                        status = tSc.absorptivity(tFloat);
                        if (status == TDF::Success) {
                            fid << tFloat << '\n';
                        }
                        else {
                            fid << -1 << '\n';
                        }
                    } // if value absorptivity type
                    else {
                        fid << -1 << '\n';
                    } // not value absorptivity type
                } // successfully retrieved surface condition
                else {
                    // Line 2: Surface Condition ID - int *1
                    fid << -1 << '\n';
                    // Line 3: Surface Condition Name - char
                    fid << -1 << '\n';
                    // Line 4: Surface Type - int *1
                    fid << -1 << '\n';
                    // Line 5: Emissivity (units not specified) - float *1
                    fid << -1 << '\n';
                    // Line 6: Absorptivity (units not specified) - float *1
                    fid << -1 << '\n';
                } // not successful surface condition
            } // valid surface condition ID
            else {
                // Line 2: Surface Condition ID - int *1
                fid << -1 << '\n';
                // Line 3: Surface Condition Name - char
                fid << -1 << '\n';
                // Line 4: Surface Type - int *1
                fid << -1 << '\n';
                // Line 5: Emissivity (units not specified) - float *1
                fid << -1 << '\n';
                // Line 6: Absorptivity (units not specified) - float *1
                fid << -1 << '\n';
            } // not valid ID
        } // for each surface condition
        std::cout << "Writing Surface Conditions data, Progress: 100%" << '\n';
    } // If have surface conditions
    else {
        std::cout << "TDFIO reports that there are no surface conditions in the TDF file" << '\n';
    } // No surface conditions
    profiler.finishStage("Write header/environment", stageStart);
    stageStart = profiler.startStage();
    // ~~~~~~~~~~~~~~~~~~~
    //  3.0 Geometry Data
    // ~~~~~~~~~~~~~~~~~~~
    // Write progress to console
    std::cout << "Writing 3.0 Geometry data" << '\n';
    std::flush(std::cout);
    // ~~ 3.1 Vertex Data ~~
    // Line 1: Number of Vertices in Model, nVerts - int *1
    int nVerts = tdfData->numberOfVertices();
    fid << nVerts << '\n';
    int tVertId;
    if (nVerts >= 1) {
        // Following section is repeated for nVerts
        for (auto j = 0; j < nVerts; j++) {
            // Write progress to console at most approximately 100 times
            if (shouldReportProgress(j, nVerts)) {
                percentage = static_cast<int>((static_cast<double>(j) / nVerts) * 100);
                std::cout << "Writing Vertex data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Convert index j to vertex ID
            tVertId = tdfData->vertexID(j);
            // Verify that vertex ID is valid
            if (tdfData->validVertexID(tVertId)) {
                // Line 2: vertexID X Y Z (meters) - float *4
                status = tdfData->vertex(tVertId, x, y, z);
                if (status == TDF::Success) {
                    fid << tVertId << " " << x << " " << y << " " << z << '\n';
                }
                else {
                    fid << "-1 -1 -1 -1" << '\n';
                }
            } // valid vertex ID
            else {
                fid << "-1 -1 -1 -1" << '\n';
            } // not valid vertex ID
        } // for nVerts
        std::cout << "Writing Vertex data, Progress: 100%" << '\n';
    } // if has verts
    else {
        std::cout << "TDFIO reports that there are no vertices in the TDF file" << '\n';
    } // no verts
    // ~~ 3.2 UVW Texture Data ~~
    // Line 1: Number of UVW Coordinates in Model, nTexVerts - int *1
    int nUvs = tdfData->numberOfUvwCoordinates();
    fid << nUvs << '\n';
    int tUvId;
    float u, v, w;
    if (nUvs >= 1) {
        // Following section is repeated for nTexVerts
        for (auto j = 0; j < nUvs; j++) {
            // Write progress to console at most approximately 100 times
            if (shouldReportProgress(j, nUvs)) {
                percentage = static_cast<int>((static_cast<double>(j) / nUvs) * 100);
                std::cout << "Writing UVW Coordinates data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Conver index j to UVW coordinate ID
            tUvId = tdfData->uvwCoordinateID(j);
            // Verify that UVW coordinate ID is valid
            if (tdfData->validUvwCoordinateID(tUvId)) {
                // Line 2: uvwCoordinateID U V W (meters) - float *4
                status = tdfData->uvwCoordinate(tUvId, u, v, w);
                if (status == TDF::Success) {
                    fid << tUvId << " " << u << " " << v << " " << w << '\n';
                }
                else {
                    fid << "-1 -1 -1 -1" << '\n';
                }
            } // valid UVW Coordinate ID
            else {
                fid << "-1 -1 -1 -1" << '\n';
            } // not valid UVW coordinate ID
        } // for each UVW Coordinate
        std::cout << "Writing UVW Coordinates data, Progress: 100%" << '\n';
    } // has UVW coordinates
    else {
        std::cout << "TDFIO reports that there are no UVW coordinates in the TDF file" << '\n';
    } // no UVW coordinates
    // ~~ 3.3 Normal Data ~~
    // Line 1: Number of Normals in Model, nNormals - int *1
    int nNormals = tdfData->numberOfVertexNormals();
    fid << nNormals << '\n';
    int tNormId;
    if (nNormals >= 1) {
        // Following section is repeated for nNormals
        for (auto j = 0; j < nNormals; j++) {
            // Write progress to console at most approximately 100 times
            if (shouldReportProgress(j, nNormals)) {
                percentage = static_cast<int>((static_cast<double>(j) / nNormals) * 100);
                std::cout << "Writing Normals data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Convert index j to normal ID
            tNormId = tdfData->vertexNormalID(j);
            // Verify that normal ID is valid
            if (tdfData->validVertexNormalID(tNormId)) {
                // Line 2: vertexNormalID X Y Z (meters) - float *4
                status = tdfData->vertexNormal(tNormId, x, y, z);
                if (status == TDF::Success) {
                    fid << tNormId << " " << x << " " << y << " " << z << '\n';
                }
                else {
                    fid << "-1 -1 -1 -1" << '\n';
                }
            } // valid normal ID
            else {
                fid << "-1 -1 -1 -1" << '\n';
            } // not valid normal ID
        } // for each normal
        std::cout << "Writing Normals data, Progress: 100%" << '\n';
    } // has normals
    else {
        std::cout << "TDFIO reports that there are no vertex normals in the TDF file" << '\n';
    } // no normals
    profiler.finishStage("Write geometry attributes", stageStart);
    stageStart = profiler.startStage();
    // ~~ 3.4 Facet Data (TdfElement) ~~
    // Line 1: Number of Facets in Model, nFacets - int *1
    int nFacets = tdfData->numberOfElements();
    int nParts = tdfData->numberOfParts();
    fid << nFacets << '\n';
    int facetId, nFacVerts, nFacUvs, nFacNorms;
    int tInds[4];
    float facPhysTemp, facAppTemp, facRadiance;
    TdfElement tFacet;
    std::unordered_map<int, std::vector<int>> facetIdsByPart;
    std::unordered_map<int, std::vector<uint32_t>> facetIndicesByPart;
    if (nParts > 0) {
        facetIdsByPart.reserve(static_cast<size_t>(nParts));
        facetIndicesByPart.reserve(static_cast<size_t>(nParts));
    }

    std::vector<float> facetMetricValues;
    std::vector<float> facetAreas;
    bool batchCacheEnabled = false;
    size_t facetValueCount = 0;
    size_t facetValueBytes = 0;
    size_t facetAreaBytes = 0;
    if (nFacets > 0 && !metricLayout.empty() &&
        static_cast<uint64_t>(nFacets) <= std::numeric_limits<uint32_t>::max() &&
        checkedProduct(static_cast<size_t>(nFacets), metricLayout.size(), facetValueCount) &&
        checkedProduct(facetValueCount, sizeof(float), facetValueBytes) &&
        checkedProduct(static_cast<size_t>(nFacets), sizeof(float), facetAreaBytes) &&
        facetValueBytes <= std::numeric_limits<size_t>::max() - facetAreaBytes) {
        const size_t cacheBytes = facetValueBytes + facetAreaBytes;
        const size_t memoryLimit = batchMemoryLimit();
        if (cacheBytes <= memoryLimit) {
            try {
                facetMetricValues.assign(
                    facetValueCount, std::numeric_limits<float>::quiet_NaN());
                facetAreas.assign(static_cast<size_t>(nFacets), 0.0f);
                batchCacheEnabled = true;
                std::cout << "Bulk cache enabled: " << formatBytes(cacheBytes) << "\n";
            }
            catch (const std::bad_alloc&) {
                std::cout << "Bulk cache disabled: memory allocation failed; using TDFIO part averages\n";
            }
        }
        else {
            std::cout << "Bulk cache disabled: " << formatBytes(cacheBytes)
                      << " exceeds the safe memory budget of " << formatBytes(memoryLimit) << "\n";
        }
    }

    if (batchCacheEnabled && nTimeSteps > 0) {
        std::vector<float> timeStepTemperatures;
        for (int timeOutputIndex = 0; timeOutputIndex < nTimeSteps; ++timeOutputIndex) {
            status = tdfData->elementTemperaturesFace(
                timeStepTemperatures, useTimeStepInds[timeOutputIndex], TDF::Front);
            if (status != TDF::Success || timeStepTemperatures.size() != static_cast<size_t>(nFacets)) {
                std::cout << "Bulk temperature read failed for source time index "
                          << useTimeStepInds[timeOutputIndex]
                          << "; scalar reads will be used for that time step\n";
                continue;
            }
            for (int facetIndex = 0; facetIndex < nFacets; ++facetIndex) {
                facetMetricValues[static_cast<size_t>(facetIndex) * metricLayout.size() +
                                  static_cast<size_t>(timeOutputIndex)] =
                    timeStepTemperatures[static_cast<size_t>(facetIndex)];
            }
        }
    }
    profiler.finishStage("Prepare facet bulk cache", stageStart);
    stageStart = profiler.startStage();

    if (nFacets >= 1) {
        // Following section is repeated for nFacets
        for (auto j = 0; j < nFacets; j++) {
            // Write progress to console at most approximately 100 times
            if (shouldReportProgress(j, nFacets)) {
                percentage = static_cast<int>((static_cast<double>(j) / nFacets) * 100);
                std::cout << "Writing Facets data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            // Convert index j to element ID
            facetId = tdfData->elementID(j);
            // Verify that element ID is valid
            if (tdfData->validElementID(facetId)) {
                status = tdfData->element(facetId, tFacet);
                if (status == TDF::Success) {
                    const int facetPartId = tFacet.part();
                    if (batchCacheEnabled) {
                        facetAreas[static_cast<size_t>(j)] = tFacet.area();
                    }
                    facetIdsByPart[facetPartId].push_back(facetId);
                    facetIndicesByPart[facetPartId].push_back(static_cast<uint32_t>(j));
                    // Line 2: facetID - int *1
                    fid << facetId << '\n';
                    // Line 3: partID, index of which TdfPart this facet is associated with - int *1
                    fid << facetPartId << '\n';
                    // Line 4: Number of Vertices for Facet, nVerts
                    nFacVerts = tFacet.numberOfVertices();
                    fid << nFacVerts << '\n';
                    // Line 5: ind1 ind2 ind3 <ind4> - vertex IDs for facet equal to nVerts - int *3-4
                    status = tFacet.vertices(tInds[0], tInds[1], tInds[2], tInds[3]);
                    if (status == TDF::Success) {
                        if (nFacVerts == 4) {
                            fid << tInds[0] << " " << tInds[1] << " " << tInds[2] << " " << tInds[3] << '\n';
                        }
                        else {
                            fid << tInds[0] << " " << tInds[1] << " " << tInds[2] << '\n';
                        }
                    }
                    else {
                        if (nFacVerts == 4) {
                            fid << "-1 -1 -1 -1" << '\n';
                        }
                        else {
                            fid << "-1 -1 -1" << '\n';
                        }
                    }
                    // Line 6: Number of UVW Coordinates for Facet, nTexCoords
                    nFacUvs = tFacet.numberOfVertexUvw();
                    fid << nFacUvs << '\n';
                    // Line 7: ind1 ind2 <ind3> <ind4> - uvw texture coordinates for facet equal to nTexCoords - int *2-4
                    status = tFacet.vertexUvw(tInds[0], tInds[1], tInds[2], tInds[3]);
                    if (status == TDF::Success) {
                        if (nFacUvs == 4) {
                            fid << tInds[0] << " " << tInds[1] << " " << tInds[2] << " " << tInds[3] << '\n';
                        }
                        else {
                            fid << tInds[0] << " " << tInds[1] << " " << tInds[2] << '\n';
                        }
                    }
                    else {
                        if (nFacUvs == 4) {
                            fid << "-1 -1 -1 -1" << '\n';
                        }
                        else {
                            fid << "-1 -1 -1" << '\n';
                        }
                    }
                    // Line 8: Number of Normals for Facet, nNormals
                    nFacNorms = tFacet.numberOfVertexNormals();
                    fid << nFacNorms << '\n';
                    // Line 9: ind1 <ind2> <ind3> <ind4> - normals for facet equal to nNormals - int *1-4
                    status = tFacet.vertexNormals(tInds[0], tInds[1], tInds[2], tInds[3]);
                    if (status == TDF::Success) {
                        if (nFacNorms == 4) {
                            fid << tInds[0] << " " << tInds[1] << " " << tInds[2] << " " << tInds[3] << '\n';
                        }
                        else {
                            fid << tInds[0] << " " << tInds[1] << " " << tInds[2] << '\n';
                        }
                    }
                    else {
                        if (nFacNorms == 4) {
                            fid << "-1 -1 -1 -1" << '\n';
                        }
                        else {
                            fid << "-1 -1 -1" << '\n';
                        }
                    }
                    // Line 10: Number of Physical Temps for this facet, nTimeSteps - int *1
                    //nFacTimeSteps = tdfData->timeStepCount();
                    fid << nTimeSteps << '\n';
                    if (nTimeSteps >= 1) {
                        // Following section is repeated for nTimeSteps
                        for (auto k = 0; k < nTimeSteps; k++) {
                            // Line 11: Physical Temperature (K) - float *1
                            const size_t metricIndex = static_cast<size_t>(j) * metricLayout.size() +
                                static_cast<size_t>(k);
                            if (batchCacheEnabled &&
                                !std::isnan(facetMetricValues[metricIndex])) {
                                facPhysTemp = facetMetricValues[metricIndex];
                            }
                            else {
                                facPhysTemp = tdfData->temperatureFace(
                                    facetId, useTimeStepInds[k], TDF::Front);
                                if (batchCacheEnabled) {
                                    facetMetricValues[metricIndex] = facPhysTemp;
                                }
                            }
                            fid << facPhysTemp << '\n';
                        }
                    }
                    // Line 12: Number of Radiance Bands, nRadBands - int *1
                    fid << nRadBands << '\n';
                    if (nRadBands >= 1) {
                        // Following section is repeated for nRadBands
                        for (auto k = 0; k < nRadBands; k++) {
                            // Line 13: Number of Time Steps for this Radiance Band, nTimeSteps - int *1
                            fid << nSigTimesPerRadBand.at(k) << '\n';
                            if (nSigTimesPerRadBand.at(k) >= 1) {
                                // Following section is repeated for nTimeSteps (which can very per radiance band)
                                for (auto l = 0; l < nSigTimesPerRadBand.at(k); l++) {
                                    // Line 14: apparentTemperature (K) radiance (W/m^2-Sr) - float *2
                                    facAppTemp = tdfData->apparentTemperatureFace(facetId, k, l, TDF::Front);
                                    facRadiance = tdfData->radianceFace(facetId, k, l, TDF::Front);
                                    if (batchCacheEnabled) {
                                        const size_t metricIndex = signatureMetricBase[k] +
                                            static_cast<size_t>(l);
                                        const size_t valueBase = static_cast<size_t>(j) * metricLayout.size();
                                        facetMetricValues[valueBase + metricIndex] = facRadiance;
                                    }
                                    fid << facAppTemp << " " << facRadiance << '\n';
                                } // for each time step
                            } // has time steps
                        } // for radiance bands
                    } // has radiance bands
                    else {
                        std::cout << "TDFIO reports there are no radiance bands in file" << '\n';
                    }
                } // successfully pulled facet
                else {
                    // Line 2: facetID
                    fid << "-1" << '\n';
                    // Line 3: partID, index of which TdfPart this facet is associated with - int *1
                    fid << "-1" << '\n';
                    // Line 4: Number of Vertices for Facet, nVerts
                    fid << "3" << '\n';
                    // Line 5: ind1 ind2 ind3 <ind4> - vertex IDs for facet equal to nVerts - int *3-4
                    fid << "-1 -1 -1" << '\n';
                    // Line 6: Number of UVW Coordinates for Facet, nTexCoords
                    fid << "3" << '\n';
                    // Line 7: ind1 ind2 <ind3> <ind4> - uvw texture coordinates for facet equal to nTexCoords - int *2-4
                    fid << "-1 -1 -1" << '\n';
                    // Line 8: Number of Normals for Facet, nNormals
                    fid << "3" << '\n';
                    // Line 9: ind1 <ind2> <ind3> <ind4> - normals for facet equal to nNormals - int *1-4
                    fid << "-1 -1 -1" << '\n';
                    // Line 10: Number of Physical Temps for this facet, nTimeSteps - int *1
                    fid << "0" << '\n';
                    // Following sections are not written because above value is 0
                } // did not pull facet
            } // valid element ID
            else {
                // Line 2: facetID
                fid << "-1" << '\n';
                // Line 3: partID, index of which TdfPart this facet is associated with - int *1
                fid << "-1" << '\n';
                // Line 4: Number of Vertices for Facet, nVerts
                fid << "3" << '\n';
                // Line 5: ind1 ind2 ind3 <ind4> - vertex IDs for facet equal to nVerts - int *3-4
                fid << "-1 -1 -1" << '\n';
                // Line 6: Number of UVW Coordinates for Facet, nTexCoords
                fid << "3" << '\n';
                // Line 7: ind1 ind2 <ind3> <ind4> - uvw texture coordinates for facet equal to nTexCoords - int *2-4
                fid << "-1 -1 -1" << '\n';
                // Line 8: Number of Normals for Facet, nNormals
                fid << "3" << '\n';
                // Line 9: ind1 <ind2> <ind3> <ind4> - normals for facet equal to nNormals - int *1-4
                fid << "-1 -1 -1" << '\n';
                // Line 10: Number of Physical Temps for this facet, nTimeSteps - int *1
                fid << "0" << '\n';
                // Following sections are not written because above value is 0
            } // not valid element ID
        } // for each facet
        std::cout << "Writing Facets data, Progress: 100%" << '\n';
    } // has facets (TdfElement)
    else {
        std::cout << "TDFIO reports that there are no facets (TdfElement) in the TDF file" << '\n';
    } // no facets
    profiler.finishStage("Extract/write facet data", stageStart);

    // Build the part/facet adjacency once. This replaces the previous O(parts * facets)
    // rescan and supplies compact indices to both CPU and GPU bulk reductions.
    stageStart = profiler.startStage();
    std::vector<int> partIds(static_cast<size_t>(std::max(0, nParts)), -1);
    std::vector<uint32_t> partOffsets(static_cast<size_t>(std::max(0, nParts)) + 1ULL, 0);
    std::vector<uint32_t> partFacetIndices;
    partFacetIndices.reserve(static_cast<size_t>(std::max(0, nFacets)));
    for (int partIndex = 0; partIndex < nParts; ++partIndex) {
        const int indexedPartId = tdfData->partID(partIndex);
        partIds[partIndex] = indexedPartId;
        const auto facetIndexIterator = facetIndicesByPart.find(indexedPartId);
        if (facetIndexIterator != facetIndicesByPart.end()) {
            partFacetIndices.insert(
                partFacetIndices.end(),
                facetIndexIterator->second.begin(), facetIndexIterator->second.end());
        }
        partOffsets[static_cast<size_t>(partIndex) + 1ULL] =
            static_cast<uint32_t>(partFacetIndices.size());
    }
    profiler.finishStage("Build part/facet index", stageStart);

    std::vector<float> bulkPartMeans;
    bool bulkPartMeansValid = false;
    std::string bulkMeansBackend = "TDFIO scalar fallback";
    if (batchCacheEnabled && nParts > 0) {
        const bool gpuRequested = options.gpuMode == GpuMode::On ||
            (options.gpuMode == GpuMode::Auto &&
             facetMetricValues.size() >= kAutoGpuMinimumValues);
        if (options.gpuMode == GpuMode::Auto && !gpuRequested) {
            std::cout << "GPU auto mode: workload is below " << kAutoGpuMinimumValues
                      << " values; using parallel CPU batching\n";
        }
        else if (options.gpuMode == GpuMode::Off) {
            std::cout << "GPU disabled by command-line option; using parallel CPU batching\n";
        }

        if (gpuRequested && selectedGpu != nullptr) {
            const auto gpuStart = profiler.startStage();
            std::string gpuError;
            if (computePartMeansGpu(
                    *selectedGpu, facetMetricValues, facetAreas, metricLayout.size(),
                    partOffsets, partFacetIndices, bulkPartMeans, gpuError)) {
                std::string validationError;
                if (validateBulkMeans(
                        tdfData, partIds, partOffsets, metricLayout,
                        bulkPartMeans, validationError)) {
                    bulkPartMeansValid = true;
                    bulkMeansBackend = "Direct3D 11 GPU (" + selectedGpu->name + ')';
                }
                else {
                    std::cout << "GPU results rejected: " << validationError << "\n";
                }
            }
            else {
                std::cout << "GPU acceleration unavailable: " << gpuError << "\n";
            }
            profiler.finishStage("GPU bulk reductions", gpuStart);
        }
        else if (gpuRequested) {
            std::cout << "GPU acceleration requested but no hardware adapter was detected\n";
        }

        if (!bulkPartMeansValid) {
            const auto cpuStart = profiler.startStage();
            computePartMeansCpuParallel(
                facetMetricValues, facetAreas, metricLayout.size(),
                partOffsets, partFacetIndices, bulkPartMeans);
            std::string validationError;
            if (!bulkPartMeans.empty() && validateBulkMeans(
                    tdfData, partIds, partOffsets, metricLayout,
                    bulkPartMeans, validationError)) {
                bulkPartMeansValid = true;
                bulkMeansBackend = "parallel CPU batch";
            }
            else {
                std::cout << "Parallel batch results rejected: " << validationError
                          << "; using TDFIO part-average calls\n";
                bulkPartMeans.clear();
            }
            profiler.finishStage("CPU bulk reductions", cpuStart);
        }
    }
    std::cout << "Part-average backend: " << bulkMeansBackend << "\n";
    facetMetricValues.clear();
    facetMetricValues.shrink_to_fit();
    facetAreas.clear();
    facetAreas.shrink_to_fit();
    stageStart = profiler.startStage();

    // ~~ 3.5 Part Data (TdfPart) ~~
    // Line 1: Number of Parts in Model, nParts
    fid << nParts << '\n';
    bool pHasGeom;
    int partId, nLayers, pMatId, nPartElements;
    float partThickness, partAvgTemp, partAvgRad;
    TDF::TdfDataLocation tDataLocation;
    TdfPart tPart;
    if (nParts >= 1) {
        // Following section is repeated for nParts
        for (auto j = 0; j < nParts; j++) {
            // Write progress to console at most approximately 100 times.
            if (shouldReportProgress(j, nParts)) {
                percentage = static_cast<int>((static_cast<double>(j) / nParts) * 100);
                std::cout << "Writing Parts data, Progress: " << percentage << "%\r";
                std::flush(std::cout);
            }
            partId = tdfData->partID(j);
            if (tdfData->validPartID(partId)) {
                // retrieve part
                status = tdfData->part(partId, tPart);
                if (status == TDF::Success) {
                    // Line 2:  partID - int *1
                    fid << partId << '\n';
                    // Line 3:  Part Name - char
                    fid << tPart.name() << '\n';
                    // Line 4:  Part Type - int *1
                    fid << tPart.type() << '\n'; // enum TdfPart::TdfPartType writes int to file
                    // Line 5:  Number of Layers in Part, nLayers - int *1
                    status = tPart.numberOfLayers(nLayers);
                    if (status == TDF::Success) {
                        fid << nLayers << '\n';
                    }
                    else {
                        fid << "-1" << '\n';
                    }
                    // Line 6:  Material ID (-999 if n/a) - int *1
                    if (status == TDF::Success) {
                        status = tPart.materialLayer(pMatId, tDataLocation, 1);
                        if (status == TDF::Success) {
                            fid << pMatId << '\n';
                        }
                        else {
                            fid << "-1" << '\n';
                        }
                    } // has layers
                    else {
                        status = tPart.materialNonlayer(pMatId, tDataLocation);
                        if (status == TDF::Success) {
                            fid << pMatId << '\n';
                        }
                        else {
                            fid << "-1" << '\n';
                        }
                    } // doesn't have layers
                    // Note: Each part can only have either a paint or surface condition, so paintUsed is used to check for both
                    // Line 7:  Surface Condition ID (-999 if n/a) - int *1
                    if (!tPart.paintUsed()) {
                        status = tPart.surfaceCondition(pMatId, TDF::Front);
                        if (status == TDF::Success) {
                            fid << pMatId << '\n';
                        }
                        else {
                            fid << "-999" << '\n';
                        }
                    } // not paint, so surface condition
                    else {
                        fid << "-999" << '\n';
                    } // was paint, so no surface condition
                    // Line 8:  Paint ID (-999 if n/a) - int *1
                    if (tPart.paintUsed()) {
                        status = tPart.paint(pMatId, TDF::Front);
                        if (status == TDF::Success) {
                            fid << pMatId << '\n';
                        }
                        else {
                            fid << "-999" << '\n';
                        }
                    } // paint was used, so no surface condition
                    else {
                        fid << "-999" << '\n';
                    } // paint was not used, so surface condition
                    // Line 9:  Part Dimensions X Y Z (meters) - float *3
                    status = tdfData->partDimensions(partId, x, y, z);
                    if (status == TDF::Success) {
                        fid << x << " " << y << " " << z << '\n';
                    }
                    else {
                        fid << "-1 -1 -1" << '\n';
                    }
                    // Line 10: Part Extents -X -Y -Z +X +Y +Z (meters) - float *6
                    status = tdfData->partExtents(partId, xMin, xMax, yMin, yMax, zMin, zMax);
                    if (status == TDF::Success) {
                        fid << xMin << " " << yMin << " " << zMin << " " << xMax << " " << yMax << " " << zMax << '\n';
                    }
                    else {
                        fid << "-1 -1 -1 -1 -1 -1" << '\n';
                    }
                    // Line 11: Thickness (meters) - float *1
                    status = tPart.thickness(partThickness);
                    if (status == TDF::Success) {
                        fid << partThickness << '\n';
                    }
                    else {
                        fid << "-1" << '\n';
                    }
                    // Line 12: Number of Facets associated with this part, nFacets
                    pHasGeom = tdfData->partHasGeometry(partId);
                    if (pHasGeom) {
                        nPartElements = tdfData->partNumberOfElements(partId);
                        const auto facetIdIterator = facetIdsByPart.find(partId);
                        const size_t indexedFacetCount = facetIdIterator == facetIdsByPart.end()
                            ? 0ULL : facetIdIterator->second.size();
                        if (nPartElements >= 0 &&
                            static_cast<size_t>(nPartElements) != indexedFacetCount) {
                            std::cout << "Warning: TDFIO reported " << nPartElements
                                      << " facets for part " << partId << ", but "
                                      << indexedFacetCount << " valid facets were indexed\n";
                        }
                        fid << indexedFacetCount << '\n';
                        if (facetIdIterator != facetIdsByPart.end()) {
                            for (int indexedFacetId : facetIdIterator->second) {
                                fid << indexedFacetId << '\n';
                            }
                        }
                    } // if part has geometry
                    else {
                        fid << "0" << '\n';
                    } // part has no geometry
                    // Line 14: Number of Physical Temperatures, nTimeSteps
                    fid << nTimeSteps << '\n';
                    if (nTimeSteps >= 1) {
                        // Following section is repeated for nTimeSteps
                        for (auto k = 0; k < nTimeSteps; k++) {
                            // Line 15: Mean Part Physical Temperature (K) - float *1
                            const bool hasIndexedFacets = partOffsets[static_cast<size_t>(j)] !=
                                partOffsets[static_cast<size_t>(j) + 1ULL];
                            const size_t physicalMetricIndex =
                                static_cast<size_t>(j) * metricLayout.size() + static_cast<size_t>(k);
                            if (pHasGeom && bulkPartMeansValid && hasIndexedFacets &&
                                std::isfinite(bulkPartMeans[physicalMetricIndex])) {
                                partAvgTemp = bulkPartMeans[physicalMetricIndex];
                            }
                            else if (pHasGeom) {
                                partAvgTemp = tdfData->averagePartTemperatureFace(
                                    partId, useTimeStepInds[k], TDF::Front);
                            }
                            else {
                                TdfIO::NoGeomEntity noGeom = TdfIO::Part;
                                partAvgTemp = tdfData->temperatureNoGeom(
                                    noGeom, useTimeStepInds[k], partId);
                            }
                            fid << partAvgTemp << '\n';
                        }
                    }
                    // Line 16: Number of Radiance Bands, nRadBands
                    fid << nRadBands << '\n';
                    if (nRadBands >= 1) {
                        // Following section is repeated for nRadBands
                        for (auto k = 0; k < nRadBands; k++) {
                            // Line 17: Number of Time Steps for this Radiance Band, nTimeSteps - int *1
                            fid << nSigTimesPerRadBand.at(k) << '\n';
                            if (nSigTimesPerRadBand.at(k) >= 1) {
                                // Following section is repeated for nTimeSteps
                                for (auto l = 0; l < nSigTimesPerRadBand.at(k); l++) {
                                    // Line 18: Mean Part Apparent Temperature (K) Mean Part Radiance (W/m^2-Sr) - float *2
                                    const bool hasIndexedFacets = partOffsets[static_cast<size_t>(j)] !=
                                        partOffsets[static_cast<size_t>(j) + 1ULL];
                                    // TDFIO computes apparent temperature by converting the area-averaged
                                    // band radiance, so it cannot be obtained by averaging facet apparent
                                    // temperatures. Keep that conversion on the authoritative library path.
                                    partAvgTemp = tdfData->averagePartApparentTemperature(
                                        partId, k, l, TDF::Front);
                                    if (pHasGeom && bulkPartMeansValid && hasIndexedFacets) {
                                        const size_t metricIndex = signatureMetricBase[k] +
                                            static_cast<size_t>(l);
                                        const size_t valueBase =
                                            static_cast<size_t>(j) * metricLayout.size();
                                        const float bulkRadiance =
                                            bulkPartMeans[valueBase + metricIndex];
                                        if (std::isfinite(bulkRadiance)) {
                                            partAvgRad = bulkRadiance;
                                        }
                                        else {
                                            partAvgRad = tdfData->averagePartRadiance(
                                                partId, k, l, TDF::Front);
                                        }
                                    }
                                    else {
                                        partAvgRad = tdfData->averagePartRadiance(
                                            partId, k, l, TDF::Front);
                                    }
                                    fid << partAvgTemp << " " << partAvgRad << '\n';
                                }
                            } // for each time step
                        } // for each rad band
                    } // if radiance bands
                    else {
                        std::cout << "TDFIO reports there are no radiance bands in file" << '\n';
                    } // no radiance bands
                } // successfully retrieved part
                else {
                    // Line 2:  partID - int *1
                    fid << "-1" << '\n';
                    // Line 3:  Part Name - char
                    fid << "Invalid Part ID" << '\n';
                    // Line 4:  Part Type - int *1
                    fid << "-1" << '\n';
                    // Line 5:  Number of Layers in Part, nLayers - int *1
                    fid << "-1" << '\n';
                    // Line 6:  Material ID (-999 if n/a) - int *1
                    fid << "-999" << '\n';
                    // Line 7:  Surface Condition ID (-999 if n/a) - int *1
                    fid << "-999" << '\n';
                    // Line 8:  Paint ID (-999 if n/a) - int *1
                    fid << "-999" << '\n';
                    // Line 9:  Part Dimensions X Y Z (meters) - float *3
                    fid << "-1 -1 -1" << '\n';
                    // Line 10: Part Extents -X -Y -Z +X +Y +Z (meters) - float *6
                    fid << "-1 -1 -1 -1 -1 -1" << '\n';
                    // Line 11: Thickness (meters) - float *1
                    fid << "-1" << '\n';
                    // Line 12: Number of Facets associated with this part, nFacets
                    fid << "0" << '\n';
                    // Following section is repeated for nFacets - not repeated because 0
                    // Line 13: facet ID - float *1
                    // Line 14: Number of Physical Temperatures, nTimeSteps
                    fid << "0" << '\n';
                    // Following section is repeated for nTimeSteps - not repeated because 0
                    // Line 15: Mean Part Physical Temperature (K) - float *1
                    // Line 16: Number of Radiance Bands, nRadBands
                    fid << "0" << '\n';
                    // Following section is repeated for nRadBands - not repeated because 0
                    // Line 17: Number of Time Steps for this Radiance Band, nTimeSteps - int *1
                    // Following section is repeated for nTimeSteps
                    // Line 18: Mean Part Apparent Temperature (K) Mean Part Radiance (W/m^2-Sr) - float *2
                } // not valid part
            } // valid part ID
            else {
                // Line 2:  partID - int *1
                fid << "-1" << '\n';
                // Line 3:  Part Name - char
                fid << "Invalid Part ID" << '\n';
                // Line 4:  Part Type - int *1
                fid << "-1" << '\n';
                // Line 5:  Number of Layers in Part, nLayers - int *1
                fid << "-1" << '\n';
                // Line 6:  Material ID (-999 if n/a) - int *1
                fid << "-999" << '\n';
                // Line 7:  Surface Condition ID (-999 if n/a) - int *1
                fid << "-999" << '\n';
                // Line 8:  Paint ID (-999 if n/a) - int *1
                fid << "-999" << '\n';
                // Line 9:  Part Dimensions X Y Z (meters) - float *3
                fid << "-1 -1 -1" << '\n';
                // Line 10: Part Extents -X -Y -Z +X +Y +Z (meters) - float *6
                fid << "-1 -1 -1 -1 -1 -1" << '\n';
                // Line 11: Thickness (meters) - float *1
                fid << "-1" << '\n';
                // Line 12: Number of Facets associated with this part, nFacets
                fid << "0" << '\n';
                // Following section is repeated for nFacets - not repeated because 0
                // Line 13: facet ID - float *1
                // Line 14: Number of Physical Temperatures, nTimeSteps
                fid << "0" << '\n';
                // Following section is repeated for nTimeSteps - not repeated because 0
                // Line 15: Mean Part Physical Temperature (K) - float *1
                // Line 16: Number of Radiance Bands, nRadBands
                fid << "0" << '\n';
                // Following section is repeated for nRadBands - not repeated because 0
                // Line 17: Number of Time Steps for this Radiance Band, nTimeSteps - int *1
                // Following section is repeated for nTimeSteps
                // Line 18: Mean Part Apparent Temperature (K) Mean Part Radiance (W/m^2-Sr) - float *2
            } // not valid part ID
        } // for each part
        std::cout << "Writing Parts data, Progress: 100%" << '\n';
    } // has parts
    else {
        std::cout << "TDFIO reports that there are no parts (TdfPart) in the TDF file" << '\n';
    } // no parts
    profiler.finishStage("Write part data", stageStart);

    // Finished writing data to file, close file and cleanup
    stageStart = profiler.startStage();
    fid.flush();
    bool outputSucceeded = fid.good();
    fid.close();
    outputSucceeded = outputSucceeded && !fid.fail();
    profiler.finishStage("Flush output file", stageStart);

    if (!outputSucceeded) {
        std::cout << "Output failed while flushing: " << outputFile << "\n";
        profiler.printSummary();
        pauseIfRequested(options.pauseAtExit);
        return 8;
    }

    std::cout << "Successfully finished writing TDF data out to HDF5 file\n";
    std::cout << "Output: " << outputFile << "\n";
    profiler.printSummary();
    pauseIfRequested(options.pauseAtExit);
    return 0;
}
