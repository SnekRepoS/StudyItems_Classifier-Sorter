import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sb
import sys
from pathlib import Path
from sklearn.linear_model import LogisticRegression
from sklearn.feature_extraction.text import TfidfVectorizer
from sklearn.model_selection import train_test_split
from sklearn.pipeline import Pipeline


df = pd.read_csv("cs_courses.csv")
df = df.melt(var_name="course", value_name="text").dropna()

model = Pipeline(steps=[
   ("tfid",TfidfVectorizer(max_features=10000)),
    ("logreg",LogisticRegression(alpha=0.1,max_iter=3000))
])

y = df['course']
x = df['text']
model.fit(x,y)

ContentPath = sys.argv[1:]
ContentPool = Path(ContentPath[0])

for item in ContentPool.iterdir():
    PredCourse = model.predict([item.name])
    print(PredCourse)
