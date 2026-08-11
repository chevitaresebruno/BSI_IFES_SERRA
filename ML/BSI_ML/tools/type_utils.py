"Simplesmente define alguns tipos para auxiliar no uso de alguns métodos internos"

import typing_extensions
import numpy as np
import pandas as pd
from numpy.typing import ArrayLike as ArrayLike
from scipy.sparse import spmatrix

MatrixLike: typing_extensions.TypeAlias = np.ndarray | pd.DataFrame | spmatrix
