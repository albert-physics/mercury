# Installation

Mercury needs a C++17 compiler, CMake ≥ 3.15, [Eigen](https://eigen.tuxfamily.org) ≥ 3.4.0
and Minuit2. If Eigen or Minuit2 are not found on the system, CMake downloads them:
Eigen 3.4.0 from GitLab and the standalone Minuit2 from GitHub. Minuit2 from ROOT is used
when ROOT is available. OpenMP is used if found.

## Python

Install from GitHub:

```bash
pip install git+https://github.com/vovasolo/pymercury.git
```

or, from a local checkout (for development):

```bash
pip install .
```

The package is imported as `mercury`:

```python
import mercury
from mercury import lrm, rec
```

## C++

The C++ library is in `lib/` and builds as a static library, `Mercury`:

```bash
cmake -S lib -B build-lib
cmake --build build-lib
```

To use it in a CMake project, fetch it with `FetchContent`:

```cmake
include(FetchContent)

FetchContent_Declare(
  Mercury
  GIT_REPOSITORY https://github.com/vovasolo/pymercury
  SOURCE_SUBDIR lib
)
FetchContent_MakeAvailable(Mercury)

target_link_libraries(my_target PRIVATE Mercury)
```

The headers are in `lib/include/mercury`, for example `#include "lrmodel.h"`.
