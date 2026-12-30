# lamflow-plugin-template

[![CI](https://github.com/lamflow/lamflow-plugin-template/actions/workflows/ci.yml/badge.svg)](https://github.com/lamflow/lamflow-plugin-template/actions/workflows/ci.yml)
[![ABI](https://img.shields.io/badge/ABI-Core%20v6%20%C2%B7%20Plugin%20v3-0f172a)](https://github.com/lamflow/lamflow/blob/main/docs/kernel-plugins.md)
[![Template](https://img.shields.io/badge/GitHub-Template%20Repo-14b8a6)](https://github.com/lamflow/lamflow-plugin-template/generate)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue)](LICENSE)

A 5-minute starter template for building, testing, and shipping out-of-tree C++17 kernel plugins against a prebuilt [LamFlow](https://github.com/lamflow/lamflow) `v0.5.x+` native SDK (Core ABI v6 / Plugin ABI v3) — **without cloning or compiling the LamFlow monorepo**.

## What is included

| Path | Purpose |
| --- | --- |
| [`CMakeLists.txt`](CMakeLists.txt) | `find_package(lamflow CONFIG REQUIRED)` + `lamflow_add_plugin()` + CTest wiring |
| [`plugin.yaml`](plugin.yaml) | Canonical plugin manifest convention (ABI versions, kernel contracts, options, metadata, counters) |
| [`src/threshold_kernel.hpp`](src/threshold_kernel.hpp) | Idiomatic C++17 kernel (`GetContract`, `Initialize`, `BeginRun`, `Process`, `EndRun`, metadata, counters) |
| [`src/plugin.cc`](src/plugin.cc) | Plugin entry points via `<lamflow/plugin.hpp>` + optional `LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX(...)` probes |
| [`tests/threshold_kernel_test.cc`](tests/threshold_kernel_test.cc) | Standalone `lamflow::KernelRunner` unit tests (multi-run state, option validation, contract enforcement) |
| [`examples/pipeline.yaml`](examples/pipeline.yaml) | Runnable YAML graph (`RangeSourceKernel` -> `ThresholdKernel` -> `type: route` -> `SinkKernel`) |
| [`tests/python_smoke.py`](tests/python_smoke.py) | Verifies the exact same plugin binary loads in Python via `lamflow.load_plugin()` |
| [`.github/workflows/ci.yml`](.github/workflows/ci.yml) | Linux + macOS CI downloading a released LamFlow native SDK archive |

## 5-minute quickstart

### 1. Install or download a prebuilt LamFlow native SDK

Use the one-line SHA-256 verified installer (Linux `x86_64`/`aarch64` & macOS `arm64`; on Windows PowerShell use `irm https://lamflow.github.io/lamflow/install.ps1 | iex`):

```bash
curl -fsSL https://lamflow.github.io/lamflow/install.sh | sh -s -- --prefix "$PWD/sdk"
```

Or download a pinned release archive directly from [LamFlow Releases](https://github.com/lamflow/lamflow/releases):

```bash
# Example for Linux x86_64 (also published: linux-aarch64, macos-arm64, windows-x86_64)
LAMFLOW_VERSION=v0.9.0
mkdir -p sdk
curl -fsSL "https://github.com/lamflow/lamflow/releases/download/${LAMFLOW_VERSION}/lamflow-${LAMFLOW_VERSION}-linux-x86_64.tar.gz" \
  | tar -xz -C sdk --strip-components=1
```

### 2. Configure, build, and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$PWD/sdk"
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

CTest runs:
1. `threshold_kernel_test` — in-process `lamflow::KernelRunner` unit tests.
2. `cli_contract_probe` — verifies `lamflow kernels --json --contracts` discovers `ThresholdKernel` with its declared `I64 -> I64` contract.
3. `cli_pipeline_smoke` — runs `examples/pipeline.yaml` through `lamflow run` and writes `pipeline.trace.json` + `pipeline.diag.dot`.

### 3. Run from the CLI (`LAMFLOW_KERNEL_PATH`)

```bash
export LAMFLOW_KERNEL_PATH="$PWD/build"

# Inspect discovered kernels and static port contracts
./sdk/bin/lamflow kernels --json --contracts

# Run the sample pipeline with runtime tracing and diagnostic DOT output
./sdk/bin/lamflow run examples/pipeline.yaml \
  --trace build/pipeline.trace.json \
  --diag-dot build/pipeline.diag.dot
```

### 4. Load the exact same binary in Python

No separate build is required for Python — pass the compiled plugin file directly to `lamflow.load_plugin()`:

```bash
python3 tests/python_smoke.py build/liblamflow_threshold_plugin.so   # .dylib on macOS, .dll on Windows
```

## Turning this template into your own plugin

1. **Rename** the CMake project and plugin target in `CMakeLists.txt` (`lamflow_add_plugin(my_plugin ...)`).
2. **Replace** `src/threshold_kernel.hpp` with your kernel(s) and register them with `LAMFLOW_REGISTER_KERNEL_AS(ns::MyKernel, "MyKernel")` in `src/plugin.cc`.
3. **Declare port contracts** in `static void GetContract(lamflow::Contract& c)` using built-in types (`LAMFLOW_TYPE_BUFFER`, `LAMFLOW_TYPE_I64`, `LAMFLOW_TYPE_F64`, `LAMFLOW_TYPE_STR`, `LAMFLOW_TYPE_BYTES`, `LAMFLOW_TYPE_BOOL`) so cross-language graphs and `lamflow kernels --contracts` can validate edges statically.
4. **Keep `plugin.yaml` and C ABI compatibility probes in sync** with your kernel names, `abi.min_lamflow_version`, `abi.required_features`, `abi.optional_features`, options, emitted metadata keys, and counters. On LamFlow `v0.11.0+` you can validate your manifest directly with `lamflow plugin verify --manifest plugin.yaml` and inspect loaded plugins with `lamflow plugin doctor`.
5. **Pin ABI expectations**: Core ABI v6 and Plugin ABI v3 are frozen (strictly additive-only across `v0.5.x`–`v0.12.x+`). Guard `LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX(...)` with `#ifdef LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX` so the exact same plugin source builds cleanly against both older (`v0.5.x`–`v0.10.x`) and newer (`v0.11.0+`) LamFlow SDKs.

## Official Plugins Built on This ABI

- [`lamflow-onnx`](https://github.com/lamflow/lamflow-onnx) — ONNX Runtime real-time vision detection (`LamFlowGpuBuffer` zero-copy)
- [`lamflow-ncnn`](https://github.com/lamflow/lamflow-ncnn) — Tencent NCNN edge & Android Vulkan inference
- [`lamflow-whisper`](https://github.com/lamflow/lamflow-whisper) — Silero VAD + `whisper.cpp` streaming speech-to-text
- [`lamflow-llama`](https://github.com/lamflow/lamflow-llama) — `llama.cpp` + `libmtmd` streaming LLM & VLM
- [`lamflow-tts`](https://github.com/lamflow/lamflow-tts) — `sherpa-onnx` streaming neural TTS + live barge-in

## License

Apache-2.0 — see [`LICENSE`](LICENSE).
