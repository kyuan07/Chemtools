# Chemtools

Chemistry calculators written in C++: molar mass, concentration from mass, mass from concentration, and molarity/volume from weight percentage (with a database of common stock solution densities).

Runs in the browser via WebAssembly: **https://projects.kyuan.ca/chemtools/**.

## Installation

Android: 

- Open **https://projects.kyuan.ca/chemtools/** in **Google Chrome**. 
- Tap **More**
- Tap **Install and create shortcut** 
- Tap **Install**

iOS: 

- Open **https://projects.kyuan.ca/chemtools/** in **Safari**. 
- Tap **More** (Hamburger menu) **→ Share** 
- Scroll down to the list of options
- Tap **Add to Home Screen**
- Turn on **Open as Web App**
- Tap **Add**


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

## Usage

You can generally use the terminal version of the app by simply following the build instructions as described above. If you do not wish to compile yourself, a .zip is available in the releases page.

### Windows:
Download the .zip file labelled Windows-x64. Then unzip and run the exe **from the folder**. Do not remove the .exe file from the folder, as the file needs the directory to function. 

Windows will likely complain about it not being safe as it is an unsigned executable. You can get by this by clicking **More info → Run anyway**.

### Linux:
Download the .zip file labelled Linux. In your terminal run:
``` bash
#Replace FOLDER with the path you downloaded to, e.g. ~/Downloads
cd FOLDER && unzip Chemtools-Linux.zip
```
Now you should have a folder in the same directory named Chemtools-Linux. Go into the folder with 
``` bash
cd Chemtools-Linux
```
Then run the file with 
``` bash
./chemtools
```
There is a possibility that you may need to give the file execute permissions. If the console says that you do not have permission to run the file, type:
``` bash
chmod u+x ./chemtools
```
Then rerun the command to run it.

### Python:
Chemtools is also available as a Python library. It requires Python 3.10 or newer, on one of:
- Linux (64-bit Intel/AMD)
- Windows (64-bit Intel/AMD)

To install the program as a python library, download Chemtools-Python.zip from the **Releases** page on Github.

In the folder that you downloaded Chemtools-Python.zip into, unzip the folder. Then, in your terminal, run: 

```bash
#Replace FOLDER with the path that you downloaded to, e.g. ~/Downloads
cd FOLDER
pip install --no-index --find-links Chemtools-Python chemtools
```
If pip gives an `externally-managed-environment` error, install it inside a [virtual environment](https://docs.python.org/3/library/venv.html).

Usage example:
```python
import chemtools as ct

print(ct.molar_mass("H2O"))                             # 18.015 g/mol
print(ct.concentration_to_mass("NaCl", "1M", "500mL"))  # 29.22 g
print(ct.get_density("HCl", 37))                        # 1.184 g/cm3
```

Use `help(ct)` to see all the functions. Masses, volumes and concentrations are strings, and units are case-sensitive (`"mL"`, not `"ml"`).


## Database

This program also contains a database of different grades of substances and their densities. This is used for calculating the molarities and/or the stock volume needed to create a solution based off of w/w percentages. When using the terminal version of the program, if the given grade matches one in the database, the program should skip the input of density, on the web version, the density input can be left empty to use the saved data.

Python users can look up any value listed in the database by simply using function get_density(formula, percentage).

Following grades of substances are listed in the database:


HCl: 25%, 32%, 35%, 36%, 37%\
H2SO4: 95%, 96%, 98%\
HNO3: 65%, 68%, 69%, 70%\
H3PO4: 75%, 85%\
CH3COOH: 80%, 99.7%, 100%\
HCOOH: 98%\
HF: 40%, 48%\
HBr: 48%\
HI: 57%\
HClO4: 60%, 70%\
NH3; 25%, 28%, 30%\
KOH: 45%, 50%\
NaOH: 30%, 32%, 50%\
H2O2: 3%, 30%, 35%, 50%\
CH2O: 37%


On the terminal version of the program, the database can be altered by simply adding or removing lines from ```data/stock_densities.json```. Alteration of the json file requires a restart of the program, but not recompiling.

## License

MIT