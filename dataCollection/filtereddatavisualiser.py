"""
Plots the microphone dB level and the Arduino dB readings from data.csv.

Top graph:    raw dB of the microphone and the Arduino readings (same axis)
Bottom graph: rolling RMS of both (same axis)

Install dependencies:
    pip install matplotlib

Usage:
    python datavisualiser.py                 # plot the file once
    python datavisualiser.py --live          # keep refreshing while the logger runs
    python datavisualiser.py --window 50     # RMS window of 50 samples (default 20)
"""

import argparse
import csv
from datetime import datetime
from pathlib import Path

import matplotlib.dates as mdates
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation

FILENAME = Path(__file__).parent / 'datDad.csv'
REFRESH_MS = 1000  # refresh rate in --live mode
ARDUINO_MIN = None  # Arduino readings below this are ignored (None = keep everything)
NAN = float('nan')
COLORS = ['tab:red', 'tab:green', 'tab:orange', 'tab:purple', 'tab:brown']


def to_float(text):
    try:
        return float(text)
    except ValueError:
        return NAN


def clean_arduino(value):
    """NaN for unparseable values or values below ARDUINO_MIN."""
    if np.isnan(value):
        return NAN
    if ARDUINO_MIN is not None and value < ARDUINO_MIN:
        return NAN
    return value


def load_data():
    """Returns (times, db_values, arduino_columns) from the CSV."""
    times, db, arduino_rows = [], [], []

    try:
        with open(FILENAME, newline='') as f:
            reader = csv.reader(f)
            next(reader, None)  # skip header
            for row in reader:
                if len(row) < 4:
                    continue  # incomplete line (e.g. still being written)
                try:
                    t = datetime.fromisoformat(row[0])
                except ValueError:
                    continue
                times.append(t)
                db.append(to_float(row[1]))
                # Invalid values become NaN: not plotted, not in the RMS
                arduino_rows.append([clean_arduino(to_float(x)) for x in row[3:]])
    except FileNotFoundError:
        pass

    # Arduino may send several comma-separated values: one column each
    width = max((len(r) for r in arduino_rows), default=0)
    arduino_cols = [
        [r[i] if i < len(r) else NAN for r in arduino_rows] for i in range(width)
    ]
    return times, db, arduino_cols


def rolling_rms(values, window):
    """RMS over a sliding window, ignoring NaNs."""
    arr = np.asarray(values, dtype=float)
    out = np.full(len(arr), np.nan)
    for i in range(len(arr)):
        seg = arr[max(0, i - window + 1): i + 1]
        seg = seg[~np.isnan(seg)]
        if seg.size:
            out[i] = np.sqrt(np.mean(seg ** 2))
    return out


def overall_rms(values):
    arr = np.asarray(values, dtype=float)
    arr = arr[~np.isnan(arr)]
    return float(np.sqrt(np.mean(arr ** 2))) if arr.size else NAN


def draw(axes, window):
    ax_raw, ax_rms = axes
    for ax in axes:
        ax.clear()

    times, db, arduino_cols = load_data()

    if not times:
        ax_raw.set_title('Waiting for data...')
        return

    def arduino_name(i):
        return 'Arduino' if len(arduino_cols) == 1 else f'Arduino {i + 1}'

    # ---- Top: raw data -------------------------------------------------------
    ax_raw.plot(times, db, color='tab:blue', label='Microphone (dB est.)')
    for i, col in enumerate(arduino_cols):
        ax_raw.plot(
            times, col, color=COLORS[i % len(COLORS)], label=f'{arduino_name(i)} (dB)',
            marker='.', markersize=3,  # keeps isolated points visible between gaps
        )
    ax_raw.set_ylabel('Sound level (dB)')
    ax_raw.set_title('Raw readings')
    ax_raw.grid(True, alpha=0.3)
    ax_raw.legend(loc='upper left')

    # ---- Bottom: rolling RMS -------------------------------------------------
    ax_rms.plot(
        times, rolling_rms(db, window), color='tab:blue',
        label=f'Microphone RMS (overall {overall_rms(db):.1f})',
    )
    for i, col in enumerate(arduino_cols):
        ax_rms.plot(
            times, rolling_rms(col, window), color=COLORS[i % len(COLORS)],
            label=f'{arduino_name(i)} RMS (overall {overall_rms(col):.1f})',
        )
    ax_rms.set_ylabel(f'dB RMS ({window}-sample window)')
    ax_rms.set_title(f'Rolling RMS (window = {window} samples)')
    ax_rms.set_xlabel('Time')
    ax_rms.xaxis.set_major_formatter(mdates.DateFormatter('%H:%M:%S'))
    ax_rms.grid(True, alpha=0.3)
    ax_rms.legend(loc='upper left')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--live', action='store_true', help='refresh while data.csv is being written')
    parser.add_argument('--window', type=int, default=20, help='RMS window size in samples (default 20)')
    args = parser.parse_args()

    fig, axes = plt.subplots(2, 1, figsize=(11, 8), sharex=True)

    if args.live:
        anim = FuncAnimation(
            fig, lambda _: draw(axes, args.window),
            interval=REFRESH_MS, cache_frame_data=False,
        )
        fig._anim = anim  # keep a reference so it isn't garbage collected
    else:
        draw(axes, args.window)

    fig.autofmt_xdate()
    plt.tight_layout()
    plt.show()


if __name__ == '__main__':
    main()