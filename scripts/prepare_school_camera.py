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

    # Sample the primary view, never the mirror. No camera parameters change.
    ssg = graphics / "ssggraph/grscreen.cpp"
    osg = graphics / "osggraph/Viewer/OsgView.cpp"
    for path, anchor, body, header in (
        (ssg, "dispCam->action();", """
    if (dispCam == curCam && GfSchoolEyePoint()->active) {
        auto eye = dispCam->getPos();
        auto center = dispCam->getCenter();
        auto up = dispCam->getUp();
        auto points = GfSchoolEyePoint();
        for (int i=0;i<8192;++i) if(points[i].active)
            schoolEye::project(points[i], {eye->x,eye->y,eye->z},
            {center->x,center->y,center->z}, {up->x,up->y,up->z},
            dispCam->getFovY(), dispCam->getAspectRatio());
    }
""", "#include <school_eye_projection.h>"),
        (osg, "cameras->update(curCar, s);", """
    if (GfSchoolEyePoint()->active) {
        for (int i=0;i<8192;++i) {
        auto& point = GfSchoolEyePoint()[i];
        if(!point.active) continue;
        const auto clip = osg::Vec4d(point.x,point.y,point.z,1.0)
                        * cam->getViewMatrix() * cam->getProjectionMatrix();
        point.visible = false;
        if (clip.w() > .2) {
            point.u = .5+.5*clip.x()/clip.w();
            point.v = .5+.5*clip.y()/clip.w();
            point.visible = point.u>.035 && point.u<.965 && point.v>.05 && point.v<.95;
        }
        }
    }
""", "#include <osg/Vec4d>")):
        source = path.read_text(encoding="utf-8")
        if source.count(anchor) != 1:
            raise RuntimeError(f"Check projection hook in {path}")
        path.write_text(header+"\n"+source.replace(anchor,anchor+body),encoding="utf-8")
