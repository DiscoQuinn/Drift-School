from pathlib import Path


def apply(root):
    path = Path(root) / 'src/modules/racing/standardgame/raceinit.cpp'
    source = path.read_text(encoding='utf-8')
    anchor = 'car->_pos_Z = RtTrackHeightL(&(car->_trkPos)) + heightInit;'
    if source.count(anchor) != 1:
        raise ValueError('Cannot locate the initial car placement in raceinit.cpp')
    code = """if (ReInfo->s->_ncars == 1 && ReInfo->track->internalname &&
        std::strcmp(ReInfo->track->internalname, "school-skidpad") == 0) {
      const char* start = GfParmGetStr(ReInfo->params, "Drift School", "start", "donut");
      struct SkillStart { const char* id; tdble x, y, yaw; };
      const SkillStart starts[] = {
        // Approach the bay on its centreline. Keep station travel and replays separate.
        {"intro-approach", 880.5, 108.25, -1.57079633},
        {"intro", 880.5, 99.25, -1.04},
        {"intro-line", 895, 109.5, -1.57079633},
        {"donut", 790, 59, 0},
        {"figure-eight", 711.2841768598511, 168.29509829012642, 1.3788101090755203},
        {"manji", 653.8, 305, 0},
        {"corner-left", 852.2099939824699, 179.2056773741796, -0.2617993877991494},
        {"corner-right", 858.7322339190533, 203.5470081966641, -0.2617993877991494},
      };
      if (GfParmGetNum(ReInfo->params, "Drift School", "custom start", nullptr, 0) > 0) {
        car->_pos_X = GfParmGetNum(ReInfo->params, "Drift School", "start x", nullptr, 790);
        car->_pos_Y = GfParmGetNum(ReInfo->params, "Drift School", "start y", nullptr, 78);
        car->_yaw = GfParmGetNum(ReInfo->params, "Drift School", "start yaw", nullptr, 0);
        RtTrackGlobal2Local(curseg, car->_pos_X, car->_pos_Y, &car->_trkPos, TR_LPOS_MAIN);
      } else for (const auto& target : starts) {
        if (std::strcmp(start, target.id) != 0) continue;
        RtTrackGlobal2Local(curseg, target.x, target.y, &car->_trkPos, TR_LPOS_MAIN);
        car->_pos_X = target.x;
        car->_pos_Y = target.y;
        car->_yaw = target.yaw;
        break;
      }
    }
    """
    path.write_text('#include <cstring>\n' + source.replace(anchor, code + anchor),
                    encoding='utf-8')

