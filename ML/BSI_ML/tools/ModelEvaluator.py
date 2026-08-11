from typing import Optional, Any
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
from IPython.display import display, HTML
from sklearn.metrics import (
    classification_report,
    confusion_matrix,
    roc_auc_score,
    roc_curve,
    log_loss
)
from .type_utils import MatrixLike, ArrayLike
from .DataSplit import DataSplit


ModelType = Any


class ModelEvaluator:
    """Classe responsável por avaliar, tabular e plotar métricas de modelos no Jupyter.

    Suporta modelos que implementam a API do scikit-learn (ex: LogisticRegression,
    RandomForestClassifier e XGBClassifier).
    """

    def __init__(self, model: ModelType, model_name: str = "Modelo") -> None:
        """Inicializa o avaliador com o modelo e seu respectivo nome."""
        self.model = model
        self.model_name = model_name

    def evaluate(self, data: Optional[DataSplit] = None, X_test: Optional[MatrixLike] = None, y_test: Optional[ArrayLike] = None) -> None:
        """Executa a avaliação completa do modelo, exibindo tabelas do pandas e gráficos."""
        if data is not None:
            x_eval = np.asarray(data.x_test)
            y_eval = np.asarray(data.y_test)
        elif X_test is not None and y_test is not None:
            x_eval = np.asarray(X_test)
            y_eval = np.asarray(y_test)
        else:
            raise ValueError("Você deve fornecer o objeto 'data' (DataSplit) ou ambos 'X_test' e 'y_test'.")

        # 1. Predições
        y_pred = self.model.predict(x_eval)
        y_proba = self.model.predict_proba(x_eval) if hasattr(self.model, "predict_proba") else None

        # 2. Renderiza primeiro as tabelas estruturadas (Pandas)
        self._print_metrics(y_eval, y_pred, y_proba)

        # 3. Construção dos gráficos
        has_features_importance = (hasattr(self.model, "feature_importances_") or 
                                    hasattr(self.model, "coef_"))
        
        num_cols = 3 if has_features_importance else 2
        
        # Criamos uma nova figura explicitamente para cada modelo no loop
        _, axes = plt.subplots(1, num_cols, figsize=(6 * num_cols, 4.5))
        if num_cols == 1:
            axes = [axes]

        # Plot 1: Matriz de Confusão
        self._plot_confusion_matrix(axes[0], y_eval, y_pred)

        # Plot 2: Curva ROC
        self._plot_roc_curve(axes[1], y_eval, y_proba)

        # Plot 3: Importância das Features
        if has_features_importance:
            self._plot_feature_importance(axes[2], feature_names=data.features_name if data is not None else None, num_features=min(10, x_eval.shape[1]))

        plt.tight_layout()
        
        # FORÇA o matplotlib a renderizar o plot atual no output da célula do Jupyter
        plt.show() 
        
        # Divisor visual entre os modelos
        display(HTML("<hr style='border-top: 2px solid #555; margin-bottom: 30px;'>"))

    def _print_metrics(self, y_test: np.ndarray, y_pred: np.ndarray, y_proba: Optional[np.ndarray]) -> None:
        """Renderiza as métricas formatadas como DataFrames do Pandas no Jupyter."""
        display(HTML(f"<h3 style='color: #1f77b4; margin-top: 10px; font-family: sans-serif;'>📊 AVALIAÇÃO: {self.model_name.upper()}</h3>"))
        
        # DataFrame do Classification Report
        report_dict = classification_report(y_test, y_pred, output_dict=True)
        df_report = pd.DataFrame(report_dict).transpose()
        
        df_styled = df_report.style.format({
            "precision": "{:.4f}",
            "recall": "{:.4f}",
            "f1-score": "{:.4f}",
            "support": "{:,.0f}"
        }).background_gradient(cmap="Blues", subset=["precision", "recall", "f1-score"])
        
        print("Relatório de Classificação:")
        display(df_styled)
        
        # DataFrame das Métricas Probabilísticas
        if y_proba is not None:
            if y_proba.shape[1] == 2:
                auc = roc_auc_score(y_test, y_proba[:, 1])
            else:
                auc = roc_auc_score(y_test, y_proba, multi_class="ovr")
            
            loss = log_loss(y_test, y_proba)
            
            df_globais = pd.DataFrame({
                "Métrica": ["ROC AUC Score", "Log Loss"],
                "Valor": [auc, loss]
            })
            
            print("\nMétricas Globais:")
            display(df_globais.style.format({"Valor": "{:.4f}"}).hide(axis='index'))
        print("\nGráficos de Suporte:")

    def _plot_confusion_matrix(self, ax: plt.Axes, y_test: np.ndarray, y_pred: np.ndarray) -> None:
        cm = confusion_matrix(y_test, y_pred)
        sns.heatmap(cm, annot=True, fmt="d", cmap="Blues", cbar=False, ax=ax)
        ax.set_title("Matriz de Confusão", fontsize=12, pad=10)
        ax.set_xlabel("Predito")
        ax.set_ylabel("Real")

    def _plot_roc_curve(self, ax: plt.Axes, y_test: np.ndarray, y_proba: Optional[np.ndarray]) -> None:
        if y_proba is None:
            ax.text(0.5, 0.5, "predict_proba não disponível", ha="center", va="center")
            ax.set_title("Curva ROC")
            return

        if y_proba.shape[1] == 2:
            fpr, tpr, _ = roc_curve(y_test, y_proba[:, 1])
            ax.plot(fpr, tpr, color="darkorange", lw=2, label="Curva ROC")
            ax.plot([0, 1], [0, 1], color="navy", lw=2, linestyle="--")
            ax.set_xlim([0.0, 1.0])
            ax.set_ylim([0.0, 1.05])
            ax.set_xlabel("FPR")
            ax.set_ylabel("TPR")
            ax.set_title("Curva ROC", fontsize=12, pad=10)
            ax.legend(loc="lower right")
        else:
            ax.text(0.5, 0.5, "Curva ROC nativa para\nclassificação binária.", ha="center", va="center")
            ax.set_title("Curva ROC (Multiclasse)")

    def _plot_feature_importance(self, ax: plt.Axes, feature_names: Optional[list[str]] = None, num_features: int = 10) -> None:
        importances: np.ndarray
        title_suffix: str = ""

        if hasattr(self.model, "feature_importances_"):
            importances = self.model.feature_importances_
            title_suffix = "MDI"
        elif hasattr(self.model, "coef_"):
            importances = np.abs(self.model.coef_[0])
            title_suffix = "Coef. Absolutos"
        else:
            return

        if feature_names is None:
            feature_names = [f"Feature {i}" for i in range(len(importances))]

        indices = np.argsort(importances)[::-1][:num_features]
        
        ax.barh([str(feature_names[i]) for i in indices], importances[indices], color="seagreen")
        ax.invert_yaxis()
        ax.set_title(f"Importância ({title_suffix})", fontsize=12, pad=10)
        ax.set_xlabel("Relevância")