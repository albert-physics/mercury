# Building these docs

The site is built with [Sphinx](https://www.sphinx-doc.org):

- the guide pages are Markdown (MyST) files in `docs/`;
- the Python API is read from the compiled `mercury` module by autodoc, so the package
  must be installed first;
- the C++ API is generated from the headers by [Doxygen](https://www.doxygen.nl) and
  shown by [Breathe](https://breathe.readthedocs.io). `docs/conf.py` runs Doxygen
  automatically.

## Build locally

You need Doxygen on your `PATH` (for example from your package manager, or
`conda install -c conda-forge doxygen`). Then:

```bash
pip install . -r docs/requirements.txt
sphinx-build -b html docs docs/_build/html
```

Open `docs/_build/html/index.html` in a browser.

## Documenting code

- **Python**: give each binding a docstring and named arguments in `src/mercury/*.cpp`:

  ```cpp
  .def("EvalAll", &LRModel::EvalAll,
      "Expected signal of every sensor at (x, y, z)",
      py::arg("x"), py::arg("y"), py::arg("z"))
  ```

  Without `py::arg`, the arguments appear as `arg0`, `arg1`, ... in the API pages.

- **C++**: add Doxygen comments in the headers in `lib/include/mercury`:

  ```cpp
  /// Expected signal of every sensor at (x, y, z), including relative gains.
  std::vector<double> EvalAll(double x, double y, double z);
  ```

## Publishing

`.github/workflows/docs.yml` builds the site on every push and pull request, and
publishes it to GitHub Pages on pushes to `master`. To turn publishing on, set
**Settings → Pages → Build and deployment → Source** to **GitHub Actions** in the
repository.
