"""
Plots the microphone dB level and the Arduino readings from data.csv.

Top graph:    raw dB (left axis) and Arduino readings as abs(value - 300) (right axis)
Bottom graph: rolling RMS of both, same axes layout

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

FILENAME = Path(__file__).parent / 'data.csv'
REFRESH_MS = 1000  # refresh rate in --live mode
ARDUINO_OFFSET = 0  # raw Arduino values become abs(value - ARDUINO_OFFSET)
ARDUINO_MIN = -100  # Arduino readings below this are ignored
NAN = float('nan')
COLORS = ['tab:red', 'tab:green', 'tab:orange', 'tab:purple', 'tab:brown']


def to_float(text):
    try:
        return float(text)
    except ValueError:
        return NAN


def load_data():
    """Returns (times, db_values, arduino_columns) from the CSV.

    Arduino values are transformed to abs(value - ARDUINO_OFFSET).
    """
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
                # Values below ARDUINO_MIN become NaN: not plotted, not in the RMS
                arduino_rows.append([
                    v if v >= ARDUINO_MIN else NAN
                    for v in (to_float(x) for x in row[3:])
                ])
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


def arduino_to_db(values, ref_arduino, ref_db):
    """
    Rough conversion of Arduino readings to dB.

    The filtered Arduino RMS (ref_arduino) is treated as the same sound level
    as the mic's dB RMS (ref_db). Everything else is scaled from there as an
    amplitude ratio: dB = ref_db + 20 * log10(value / ref_arduino).
    So a reading equal to the reference gives ref_db, and doubling it adds ~6 dB.
    """
    arr = np.asarray(values, dtype=float)
    out = np.full(arr.shape, np.nan)
    valid = arr > 0  # log is undefined for 0 / negatives; NaNs stay NaN
    out[valid] = ref_db + 20 * np.log10(arr[valid] / ref_arduino)
    return out


def style_right_axis(ax, label):
    ax.yaxis.tick_right()
    ax.yaxis.set_label_position('right')
    ax.set_ylabel(label)


def draw(axes, window):
    ax_db, ax_ard, ax_rms_db, ax_rms_ard = axes
    for ax in axes:
        ax.clear()

    times, db, arduino_cols = load_data()

    if not times:
        ax_db.set_title('Waiting for data...')
        return

    # ---- Top: raw data -------------------------------------------------------
    lines = ax_db.plot(times, db, color='tab:blue', label='Sound level (dB est.)')
    ax_db.set_ylabel('Sound level (dB est.)', color='tab:blue')
    ax_db.tick_params(axis='y', labelcolor='tab:blue')

    for i, col in enumerate(arduino_cols):
        name = 'Arduino' if len(arduino_cols) == 1 else f'Arduino {i + 1}'
        lines += ax_ard.plot(
            times, col, color=COLORS[i % len(COLORS)], label=name,
            marker='.', markersize=3,  # keeps isolated points visible between gaps
        )
    # Arduino converted to dB, referenced to the filtered RMS of both signals
    ref_db = overall_rms(db)
    for i, col in enumerate(arduino_cols):
        ref_ard = overall_rms(col)
        if np.isnan(ref_ard) or np.isnan(ref_db):
            continue
        name = 'Arduino' if len(arduino_cols) == 1 else f'Arduino {i + 1}'
        lines += ax_db.plot(
            times, arduino_to_db(col, ref_ard, ref_db),
            color=COLORS[i % len(COLORS)], linestyle='--', alpha=0.7,
            label=f'{name} as dB (ref: {ref_ard:.0f} = {ref_db:.1f} dB)',
        )
    style_right_axis(ax_ard, f'Arduino |reading - {ARDUINO_OFFSET}|')

    ax_db.set_title('Raw readings')
    ax_db.grid(True, alpha=0.3)
    ax_db.legend(lines, [l.get_label() for l in lines], loc='upper left')

    # ---- Bottom: rolling RMS -------------------------------------------------
    rms_db = rolling_rms(db, window)
    lines = ax_rms_db.plot(
        times, rms_db, color='tab:blue',
        label=f'dB RMS (overall {overall_rms(db):.1f})',
    )
    ax_rms_db.set_ylabel(f'dB RMS ({window}-sample window)', color='tab:blue')
    ax_rms_db.tick_params(axis='y', labelcolor='tab:blue')

    for i, col in enumerate(arduino_cols):
        name = 'Arduino' if len(arduino_cols) == 1 else f'Arduino {i + 1}'
        lines += ax_rms_ard.plot(
            times, rolling_rms(col, window), color=COLORS[i % len(COLORS)],
            label=f'{name} RMS (overall {overall_rms(col):.1f})',
        )
    style_right_axis(ax_rms_ard, f'RMS of Arduino |reading - {ARDUINO_OFFSET}|')

    ax_rms_db.set_title(f'Rolling RMS (window = {window} samples)')
    ax_rms_db.set_xlabel('Time')
    ax_rms_db.xaxis.set_major_formatter(mdates.DateFormatter('%H:%M:%S'))
    ax_rms_db.grid(True, alpha=0.3)
    ax_rms_db.legend(lines, [l.get_label() for l in lines], loc='upper left')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--live', action='store_true', help='refresh while data.csv is being written')
    parser.add_argument('--window', type=int, default=20, help='RMS window size in samples (default 20)')
    args = parser.parse_args()

    fig, (ax_db, ax_rms_db) = plt.subplots(2, 1, figsize=(11, 8), sharex=True)
    axes = (ax_db, ax_db.twinx(), ax_rms_db, ax_rms_db.twinx())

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