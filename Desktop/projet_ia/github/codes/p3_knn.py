import matplotlib.pyplot as plt
import pandas as pd
from sklearn.metrics import ConfusionMatrixDisplay
from sklearn.neighbors import KNeighborsClassifier
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler
from commun import evaluer, sauver, separer

d = separer()
Xtr, Xte, ytr, yte = d
res = pd.DataFrame({k: evaluer(KNeighborsClassifier(k), *d)
                    for k in [1, 3, 5, 7, 9, 11, 15, 25, 51, 101, 201]}).T
print(res.round(4))
meilleur_k = int(res.loc[:15, "F1 validation"].idxmax())
print("Meilleur K:", meilleur_k)
res[["F1 entrainement", "F1 validation", "F1 test"]].plot(marker="o", logx=True, xlabel="K"); sauver("06_influence_k.png")

distances = {"euclidienne": {}, "manhattan": {"metric": "manhattan"}, "minkowski p=3": {"p": 3},
             "chebyshev": {"metric": "chebyshev"}, "cosinus": {"metric": "cosine"}}
print(pd.DataFrame({n: evaluer(KNeighborsClassifier(meilleur_k, **a), *d) for n, a in distances.items()}).T.round(4))

knn = make_pipeline(StandardScaler(), KNeighborsClassifier(meilleur_k)).fit(Xtr, ytr)
ConfusionMatrixDisplay.from_estimator(knn, Xte, yte, cmap="Blues", xticks_rotation=90); sauver("07_confusion_knn.png")
