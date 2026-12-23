# Chemtools

Chemistry calculators written in C++: molar mass, concentration from mass, mass from concentration, and molarity/volume from weight percentage (with a database of common stock solution densities).

Runs in the browser via WebAssembly: **https://projects.kyuan.ca/chemtools/**.

## Installation

Android: open **https://projects.kyuan.ca/chemtools/** in **Google Chrome**. Click "More", then click "Install and create shortcut" and finally "Install".

iOS: open **https://projects.kyuan.ca/chemtools/** in **Safari**. Click "More" (Hamburger menu), then "Share". Scroll down to the list of options, then tap "Add to Home Screen". Turn on "Open as Web App" and then tap "Add".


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

This program also contains a databse of different grades of substances and their densities. This is used for calculating the molarities and/or the stock volume needed to create a solution based off of w/w percentages. When using the terminal version of the program, if the given grade matches one in the database, the program should skip the input of density, on the web version, the density input can be left empty to use the saved data.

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
