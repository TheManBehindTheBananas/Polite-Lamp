import pandas as pd
from pathlib import Path

FILENAME = Path(__file__).parent / 'data.csv'
banana = pd.read_csv(FILENAME)
print(banana[banana['arduino']<300])