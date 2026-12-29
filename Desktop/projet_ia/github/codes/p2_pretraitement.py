from sklearn.preprocessing import StandardScaler
from commun import separer

Xtr, Xte, ytr, yte = separer()
scaler = StandardScaler().fit(Xtr)  # ajuste sur l'entrainement uniquement
print(Xtr.shape, Xte.shape)
print(scaler.transform(Xtr).mean(axis=0).round(3))
