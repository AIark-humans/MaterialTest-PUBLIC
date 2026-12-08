# Hydrogel Enhancing Layer Integrated Orbital Shield (HELIOS): Flexible Multilayer Radiation Shielding

My teammate Pratyush Senthil and I developed HELIOS, a flexible radiation shield for spacecraft electronics. I built the Geant4 radiation-transport model and analyzed the energy deposited behind the shield. Pratyush focused on manufacturability.

**Preliminary physical tests at the University of Texas MD Anderson Cancer Center.** We exposed an early HELIOS prototype to a 200.3 megaelectronvolt (MeV) proton beam and measured depth-dose profiles to characterize how far the protons traveled. The [preliminary range-shift comparison](#preliminary-range-shift-comparison) provides an initial comparison of proton stopping behavior.

**Strongest simulated results: 50–150 MeV.** Pooling simulations at 50, 100, and 150 MeV, HELIOS cut absorbed dose by **40%** and high-risk energy-deposition events in silicon by **38%** versus high-density polyethylene (HDPE). It beat HDPE on both measures at each of the three sampled energies.

[Preliminary beam tests](#preliminary-proton-beam-tests) · [Results](#simulation-results) · [Repository structure](#repository-structure)

<a id="experimental-proton-beam-testing"></a>

## Preliminary proton-beam tests

<p align="center">
  <a href="assets/photos/helios-test-setup.jpg"><img src="assets/photos/helios-test-setup.jpg" alt="HELIOS proton-beam testing equipment at UT MD Anderson Cancer Center" width="560"></a>
  <br>
  <em>Proton-beam testing of HELIOS at UT MD Anderson Cancer Center.</em>
</p>

Depth-dose profiles were measured using a 200.3 MeV proton beam. For the range-shift comparison, we used the distal 90% dose point (R90), on the falling side of the Bragg peak. The water-equivalent thickness (WET) is the difference between R90 for the unshielded beam and R90 with the sample upstream of the water measurement. Dividing WET by sample areal density (bulk density × thickness) gives the range reduction per unit areal mass.

### Preliminary range-shift comparison

This comparison uses an early HELIOS prototype and an HDPE sample, both nominally 5 cm thick. The fabrication team confirmed the HELIOS bulk density of 1.06 g/cm³. The range shifts below come from the original records of the 200.3 MeV proton-beam tests. The HDPE density is assumed, and the measurement uncertainty has not been quantified.

| Metric | HELIOS | HDPE |
| --- | ---: | ---: |
| Physical thickness (cm) | 5.00 | 5.00 |
| Bulk density (g/cm³) | 1.06 | ~1.00 |
| Areal density (g/cm²) | 5.30 | ~5.00 |
| Distal R90 shift / WET (cm) | ~5.13 | ~4.53 |
| WET per unit thickness | ~1.026 | ~0.906 |
| WET per unit areal mass (cm³/g) | ~0.968 | ~0.906 |

The measured range shifts indicate **about 13% more proton range reduction at equal thickness**. With the assumed HDPE density, the nominal difference is **about 7% per unit areal mass**, but that estimate is sensitive to the HDPE sample’s actual density.

These first tests measured proton range shifts; they did not directly test the simulated dose or high-risk event reductions.

**Status:** Ongoing research; original simulation study and preliminary proton-beam testing completed.

## Recognition

- 2nd place in Materials Science at the [Texas Science & Engineering Fair](https://txsef.tamu.edu/awards/2026-category-awards/) at Texas A&M University (College Station, TX).
- 2nd place in Materials Science at the [Greater Austin Regional Science & Engineering Fair](https://sciencefest.org/rackforms/output/forms/sfawdsecplcsch/placessecbyschool.php?Page=3).
- U.S. provisional patent application filed in January 2026.

## Simulation Results

The table compares HELIOS with HDPE at each energy in its strongest simulated range.

| Proton energy | Absorbed dose reduction vs. HDPE | High-risk event reduction vs. HDPE |
| --- | ---: | ---: |
| 50 MeV | 97.00% | 95.03% |
| 100 MeV | 47.29% | 40.69% |
| 150 MeV | 37.00% | 33.23% |
| **Aggregate (50, 100, 150 MeV)** | **39.77%** | **37.59%** |

For HELIOS and HDPE, the archived [50 MeV](Data/official_proton_50MeV.csv), [100 MeV](Data/official_proton_100MeV.csv), and [150 MeV](Data/official_proton_150MeV.csv) files use matching thickness grids at each energy: 2–15 cm for 50 and 100 MeV (27 settings each) and 2–20 cm for 150 MeV (37 settings), in 0.5 cm steps. For each metric, the aggregate is `100 × (1 − total HELIOS / total HDPE)` across all 91 matched settings. No solar spectrum weights are applied.

<p align="center">
  <a href="Graphs/plot_Rad_100MeV.svg"><img src="Graphs/plot_Rad_100MeV.svg" alt="Dose versus shield thickness for the three material comparisons at 100 MeV" width="720"></a>
  <br>
  <em>Absorbed dose by shielding thickness at 100 MeV, shown at each thickness in the dataset.</em>
</p>

Performance was energy-dependent: neither metric improved relative to HDPE at 10, 25, or 300 MeV. Across all six energy datasets, the pooled reductions were 26.2% in dose and 29.4% in high-risk events. The [300 MeV outputs](Data/official_proton_300MeV.csv) are included for comparison.

[`combined_output.csv`](Data/combined_output.csv) combines the six public energy-specific comma-separated values (CSV) files and identifies each row's proton energy.

## Material design

HELIOS stands for **Hydrogel Enhancing Layer Integrated Orbital Shield**.

The original simulation compared HELIOS against HDPE and a fixed 6 mm aluminum wall as a baseline. The aluminum thickness remained constant throughout the sweep. The thickness axis refers to the variable shielding configurations.

## Methodology

I used Geant4 to model proton transport through the shielding and score absorbed dose and concentrated energy deposition in the detector.

The public sample CSVs cover **10, 25, 50, 100, 150, and 300 MeV** protons. Most cover 2–15 cm shield thicknesses; the 150 MeV file extends to 20 cm. The original simulation driver swept 10, 25, 50, 100, and 300 MeV using **100,000 primary protons per run**. The archived 150 MeV output is included as data; that energy is not in the original driver’s sweep.

The original detector used two measurements.

- **Absorbed dose (rad):** deposited energy divided by the detector mass.
- **High Risk Events:** simulation steps in the silicon detector with deposited energy per unit step length greater than **10 keV/µm**, as implemented in the [sensitive detector scorer](materialTest/detector.cc). This metric screens for concentrated energy deposition associated with single-event upset risk.

### Related research

The original HELIOS simulations compared shields at equal physical thickness. In my later [Flexible Polymer Radiation Shielding study](https://github.com/AIark-humans/Aerospace-Radiation-Shielding-Sim-And-Analysis-), I compared materials by areal density (g/cm²), which is density times thickness, summed across layers for a composite. For a fixed coverage area, this means comparing shields of equal mass, an important consideration for spacecraft. I applied the same idea to the preliminary beam measurements by normalizing the range shifts by estimated sample areal mass. The experiments characterize proton stopping behavior, while the two simulation studies use different detectors and performance metrics.

## Future work

Further work could compare HELIOS and HDPE at equal areal density using the same beam energies and detector geometry. More consistent fabrication and beam tests that match the simulation setup would also allow a direct comparison of measured and simulated absorbed dose.

## Repository structure

| Folder | Purpose |
| --- | --- |
| [Data/](Data/) | Sample CSV outputs and their combined dataset |
| [Scripts/](Scripts/) | Python scripts for aggregate bar charts and dose-versus-thickness plots |
| [Graphs/](Graphs/) | Saved energy-specific dose and high-risk-event comparisons |
| [materialTest/](materialTest/) | Public reference code with an elemental carbon shield in place of the original HELIOS composite. See the [example documentation](materialTest/README.md). |
