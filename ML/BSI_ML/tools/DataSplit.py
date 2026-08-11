from typing import Callable
from dataclasses import dataclass
from sklearn.model_selection import train_test_split
from .type_utils import MatrixLike, ArrayLike


@dataclass
class DataSplit:
    """DTO para maepar os tipos de treino e teste pelo padrão da função de divisão do sklearn"""
    x_train: MatrixLike | ArrayLike
    y_train: MatrixLike | ArrayLike
    x_test: MatrixLike | ArrayLike
    y_test: MatrixLike | ArrayLike
    x_val: MatrixLike | ArrayLike | None = None
    y_val: MatrixLike | ArrayLike | None = None
    features_name: list[str] | None = None
    
    @staticmethod
    def sklearn_train_test_split(attrs, trg, *args, **kwargs) -> "DataSplit":
        """
        Divide os dados em 70/20/10 (train/val/test) usando sklearn.
        """

        # 1) separa 10% para teste
        x_train_val, x_test, y_train_val, y_test = train_test_split(
            attrs,
            trg,
            *args,
            test_size=0.10,
            stratify=trg,
            **kwargs,
        )

        # 2) do restante (90%), separa 70/20:
        # 70% de 100% => 70/90 = 7/9
        x_train, x_val, y_train, y_val = train_test_split(
            x_train_val,
            y_train_val,
            test_size=(2/9),
            **kwargs,
            stratify=y_train_val,
        )
            
        return DataSplit(
            x_train=x_train,
            y_train=y_train,
            x_test=x_test,
            y_test=y_test,
            x_val=x_val,
            y_val=y_val
        )