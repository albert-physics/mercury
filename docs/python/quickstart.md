# Python quick start

This example builds a small hexagonal sensor array, fits an LRF for each sensor to
simulated calibration data, and reconstructs events. A fuller version, with plots, is in
`examples/PyMercury example.ipynb`.

## Make a sensor array and calibration data

```python
import json
import numpy as np
from mercury import lrm, rec

rng = np.random.default_rng(1)

# hexagonal array of 37 sensors with unit pitch
sensor_x, sensor_y = [0.0], [0.0]
for ring in range(1, 4):
    for side in range(6):
        corner = ring * np.exp(1j * np.pi / 3 * side)
        step = np.exp(1j * np.pi / 3 * (side + 2))
        for k in range(ring):
            point = corner + k * step
            sensor_x.append(point.real)
            sensor_y.append(point.imag)
sensor_x, sensor_y = np.array(sensor_x), np.array(sensor_y)
n_sensors = len(sensor_x)

def random_positions(n, rmax):
    radius = rmax * np.sqrt(rng.random(n))
    angle = 2 * np.pi * rng.random(n)
    return radius * np.cos(angle), radius * np.sin(angle)

def simulate_signals(x, y, photons_at_centre=100):
    distance = np.hypot(x[:, None] - sensor_x, y[:, None] - sensor_y)
    return rng.poisson(photons_at_centre * np.exp(-distance**2))

flood_x, flood_y = random_positions(10000, 3.2)
flood_signals = simulate_signals(flood_x, flood_y)
```

## Create the model and fit the LRFs

Each sensor gets an `Axial` LRF centred on it:

```python
model = lrm.LRModel(n_sensors)
for id in range(n_sensors):
    model.AddSensor(id, sensor_x[id], sensor_y[id])
    lrf = {
        "type": "Axial",
        "x0": sensor_x[id],
        "y0": sensor_y[id],
        "rmin": 0,
        "rmax": 4 + np.hypot(sensor_x[id], sensor_y[id]),
        "nint": 15,
        "compression": {"method": "dualslope", "k": 5, "lam": 0.5, "r0": 1},
        "constraints": ["non-negative", "non-increasing", "flattop"],
    }
    model.SetLRF(id, json.dumps(lrf))

model.ClearAllFitData()
flood_z = np.zeros(len(flood_x))
for id in range(n_sensors):
    rows = np.column_stack((flood_x, flood_y, flood_z, flood_signals[:, id]))
    model.AddFitData(id, rows)
    model.FitSensor(id)

print(model.IsModelReady())
```

Save the fitted model as JSON to reuse it:

```python
with open("model.json", "w") as file:
    file.write(model.ModelAsJson())

with open("model.json") as file:
    model = lrm.LRModel(file.read())
```

## Evaluate the model

```python
expected = model.EvalAll(0.5, 0.2, 0)                # expected signal in each sensor
fractions = model.EvalAllNormalised(0.5, 0.2, 0)     # share of the total, sums to 1
photons = model.SimulatePhotons(0.5, 0.2, 0, 1000)   # 1000 photons split over the sensors
```

See {doc}`../light-sharing-and-photon-simulation` for what the last two mean.

## Reconstruct events

```python
test_x, test_y = random_positions(1000, 3.2)
test_signals = simulate_signals(test_x, test_y)

reconstructor = rec.RecML(model.ModelAsJson())
reconstructor.setCogRelCutoff(0.1)
reconstructor.setRecCutoffRadius(2.5)

saturated = [False] * n_sensors
reconstructor.ProcessEvent(test_signals[0].tolist(), saturated)
print(reconstructor.getRecStatus(), reconstructor.getRecX(), reconstructor.getRecY())
```

To process many events on several threads, use the `_MP` version:

```python
reconstructor = rec.RecML_MP(model.ModelAsJson(), 4)   # 4 threads
reconstructor.setCogRelCutoff(0.1)
reconstructor.setRecCutoffRadius(2.5)
reconstructor.ProcessEvents(test_signals.tolist(), (test_signals < 0).tolist())

status = np.array(reconstructor.getRecStatus())
reconstructed_x = np.array(reconstructor.getRecX())
good = status == 0
print("rms x error:", np.std(reconstructed_x[good] - test_x[good]))
```
