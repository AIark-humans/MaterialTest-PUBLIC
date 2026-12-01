# HELIOS: Flexible Multilayer Radiation Shielding

HELIOS is a flexible multilayer radiation shield developed to protect spacecraft electronics from energetic particles. I developed the Geant4 radiation-transport simulation and computational analysis workflow to compare the energy deposited behind different shielding materials. **Pratyush Senthil** focused on manufacturability.

HELIOS stands for **Hydrogel Enhancing Layer Integrated Orbital Shield**. This public repository contains archived simulation data and the Python scripts I used to visualize the results.

## Recognition

- **[Texas Science & Engineering Fair](https://txsef.tamu.edu/awards/2026-category-awards/):** 2nd Place in Materials Science.
- **[Greater Austin Regional Science & Engineering Fair](https://sciencefest.org/rackforms/output/forms/sfawdsecplcsch/placessecbyschool.php?Page=3):** 2nd Place in Materials Science.
- **U.S. provisional patent application:** filed in January 2026.

## Experimental Proton-Beam Testing

<p align="center">
  <img src="assets/photos/helios-test-setup.jpg" alt="HELIOS proton-beam testing equipment at UT MD Anderson Cancer Center" width="760">
</p>

<p align="center"><em>Experimental proton-beam testing of HELIOS at UT MD Anderson Cancer Center at 220 MeV and 70 MeV.</em></p>

Dose deposition was measured during the experimental beam tests. The quantitative comparisons below are from the Geant4 simulations; experimental measurements are not included in this public archive.

## Material Design

HELIOS is a flexible, multilayer radiation-shielding material. The original simulation compared it against HDPE and a fixed 6 mm aluminium wall as a baseline. The aluminium thickness remained constant throughout the sweep; the thickness axis refers to the variable shielding configurations, not the aluminium wall.

## Methodology

I used Geant4 to model proton transport through the shielding and score absorbed dose and concentrated energy deposition in the detector.

The individual sample CSVs cover **10, 25, 50, 100, 150, and 300 MeV** protons. Most cover 2–15 cm shield thicknesses; the 150 MeV file extends to 20 cm. The original simulation driver swept 10, 25, 50, 100, and 300 MeV using **100,000 primary protons per run**.

The original detector used two measurements.

- **Absorbed dose:** deposited energy divided by the detector mass.
- **High Risk Events:** the original CSV label for simulation steps exceeding a specified energy-deposition-per-unit-length threshold. This is a screening metric for concentrated energy deposition, rather than a direct count of electronics failures. The original scorer is not included in this release, so the numerical threshold and its units remain unverified. The archived dose labels and conversions likewise have not been independently verified.

## Results

At 100 MeV, the archived data give approximately 47.3% lower summed dose and 40.7% fewer flagged energy-deposition steps for HELIOS than HDPE across the included shield thicknesses. At 300 MeV, the corresponding sums are about 2.1% and 5.9% higher. These are unweighted comparisons over the archived thickness grid, not mission-spectrum predictions.

![Dose versus shield thickness for the three material comparisons at 100 MeV.](Graphs/plot_Rad_100MeV.png)

*The 100 MeV plot shows how dose changes with thickness, rather than combining the whole dataset into one value.*

The [300 MeV data](Data/official_proton_300MeV.csv) show the higher-energy reversal. The archived aggregate figures are retained in Graphs as unweighted sums across the grid.

The underlying data are in [Data/](Data/), including [combined_output.csv](Data/combined_output.csv). The remaining energy-specific comparisons are in [Graphs/](Graphs/).

## Repository Structure

| Folder | Purpose |
| --- | --- |
| [Data/](Data/) | Sample CSV outputs and the combined dataset used for the aggregate plots |
| [Scripts/](Scripts/) | Python scripts for aggregate bar charts and dose-versus-thickness plots |
| [Graphs/](Graphs/) | Saved dose and high-risk-event comparisons |

## Public-Source Scope

The original HELIOS composite specification and simulation geometry are not included in this public release. This repository contains the original study data and visualization scripts. The separate reference PCB transport model is now maintained under the [flexible-polymer shielding study](https://github.com/AIark-humans/Aerospace-Radiation-Shielding-Sim-And-Analysis-#electronics-radiation-transport-model); it does not reproduce the HELIOS composite.

For a separate simulation repository with material definitions and a fuller analysis workflow, see my [flexible-polymer shielding study](https://github.com/AIark-humans/Aerospace-Radiation-Shielding-Sim-And-Analysis-).
