from ._core import molar_mass
from ._core import mass_to_concentration
from ._core import concentration_to_mass
from ._core import ww_to_mol
from ._core import ww_to_volume
from ._core import get_density
from ._core import _set_density_path
from pathlib import Path

__all__ = ["molar_mass", "mass_to_concentration", "concentration_to_mass", "ww_to_mol", "ww_to_volume", "get_density"]
_set_density_path(str(Path(__file__).parent / "data" / "stock_densities.json"))