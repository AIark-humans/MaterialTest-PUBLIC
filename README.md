# HELIOS: Flexible Multilayer Radiation Shielding

HELIOS is a flexible multilayer radiation shield developed to protect spacecraft electronics from energetic particles. I developed the Geant4 radiation-transport simulation and computational analysis workflow to compare the energy deposited behind different shielding materials. **Pratyush Senthil** focused on manufacturability.

HELIOS stands for **Hydrogel Enhancing Layer Integrated Orbital Shield**. This public repository contains archived simulation data and the Python scripts I used to visualize the results.

[Experimental testing](#experimental-proton-beam-testing) · [Results](#results) · [Repository structure](#repository-structure)

## Recognition

- 2nd place in Materials Science at the [Texas Science & Engineering Fair](https://txsef.tamu.edu/awards/2026-category-awards/).
- 2nd place in Materials Science at the [Greater Austin Regional Science & Engineering Fair](https://sciencefest.org/rackforms/output/forms/sfawdsecplcsch/placessecbyschool.php?Page=3).
- U.S. provisional patent application filed in January 2026.

## Experimental proton-beam testing

<p align="center">
  <a href="assets/photos/helios-test-setup.jpg"><img src="assets/photos/helios-test-setup.jpg" alt="HELIOS proton-beam testing equipment at UT MD Anderson Cancer Center" width="560"></a>
  <br>
  <em>Experimental proton-beam testing of HELIOS at UT MD Anderson Cancer Center at 220 MeV and 70 MeV.</em>
</p>

Dose deposition was measured during the experimental beam tests. The results below describe the Geant4 simulation study.

## Material design

The original simulation compared HELIOS against HDPE and a fixed 6 mm aluminum wall as a baseline. The aluminum thickness remained constant throughout the sweep. The thickness axis refers to the variable shielding configurations.

## Methodology

I used Geant4 to model proton transport through the shielding and score absorbed dose and concentrated energy deposition in the detector.

The public sample CSVs cover **10, 25, 50, 100, 150, and 300 MeV** protons. Most cover 2–15 cm shield thicknesses; the 150 MeV file extends to 20 cm. The original simulation driver swept 10, 25, 50, 100, and 300 MeV using **100,000 primary protons per run**.

The original detector used two measurements.

- **Absorbed dose (rad):** deposited energy divided by the detector mass.
- **High Risk Events:** simulation steps in the silicon detector with deposited energy per unit step length greater than **10 keV/µm**, as implemented in the [sensitive detector scorer](materialTest/detector.cc). This metric screens for concentrated energy deposition associated with single-event upset risk.

## Results

**Across the 50, 100, and 150 MeV simulation datasets, HELIOS reduced summed absorbed dose by approximately 40% (39.77%) and high-risk energy-deposition events by approximately 38% (37.59%) relative to HDPE.**

| Proton energy | Absorbed dose reduction vs. HDPE | High-risk event reduction vs. HDPE |
| --- | ---: | ---: |
| 50 MeV | 97.00% | 95.03% |
| 100 MeV | 47.29% | 40.69% |
| 150 MeV | 37.00% | 33.23% |
| **Aggregate (50, 100, 150 MeV)** | **39.77%** | **37.59%** |

HELIOS outperformed HDPE on both summed absorbed dose and high-risk event count at each of these three tested energies, across the archived thickness configurations. The aggregate is calculated from pooled totals as `100 × (1 − total HELIOS / total HDPE)` for each metric. The comparisons use unweighted simulation totals.

<p align="center">
  <a href="Graphs/plot_Rad_100MeV.svg"><img src="Graphs/plot_Rad_100MeV.svg" alt="Dose versus shield thickness for the three material comparisons at 100 MeV" width="720"></a>
  <br>
  <em>Absorbed dose by shielding thickness at 100 MeV, shown at each thickness in the dataset.</em>
</p>

Performance was energy-dependent: neither metric improved relative to HDPE at 10, 25, or 300 MeV. Across all six energy datasets, the pooled reductions were 26.2% in dose and 29.4% in high-risk events. The [300 MeV outputs](Data/official_proton_300MeV.csv) are included for comparison.

[`combined_output.csv`](Data/combined_output.csv) combines the six public energy-specific CSVs and identifies each row's proton energy.

## Repository structure

| Folder | Purpose |
| --- | --- |
| [Data/](Data/) | Sample CSV outputs and their combined dataset |
| [Scripts/](Scripts/) | Python scripts for aggregate bar charts and dose-versus-thickness plots |
| [Graphs/](Graphs/) | Saved energy-specific dose and high-risk-event comparisons |
| [materialTest/](materialTest/) | Public reference code with an elemental carbon shield in place of the original HELIOS composite. See the [example documentation](materialTest/README.md). |
