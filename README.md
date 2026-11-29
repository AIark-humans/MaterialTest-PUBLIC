# HELIOS: Flexible Multilayer Radiation Shielding

HELIOS is a flexible multilayer radiation shield developed to protect spacecraft electronics from energetic particles. My contribution focused on modelling the shield in Geant4 and analyzing the energy deposited behind different shielding materials. **Pratyush Senthil** focused on manufacturability.

HELIOS stands for **Hydrogel Enhancing Layer Integrated Orbital Shield**. This public repository contains selected simulation source, sample data, and the Python scripts I used to visualize the results.

## Test setup

<p align="center">
  <img src="assets/photos/helios-test-setup.jpg" alt="Radiation-testing equipment and instruments arranged for HELIOS" width="760">
</p>

<p align="center"><em>HELIOS radiation-testing setup.</em></p>

## Material Design

HELIOS is a flexible, multilayer radiation-shielding material. The public simulation compares it against HDPE and an aluminium baseline. Its detailed material geometry was intentionally left out of this release; the available code and data show the computational comparison without exposing those files.

## Methodology

I used Geant4 to model proton transport through the shielding and score absorbed dose and concentrated energy deposition in the detector.

The individual sample CSVs cover **10, 25, 50, 100, 150, and 300 MeV** protons. Most cover 2–15 cm shield thicknesses; the 150 MeV file extends to 20 cm. The checked-in simulation driver sweeps 10, 25, 50, 100, and 300 MeV, using **100,000 primary protons per run**.

The detector records two quantities:

- **Absorbed dose:** deposited energy divided by the detector mass.
- **High Risk Events:** the original CSV label for simulation steps whose deposited energy per unit length exceeds **10 keV/µm**. This is a screening metric for concentrated energy deposition, rather than a direct count of electronics failures.

## Results

![Aggregate absorbed dose for aluminium, HDPE, and HELIOS in the included sample data.](Graphs/BarAggregate_Radiation.png)

*The bar chart sums the dose values in the included combined dataset. HELIOS has a lower aggregate dose than the HDPE and aluminium comparisons.*

![Aggregate high-risk-event counts for aluminium, HDPE, and HELIOS in the included sample data.](Graphs/BarAggregate_HRE.png)

*The second comparison shows fewer flagged energy-deposition steps for HELIOS in the same sample dataset. These aggregates combine multiple energies and thicknesses.*

![Dose versus shield thickness for the three material comparisons at 100 MeV.](Graphs/plot_Rad_100MeV.png)

*The 100 MeV plot shows how dose changes with thickness, rather than combining the whole dataset into one value.*

The underlying data are in [Data/](Data/), including [combined_output.csv](Data/combined_output.csv). The remaining energy-specific comparisons are in [Graphs/](Graphs/).

## Contributions

I primarily handled **simulation and computational modelling**: building the Geant4 comparison, modelling shielding performance, and writing the Python scripts used to visualize the results. **Pratyush Senthil** focused on manufacturability.

## Recognition

- **Texas Science & Engineering Fair:** 2nd Place in Materials Science.
- **Greater Austin Regional Science & Engineering Fair:** 2nd Place in Materials Science.
- **U.S. provisional patent application:** filed in January 2026.

## Repository Structure

| Folder | Purpose |
| --- | --- |
| [Simulation/](Simulation/) | Public Geant4 source: proton generation, physics setup, detector scoring, and the sweep driver |
| [Data/](Data/) | Sample CSV outputs and the combined dataset used for the aggregate plots |
| [Scripts/](Scripts/) | Python scripts for aggregate bar charts and dose-versus-thickness plots |
| [Graphs/](Graphs/) | Saved dose and high-risk-event comparisons |

## Public-Source Scope

This is a partial research-code release. The original public release intentionally omitted `construction.cc` and `construction.hh`, along with `costGraph.py`.

For a separate simulation repository with material definitions and a fuller analysis workflow, see my [flexible-polymer shielding study](https://github.com/AIark-humans/Aerospace-Radiation-Shielding-Sim-And-Analysis-).
