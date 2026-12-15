import os
from openpilot.common.basedir import BASEDIR

MAPD_BIN_DIR = os.path.join(BASEDIR, 'openpilot', 'third_party/mapd_pfeiferj')
MAPD_PATH = os.path.join(MAPD_BIN_DIR, 'mapd')

# OsmAreaMode values
AREA_MODE_COUNTRY = 0  # download a whole country or US state (mapd does it)
AREA_MODE_AROUND = 1  # download the tiles within OsmRadiusKm of the last GPS position (mapd_manager does it)
