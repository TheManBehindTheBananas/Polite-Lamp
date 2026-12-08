import threading
import time
from collections import deque
from datetime import datetime
from pathlib import Path

import numpy as np
import serial
import sounddevice as sd

# ---- Settings ---------------------------------------------------------------
SERIAL_PORT = '/dev/cu.usbmodem12401'
BAUD_RATE = 9600
FILENAME = Path(__file__).parent / 'data.csv'

# Optional reference: log the computer's mic level alongside the Arduino value,
# so you can later fit a calibration between the two.
USE_MIC = True
SAMPLE_RATE = 44100
BLOCK_SIZE = 2048
CALIBRATION_OFFSET = 110  # dB added to dBFS to estimate SPL; tune against a real meter

# Must match the Arduino: ROLVALLEN * TPS readings make up one rolling window.
# The Arduino value is a RMS over that window, so the mic is averaged the same way.
ROLLING_LEN = 5 * 10
# -----------------------------------------------------------------------------

HEADER = 'timestamp,arduino,db_est,dbfs\n' if USE_MIC else 'timestamp,arduino\n'

# Shared between the audio thread and the main loop
_lock = threading.Lock()
_sum_sq = 0.0
_count = 0
_window = deque(maxlen=ROLLING_LEN)  # (sum_sq, count) per Arduino reading


def audio_callback(indata, frames, time_info, status):
    """Accumulates audio energy between Arduino readings."""
    global _sum_sq, _count
    samples = indata[:, 0]
    with _lock:
        _sum_sq += float(np.sum(samples ** 2))
        _count += len(samples)


def take_db_reading():
    """Returns (db_est, dbfs) over the rolling window, after closing the current slice."""
    global _sum_sq, _count
    with _lock:
        _window.append((_sum_sq, _count))
        _sum_sq, _count = 0.0, 0

    total_sq = sum(s for s, _ in _window)
    total_n = sum(n for _, n in _window)
    if total_n == 0:
        return float('nan'), float('nan')

    rms = np.sqrt(total_sq / total_n)
    dbfs = 20 * np.log10(max(rms, 1e-10))
    return dbfs + CALIBRATION_OFFSET, dbfs


def main():
    arduino = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=2)
    time.sleep(2)  # Arduino resets when the port opens; give it a moment
    arduino.reset_input_buffer()

    stream = sd.InputStream(
        channels=1,
        samplerate=SAMPLE_RATE,
        blocksize=BLOCK_SIZE,
        callback=audio_callback,
    ) if USE_MIC else None

    new_file = not FILENAME.exists() or FILENAME.stat().st_size == 0

    try:
        with open(FILENAME, 'a') as data:
            if stream:
                stream.start()
            if new_file:
                data.write(HEADER)

            print('Logging... press Ctrl+C to stop.')

            while True:
                line = arduino.readline().decode('utf-8', errors='ignore').strip()
                if not line:
                    continue  # timeout or empty line

                try:
                    value = float(line)
                except ValueError:
                    continue  # garbled/partial line (e.g. right after reset)

                timestamp = datetime.now().isoformat(timespec='milliseconds')
                if USE_MIC:
                    db_est, dbfs = take_db_reading()
                    row = f'{timestamp},{value:.2f},{db_est:.1f},{dbfs:.1f}'
                else:
                    row = f'{timestamp},{value:.2f}'

                print(row)
                data.write(row + '\n')
                data.flush()
    except KeyboardInterrupt:
        print('\nStopped.')
    finally:
        if stream:
            stream.stop()
            stream.close()
        arduino.close()


if __name__ == '__main__':
    main()