import time
import numpy as np
import pandas as pd
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix, f1_score, precision_score, recall_score
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC
from commun import sauver, separer

Xtr, Xte, ytr, yte = separer()
res, f1 = {}, {}
for nom, m in {"KNN": KNeighborsClassifier(9), "SVM": SVC(C=10)}.items():
    t_fit, t_pred = [], []
    for _ in range(9):
        pipe = make_pipeline(StandardScaler(), m)
        t = time.perf_counter(); pipe.fit(Xtr, ytr); t_fit.append(time.perf_counter() - t)
        t = time.perf_counter(); pred = pipe.predict(Xte); t_pred.append(time.perf_counter() - t)
    res[nom] = {"Accuracy": accuracy_score(yte, pred),
                "Precision (macro)": precision_score(yte, pred, average="macro"),
                "Recall (macro)": recall_score(yte, pred, average="macro"),
                "F1 (macro)": f1_score(yte, pred, average="macro"),
                "Entrainement (s)": np.median(t_fit), "Prediction (s)": np.median(t_pred),
                "Erreurs": int((pred != yte).sum())}
    print(nom); print(classification_report(yte, pred, digits=4)); print(confusion_matrix(yte, pred))
    f1[nom] = pd.Series(f1_score(yte, pred, average=None), index=np.unique(yte))
res = pd.DataFrame(res)
print(res.round(4))
res.iloc[:4].plot.bar(ylim=(0.85, 0.96), rot=0); sauver("10_comparaison.png")
pd.DataFrame(f1).plot.bar(ylim=(0.8, 1.01), rot=0); sauver("11_f1_par_variete.png")
