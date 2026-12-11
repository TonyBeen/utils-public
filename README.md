# utils

C++ utility library. Build from the `utils/` directory. Initialize the libiconv submodule before building on Linux or Windows.

```sh
git submodule update --init --recursive
cmake -S utils -B build -DUTILS_DYNAMIC_LIB=OFF
cmake --build build
```
