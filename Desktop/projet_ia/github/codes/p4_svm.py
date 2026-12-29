import pandas as pd
import seaborn as sns
import matplotlib.pyplot as plt
from sklearn.metrics import ConfusionMatrixDisplay
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC
from commun import evaluer, sauver, separer

d = separer()
Xtr, Xte, ytr, yte = d
res = pd.DataFrame([{"noyau": n, "C": C, **evaluer(SVC(kernel=n, C=C), *d)}
                    for n in ["linear", "rbf", "poly"] for C in [0.01, 0.1, 1, 10, 100]])
print(res.round(4))
sns.lineplot(data=res, x="C", y="F1 validation", hue="noyau", marker="o"); plt.xscale("log"); sauver("08_influence_C.png")
best = res.loc[res["F1 validation"].idxmax()]
print("Meilleure configuration:", best["noyau"], best["C"])
svm = make_pipeline(StandardScaler(), SVC(kernel=best["noyau"], C=best["C"])).fit(Xtr, ytr)
print("Vecteurs de support:", svm[-1].n_support_.sum())
ConfusionMatrixDisplay.from_estimator(svm, Xte, yte, cmap="Blues", xticks_rotation=90); sauver("09_confusion_svm.png")
