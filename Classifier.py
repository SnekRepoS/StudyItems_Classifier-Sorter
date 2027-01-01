import pandas as pd
import sys
import joblib as job
from TextEncoder import encodedText
from pathlib import Path

model = job.load("logisticSentenceTrans.mdl")

ContentPath = sys.argv[1:]
ContentPool = Path(ContentPath[0])

for item in ContentPool.iterdir():
    found = False
    PredCourse = model.predict([item.stem])
    if not any(PredCourse == file.name for file in ContentPool.parent.iterdir()):
        print("Folder Doesnt exist , initializing")
        requiredPath = ContentPool.parent._str + '\\' + PredCourse
        requiredPath = Path(requiredPath[0])
        requiredPath.mkdir(exist_ok=True)
    requiredPath = Path(ContentPool.parent._str + '\\' + PredCourse[0])
    item.replace(requiredPath / item.name)
    
