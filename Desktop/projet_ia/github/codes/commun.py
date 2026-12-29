"""Chargement, separation et outils communs. Placer Dry_Bean_Dataset.xlsx a la racine du depot."""
from pathlib import Path
import matplotlib.pyplot as plt
import pandas as pd
from sklearn.model_selection import StratifiedKFold, cross_validate, train_test_split
from sklearn.metrics import accuracy_score, precision_recall_fscore_support
from sklearn.pipeline import make_pipeline
from sklearn.preprocessing import StandardScaler

RACINE = Path(__file__).resolve().parent.parent
FIG = RACINE / "figures"
FIG.mkdir(exist_ok=True)
CV = StratifiedKFold(5, shuffle=True, random_state=42)

def charger():
    df = pd.read_excel(RACINE / "Dry_Bean_Dataset.xlsx").drop_duplicates()
    return df.drop(columns="Class"), df["Class"]

def separer():
    X, y = charger()
    return train_test_split(X, y, test_size=0.2, random_state=42, stratify=y)

def evaluer(modele, Xtr, Xte, ytr, yte):
    pipe = make_pipeline(StandardScaler(), modele)
    cv = cross_validate(pipe, Xtr, ytr, cv=CV, scoring="f1_macro", return_train_score=True)
    pred = pipe.fit(Xtr, ytr).predict(Xte)
    p, r, f, _ = precision_recall_fscore_support(yte, pred, average="macro")
    return {"F1 entrainement": cv["train_score"].mean(), "F1 validation": cv["test_score"].mean(),
            "Accuracy": accuracy_score(yte, pred), "Precision": p, "Recall": r, "F1 test": f}

def sauver(nom):
    plt.tight_layout()
    plt.savefig(FIG / nom, dpi=200)
    plt.show()
