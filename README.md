# Chemtools

Chemistry calculators written in C++: molar mass, concentration from mass, mass from concentration, and molarity/volume from weight percentage (with a database of common stock solution densities).

Runs in the browser via WebAssembly: **https://projects.kyuan.ca/chemtools/** (all calculations run locally, nothing is uploaded).

## Build

Terminal version (needs CMake and a C++23 compiler):

```bash
cmake -B build && cmake --build build
./build/chemtools
```

Web version (needs [Emscripten](https://emscripten.org)):

```bash
emcmake cmake -B build-wasm && cmake --build build-wasm
bash scripts/build-site.sh
cd site && python -m http.server   # open http://localhost:8000/chemtools/
```

## License

MIT
