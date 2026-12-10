# Interference Lab

Wave-optics simulation of laser beams in C++. Light is represented as a complex field and propagated with FFTs, so diffraction and interference come out of the physics rather than being drawn in.

![Gaussian beam after 2 m of propagation](docs/gaussian_beam_2m.png)

## Features

- Complex vector field (Ex, Ey) on a square grid
- Gaussian beam source with arbitrary linear polarisation
- Angular-spectrum propagation using FFTW, with cached plans and transfer function
- Tests that compare simulation output with analytic results

Planned: thin lens, mirror, iris and slits; linear polariser and beam splitter (Michelson interferometer); an ImGui optical bench.

## Building

Requires a C++17 compiler, CMake 3.16+ and FFTW3
(`apt install libfftw3-dev`, `brew install fftw`, or `vcpkg install fftw3` on Windows).

```bash
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

## Example

`examples/gaussian_beam.cpp` propagates a 0.4 mm, 633 nm beam over 2 m and prints its radius next to the analytic value:

```
   z (m)     sim w (mm)  theory w (mm)    error %
    0.00         0.4000         0.4000      0.000
    1.00         0.6432         0.6432      0.000
    2.00         1.0840         1.0840     -0.000
```

## How propagation works

The field is decomposed into plane waves with a 2D FFT. Each plane wave with transverse wavenumbers (kx, ky) picks up a phase over distance z, after which an inverse FFT gives the new field:

```
H(kx, ky) = exp( i z sqrt(k^2 - kx^2 - ky^2) )
```

Components with kx^2 + ky^2 > k^2 are evanescent and are discarded.

## License

MIT
