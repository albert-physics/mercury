# Mercury

Mercury reconstructs event positions and energies from the signals of an array of
photosensors (PMTs or SiPMs). It does this with a **light response model**: for every
sensor, a light response function (LRF) gives the expected signal for light emitted at
a position $(x, y, z)$.

Mercury is a C++17 library with Python bindings (pybind11). Both expose the same classes:

- `LRModel`: the sensor array and its LRFs. It is fitted to calibration data and then
  evaluated at any position.
- Reconstructors (`RecCoG`, `RecLS`, `RecML` and multithreaded `_MP` versions): find the
  position and energy that best match an event's sensor signals.

```{toctree}
:maxdepth: 2
:caption: User guide

installation
concepts
python/quickstart
light-sharing-and-photon-simulation
cpp/usage
```

```{toctree}
:maxdepth: 2
:caption: API reference

python/api
cpp/api
```

```{toctree}
:maxdepth: 1
:caption: Development

building-docs
```
