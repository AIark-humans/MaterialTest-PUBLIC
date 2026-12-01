# HELIOS: Flexible Multilayer Radiation Shielding

HELIOS is a flexible multilayer radiation shield developed to protect spacecraft electronics from energetic particles. I developed the Geant4 radiation-transport simulation and computational analysis workflow to compare the energy deposited behind different shielding materials. **Pratyush Senthil** focused on manufacturability.

HELIOS stands for **Hydrogel Enhancing Layer Integrated Orbital Shield**. This public repository contains selected simulation source, sample data, and the Python scripts I used to visualize the results.

## Recognition

- **Texas Science & Engineering Fair:** 2nd Place in Materials Science.
- **Greater Austin Regional Science & Engineering Fair:** 2nd Place in Materials Science.
- **U.S. provisional patent application:** filed in January 2026.

## Test setup

<p align="center">
  <img src="assets/photos/helios-test-setup.jpg" alt="Radiation-testing equipment and instruments arranged for HELIOS" width="760">
</p>

<p align="center"><em>HELIOS radiation-testing setup.</em></p>

## Material Design

HELIOS is a flexible, multilayer radiation-shielding material. The original simulation compared it against HDPE and an aluminium baseline. The saved data show that comparison.

## Methodology

I used Geant4 to model proton transport through the shielding and score absorbed dose and concentrated energy deposition in the detector.

The individual sample CSVs cover **10, 25, 50, 100, 150, and 300 MeV** protons. Most cover 2–15 cm shield thicknesses; the 150 MeV file extends to 20 cm. The original simulation driver swept 10, 25, 50, 100, and 300 MeV using **100,000 primary protons per run**.

The original detector used two measurements.

- **Absorbed dose:** deposited energy divided by the detector mass.
- **High Risk Events:** the original CSV label for simulation steps whose deposited energy per unit length exceeds **10 keV/µm**. This is a screening metric for concentrated energy deposition, rather than a direct count of electronics failures.

## Results

The saved comparative data show lower aggregate absorbed dose and fewer flagged high-energy-deposition steps for HELIOS than for the HDPE and aluminium comparison materials across the included energies and thicknesses.

![Aggregate absorbed dose for aluminium, HDPE, and HELIOS in the included sample data.](Graphs/BarAggregate_Radiation.png)

*The bar chart sums the dose values in the included combined dataset. HELIOS has a lower aggregate dose than the HDPE and aluminium comparisons.*

![Aggregate high-risk-event counts for aluminium, HDPE, and HELIOS in the included sample data.](Graphs/BarAggregate_HRE.png)

*The second comparison shows fewer flagged energy-deposition steps for HELIOS in the same sample dataset. These aggregates combine multiple energies and thicknesses.*

![Dose versus shield thickness for the three material comparisons at 100 MeV.](Graphs/plot_Rad_100MeV.png)

*The 100 MeV plot shows how dose changes with thickness, rather than combining the whole dataset into one value.*

The underlying data are in [Data/](Data/), including [combined_output.csv](Data/combined_output.csv). The remaining energy-specific comparisons are in [Graphs/](Graphs/).

## PCB simulation

The Geant4 model uses a populated 80 × 55 mm four-layer PCB. Sensitive silicon cells in the microcontroller and memory register single-event upset (SEU) candidates when estimated collected charge reaches 0.20 fC within 100 ps under the default settings.

### Reference multilayer shielding configuration

The public `matTest` uses three equal-thickness reference layers in place of the original HELIOS composite. The default 3 mm stack is 2 mm in front of the PCB. The table lists the layers in beam order.

| Layer | Geant4 material | Default thickness |
| --- | --- | ---: |
| 1 | Aluminium (`G4_Al`) | 1 mm |
| 2 | Polyethylene (`G4_POLYETHYLENE`) | 1 mm |
| 3 | Polyimide (`G4_KAPTON`) | 1 mm |

![Simulated PCB behind three dummy shield layers, outlined in blue, gold, and teal.](assets/pcb/pcb-model.png)

*The coloured outlines mark the three dummy layers. Purple regions show the silicon dies.*

![Cyan proton track through the three dummy layers and into the PCB's memory die.](assets/pcb/pcb-proton-event.png)

*In this 40 MeV replay, a modeled memory cell crossed the upset threshold.*

### Build and run

Use a C++17 compiler and Geant4 11.3 with its physics datasets and visualization support. If needed, set `Geant4_DIR` to the directory containing `Geant4Config.cmake`.

```sh
cmake -S Simulation -B build
cmake --build build --config Release
./build/matTest --events 20000 --energy 40
```

With Visual Studio on Windows, run `.\build\Release\matTest.exe` with the same arguments.

The default run compares a bare PCB with the dummy stack. `electronics_upsets.csv` identifies the dummy shield as `three_dummy_layers` and reports the layer count, material order, and upset statistics. `electronics_upsets_candidates.csv` records the cells and particle steps that crossed the threshold. Use `--shield-material G4_Al` or `--shield-material HDPE` for a single-material comparison.

Run `matTest --vis` to open the board viewer. To replay the event pictured above, use `--beam-target memory --replay-event 1 --replay-scenario shielded --vis` with the default shield settings.

### Original Material Test sweep

The `--sweep` mode uses the energy and thickness grid from my local `matTest` driver. It compares aluminium, HDPE, and the three dummy layers at 10, 25, 50, 100, and 300 MeV and 20–150 mm total shield thickness in 5 mm increments. The measured quantities in this PCB sweep are upset candidates and their probabilities.

This example runs the three shield configurations at 100 MeV and 25 mm total thickness.

```sh
./build/matTest --sweep --energy 100 --shield-thickness-mm 25 --events 1000 --output pcb_sweep.csv
```

## Contributions

I primarily handled **simulation and computational modelling**: building the Geant4 comparison, modelling shielding performance, and writing the Python scripts used to visualize the results. **Pratyush Senthil** focused on manufacturability.


## Repository Structure

| Folder | Purpose |
| --- | --- |
| [Simulation/](Simulation/) | Geant4 PCB geometry, proton beam, and sensitive-cell scoring |
| [assets/pcb/](assets/pcb/) | PCB geometry and event replay images |
| [Data/](Data/) | Sample CSV outputs and the combined dataset used for the aggregate plots |
| [Scripts/](Scripts/) | Python scripts for aggregate bar charts and dose-versus-thickness plots |
| [Graphs/](Graphs/) | Saved dose and high-risk-event comparisons |

## Public-Source Scope

The original HELIOS composite specification and simulation geometry are not included in this public release. This repository contains the PCB model, reference shield stack, and original study data. The reference stack is not the HELIOS composite.

For a separate simulation repository with material definitions and a fuller analysis workflow, see my [flexible-polymer shielding study](https://github.com/AIark-humans/Aerospace-Radiation-Shielding-Sim-And-Analysis-).
