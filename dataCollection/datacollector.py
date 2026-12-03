import serial
from pathlib import Path
import time

arduino = serial.Serial('/dev/cu.usbmodem12301', 9600)
filename = Path(__file__).parent / 'data.csv'

try:
    with open(filename, 'w') as data:
        while True:
            readed = arduino.readline().decode('utf-8').strip()
            print(readed)
            data.write(readed + '\n')
            data.flush()
            time.sleep(0.1)
except KeyboardInterrupt:
    arduino.close()