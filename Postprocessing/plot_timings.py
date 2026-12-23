"""Speedup and loop-schedule graphs from the recorded run times.

It can be run from any folder. It reads data/timings.csv (in the folder next to this script), which has one line per
timed run and this header:
    geometry,mode,threads,schedule,chunk,rep,seconds
where geometry is std or man, mode is serial or parallel, schedule is static or dynamic
(use none for serial runs), chunk is the -chunk value (0 = default) and seconds is the
"Time taken" printed by the program. Serial runs use threads 1 and chunk 0.
Writes figures/timings.png.
"""
import os
import sys
import pandas as pd
import matplotlib.pyplot as plt

here = os.path.dirname(os.path.abspath(__file__))    # the folder containing this script
data = os.path.join(here, 'data')
figures = os.path.join(here, 'figures')
os.makedirs(data, exist_ok=True)
os.makedirs(figures, exist_ok=True)

timings_file = os.path.join(data, 'timings.csv')
if not os.path.exists(timings_file):
    sys.exit(f'Missing {timings_file}: record the program run times in it first (see the README).')
timings = pd.read_csv(timings_file)

# Each setting was run several times: use the median, which is not thrown off by one slow run.
median = timings.groupby(['geometry', 'mode', 'threads', 'schedule', 'chunk'],
                         as_index=False)['seconds'].median()
serial = median[median['mode'] == 'serial'].set_index('geometry')['seconds']
parallel = median[median['mode'] == 'parallel']

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4.5))

# (a) Speedup against the number of threads, with the default static schedule.
static = parallel[(parallel['schedule'] == 'static') & (parallel['chunk'] == 0)]
print('geometry   threads   time (s)   speedup   efficiency')
for geometry in sorted(static['geometry'].unique(), reverse=True):   # whichever geometries were timed
    rows = static[static['geometry'] == geometry].sort_values('threads')
    speedup = serial[geometry] / rows['seconds']      # serial time / parallel time
    ax1.plot(rows['threads'], speedup, 'o-', label={'std': 'Standard (L2)', 'man': 'Manhattan (L1)'}[geometry])
    for threads, seconds, s in zip(rows['threads'], rows['seconds'], speedup):
        print(f'{geometry:<10}{threads:>7}{seconds:>11.3f}{s:>10.2f}{s / threads:>12.2f}')
threads = sorted(static['threads'].unique())
ax1.plot(threads, threads, 'k--', label='ideal')
ax1.set_xticks(threads)    # whole numbers of threads only
ax1.set_xlabel('number of threads')
ax1.set_ylabel('speedup (serial time / parallel time)')
ax1.set_title('Speedup against number of threads')
ax1.legend()

# (b) Loop schedule and chunk size at the largest thread count, standard distance.
# A bar chart suits these separate categories, and its bars start at zero.
max_threads = parallel['threads'].max()
schedules = parallel[(parallel['geometry'] == 'std') & (parallel['threads'] == max_threads)]
schedules = schedules.sort_values(['schedule', 'chunk'], ascending=[False, True])   # static first
labels = [f"{s}\n{c if c > 0 else 'default'}" for s, c in zip(schedules['schedule'], schedules['chunk'])]
colours = ['cornflowerblue' if s == 'static' else 'darkorange' for s in schedules['schedule']]
ax2.bar(labels, schedules['seconds'], color=colours)
ax2.set_xlabel('schedule and chunk size')
ax2.set_ylabel('run time (s)')
ax2.set_title(f'Loop schedules ({max_threads} threads, standard distance)')
ax2.tick_params(axis='x', labelsize=8)

print(f'\nSchedules at {max_threads} threads, standard distance')
for label, seconds in zip(labels, schedules['seconds']):
    print(f"  {label.replace(chr(10), ' chunk '):<20}{seconds:>8.3f} s")

fig.tight_layout()
fig.savefig(os.path.join(figures, 'timings.png'), dpi=200)
print('Wrote', os.path.join(figures, 'timings.png'))
