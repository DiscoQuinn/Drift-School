#pragma once
#include <array>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>

namespace schoolDonut {
struct Run {
    std::ostringstream csv;
    double start = 0, last = -1;
    unsigned rows = 0;

    void reset(double now)
    {
        csv.str(""); csv.clear(); csv.imbue(std::locale::classic());
        csv << std::fixed << std::setprecision(4);
        start = now;
        last = -1;
        rows = 0;
    }

    void sample(double now, const tCarElt& c)
    {
        if (rows >= 6000 || (last >= 0 && now - last < .045)) return;
        last = now;
        ++rows;
        csv << now-start << ',' << c._pos_X << ',' << c._pos_Y << ',' << c._yaw << ','
            << c._speed_x << ',' << c._speed_y << ',' << c._accelCmd << ',' << c._brakeCmd
            << ',' << c._steerCmd << ',' << c._gear << '\n';
    }
};

struct Saved {
    bool passed = false;
    bool kept = false;
};

static Saved retain(const std::string& maneuver, int score, bool clean, const Run& run)
{
    if (run.rows < 8) return {};
    const std::string dir = std::string(GfLocalDir()) + "telemetry/";
    GfDirCreate(dir.c_str());
    const std::string prefix = dir + "coach-" + maneuver;
    const std::string passed = prefix + "-passed.csv";
    if (GfFileExists(passed.c_str())) return {true, false};

    int slot = 0, low = 101;
    bool priorClean = false;
    std::array<std::string, 10> paths;
    for (int i=0; i<10; ++i) {
        paths[i] = prefix + "-" + std::to_string(i+1) + ".csv";
        std::ifstream file(paths[i]);
        std::string line;
        int old = 0, good = 0;
        if (std::getline(file,line))
            std::sscanf(line.c_str(), "# coach_score=%d clean=%d", &old, &good);
        else old = -1;
        priorClean |= good != 0;
        if (old < low) { low = old; slot = i; }
    }
    const bool pass = clean && priorClean;
    if (!pass && score <= low) return {};
    const std::string target = pass ? passed : paths[slot];
    const std::string staging = target + ".tmp";
    {
        std::ofstream file(staging, std::ios::trunc);
        file << "# coach_score=" << score << " clean=" << int(clean) << '\n'
             << "# track=school-skidpad; maneuver=" << maneuver << '\n'
             << "sim_s,x_m,y_m,body_heading_rad,vx_body_m_s,vy_body_m_s,throttle,brake,steer_cmd,gear\n"
             << run.csv.str();
        file.close();
        if (!file) { std::remove(staging.c_str()); return {}; }
    }
    // Keep the previous slot until the staged file can be moved into place.
    const std::string backup = target + ".bak";
    const bool hadFile = GfFileExists(target.c_str());
    if (hadFile && std::rename(target.c_str(), backup.c_str()) != 0) {
        std::remove(staging.c_str());
        return {};
    }
    if (std::rename(staging.c_str(), target.c_str()) != 0) {
        if (hadFile) std::rename(backup.c_str(), target.c_str());
        std::remove(staging.c_str());
        return {};
    }
    if (hadFile) std::remove(backup.c_str());
    if (pass) for (const auto& path : paths) std::remove(path.c_str());
    return {pass, true};
}
}
