import seaborn as sns
import matplotlib.pyplot as plt
import pandas as pd
from commun import RACINE, charger, sauver

brut = pd.read_excel(RACINE / "Dry_Bean_Dataset.xlsx")
print(brut.shape, "manquantes:", brut.isna().sum().sum(), "doublons:", brut.duplicated().sum())
X, y = charger()
df = X.assign(Class=y)
print(y.value_counts())
print(X.describe().T)

ordre = y.value_counts().index
sns.countplot(x=y, order=ordre); sauver("01_repartition.png")
X.hist(bins=40, figsize=(14, 12)); sauver("02_histogrammes.png")
fig, axes = plt.subplots(2, 2, figsize=(12, 9))
for ax, v in zip(axes.flat, ["Area", "AspectRation", "roundness", "ShapeFactor4"]):
    sns.boxplot(data=df, x="Class", y=v, ax=ax)
    ax.tick_params(axis="x", rotation=45)
sauver("03_boites.png")
plt.figure(figsize=(9, 6))
sns.scatterplot(data=df, x="MajorAxisLength", y="MinorAxisLength", hue="Class", s=6); sauver("04_nuage.png")
plt.figure(figsize=(12, 10))
sns.heatmap(X.corr(), annot=True, fmt=".2f", cmap="coolwarm", annot_kws={"size": 6}); sauver("05_correlation.png")
