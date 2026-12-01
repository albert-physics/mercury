# Concepts

## Sensors and the light response model

An `LRModel` holds a fixed number of sensors, numbered from 0. Each sensor has:

| Property | Meaning | Default |
|---|---|---|
| position `x`, `y` | sensor position | set by `AddSensor(id, x, y)` |
| LRF | light response function: expected signal from light emitted at $(x, y, z)$ | default LRF, if one is set |
| gain | relative gain; `Eval` multiplies the LRF by it | 1 |
| disabled | excluded from sums, normalisation and simulation | enabled |
| group | sensors in a group share one LRF | no group |
| transform | maps world coordinates to the LRF's local coordinates (translate, rotate, reflect) | none |

Mercury does not fix units: positions are in whatever unit the LRFs were built in (for
example mm).

`Eval(id, x, y, z)` returns `gain × LRF(x, y, z)` for one sensor. `EvalAll(x, y, z)`
returns it for every sensor.

## LRF types

LRFs are created from JSON. The `type` key selects the kind of LRF:

| `type` | Description | Main keys |
|---|---|---|
| `Axial` | radial B-spline around $(x_0, y_0)$, independent of $z$ | `x0`, `y0`, `rmin`, `rmax`, `nint`, `compression`, `constraints` |
| `Axial3D` | radial B-spline with $z$ dependence | as `Axial`, plus `zmin`, `zmax`, `nintz`, `compress_z` |
| `XY` | 2D B-spline in $x, y$ | `xmin`, `xmax`, `nintx`, `ymin`, `ymax`, `ninty`, `constraints` |
| `XYZ` | 3D B-spline in $x, y, z$ | as `XY`, plus `zmin`, `zmax`, `nintz` |
| `Composite` | sum of several LRFs | `layers` |
| `Formula1` | analytic radial profile: `Gauss`, `Sech`, `Sech2` or `Cauchy` | `function`, `a`, `s`, `c`, `x0`, `y0`, `rmin`, `rmax` |
| `FormulaV` | radial profile from an expression | `expression`, `parnames`, `parvals`, `x0`, `y0`, `rmin`, `rmax` |
| `FormulaXY` | 2D profile from an expression | `expression`, `parnames`, `parvals`, `xmin`, `xmax`, `ymin`, `ymax` |

The `n…` keys set the number of spline intervals. A fitted spline LRF stores its
coefficients in `response`.

Spline fits can be constrained with `constraints`, a list of any of `"non-negative"`,
`"non-increasing"` and `"flattop"` (the last two apply to radial LRFs).

Radial LRFs can use a `compression` of the radius (for example
`{"method": "dualslope", "k": 5, "lam": 0.5, "r0": 1}`), which gives the spline more
resolution near the sensor.

### Domain

Each LRF is defined only inside its domain (for example `rmin ≤ r ≤ rmax`, or the
`xmin…xmax` box). Spline LRFs evaluate to 0 outside their domain. The formula LRFs do not
check it and keep returning the formula's value. Use `InDomain(id, x, y, z)` to check a
position.

## The model as JSON

A whole model saves to and loads from JSON:

```python
text = model.ModelAsJson()
model = lrm.LRModel(text)
```

The top level has `n_sensors`, `sensors` (one entry per sensor with `id`, `x`, `y`,
`gain`, `disabled`, `group_id` and `LRF`), `n_groups` and `groups`.

## Fitting

LRFs are fitted to calibration data: events at known positions with the signal measured
in each sensor.

1. `ClearAllFitData()`
2. `AddFitData(id, data)` for each sensor, where `data` is a list of rows
   `(x, y, z, signal)`. Calls add up, so data can be added in batches.
3. `FitSensor(id)` (or `FitGroup(gid)` for a group) fits the LRF.

Signals are divided by the sensor's gain before fitting, so the fitted LRF describes a
sensor with gain 1. Disabled sensors are not fitted.

`GetFitStatus(id)` and `GetLRFError(id)` report the result of the fit.

## Groups

Sensors that are expected to respond alike (for example, the same distance from the
centre in a symmetric array) can be grouped. A group has one LRF, fitted to the data of
all its members after transforming each into the group's frame. Groups are made with
`MakeGroupsByRadius`, `MakeGroupsRectangle`, `MakeGroupsSquare`, `MakeGroupsHexagon`,
`MakeGroupsNgon` or `MakeGroupsCommon`, or by hand with `CreateGroup` and `AddToGroup`.
Differences between members are then absorbed by their relative gains.

## Light collection correction

The sum of the LRFs over the enabled sensors, `GetLRFSum(x, y, z)`, is the total expected
signal at a position. After choosing a reference point with `SetRefPoint(x, y, z)`,

$$
\text{GetCorrFactor}(x, y, z) = \frac{\sum_i \text{LRF}_i(x_\text{ref}, y_\text{ref}, z_\text{ref})}{\sum_i \text{LRF}_i(x, y, z)}
$$

scales a signal measured at $(x, y, z)$ to what it would be at the reference point.
`GetCorrectedArea` applies this to measured areas directly. These functions take an
optional mask; sensors with `True` in the mask are left out of the sum.

## Reconstruction

Reconstructors are built from a model's JSON and fit each event's sensor signals:

| Class | Method |
|---|---|
| `RecCoG` | centre of gravity of the signals |
| `RecLS` | least squares fit of the LRFs to the signals (Minuit2) |
| `RecML` | maximum likelihood fit (Minuit2) |
| `RecCoG_MP`, `RecLS_MP`, `RecML_MP` | the same, processing many events on several threads |

The fit starts from a centre-of-gravity guess. `setCogRelCutoff` / `setCogAbsCutoff` set
which sensors enter the guess, and `setRecCutoffRadius`, `setRecRelCutoff` and
`setRecAbsCutoff` which sensors enter the fit. `setFixedZ` / `setFreeZ` choose 2D or 3D
fitting. A status of 0 from `getRecStatus()` means the fit succeeded.
