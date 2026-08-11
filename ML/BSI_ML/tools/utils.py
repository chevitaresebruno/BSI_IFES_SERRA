from typing import Literal

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

def plot_correlation_matrix(
    df: pd.DataFrame,
    method: Literal["pearson", "spearman", "kendall"] = "pearson",
    figsize: tuple[float, float] = (10, 8),
    cmap: str = "RdBu_r",
) -> None:
    """
    Plota uma matriz de correlação para as colunas numéricas de um DataFrame.

    Parameters
    ----------
    df
        DataFrame de entrada.
    method
        Método de correlação.
    figsize
        Tamanho da figura (largura, altura).
    cmap
        Nome do colormap do matplotlib/seaborn.
        
    Alerta de IA: criado inteiramente pelo chat gpt.
    """
    numeric_df = df.select_dtypes(include=np.number)

    if numeric_df.shape[1] < 2:
        raise ValueError(
            "O DataFrame precisa conter pelo menos duas colunas numéricas."
        )

    corr = numeric_df.corr(method=method)

    mask = np.triu(np.ones_like(corr, dtype=bool))

    fig, ax = plt.subplots(figsize=figsize)

    sns.heatmap(
        corr,
        mask=mask,
        annot=True,
        fmt=".2f",
        cmap=cmap,
        center=0,
        square=True,
        linewidths=0.5,
        vmin=-1,
        vmax=1,
        cbar_kws={"shrink": 0.8},
        ax=ax,
    )

    ax.set_title(f"Matriz de Correlação ({method.capitalize()})")
    fig.tight_layout()
    plt.show()

