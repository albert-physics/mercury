from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import mercury

# pybind11 submodules are attributes of mercury, not importable modules, so register them for autodoc
for submodule_name in ("lrm", "rec", "formula"):
    sys.modules[f"mercury.{submodule_name}"] = getattr(mercury, submodule_name)

DOCS_DIR = Path(__file__).parent

# generate the C++ API XML that Breathe reads
subprocess.run(["doxygen", "Doxyfile"], cwd=DOCS_DIR, check=True)

project = "Mercury"
author = "Mercury developers"
release = "1.0.0"

extensions = [
    "myst_parser",
    "sphinx.ext.autodoc",
    "sphinx.ext.mathjax",
    "sphinx_copybutton",
    "breathe",
]

source_suffix = {".rst": "restructuredtext", ".md": "markdown"}
exclude_patterns = ["_build", "_doxygen"]

myst_enable_extensions = ["dollarmath", "colon_fence"]
myst_heading_anchors = 3

autodoc_default_options = {
    "members": True,
    "undoc-members": True,
    "member-order": "bysource",
    # pybind11 classes report their module as mercury._mercury.*, so autodoc treats them as imported
    "imported-members": True,
}

breathe_projects = {"mercury": str(DOCS_DIR / "_doxygen" / "xml")}
breathe_default_project = "mercury"

html_theme = "furo"
html_title = "Mercury"
