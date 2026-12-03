"""
Logs Arduino serial readings together with the live microphone dB level
into one CSV file (data.csv, next to this script).

Each row:  timestamp, db_est, dbfs, <whatever the Arduino sent>

Install dependencies:
    pip install pyserial sounddevice numpy
"""

import threading
import time
from datetime import datetime
from pathlib import Path

import numpy as np
import serial
import sounddevice as sd

# ---- Settings ---------------------------------------------------------------
SERIAL_PORT = '/dev/cu.usbmodem12301'
BAUD_RATE = 9600
SAMPLE_RATE = 44100
BLOCK_SIZE = 2048
CALIBRATION_OFFSET = 110  # dB added to dBFS to estimate SPL; tune against a real meter
FILENAME = Path(__file__).parent / 'data.csv'
# -----------------------------------------------------------------------------

# Shared between the audio thread and the main loop
_lock = threading.Lock()
_sum_sq = 0.0
_count = 0


def audio_callback(indata, frames, time_info, status):
    """Accumulates audio energy between Arduino readings."""
    global _sum_sq, _count
    samples = indata[:, 0]
    with _lock:
        _sum_sq += float(np.sum(samples ** 2))
        _count += len(samples)


def take_db_reading():
    """Returns (db_est, dbfs) averaged since the last call, then resets."""
    global _sum_sq, _count
    with _lock:
        sum_sq, count = _sum_sq, _count
        _sum_sq, _count = 0.0, 0

    if count == 0:
        return float('nan'), float('nan')

    rms = np.sqrt(sum_sq / count)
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
    )

    try:
        with open(FILENAME, 'w') as data, stream:
            data.write('timestamp,db_est,dbfs,arduino\n')
            print('Logging... press Ctrl+C to stop.')

            while True:
                line = arduino.readline().decode('utf-8', errors='ignore').strip()
                if not line:
                    continue  # timeout or empty line

                db_est, dbfs = take_db_reading()
                timestamp = datetime.now().isoformat(timespec='milliseconds')
                row = f'{timestamp},{db_est:.1f},{dbfs:.1f},{line}'

                print(row)
                data.write(row + '\n')
                data.flush()
    except KeyboardInterrupt:
        print('\nStopped.')
    finally:
        arduino.close()


if __name__ == '__main__':
    main()