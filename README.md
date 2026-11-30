# Dot Product: C vs x86-64

**Name:** Dustine Gian G. Rivera (S30D) - solo

Computes `sdot = A[0]*B[0] + A[1]*B[1] + ... + A[n-1]*B[n-1]` with a C kernel (`cdot.c`) and an x86-64 kernel (`asmdot.asm`). The x86-64 kernel uses scalar SIMD registers and instructions (`movsd`, `mulsd`, `addsd`).

**To run:** open `riveraMP.slnx` in Visual Studio 2026, set it to x64 Debug or Release, then press Ctrl+F5. NASM must be at `C:\NASM\nasm.exe`.

**Note:** I used n = 2^28 instead of 2^30. The two vectors need 16 GB at 2^30 and 8 GB at 2^29, but my laptop has 7.4 GB of usable RAM.

## Execution time (average of 20 runs, in ms)

| n | Debug C | Debug x86-64 | Release C | Release x86-64 |
|---|---:|---:|---:|---:|
| 2^20 | 3.617 | 0.948 | 1.165 | 1.113 |
| 2^24 | 53.165 | 15.504 | 16.089 | 15.414 |
| 2^28 | 815.090 | 217.421 | 284.391 | 257.621 |

Only the kernel calls are timed.

## Analysis

- **Debug:** x86-64 is about 3.4 to 3.8 times faster. Debug C is not optimized, so it keeps its variables in memory. The x86-64 kernel keeps the sum, pointers and counter in registers.
- **Release:** both are close, with x86-64 about 4 to 10% faster. The compiler optimizes the C kernel, while the x86-64 code stays the same in both modes.
- At 2^28 in Release, run 1 was slow (1001.9 ms for C, 511.9 ms for x86-64), likely because of memory use. Without run 1, the averages are 246.6 ms and 244.2 ms. The table keeps all 20 runs.
- Both kernels displayed the same result in every test, and all correctness checks passed.

## Screenshots

Each screenshot shows the C output, the x86-64 output and the correctness check.

### Debug

![Debug 2^20](screenshots/debug_2_20.png)
![Debug 2^24](screenshots/debug_2_24.png)
![Debug 2^28](screenshots/debug_2_28.png)

### Release

![Release 2^20](screenshots/release_2_20.png)
![Release 2^24](screenshots/release_2_24.png)
![Release 2^28](screenshots/release_2_28.png)

## Project specification

![Project specification](screenshots/project_spec.png)
![Project specification, continued](screenshots/project_spec_2.png)

## Video
https://drive.google.com/file/d/1YxkVLJSU76SrfqJVIQ47GZ_sbdhhiGSQ/view?usp=sharing
