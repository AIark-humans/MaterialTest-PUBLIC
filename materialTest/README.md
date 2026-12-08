# Hydrogel Enhancing Layer Integrated Orbital Shield (HELIOS) material test

This Geant4 example sweeps aluminum (`G4_Al`), high-density polyethylene (0.961 g/cm³), and elemental carbon (`G4_C`) shields. Each shield is 40 cm × 40 cm and varies in thickness from 2 to 15 cm in 0.5 cm steps. A 5 cm vacuum gap separates the shield from a 60 cm × 60 cm × 5 cm elemental silicon (`G4_Si`) scoring block.

[HELIOS project overview and archived results](../README.md)

## Build and run

Use CMake 3.16 or newer, a C++17 compiler, and Geant4 with its physics datasets. On Windows, configure from an x64 developer command prompt.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="<Geant4 install prefix>" -DCMAKE_BUILD_TYPE=Release -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build --config Release
```

Load your Geant4 runtime environment with `geant4.sh` on Unix-like systems or `geant4.bat` in the Windows command prompt. Run the executable from the directory where you want the comma-separated values (CSV) files.

```sh
./build/matTest --events 10
```

Use `.\build\matTest.exe` for a Windows single-configuration build or `.\build\Release\matTest.exe` for a Visual Studio build. The default is 100,000,000 protons per configuration. Pass `--events` to set a smaller count for a quick run.

## Output

The test writes `helios_proton_<energy>MeV.csv` for 10, 25, 50, 100, and 300 MeV protons. Each file has one row per shield material and thickness. Dose is total energy deposited in the silicon block divided by its mass, reported in rad. The `High Risk Events` column counts individual steps with deposited energy per path length above 10 keV/µm.
