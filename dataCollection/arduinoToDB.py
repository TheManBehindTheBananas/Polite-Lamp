import numpy as np
import pandas as pd
from pathlib import Path

FILENAME = Path(__file__).parent / 'data.csv'

arr = pd.read_csv(FILENAME).dropna()
underTH = arr['arduino']<300
arr.loc[underTH, 'arduino'] = 600-arr.loc[underTH, 'arduino']

gratio = arr['db_est'].mean()/arr['arduino'].mean()

arr['arduino'] *= (gratio)

print(arr['arduino'].head())
print(gratio)

WRITENAME = Path(__file__).parent / 'datDad.csv'
arr.to_csv(WRITENAME, index=0)

GRATIONAME = Path(__file__).parent.parent / 'src' / 'gratio.txt'

with open (GRATIONAME, 'w') as grafile:
    grafile.write(str(gratio))