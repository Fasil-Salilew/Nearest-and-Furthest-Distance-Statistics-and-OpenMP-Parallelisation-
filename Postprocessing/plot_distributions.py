"""Histograms of the nearest and furthest distances, for both distance measures.

It can be run from any folder. It reads four files in the data folder next to this script, which are
copies of the program's nearest.csv and furthest.csv, renamed after each run:
    data/nearest_std.csv   data/furthest_std.csv    (run with -d std)
    data/nearest_man.csv   data/furthest_man.csv    (run with -d man)
and writes figures/distributions.png.
"""
import os
import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

here = os.path.dirname(os.path.abspath(__file__))    # the folder containing this script
data = os.path.join(here, 'data')
figures = os.path.join(here, 'figures')
os.makedirs(data, exist_ok=True)
os.makedirs(figures, exist_ok=True)

# Stop with a clear message if the program's output has not been copied here yet.
needed = [f'{kind}_{geometry}.csv' for kind in ('nearest', 'furthest') for geometry in ('std', 'man')]
missing = [name for name in needed if not os.path.exists(os.path.join(data, name))]
if missing:
    sys.exit(f'Missing in {data}: ' + ', '.join(missing) +
             '\nCopy nearest.csv and furthest.csv from a run of the program, renamed (see the README).')

titles = {'std': 'Standard (L2) distance', 'man': 'Manhattan (L1) distance'}
fig, axes = plt.subplots(2, 2, figsize=(10, 7))

print('geometry        N   mean nearest   expected   mean furthest')
for row, geometry in enumerate(['std', 'man']):
    # The files have no header: one distance per line.
    nearest = pd.read_csv(os.path.join(data, f'nearest_{geometry}.csv'), header=None)[0]
    furthest = pd.read_csv(os.path.join(data, f'furthest_{geometry}.csv'), header=None)[0]
    n = len(nearest)

    # Expected distribution of the nearest distance for n uniformly random points in a unit
    # square, ignoring edge effects: P(nearest > r) = exp(-n * area of a ball of radius r),
    # where the ball has area pi r^2 (L2) or 2 r^2 (L1).
    r = np.linspace(0, nearest.max(), 400)
    if geometry == 'std':
        expected_density = 2 * np.pi * n * r * np.exp(-np.pi * n * r**2)
        expected_mean = 0.5 / np.sqrt(n)
    else:
        expected_density = 4 * n * r * np.exp(-2 * n * r**2)
        expected_mean = np.sqrt(np.pi / 8) / np.sqrt(n)

    # Left: nearest distances. A histogram suits a distribution of continuous values.
    ax = axes[row, 0]
    ax.hist(nearest, bins=60, density=True, color='cornflowerblue', label='computed')
    ax.plot(r, expected_density, 'k-', label='expected for uniform points')
    ax.axvline(nearest.mean(), color='red', linestyle='--', label='mean')
    ax.set_xlabel('distance to nearest other object')
    ax.set_ylabel('probability density')
    ax.set_title(titles[geometry] + ': nearest')
    ax.legend(fontsize=8)

    # Right: furthest distances.
    ax = axes[row, 1]
    ax.hist(furthest, bins=60, density=True, color='darkorange')
    ax.axvline(furthest.mean(), color='red', linestyle='--', label='mean')
    ax.set_xlabel('distance to furthest other object')
    ax.set_ylabel('probability density')
    ax.set_title(titles[geometry] + ': furthest')
    ax.legend(fontsize=8)

    print(f'{geometry:<8}{n:>9}{nearest.mean():>15.6g}{expected_mean:>11.6g}{furthest.mean():>15.6g}')

fig.tight_layout()
out = os.path.join(figures, 'distributions.png')
fig.savefig(out, dpi=200)
print('Wrote', out)
