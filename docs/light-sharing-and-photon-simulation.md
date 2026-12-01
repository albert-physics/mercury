# Light sharing and photon simulation

Two `LRModel` methods describe how the light from one position is shared between the
sensors.

## `EvalAllNormalised(x, y, z)`

Returns, for each sensor $i$, its share of the total expected signal:

$$
f_i(x, y, z) = \frac{\text{Eval}_i(x, y, z)}{\sum_{j \in \text{enabled}} \text{Eval}_j(x, y, z)}
$$

- Disabled sensors get 0, and the fractions of the enabled sensors sum to 1.
- `Eval` includes the relative gain, so the gains also shape the fractions.
- If the sum is 0 or negative (for example, a position outside every LRF's domain), all
  fractions are 0.

## `SimulatePhotons(x, y, z, nphotons, seed=-1)`

Splits `nphotons` photons from $(x, y, z)$ over the sensors and returns the count in each.
The counts are drawn from a multinomial distribution with probabilities $f_i$, so:

- the counts always sum to `nphotons`;
- each count has mean $N f_i$ and variance $N f_i (1 - f_i)$;
- disabled sensors always get 0;
- negative LRF values (possible with an unconstrained fit) are treated as probability 0.

`seed` makes the result reproducible; a negative seed (the default) takes a random seed.
If every LRF is 0 at the position, all counts are 0 rather than summing to `nphotons`.

```python
counts = model.SimulatePhotons(120.0, -40.0, 500.0, 1000, seed=42)
```

### What `nphotons` means

The fractions come from LRFs fitted to measured signals, so they already contain
everything that differs between sensors: quantum efficiency, collection efficiency, and
the geometry of each sensor relative to the position. What normalisation removes is the
**overall** efficiency common to all sensors. `nphotons` is therefore the number of
photons **detected** in the whole array (photoelectrons, or phd if the LRFs were fitted to
areas in phd), not the number emitted.

To start from emitted photons, multiply by the detection efficiency at that position, for
example $g_1(x, y, z)$ for S1 light. Since that efficiency depends on position, it is not
the same number everywhere.

### Fixed total or fluctuating total

The multinomial answers: *given that exactly $N$ photons were detected, how are they shared?*
Fixing the total makes the sensor counts slightly anti-correlated.

If instead the total should fluctuate (for example, a fixed mean number of photons, each
detected independently), the counts are independent Poisson numbers with means
$\mu f_i$. That is the same as drawing the total from a Poisson distribution of mean $\mu$
and then calling `SimulatePhotons` with that total:

```python
import numpy as np

rng = np.random.default_rng()
total = rng.poisson(mean_detected_photons)
counts = model.SimulatePhotons(x, y, z, int(total))
```

### What is not simulated

`SimulatePhotons` only shares photons between sensors. It does not model the sensor
response: gain spread, single-photoelectron resolution, double photoelectron emission,
afterpulsing or thresholds.
