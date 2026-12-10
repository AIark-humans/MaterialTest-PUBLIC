# Hydrogel Enhancing Layer Integrated Orbital Shield (HELIOS)

My teammate and I developed a flexible proton shield for spacecraft electronics. Across simulations at 50, 100, and 150 megaelectronvolts (MeV), HELIOS reduced absorbed dose by about 40% and high-risk energy-deposition events by 38% compared with high-density polyethylene (HDPE). We also measured how far a proton beam traveled after passing through an early prototype.

**Status:** Ongoing research.

## Simulation design and contributions

I built the Geant4 radiation-transport model and analyzed energy deposition behind the shield. My teammate Pratyush Senthil focused on manufacturability. We compared HELIOS and HDPE at matching physical thicknesses and included a fixed 6 mm aluminum reference wall. Each simulation used 100,000 primary protons.

## Results

### Simulation

| Proton energy | Absorbed dose reduction vs. HDPE | High-risk event reduction vs. HDPE |
| --- | ---: | ---: |
| 50 MeV | 97.00% | 95.03% |
| 100 MeV | 47.29% | 40.69% |
| 150 MeV | 37.00% | 33.23% |
| Aggregate (50, 100, 150 MeV) | 39.77% | 37.59% |

<p align="center">
  <img src="Graphs/plot_Rad_100MeV.svg" alt="Absorbed dose at 100 MeV" width="640">
</p>

<p align="center">
  <img src="Graphs/plot_HRE_100MeV.png" alt="High-risk events at 100 MeV" width="640">
</p>

The high-risk metric counts simulation steps in silicon where energy deposition exceeds 10 kiloelectronvolts per micrometer (keV/µm). It serves as a proxy for bit-flip risk. Neither metric improved over HDPE at 10, 25, or 300 MeV. Pooling all six energies gives a 26.2% reduction in absorbed dose and a 29.4% reduction in high-risk events.

### Preliminary proton-beam tests

<p align="center">
  <img src="assets/photos/helios-test-setup.jpg" alt="Proton-beam test setup at the University of Texas MD Anderson Cancer Center" width="640">
</p>

We measured proton range shifts at the University of Texas MD Anderson Cancer Center. We used a 200.3 MeV beam and recorded the depth at which the dose fell to 90% of its peak (distal R90).

<a id="preliminary-range-shift-comparison"></a>

| Metric | HELIOS | HDPE |
| --- | ---: | ---: |
| Physical thickness (cm) | 5.00 | 5.00 |
| Bulk density (g/cm³) | 1.06 | ~1.00 |
| Areal density (g/cm²) | 5.30 | ~5.00 |
| Distal R90 shift / water-equivalent thickness (WET) (cm) | ~5.13 | ~4.53 |
| WET per unit thickness | ~1.026 | ~0.906 |
| WET per unit areal mass (cm³/g) | ~0.968 | ~0.906 |

At equal thickness, HELIOS shortened the proton range by about 13% more than HDPE. Using the assumed HDPE density, its range reduction per unit areal mass was about 7% greater. Measurement uncertainty remains unquantified. The dose and high-risk event reductions above come from simulation.

[Simulation data](Data/) · [Plots](Graphs/) · [Public reference code](materialTest/) · [Technical notes](TECHNICAL_NOTES.md)

## Recognition

- 2nd Place Grand Award in Material Science, [Texas Science & Engineering Fair](https://txsef.tamu.edu/awards/2026-category-awards/), College Station, Texas.
- 2nd place, Materials Science, [Greater Austin Regional Science & Engineering Fair](https://sciencefest.org/rackforms/output/forms/sfawdsecplcsch/placessecbyschool.php?Page=3).
- United States provisional patent application filed in January 2026.
