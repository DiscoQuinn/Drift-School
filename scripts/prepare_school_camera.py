"""Install the R3 camera reset in both graphics backends."""
from pathlib import Path
import re
import sys


def patch(path, anchor, change):
    source = path.read_text(encoding="utf-8")
    result, count = re.subn(anchor, lambda match: change + match.group(), source, count=1)
    if count != 1:
        raise RuntimeError(f"Cannot find camera update in {path}")
    path.write_text(result, encoding="utf-8")


if __name__ == "__main__":
    graphics = Path(sys.argv[1]) / "src/modules/graphic"
    patch(graphics / "osggraph/Viewer/OsgView.cpp",
          r"(?m)^    cameras->update\(curCar,\s*s\);",
          """    if (GfSchoolSetting(29) > 0.5) {
        GfSchoolSettingAdjust(29, -1);
        for (int i = 0; i < s->_ncars; ++i) {
            if (s->cars[i]->_driverType == RM_DRV_HUMAN) {
                curCar = s->cars[i];
                break;
            }
        }
        cameras->selectCamera(1, 1);
    }

""")
    patch(graphics / "ssggraph/grscreen.cpp",
          r"(?m)^[ \t]*int carChanged = 0;",
          """    if (GfSchoolSetting(29) > 0.5) {
        GfSchoolSettingAdjust(29, -1);
        for (int i = 0; i < s->_ncars; ++i) {
            if (s->cars[i]->_driverType == RM_DRV_HUMAN) {
                curCar = s->cars[i];
                break;
            }
        }
        selectNthCamera(1, 0);
        if (curCar && curCam) curCam->onSelect(curCar, s);
    }

""")
