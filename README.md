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

## Database

Following grades of substances are listed in the database:

\
HCl: 25%, 32%, 35%, 36%, 37%\
H2SO4: 95%, 96%, 98%\
HNO3: 65%,68%, 69%, 70%\
H3PO4: 75%, 85%\
AcOH: 80%, 99,7%, 100%\
HCOOH: 98%\
HF: 40%, 48%\
HBr: 48%\
HI: 57%\
HClO4: 60%, 70%\
NH3; 25%, 28%\
KOH: 45%, 50%\
H2O2: 3%, 30%, 35%, 50%\
CH2O: 37%


The database can be altered by simply adding or removing lines from ```data/stock_densities.json```. Alteration of the json file requires a restart of the program, but not recompiling.

## License

MIT
