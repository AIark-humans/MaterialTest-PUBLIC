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

The public sample CSVs cover **10, 25, 50, 100, 150, and 300 MeV** protons. Most cover 2–15 cm shield thicknesses; the 150 MeV file extends to 20 cm. The original simulation driver swept 10, 25, 50, 100, and 300 MeV using **100,000 primary protons per run**.

The original detector used two measurements.

- **Absorbed dose:** deposited energy divided by the detector mass.
- **High Risk Events:** simulation steps in the silicon detector with deposited energy per unit step length greater than **10 keV/µm**, as implemented in the [sensitive detector scorer](materialTest/detector.cc). This serves as a screening metric for concentrated energy deposition associated with single-event upset risk, rather than a direct count of electronics failures.

The original dose exporter multiplied Geant4's internal dose value by 100 without first converting to gray. Consequently, the archived CSV dose column labeled `rad` is not calibrated in rad. Relative dose reductions are unaffected by this common scaling factor. The public reference implementation uses the explicit gray-to-rad conversion in [matTest.cc](materialTest/matTest.cc).

## Results

**Across the 50, 100, and 150 MeV simulation datasets, HELIOS reduced summed absorbed dose by approximately 40% (39.77%) and high-risk energy-deposition events by approximately 38% (37.59%) relative to HDPE.** These figures compare the pooled totals across the archived thickness configurations at those three energies, where both metrics improved, rather than averaging the individual percentage reductions.

| Proton energy | Absorbed dose reduction vs. HDPE | High-risk event reduction vs. HDPE |
| --- | ---: | ---: |
| 50 MeV | 97.00% | 95.03% |
| 100 MeV | 47.29% | 40.69% |
| 150 MeV | 37.00% | 33.23% |
| **Aggregate (50, 100, 150 MeV)** | **39.77%** | **37.59%** |

HELIOS outperformed HDPE on both summed absorbed dose and high-risk event count at each of these three tested energies, across the archived thickness configurations. The aggregate is calculated as `100 × (1 − total HELIOS / total HDPE)` separately for each metric; it is not the arithmetic mean of the three percentages. These are unweighted simulation comparisons, not mission-spectrum predictions.

![Dose versus shield thickness for the three material comparisons at 100 MeV.](Graphs/plot_Rad_100MeV.png)

*The 100 MeV plot shows how dose changes with thickness, rather than combining the whole dataset into one value.*

Performance was energy-dependent: neither metric improved relative to HDPE at 10, 25, or 300 MeV. Across all six energy datasets, the pooled reductions were 26.2% in dose and 29.4% in high-risk events. The [300 MeV outputs](Data/official_proton_300MeV.csv) are included for comparison.

The underlying data are in [Data/](Data/), including [combined_output.csv](Data/combined_output.csv), which combines the six public energy-specific CSVs and identifies each row's proton energy. The remaining energy-specific comparisons are in [Graphs/](Graphs/).

## Repository Structure

| Folder | Purpose |
| --- | --- |
| [Data/](Data/) | Sample CSV outputs and their combined dataset |
| [Scripts/](Scripts/) | Python scripts for aggregate bar charts and dose-versus-thickness plots |
| [Graphs/](Graphs/) | Saved dose and high-risk-event comparisons |

## Public-Source Scope

The original HELIOS composite specification and simulation geometry are not included in this public release.

