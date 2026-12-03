from pathlib import Path


def apply(root):
    path = Path(root) / 'src/modules/racing/standardgame/raceinit.cpp'
    source = path.read_text(encoding='utf-8')
    anchor = 'car->_pos_Z = RtTrackHeightL(&(car->_trkPos)) + heightInit;'
    if source.count(anchor) != 1:
        raise ValueError('Cannot locate the initial car placement in raceinit.cpp')
    code = """if (ReInfo->s->_ncars == 1 && ReInfo->track->internalname &&
        std::strcmp(ReInfo->track->internalname, "school-skidpad") == 0) {
      const char* start = GfParmGetStr(ReInfo->params, "Drift School", "start", "");
      struct SkillStart { const char* id; tdble x, y, yaw; };
      const SkillStart starts[] = {
        {"donut", 800, 181, 0},
        {"figure-eight", 972.5, 182, 0},
        {"manji", 560, 325, 0},
        {"corner-left", 661.5, 75.4, 0},
        {"corner-right", 661.5, 100.6, 0},
      };
      if (GfParmGetNum(ReInfo->params, "Drift School", "custom start", nullptr, 0) > 0) {
        car->_pos_X = GfParmGetNum(ReInfo->params, "Drift School", "start x", nullptr, 800);
        car->_pos_Y = GfParmGetNum(ReInfo->params, "Drift School", "start y", nullptr, 200);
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
