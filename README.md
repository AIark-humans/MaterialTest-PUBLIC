# Hydrogel Enhancing Layer Integrated Orbital Shield (HELIOS)

**Summary:** My teammate and I developed a flexible radiation shield for spacecraft electronics. In simulations at 50, 100 and 150 megaelectronvolts (MeV), HELIOS reduced absorbed dose by about 40% and high-risk energy-deposition events by 38% compared with high-density polyethylene (HDPE). We also tested an early prototype in a proton beam.

**Status:** Ongoing research.

## Problem

We wanted to develop a flexible shield to protect spacecraft electronics from energetic protons.

## What I did

I built the Geant4 radiation-transport model and analyzed energy deposition behind the shield. My teammate Pratyush Senthil focused on manufacturability. We compared HELIOS and HDPE at matching physical thicknesses and included a fixed 6 mm aluminum reference wall. We ran simulations with 100,000 primary protons per run.

## Results

### Simulation

| Proton energy | Absorbed dose reduction vs. HDPE | High-risk event reduction vs. HDPE |
| --- | ---: | ---: |
| 50 MeV | 97.00% | 95.03% |
| 100 MeV | 47.29% | 40.69% |
| 150 MeV | 37.00% | 33.23% |
| Aggregate (50, 100, 150 MeV) | 39.77% | 37.59% |

![Absorbed dose at 100 MeV](https://github.com/AIark-humans/MaterialTest-PUBLIC/blob/main/Graphs/plot_Rad_100MeV.svg)

![High-risk events at 100 MeV](https://github.com/AIark-humans/MaterialTest-PUBLIC/blob/main/Graphs/plot_HRE_100MeV.png)

The high-risk metric counts silicon detector steps above 10 kiloelectronvolts per micrometer (keV/µm), not measured bit flips. Neither metric improved over HDPE at 10, 25 or 300 MeV. Across all six energies, pooled reductions were 26.2% and 29.4%, respectively.

### Preliminary proton-beam tests

![Proton-beam test setup at the University of Texas MD Anderson](https://github.com/AIark-humans/MaterialTest-PUBLIC/blob/main/assets/photos/helios-test-setup.jpg)

We measured proton range shifts at UT MD Anderson Cancer Center using a 200.3 MeV beam and the distal 90% dose point (R90).

<a id="preliminary-range-shift-comparison"></a>

| Metric | HELIOS | HDPE |
| --- | ---: | ---: |
| Physical thickness (cm) | 5.00 | 5.00 |
| Bulk density (g/cm³) | 1.06 | ~1.00 |
| Areal density (g/cm²) | 5.30 | ~5.00 |
| Distal R90 shift / water-equivalent thickness (WET) (cm) | ~5.13 | ~4.53 |
| WET per unit thickness | ~1.026 | ~0.906 |
| WET per unit areal mass (cm³/g) | ~0.968 | ~0.906 |

The measured shifts suggest about 13% more range reduction at equal thickness, or about 7% per unit mass using the assumed HDPE density. Measurement uncertainty has not been quantified. These tests measured range shifts, not the simulated dose or high-risk-event reductions.

[Simulation data](https://github.com/AIark-humans/MaterialTest-PUBLIC/blob/main/Data/) · [Plots](https://github.com/AIark-humans/MaterialTest-PUBLIC/blob/main/Graphs/) · [Public reference code](https://github.com/AIark-humans/MaterialTest-PUBLIC/blob/main/materialTest/) · [Technical notes](TECHNICAL_NOTES.md)

## Recognition

- 2nd Grand Award, [Texas Science & Engineering Fair](https://txsef.tamu.edu/awards/2026-category-awards/), College Station, Texas.
- 2nd place, Materials Science, [Greater Austin Regional Science & Engineering Fair](https://sciencefest.org/rackforms/output/forms/sfawdsecplcsch/placessecbyschool.php?Page=3).
- United States provisional patent application filed in January 2026.