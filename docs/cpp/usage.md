# C++ usage

The C++ classes are the same as in Python; the Python methods are thin wrappers. Link the
`Mercury` CMake target (see {doc}`../installation`) and include the headers you need.

## Load a model and evaluate it

```cpp
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#include "lrmodel.h"

int main()
{
    std::ifstream file("model.json");
    std::stringstream buffer;
    buffer << file.rdbuf();
    LRModel model(buffer.str());

    double x = 120.0, y = -40.0, z = 500.0;

    std::vector<double> expected = model.EvalAll(x, y, z);
    std::vector<double> fractions = model.EvalAllNormalised(x, y, z);
    std::vector<int> photons = model.SimulatePhotons(x, y, z, 1000, 42);

    for (int id = 0; id < model.GetSensorCount(); id++)
        std::cout << id << " " << expected[id] << " " << fractions[id] << " " << photons[id] << "\n";
    return 0;
}
```

## Create LRFs

LRFs are made from JSON, either by the model or with `LRF::mkFromJson`:

```cpp
LRModel model(n_sensors);
for (int id = 0; id < n_sensors; id++) {
    model.AddSensor(id, sensor_x[id], sensor_y[id]);
    model.SetJsonLRF(id, R"({"type": "XY", "xmin": -4, "xmax": 4, "nintx": 15,
                             "ymin": -4, "ymax": 4, "ninty": 15,
                             "constraints": ["non-negative"]})");
}
```

The model takes ownership of LRFs passed to `SetLRF`.

## Fit and reconstruct

```cpp
#include "reconstructor.h"

model.ClearAllFitData();
for (int id = 0; id < n_sensors; id++) {
    model.AddFitData(id, rows_for_sensor[id]);   // std::vector<Vec4data>: {x, y, z, signal}
    model.FitSensor(id);
}

RecML reconstructor(&model);
reconstructor.setCogRelCutoff(0.1);
reconstructor.setRecCutoffRadius(2.5);
reconstructor.ProcessEvent(signals, saturated);  // std::vector<double>, std::vector<bool>
if (reconstructor.getRecStatus() == 0)
    std::cout << reconstructor.getRecX() << " " << reconstructor.getRecY() << "\n";
```

A reconstructor built from `&model` keeps a pointer to it, so the model must outlive the
reconstructor. Building it from `model.GetJsonString()` gives it its own copy.
