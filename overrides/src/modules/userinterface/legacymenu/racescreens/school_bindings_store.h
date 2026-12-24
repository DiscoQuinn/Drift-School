#pragma once
// Included after the SDL binding tables. Configuration IO stays outside input polling.
static const char* const schoolControlFile = "config/school-controls.xml";

static void schoolActionSave() {
    void* config = GfParmReadFileLocal(schoolControlFile, GFPARM_RMODE_CREAT);
    if (!config) return;
    for (int action=0; action<schoolActionCount; ++action) {
        const std::string path = "actions/" + std::to_string(action);
        const auto& binding = schoolActions[action];
        GfParmSetNum(config, path.c_str(), "key", nullptr, binding.key);
        GfParmSetNum(config, path.c_str(), "button", nullptr, binding.button);
        GfParmSetNum(config, path.c_str(), "raw", nullptr, binding.raw);
    }
    GfParmWriteFileLocal(schoolControlFile, config, "Drift School controls");
    GfParmReleaseHandle(config);
    schoolReserveActions();
}

static void schoolLoadBindings() {
    void* config = GfParmReadFileLocal(schoolControlFile, GFPARM_RMODE_CREAT);
    if (!config) return;
    for (int action=0; action<schoolActionCount; ++action) {
        const std::string path = "actions/" + std::to_string(action);
        auto& binding = schoolActions[action];
        binding.key = static_cast<int>(GfParmGetNum(config,path.c_str(),"key",nullptr,binding.key));
        binding.button = static_cast<int>(GfParmGetNum(config,path.c_str(),"button",nullptr,binding.button));
        binding.raw = GfParmGetNum(config,path.c_str(),"raw",nullptr,0)!=0;
    }
    const bool custom = GfParmGetNum(config,"driving keys","custom",nullptr,0)>0;
    for (int i=0; i<9; ++i) {
        int key = static_cast<int>(GfParmGetNum(config,"driving keys",schoolDrivingNames[i],nullptr,schoolDrivingKeys[i]));
        // Migrate old E/Q defaults without taking away intentionally assigned keys.
        bool oldDefault = (i==5 && key==SDL_SCANCODE_E) || (i==6 && key==SDL_SCANCODE_Q);
        if (key>0 && key<SDL_NUM_SCANCODES && (!oldDefault || custom)) schoolDrivingKeys[i]=key;
    }
    auto& marker=schoolActions[2];
    if (!marker.raw && marker.button==SDL_CONTROLLER_BUTTON_RIGHTSTICK)
        marker.button=SDL_CONTROLLER_BUTTON_DPAD_UP;
    for (int i=0; i<4; ++i) {
        const std::string path=std::string("axes/")+schoolAxisNames[i];
        auto& axis=schoolAxes[i];
        axis.guid=GfParmGetStr(config,path.c_str(),"device","");
        axis.axis=static_cast<int>(GfParmGetNum(config,path.c_str(),"axis",nullptr,-1));
        axis.rest=static_cast<int>(GfParmGetNum(config,path.c_str(),"rest",nullptr,0));
        axis.end=static_cast<int>(GfParmGetNum(config,path.c_str(),"end",nullptr,0));
    }
    GfParmReleaseHandle(config);
    schoolActionLoaded=true;
}
