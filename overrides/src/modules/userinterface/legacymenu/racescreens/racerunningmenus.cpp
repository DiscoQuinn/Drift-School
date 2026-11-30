#include <cstring>
#include "school_speed.h"
/***************************************************************************

    file        : racerunningmenus.cpp
    created     : Sat Nov 16 18:22:00 CET 2002
    copyright   : (C) 2002 by Eric Espie
    email       : eric.espie@torcs.org

 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

/** @file
    		The menus for when the race is running
    @author	<a href=mailto:eric.espie@torcs.org>Eric Espie</a>
*/

#include <cstdlib>
#include <cstdio>
#include <cctype>
#include <sstream>

#include <portability.h>
#include <tgf.hpp>
#include <tgfclient.h>

#include <isoundengine.h>
#include <raceman.h>
#include <robot.h>

#include "legacymenu.h"
#include "racescreens.h"
#include "school_motion_panel.h"


static void	*rmScreenHandle = 0;
static void* schoolSettingsScreen = nullptr;
static void* schoolYawScreen = nullptr;
static int schoolYawValueLabel, schoolPressureLabels[2], schoolLockLabel;
static int schoolYawTicks[21];
static void schoolClosePanel(void*);
static void schoolCycleSteering(void*);
static const char* schoolAssistNames[] = {
 "Physics ESP", "Physics TCS", "Physics ABS", "Driver ESP",
 "Speed steering", "Analog curve", "Digital pedal ramp", "Shift throttle",
 "EXPERIMENT: steer rate", "EXPERIMENT: yaw cap", "EXPERIMENT: sticking"
};
static int schoolAssistButtons[11], schoolValueLabels[9], schoolValueButtons[18];
static int schoolModeButton, schoolPanelTitle, schoolTelemetryButton, schoolViewButton, schoolSnapButton, schoolDiffButton;
static bool schoolPanelOpen=false;
#include "school_log_panel.h"
#include "../mainscreens/school_workshop_ui.h"
static void schoolReplaySaved(void*){if(schoolLog.active())schoolLogStop();schoolOpenReplay(nullptr);schoolLogRefresh();}
#include "school_actions.h"
static const char* schoolSettingNames[9]={"Road follow gain", "Align response ms", "Slide trim +/- deg", "Player IN deg/s", "Player OUT deg/s", "Handbrake strength", "Yaw plot range m", "Temperature grip", "Fixed grip temp C"};
static const double schoolSteps[9]={0.1,5,1,30,30,0.1,5,1,10};
static void schoolRefreshAssists() {
    for(unsigned i=0;i<11;++i) {
        char text[96];
        const bool virtualMode=(GfSchoolAssistMask()&(1u<<11))!=0;
        const char* state=GfSchoolAssistDisabled(1u<<i)?"BYPASS":"CAR/INPUT";
        if(virtualMode && (i==4 || i==5 || i==8)) state="VIRTUAL MODE";
        snprintf(text,sizeof(text),"%s: %s",schoolAssistNames[i],state);
        GfuiButtonSetText(schoolSettingsScreen,schoolAssistButtons[i],text);
        GfuiVisibilitySet(schoolSettingsScreen,schoolAssistButtons[i],schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
    }
    for(unsigned i=0;i<9;++i) {
        char text[96]; snprintf(text,sizeof(text),"%s: %.1f",schoolSettingNames[i],GfSchoolSetting(i));
        if(i==7) {
            const char* modes[]={"NORMAL","FIXED TEMP","BYPASS"};
            snprintf(text,sizeof(text),"Temp grip: %s",modes[static_cast<int>(GfSchoolSetting(7))]);
        }
        if(i==8 && static_cast<int>(GfSchoolSetting(7))!=1)
            snprintf(text,sizeof(text),"Fixed C: %.0f (inactive)",GfSchoolSetting(8));
        if(i==2 && static_cast<int>(GfSchoolSetting(11))!=0)
            snprintf(text,sizeof(text),"V23 trim: inactive (new full span)");
        if((i==0||i==1) && static_cast<int>(GfSchoolSetting(11))==2)
            snprintf(text,sizeof(text),"%s: inactive (DIRECT)",schoolSettingNames[i]);
        if(i<5 && !(GfSchoolAssistMask()&(1u<<11)))
            snprintf(text,sizeof(text),"%s: inactive",schoolSettingNames[i]);
        GfuiLabelSetText(schoolSettingsScreen,schoolValueLabels[i],text);
        GfuiVisibilitySet(schoolSettingsScreen,schoolValueLabels[i],schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
        for(unsigned j=0;j<2;++j) GfuiVisibilitySet(schoolSettingsScreen,schoolValueButtons[2*i+j],schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
    }
    const char* steeringModes[]={"V23 ORIGINAL","NEW CONTINUOUS","DIRECT"};
    char steeringText[96];snprintf(steeringText,sizeof(steeringText),"Steering: %s (stop)",steeringModes[static_cast<int>(GfSchoolSetting(11))]);
    GfuiButtonSetText(schoolSettingsScreen,schoolModeButton,steeringText);
    GfuiVisibilitySet(schoolSettingsScreen,schoolModeButton,schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
    GfuiVisibilitySet(schoolSettingsScreen,schoolPanelTitle,schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
    GfuiButtonSetText(schoolSettingsScreen,schoolTelemetryButton,GfSchoolAssistDisabled(1u<<12)?"Motion panel: OFF":"Motion panel: ON");
    GfuiVisibilitySet(schoolSettingsScreen,schoolTelemetryButton,schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
    GfuiButtonSetText(schoolSettingsScreen,schoolSnapButton,GfSchoolAssistDisabled(1u<<14)?"Wheel-speed snap: BYPASS":"Wheel-speed snap: ORIGINAL");
    const char* diffModes[]={"OPEN","LSD (original)","LOCKED"};
    char diffText[96];snprintf(diffText,sizeof(diffText),"Rear diff: %s (stop to change)",diffModes[static_cast<int>(GfSchoolSetting(9))]);
    GfuiButtonSetText(schoolSettingsScreen,schoolDiffButton,diffText);
    GfuiButtonSetText(schoolSettingsScreen,schoolViewButton,(GfSchoolAssistMask()&(1u<<13))?"G / Yaw overlay: ON":"G / Yaw overlay: OFF");
    GfuiVisibilitySet(schoolSettingsScreen,schoolViewButton,schoolPanelOpen?GFUI_VISIBLE:GFUI_INVISIBLE);
}
static void schoolRefreshYaw() {
    const char* presets[]={"Stock","Stock+","Pro"};
    char setup[80];
    snprintf(setup,sizeof(setup),"Steering lock: %s",presets[static_cast<int>(GfSchoolSetting(15))]);
    GfuiButtonSetText(schoolYawScreen,schoolLockLabel,setup);
    for(unsigned axle=0;axle<2;++axle){
        snprintf(setup,sizeof(setup),"%s cold tire pressure: %.0f psi",axle?"Rear":"Front",GfSchoolSetting(13+axle));
        GfuiLabelSetText(schoolYawScreen,schoolPressureLabels[axle],setup);
    }
    const int value = static_cast<int>(GfSchoolSetting(12));
    char text[96];
    if (value == 0)
        snprintf(text, sizeof(text), "Yaw inertia: Original (Z35 baseline 1137 kg.m2)");
    else
        snprintf(text, sizeof(text), "Yaw inertia: %d kg.m2", value);
    GfuiLabelSetText(schoolYawScreen, schoolYawValueLabel, text);
    const int selected = (value + 125) / 250;
    for (int i = 0; i <= 20; ++i)
        GfuiButtonSetText(schoolYawScreen, schoolYawTicks[i], i == selected ? "|" : "-");
}
static void schoolPressureAdjust(void* value) {
    const auto code=reinterpret_cast<size_t>(value);
    GfSchoolSettingAdjust(13+static_cast<unsigned>(code/2),code%2?1:-1);
    schoolRefreshYaw();
}
static void schoolCycleLock(void*) {
    GfSchoolSettingAdjust(15,GfSchoolSetting(15)>=2?-2:1);
    schoolRefreshYaw();
}
static void schoolYawChoose(void* data) {
    const double value = static_cast<double>(reinterpret_cast<size_t>(data));
    GfSchoolSettingAdjust(12, value - GfSchoolSetting(12));
    schoolRefreshYaw();
}
static void schoolYawStep(void* data) {
    const double current = GfSchoolSetting(12);
    const double delta = data ? 50 : -50;
    GfSchoolSettingAdjust(12, delta + (current == 0 ? 1137 : current) - current);
    schoolRefreshYaw();
}
static void schoolYawOpen(void*) {
    const tCarElt* car = schoolLogPlayer();
    if (!car || fabs(car->_speed_x) > .35 || fabs(car->_speed_y) > .35 ||
        std::strcmp(car->_carName, "sc-kanagawa-z35gts") != 0) return;
    schoolRefreshYaw();
    GfuiScreenActivate(schoolYawScreen);
}
static void schoolYawReturn(void*) {
    GfuiScreenActivate(schoolSettingsScreen);
}
static void schoolCycleSteering(void*) {
    const tCarElt* car=schoolLogPlayer();
    if(!car || fabs(car->_speed_x)>.35 || fabs(car->_speed_y)>.35)return;
    const int mode=static_cast<int>(GfSchoolSetting(11));
    GfSchoolSettingAdjust(11,mode==2?-2:1);
    if(!(GfSchoolAssistMask()&(1u<<11)))GfSchoolAssistToggle(1u<<11);
    schoolRefreshAssists();
}
static void schoolRunRig(void*) {
    GfSchoolSettingAdjust(10,1);
    schoolClosePanel(nullptr);
}
static void schoolCycleDiff(void*) {
    const tCarElt* car=schoolLogPlayer();
    if(!car || (fabs(car->_speed_x)>0.35 || fabs(car->_speed_y)>0.35)) return;
    const int mode=static_cast<int>(GfSchoolSetting(9));
    GfSchoolSettingAdjust(9,mode==2?-2:1);
    schoolRefreshAssists();
}
static void schoolToggleAssist(void* value) {
    GfSchoolAssistToggle(1u<<static_cast<unsigned>(reinterpret_cast<size_t>(value)));
    schoolRefreshAssists();
}
static void schoolAdjustValue(void* value) {
    unsigned code=static_cast<unsigned>(reinterpret_cast<size_t>(value));
    GfSchoolSettingAdjust(code/2,schoolSteps[code/2]*(code%2?1:-1)); schoolRefreshAssists();
    GfLogInfo("School setting %u changed to %.3f\n",code/2,GfSchoolSetting(code/2));
}
static void schoolTogglePanel(void*) {
    schoolHornHeld=false;
    schoolPanelOpen=true;
    LmRaceEngine().stop();
    if(LegacyMenu::self().soundEngine()) LegacyMenu::self().soundEngine()->mute(true);
    schoolRefreshAssists();
    GfuiScreenActivate(schoolSettingsScreen);
    GfuiMouseShow();
}

static int schoolHelpId = -1;
static int	rmPauseId;
static int	rmMsgId;
static int	rmBigMsgId;

static float black[4] = { 0.0, 0.0, 0.0, 0.0 };


// Uncomment to activate FPS limiter at compile-time.
//#define UseFPSLimiter true

#ifdef UseFPSLimiter

// Forced max. graphics update rate (Hz) (0 means no maximum).
static double FPSLimMaxRate = 0;

// Last time a real graphics update was done (only used if FPSLimMaxRate).
static double FPSLimLastTime = 0;

#endif

/**************************************************************************
 * "Slow resume race" manager (from Race Stop menu)
 */
const double RmProgressiveTimeModifier::_sfTimeMultiplier = 4;
const double RmProgressiveTimeModifier::_sfDelay = 1;
const double RmProgressiveTimeModifier::_sfTimeLapse = 2;

RmProgressiveTimeModifier rmProgressiveTimeModifier;

RmProgressiveTimeModifier::RmProgressiveTimeModifier()
{
	reset();
}

void RmProgressiveTimeModifier::reset()
{
	_bExecRunning = false;
	_fExecStartTime = 0;
	_fWholeTimeLapse = 0;
	_fOldTimeMultiplier = _sfTimeMultiplier;
	_fResetterTimeMultiplier = 1;
}

void RmProgressiveTimeModifier::start()
{
	// First, reset to the initial time multiplier if already running.
	if (_bExecRunning)
		LmRaceEngine().accelerateTime(1 / _fResetterTimeMultiplier);

	// Initially apply the whole simulation-time change.
	LmRaceEngine().accelerateTime(_sfTimeMultiplier);

	// Log the activation time.
	_fExecStartTime = GfTimeClock();

	// Initialize manager state.
	_fWholeTimeLapse = _sfDelay + _sfTimeLapse;
	_fOldTimeMultiplier = _fResetterTimeMultiplier = _sfTimeMultiplier;

	// Enable the manager.
	_bExecRunning = true;
}

void RmProgressiveTimeModifier::execute()
{
	if (_bExecRunning)
	{
		// Get current time.
		const double fExecCurrentTime = GfTimeClock();

		// Calculate the difference from start time to current time :
		// how long have run the manger until now ?
		double fExecTimeDifference = fExecCurrentTime - _fExecStartTime;

		// We wait until we reached the delay time.
		if (fExecTimeDifference > _sfDelay)
		{
			// We should be sure that we dont set a speed higher than the 1.0 one ;
			// this can happen if the execTimeDifference is higther that the timeLapse.
			if (fExecTimeDifference > _fWholeTimeLapse)
				fExecTimeDifference = _fWholeTimeLapse;

			// Factor to restore normal game speed.
			const double fResetter = 1 / _fOldTimeMultiplier;

			// Factor to apply the new acceleration.
			const double fNewMult =
				1 + _sfTimeMultiplier * ((_fWholeTimeLapse - fExecTimeDifference) / _fWholeTimeLapse);

			// Apply the simulation-time changes.
			LmRaceEngine().accelerateTime(fResetter * fNewMult);

			// Remember the integrated-since-start applied acceleration.
			_fResetterTimeMultiplier *= fResetter * fNewMult;

			// Remember the new applied acceleration.
			_fOldTimeMultiplier = fNewMult;
		}

		// if the timeLapse is reached we should not run next time.
		if (fExecTimeDifference >= _fWholeTimeLapse)
			terminate();
	}
}

void RmProgressiveTimeModifier::terminate()
{
	// Seems we have done our work. Lets keep quiet until next time start() is called.
	reset();
}

/***************************************************************************/
static void
rmUpdateRaceEngine(unsigned ms, void *)
{
    LmRaceEngine().updateState(ms);
}

/**************************************************************************
 * Normal race screen (3D animated scene mode = non "blind" mode)
 */

// Current values for the menu messages.
static std::string rmStrCurMsg;
static std::string rmStrCurBigMsg;

// Race pause flag
// There are 2 concepts of "Pause" here, and they can overlap each other :
// 1) the race engine : LmRaceEngine().outData()->s->_raceState & RM_RACE_PAUSED
//      which matches with the in-game 'P' key shortcut to freeze the race screen,
// 2) the menu one : you can also pause the game through the 'Esc' key (=> Stop Race menu)
//      and through the 'F1' key (=> help menu).
// This flag is for the 2nd one :
//  when you unpause in the 2nd one meaning, you may stay paused in the 1st one meaning.
static bool rmRacePaused = false;

// Flag to know if the menu state has been changed (and thus needs a redraw+redisplay).
static bool rmbMenuChanged = false;

bool rmPreRacePause = false;

struct RmMovieCapture
{
    int		enabled;
    int		active;
    double	simuRate; // Hz
    double	frameRate; // Hz
    char*	outputBase;
    int		currentCapture;
    int		currentFrame;
};


static RmMovieCapture rmMovieCapture =
{
	false, // enabled
	false, // active
	0.0,   // simuRate
	0.0,   // frameRate
	0,     // outputBase
	0,     // currentCapture
	0      // currentFrame
};

static void
rmInitMovieCapture()
{
	// Don't do it twice.
	if (rmMovieCapture.outputBase)
		return;

	// But do it the first time.
	void* hparmRaceEng = GfParmReadFileLocal(RACE_ENG_CFG, GFPARM_RMODE_REREAD | GFPARM_RMODE_CREAT);

	rmMovieCapture.enabled =
		strcmp(GfParmGetStr(hparmRaceEng, RM_SECT_MOVIE_CAPTURE, RM_ATT_CAPTURE_ENABLE,
							RM_VAL_NO),
			   RM_VAL_NO) ? true : false;
	rmMovieCapture.active = false;
	if (!rmMovieCapture.enabled)
	{
		rmMovieCapture.outputBase = 0;
		GfLogInfo("Movie capture disabled (see raceengine.xml)\n");
	}
	else
	{
		rmMovieCapture.frameRate =
			GfParmGetNum(hparmRaceEng, RM_SECT_MOVIE_CAPTURE, RM_ATT_CAPTURE_FPS, NULL, 25.0);
		rmMovieCapture.simuRate = 1.0 / RCM_MAX_DT_SIMU;
		char pszDefOutputBase[256];
		snprintf(pszDefOutputBase, sizeof(pszDefOutputBase), "%s%s",
				 GfLocalDir(), GfParmGetStr(hparmRaceEng, RM_SECT_MOVIE_CAPTURE,
											RM_ATT_CAPTURE_OUT_DIR, "captures"));
		rmMovieCapture.outputBase = strdup(pszDefOutputBase);
		GfDirCreate(pszDefOutputBase); // In case not already done.
		GfLogInfo("Movie capture enabled (%.0f FPS, PNG frames in %s)\n",
				  rmMovieCapture.frameRate, rmMovieCapture.outputBase);
	}
}

static void
rmCaptureScreen()
{
	char filename[256];

    snprintf(filename, sizeof(filename), "%s/sd-%4.4d-%8.8d.png", rmMovieCapture.outputBase,
			 rmMovieCapture.currentCapture, rmMovieCapture.currentFrame++);

    GfScrCaptureAsPNG(filename);
}

static void
rmUpdateRaceMessages()
{
	if (!rmScreenHandle)
		return;

	// Set the new text for the "message" label if it changed.
	const char *pszMsg = LmRaceEngine().outData()->_reMessage;
	if ((pszMsg && rmStrCurMsg != pszMsg) || (!pszMsg && !rmStrCurMsg.empty()))
	{
		rmStrCurMsg = pszMsg ? pszMsg : "";
		GfuiLabelSetText(rmScreenHandle, rmMsgId, rmStrCurMsg.c_str());

		// The menu changed.
		rmbMenuChanged = true;
	}

	// Set the new text for the "big message" label if it changed.
	const char *pszBigMsg = LmRaceEngine().outData()->_reBigMessage;
	if ((pszBigMsg && rmStrCurBigMsg != pszBigMsg) || (!pszBigMsg && !rmStrCurBigMsg.empty()))
	{
		rmStrCurBigMsg = pszBigMsg ? pszBigMsg : "";
		GfuiLabelSetText(rmScreenHandle, rmBigMsgId, rmStrCurBigMsg.c_str());

		// The menu changed.
		rmbMenuChanged = true;
	}
}

static void
rmRedisplay()
{
	// Process any pending (human) pit request.
	const bool bPitRequested = RmCheckPitRequest();

#ifdef UseFPSLimiter

	// Auto FPS limitation if specified and if not capturing frames.
	if (FPSLimMaxRate > 0 && !rmMovieCapture.active)
	{
		// If too early to refresh graphics, do nothing more than wait a little.
		const double dCurrentTime = GfTimeClock();
		if (dCurrentTime < FPSLimLastTime + 1.0 / FPSLimMaxRate)
		{
			// Wait a little, to let the CPU take breath.
			// Note : Theorical resolution is 1ms, but actual one is from far more
			//        (10-15ms under Windows, even worse under Linux ?)
			//        which explains a lower than expected actual FPS mean.
			GfSleep(0.001);

			// Only giving back control to the scheduler gives good results
			// as for the actual mean FPS, but keeps the CPU 100 % (not very cool).
			//GfSleep(0.0);

			// Request an update in the next event loop though.
			GfuiApp().eventLoop().postRedisplay();

			return;
		}

		// Otherwise, last update time is now : go on with graphics update.
		FPSLimLastTime = dCurrentTime;
	}

#endif

	// Exec the "slow resume race" manager, if needed.
	if (!rmPreRacePause)
	{
		rmProgressiveTimeModifier.execute();
	}

	// Redraw the graphics part of the GUI if requested.
	const bool bUpdateGraphics =
		LmRaceEngine().outData()->_displayMode == RM_DISP_MODE_NORMAL
		&& !bPitRequested && LegacyMenu::self().graphicsEngine();

	if (bUpdateGraphics)
	{
		//GfSchedBeginEvent("raceupdate", "graphics");
		LegacyMenu::self().redrawGraphicsView(LmRaceEngine().outData()->s);
		//GfSchedEndEvent("raceupdate", "graphics");
	}

	// Drift-school prompt stays independent of the active graphics engine.
    if (rmScreenHandle && schoolHelpId >= 0) {
        const auto* situation = LmRaceEngine().outData()->s;
        const tCarElt* player = nullptr;
        if (situation) for (int i=0;i<situation->_ncars;++i)
            if (situation->cars[i]->_driverType == RM_DRV_HUMAN) {player=situation->cars[i];break;}
        const bool slow=player && SchoolHelpVisible(player->_speed_x,player->_speed_y,player->_speed_z);
        GfuiVisibilitySet(rmScreenHandle, schoolHelpId, slow ? GFUI_VISIBLE : GFUI_INVISIBLE);
    }
    if(!schoolPanelOpen)schoolActionsTick();
    if(const auto* c=schoolLogPlayer()) schoolLogCapture(c,LmRaceEngine().outData()->s->currentTime);
    // Synchronize the menu with the race messages if any changed.
	rmUpdateRaceMessages();

	// Redraw the menu part of the GUI
	// (always necessary if the graphics were redrawn first).
	if (bUpdateGraphics || rmbMenuChanged)
		GfuiRedraw();

    if(SDL_GetTicks()<schoolActionNoticeUntil){float white[]={1,1,1,1};GfuiDrawString(schoolActionNotice.c_str(),white,GFUI_FONT_SMALL_C,12,402);}
    if(schoolLog.active()) {float red[]={1,.3f,.2f,1};GfuiDrawString("REC - Record / Logs to stop",red,GFUI_FONT_SMALL_C,12,422);}
    if ((bUpdateGraphics || rmbMenuChanged) && !schoolPanelOpen && !GfSchoolAssistDisabled(1u<<12)) {
        const auto* situation=LmRaceEngine().outData()->s;
        const tCarElt* player=nullptr;
        if(situation) for(int i=0;i<situation->_ncars;++i)
            if(situation->cars[i]->_driverType==RM_DRV_HUMAN){player=situation->cars[i];break;}
        schoolDrawMotionPanel(player);
    }
	// Really do the display work.
	if (bUpdateGraphics || rmbMenuChanged)
		GfuiSwapBuffers();

	// The menu changes has now been taken into account.
	rmbMenuChanged = false;

	// Capture the newly displayed frame if movie capture mode.
	if (rmMovieCapture.active)
		rmCaptureScreen();

	// Request an redisplay in the next event loop.
	GfuiApp().eventLoop().postRedisplay();
}

// Warning : This function is called when the race is actually starting in "non-blind" mode,
//           but also when coming back from the Stop Race menu (the user chose "Resume")
//           or from the Help menu. It must also consider that the race may be currently paused !

static void
rmScreenActivate(void * /* dummy */)
{
	// Configure the FPS limiter if active.
#ifdef UseFPSLimiter

	// Get the max. refresh rate from the screen config params file.
	void* hparmScrConf = GfParmReadFileLocal(GFSCR_CONF_FILE, GFPARM_RMODE_STD);
	FPSLimLastTime = 0.0;
	FPSLimMaxRate =
		GfParmGetNum(hparmScrConf, GFSCR_SECT_VALIDPROPS, GFSCR_ATT_MAXREFRESH, NULL, 0.0);
	if (FPSLimMaxRate)
		GfLogInfo("FPS limiter is on (%.1f Hz).\n", FPSLimMaxRate);
	else
		GfLogInfo("FPS limiter is off.\n");

	GfParmReleaseHandle(hparmScrConf);

#endif

	// Configure the event loop.
	GfuiApp().eventLoop().setRecomputeCB(rmUpdateRaceEngine, nullptr);
    GfuiApp().eventLoop().setRedisplayCB(rmRedisplay);

	// If not paused ...
	if ((!rmRacePaused)&&(!rmPreRacePause))
	{
		// Reset normal sound volume.
		if (LegacyMenu::self().soundEngine())
			LegacyMenu::self().soundEngine()->mute(false);

		// Resynchronize the race engine.
		LmRaceEngine().start();
	}

	// Request a redisplay for the next event loop.
    GfuiApp().eventLoop().postRedisplay();

	// The menu changed.
	rmbMenuChanged = true;
}

static void schoolClosePanel(void*) {
    schoolPanelOpen=false;
    GfuiScreenActivate(rmScreenHandle); // normal activation respects existing pause state
}

static void
rmRacePause(void * /* vboard */)
{
   // Pause is disabled during Pre Race Pause
   // as the simulation is already Paused
   if (!rmPreRacePause)
   {
      if (rmRacePaused)
      {
         if (LegacyMenu::self().soundEngine())
            LegacyMenu::self().soundEngine()->mute(false);

		LmRaceEngine().start();

		// Hide the "Pause" label.
		GfuiVisibilitySet(rmScreenHandle, rmPauseId, GFUI_INVISIBLE);

		// Show again the hidden message label.
		GfuiVisibilitySet(rmScreenHandle, rmMsgId, GFUI_VISIBLE);

		// Launch the "slow resume race" manager if non-blind mode.
		if (LmRaceEngine().outData()->_displayMode == RM_DISP_MODE_NORMAL)
			rmProgressiveTimeModifier.start();
    }
	else
	{
		if (LegacyMenu::self().soundEngine())
			LegacyMenu::self().soundEngine()->mute(true);

		LmRaceEngine().stop();

		// Show the "Pause" label.
		GfuiVisibilitySet(rmScreenHandle, rmPauseId, GFUI_VISIBLE);

		// Hide the message label (no need to bother the user with the time mult. factor
		// when it is changing, whihc occurs when the user hits P when a slow start
		// is in-process).
		GfuiVisibilitySet(rmScreenHandle, rmMsgId, GFUI_INVISIBLE);
    }

	// Toggle the race-paused flag.
	rmRacePaused = !rmRacePaused;

	// The menu changed.
	rmbMenuChanged = true;
	}
}

static void
rmSkipPreStart(void * /* dummy */)
{
	// TODO: move this to a new LmRaceEngine().skipRacePreStart() ...
	tRmInfo* reInfo = LmRaceEngine().inData();
    if (reInfo->s->currentTime < -1.0) {
		reInfo->s->currentTime = -1.0;
		reInfo->_reLastRobTime = -1.0;
    }
}
static void
rmToggleSound(void * /* dummy */)
{
	static bool muteToggle = true;
	if (LegacyMenu::self().soundEngine())
	{
		LegacyMenu::self().soundEngine()->mute(muteToggle);
		muteToggle = !muteToggle;
	}
}

static void
rmVolumeMod (int cmd)
{
	// If not paused ...
	if ((!rmRacePaused)&&(!rmPreRacePause))
	{
		if (LegacyMenu::self().soundEngine())
		{
			float curr = LegacyMenu::self().soundEngine()->getVolume();

			if (cmd > 0)
			{
				curr += 0.1f;
				LegacyMenu::self().soundEngine()->setVolume(curr);
			}
			else if (cmd < 0)
			{
				curr -= 0.1f;
				LegacyMenu::self().soundEngine()->setVolume(curr);
			}
		}
	}
}

static void
rmVolumeUp(void *)
{
	rmVolumeMod(1);
}

static void
rmVolumeDown(void *)
{
	rmVolumeMod(-1);
}

static void
rmTimeMod (int cmd)
{
	double fMultFactor = 0.0; // The mult. factor for resetting "real time" simulation step.
	if (cmd > 0)
		fMultFactor = 0.5; // Accelerate time means reduce the simulation time step.
	else if (cmd < 0)
		fMultFactor = 2.0; // Slow-down time means increase the simulation time step.
	LmRaceEngine().accelerateTime(fMultFactor);
}

static void
rmTimeSlowDown(void *)
{
	rmTimeMod(-1);
}

static void
rmTimeAccelerate(void *)
{
	rmTimeMod(1);
}

static void
rmTimeRestore(void *)
{
	rmTimeMod(0);
}

static void
rmToggleMovieCapture(void * /* dummy */)
{
    if (!rmMovieCapture.enabled)
    {
		GfLogWarning("Movie capture is not enabled : command ignored\n");
		return;
    }

    if (!(LmRaceEngine().outData()->_displayMode & RM_DISP_MODE_NORMAL))
    {
		GfLogWarning("Movie capture is available only in normal display mode : command ignored\n");
		return;
    }

    rmMovieCapture.active = !rmMovieCapture.active;
    if (rmMovieCapture.active)
	{
		// Try and change the race engine scheduling scheme for movie capture.
		if (LmRaceEngine().setSchedulingSpecs(rmMovieCapture.simuRate, rmMovieCapture.frameRate))
		{
			rmMovieCapture.currentFrame = 0;
			rmMovieCapture.currentCapture++;
			GfLogInfo("Starting movie capture\n");
		}
		else
		{
			// Not supported (multi-threaded mode).
			rmMovieCapture.active = false;
			GfLogWarning("Movie capture not supported in multi-threaded mode : command ignored\n");
		}
    }
	else
	{
		GfLogInfo("Stopping movie capture\n");
		LmRaceEngine().setSchedulingSpecs(1.0 / RCM_MAX_DT_SIMU);
		LmRaceEngine().start(); // Resynchronize the race engine.
    }
}

static void
rmHideShowMouseCursor(void * /* dummy */)
{
    GfuiMouseToggleVisibility();
}

static void
rmApplyState(int state)
{
    LmRaceEngine().applyState(state);
}

static void
rmStateStop(void *)
{
	rmApplyState(RE_STATE_RACE_STOP);
}

static void
rmStateExit(void *)
{
	rmApplyState(RE_STATE_EXIT);
}

// Not used : see below the commented-out call.
// static void
// rmOneStep(void *pvState)
// {
//     LmRaceEngine().step((int)(long)pvState);
// }

static void
rmOpenHelpScreen(void * /* dummy */)
{
	LmRaceEngine().stop();

	if (LegacyMenu::self().soundEngine())
		LegacyMenu::self().soundEngine()->mute(true);

	GfuiHelpScreen(rmScreenHandle, RmBackToRaceHookInit());
}

static void
rmAddKeys()
{
    GfuiMenuDefaultKeysAdd(rmScreenHandle);

    GfuiAddKey(rmScreenHandle, GFUIK_F1,  "Help", NULL, rmOpenHelpScreen, NULL);

    GfuiAddKey(rmScreenHandle, '-', "Slow down time",    NULL, rmTimeSlowDown, NULL);
    GfuiAddKey(rmScreenHandle, '+', "Accelerate time",   NULL, rmTimeAccelerate, NULL);
    GfuiAddKey(rmScreenHandle, '.', "Restore real time", NULL, rmTimeRestore, NULL);

    GfuiAddKey(rmScreenHandle, 'p', "Pause Race",        (void*)0, rmRacePause, NULL);
    GfuiAddKey(rmScreenHandle, GFUIK_ESCAPE,  "Stop current race", NULL, rmStateStop, NULL);
    GfuiAddKey(rmScreenHandle, 'q', GFUIM_ALT, "Quit (without saving)", NULL, rmStateExit, NULL);
    GfuiAddKey(rmScreenHandle, ' ', "Skip pre-start",    (void*)0, rmSkipPreStart, NULL);

    GfuiAddKey(rmScreenHandle, '>', "SFX volume up", NULL, rmVolumeUp, NULL);
    GfuiAddKey(rmScreenHandle, '<', "SFX volume down", NULL, rmVolumeDown, NULL);
    //GfuiAddKey(rmScreenHandle, '?', "Toggle Sound FX",     (void*)0, rmToggleSound, NULL);

	// WARNING: Sure this won't work with multi-threading On/Auto ...
    //GfuiAddKey(rmScreenHandle, '0', "One step simulation",    (void*)1, rmOneStep, NULL);

    GfuiAddKey(rmScreenHandle, 'c', "Movie capture (if enabled)", (void*)0, rmToggleMovieCapture, NULL);
    GfuiAddKey(rmScreenHandle, 'o', "Hide / Show mouse cursor",   (void*)0, rmHideShowMouseCursor, NULL);
}

void *
RmScreenInit()
{
    // Release screen if was initialized.
    RmScreenShutdown();

    // Create screen, load menu XML descriptor and create static controls.
    rmScreenHandle = GfuiScreenCreate(black, 0, rmScreenActivate, 0, [](void*){schoolHornHeld=false;}, 0);
    schoolActionsInit();
    schoolHelpId = GfuiLabelCreate(rmScreenHandle, "F1 - Controls & Help", GFUI_FONT_MEDIUM_C, 12, 450, 360, GFUI_ALIGN_HL, 80);
    GfuiVisibilitySet(rmScreenHandle, schoolHelpId, GFUI_INVISIBLE);
    schoolPanelOpen=false;
    GfuiButtonCreate(rmScreenHandle,"Test Settings",GFUI_FONT_MEDIUM_C,440,450,185,GFUI_ALIGN_HC,GFUI_MOUSE_UP,nullptr,schoolTogglePanel,nullptr,nullptr,nullptr);
    GfuiButtonCreate(rmScreenHandle,"Record / Logs",GFUI_FONT_SMALL_C,440,422,185,GFUI_ALIGN_HC,GFUI_MOUSE_UP,nullptr,schoolLogOpen,nullptr,nullptr,nullptr);
    static float schoolBackground[]={.035f,.05f,.07f,1};
    schoolSettingsScreen=GfuiScreenCreate(schoolBackground);
    schoolYawScreen=GfuiScreenCreate(schoolBackground);
    GfuiLabelCreate(schoolYawScreen, "ZEE SETUP", GFUI_FONT_MEDIUM_C, 32, 414, 570, GFUI_ALIGN_HL, 80);
    schoolYawValueLabel=GfuiLabelCreate(schoolYawScreen, "", GFUI_FONT_MEDIUM_C, 32, 362, 570, GFUI_ALIGN_HL, 96);
    for (int i = 0; i <= 20; ++i)
        schoolYawTicks[i]=GfuiButtonCreate(schoolYawScreen, "-", GFUI_FONT_SMALL_C, 54+i*26, 308, 25, GFUI_ALIGN_HC, GFUI_MOUSE_UP, reinterpret_cast<void*>(static_cast<size_t>(i*250)), schoolYawChoose, nullptr, nullptr, nullptr);
    GfuiLabelCreate(schoolYawScreen, "0 = Original", GFUI_FONT_SMALL_C, 42, 277, 160, GFUI_ALIGN_HL, 32);
    GfuiLabelCreate(schoolYawScreen, "5000 kg.m2", GFUI_FONT_SMALL_C, 520, 277, 110, GFUI_ALIGN_HL, 32);
    GfuiButtonCreate(schoolYawScreen, "Original (1137)", GFUI_FONT_SMALL_C, 112, 225, 160, GFUI_ALIGN_HC, GFUI_MOUSE_UP, nullptr, schoolYawChoose, nullptr, nullptr, nullptr);
    GfuiButtonCreate(schoolYawScreen, "Default (2750)", GFUI_FONT_SMALL_C, 286, 225, 170, GFUI_ALIGN_HC, GFUI_MOUSE_UP, reinterpret_cast<void*>(static_cast<size_t>(2750)), schoolYawChoose, nullptr, nullptr, nullptr);
    GfuiButtonCreate(schoolYawScreen, "-50", GFUI_FONT_SMALL_C, 430, 225, 65, GFUI_ALIGN_HC, GFUI_MOUSE_UP, nullptr, schoolYawStep, nullptr, nullptr, nullptr);
    GfuiButtonCreate(schoolYawScreen, "+50", GFUI_FONT_SMALL_C, 510, 225, 65, GFUI_ALIGN_HC, GFUI_MOUSE_UP, reinterpret_cast<void*>(static_cast<size_t>(1)), schoolYawStep, nullptr, nullptr, nullptr);
    schoolLockLabel=GfuiButtonCreate(schoolYawScreen,"",GFUI_FONT_SMALL_C,40,175,400,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolCycleLock,nullptr,nullptr,nullptr);
    for(unsigned axle=0;axle<2;++axle){
        const int y=140-static_cast<int>(axle)*34;
        schoolPressureLabels[axle]=GfuiLabelCreate(schoolYawScreen,"",GFUI_FONT_SMALL_C,40,y,340,GFUI_ALIGN_HL,80);
        for(unsigned op=0;op<2;++op)
            GfuiButtonCreate(schoolYawScreen,op?"+":"-",GFUI_FONT_SMALL_C,390+op*45,y-4,35,GFUI_ALIGN_HC,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(axle*2+op)),schoolPressureAdjust,nullptr,nullptr,nullptr);
    }
    GfuiButtonCreate(schoolYawScreen, "Back to Test Settings", GFUI_FONT_MEDIUM_C, 170, 35, 300, GFUI_ALIGN_HC, GFUI_MOUSE_UP, nullptr, schoolYawReturn, nullptr, nullptr, nullptr);
    GfuiAddKey(schoolYawScreen, GFUIK_ESCAPE, "Back to Test Settings", nullptr, schoolYawReturn, nullptr);
    schoolLogStop();
    schoolLogScreen=GfuiScreenCreate(schoolBackground);
    schoolDrivingKeysScreen=GfuiScreenCreate(schoolBackground);
    GfuiLabelCreate(schoolDrivingKeysScreen,"ALTERNATE DRIVING KEYS",GFUI_FONT_MEDIUM_C,20,430,600,GFUI_ALIGN_HL,80);
    for(size_t i=0;i<7;++i)
        schoolDrivingKeyButtons[i]=GfuiButtonCreate(schoolDrivingKeysScreen,"",GFUI_FONT_SMALL_C,20,390-static_cast<int>(i)*42,400,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(i),schoolDrivingKeyBegin,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolDrivingKeysScreen,"Return",GFUI_FONT_SMALL_C,20,40,230,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolDrivingKeysReturn,nullptr,nullptr,nullptr);
    GfuiAddKey(schoolDrivingKeysScreen,GFUIK_ESCAPE,"Return",nullptr,schoolDrivingKeysReturn,nullptr);
    schoolBindingsScreen=GfuiScreenCreate(schoolBackground);
    GfuiLabelCreate(schoolBindingsScreen,"SCHOOL BUTTON BINDINGS",GFUI_FONT_MEDIUM_C,20,430,600,GFUI_ALIGN_HL,100);
    for(int a=0;a<3;++a){int y=355-a*75;
        schoolBindingLabels[a]=GfuiLabelCreate(schoolBindingsScreen,"",GFUI_FONT_SMALL_C,20,y+25,590,GFUI_ALIGN_HL,150);
        for(int c=0;c<2;++c)GfuiButtonCreate(schoolBindingsScreen,c?"Set controller":"Set keyboard",GFUI_FONT_SMALL_C,20+c*300,y-10,280,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(a*2+c)),schoolBindingBegin,nullptr,nullptr,nullptr);
    }
    schoolBindingStatus=GfuiLabelCreate(schoolBindingsScreen,"L3 horn / RB record / D-pad up marker. H / F12 / Insert on keyboard.",GFUI_FONT_SMALL_C,20,110,600,GFUI_ALIGN_HL,180);
    GfuiLabelCreate(schoolBindingsScreen,"School bindings take priority over matching driver assignments.",GFUI_FONT_SMALL_C,20,85,600,GFUI_ALIGN_HL,140);
    GfuiButtonCreate(schoolBindingsScreen,"Return",GFUI_FONT_MEDIUM_C,170,30,300,GFUI_ALIGN_HC,GFUI_MOUSE_UP,nullptr,schoolBindingsReturn,nullptr,nullptr,nullptr);
    GfuiAddKey(schoolBindingsScreen,GFUIK_ESCAPE,"Cancel / return",nullptr,schoolBindingsReturn,nullptr);

    GfuiLabelCreate(schoolLogScreen,"DRIFT RECORDING - simulation paused",GFUI_FONT_MEDIUM_C,20,430,600,GFUI_ALIGN_HL,100);
    schoolLogStatus=GfuiLabelCreate(schoolLogScreen,"Ready",GFUI_FONT_SMALL_C,20,390,600,GFUI_ALIGN_HL,200);
    schoolLogReference=GfuiLabelCreate(schoolLogScreen,"",GFUI_FONT_SMALL_C,20,355,600,GFUI_ALIGN_HL,200);
    schoolLogButton=GfuiButtonCreate(schoolLogScreen,"Start recording",GFUI_FONT_MEDIUM_C,20,305,280,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolLogToggle,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Use skidpad circle center",GFUI_FONT_SMALL_C,20,255,280,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(1),schoolLogCenter,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Set center at parked car",GFUI_FONT_SMALL_C,320,255,290,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolLogCenter,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Cycle target radius",GFUI_FONT_SMALL_C,20,210,280,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolLogRadius,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Open logs folder",GFUI_FONT_SMALL_C,320,210,290,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolLogOpenFolder,nullptr,nullptr,nullptr);
    schoolLogTires=GfuiLabelCreate(schoolLogScreen,"",GFUI_FONT_SMALL_C,20,185,600,GFUI_ALIGN_HL,160);
    GfuiLabelCreate(schoolLogScreen,"Stop before changing center/radius. Maximum 5 simulation minutes.",GFUI_FONT_SMALL_C,20,165,600,GFUI_ALIGN_HL,120);
    GfuiLabelCreate(schoolLogScreen,"Compressed CSV saved in your user settings folder / telemetry.",GFUI_FONT_SMALL_C,20,140,600,GFUI_ALIGN_HL,120);
    GfuiLabelCreate(schoolLogScreen,"Attach the .csv.gz file to chat and describe the lap.",GFUI_FONT_SMALL_C,20,115,600,GFUI_ALIGN_HL,120);
    GfuiButtonCreate(schoolLogScreen,"Replay saved log",GFUI_FONT_SMALL_C,320,75,290,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolReplaySaved,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Driving keys",GFUI_FONT_SMALL_C,335,75,250,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolDrivingKeysOpen,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Button bindings",GFUI_FONT_SMALL_C,20,75,280,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolBindingsOpen,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolLogScreen,"Return to driving",GFUI_FONT_MEDIUM_C,170,40,300,GFUI_ALIGN_HC,GFUI_MOUSE_UP,nullptr,schoolLogReturn,nullptr,nullptr,nullptr);
    GfuiAddKey(schoolLogScreen,GFUIK_ESCAPE,"Return to driving",nullptr,schoolLogReturn,nullptr);

    schoolPanelOpen=true;
    schoolPanelTitle=GfuiLabelCreate(schoolSettingsScreen,"TEST SETTINGS - simulation paused",GFUI_FONT_MEDIUM_C,12,424,600,GFUI_ALIGN_HL,96);
    for(unsigned i=0;i<11;++i)
        schoolAssistButtons[i]=GfuiButtonCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,12,394-static_cast<int>(i)*25,255,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(i)),schoolToggleAssist,nullptr,nullptr,nullptr);
    schoolModeButton=GfuiButtonCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,290,394,325,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolCycleSteering,nullptr,nullptr,nullptr);
    for(unsigned i=0;i<9;++i) {
        const int y=350-static_cast<int>(i)*25;
        schoolValueLabels[i]=GfuiLabelCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,290,y,240,GFUI_ALIGN_HL,96);
        for(unsigned j=0;j<2;++j)
            schoolValueButtons[2*i+j]=GfuiButtonCreate(schoolSettingsScreen,j?"+":"-",GFUI_FONT_MEDIUM_C,540+static_cast<int>(j)*40,y-4,32,GFUI_ALIGN_HC,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(2*i+j)),schoolAdjustValue,nullptr,nullptr,nullptr);
    }
    schoolTelemetryButton=GfuiButtonCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,290,115,325,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(12)),schoolToggleAssist,nullptr,nullptr,nullptr);
    schoolViewButton=GfuiButtonCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,290,80,325,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(13)),schoolToggleAssist,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolSettingsScreen,"Run tow carriage / save CSV",GFUI_FONT_SMALL_C,12,140,255,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolRunRig,nullptr,nullptr,nullptr);
    schoolDiffButton=GfuiButtonCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,12,70,255,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolCycleDiff,nullptr,nullptr,nullptr);
    schoolSnapButton=GfuiButtonCreate(schoolSettingsScreen,"",GFUI_FONT_SMALL_C,12,105,255,GFUI_ALIGN_HL,GFUI_MOUSE_UP,reinterpret_cast<void*>(static_cast<size_t>(14)),schoolToggleAssist,nullptr,nullptr,nullptr);
    schoolRefreshAssists();
    GfuiButtonCreate(schoolSettingsScreen,"ZEE setup...",GFUI_FONT_SMALL_C,480,46,135,GFUI_ALIGN_HL,GFUI_MOUSE_UP,nullptr,schoolYawOpen,nullptr,nullptr,nullptr);
    GfuiButtonCreate(schoolSettingsScreen,"Apply / Return to driving",GFUI_FONT_MEDIUM_C,170,35,300,GFUI_ALIGN_HC,GFUI_MOUSE_UP,nullptr,schoolClosePanel,nullptr,nullptr,nullptr);
    GfuiAddKey(schoolSettingsScreen,GFUIK_ESCAPE,"Return to driving",nullptr,schoolClosePanel,nullptr);
    schoolPanelOpen=false;
    void *menuXMLDescHdle = GfuiMenuLoad("raceglscreen.xml");
    GfuiMenuCreateStaticControls(rmScreenHandle, menuXMLDescHdle);

    // Create Message, BigMessage and Pause labels.
    rmMsgId = GfuiMenuCreateLabelControl(rmScreenHandle, menuXMLDescHdle, "message");
    rmBigMsgId = GfuiMenuCreateLabelControl(rmScreenHandle, menuXMLDescHdle, "bigmessage");
    rmPauseId = GfuiMenuCreateLabelControl(rmScreenHandle, menuXMLDescHdle, "pause");

    // Close menu XML descriptor.
    GfParmReleaseHandle(menuXMLDescHdle);

    // Register keyboard shortcuts.
    rmAddKeys();

    // We are starting "unpaused".
    GfuiVisibilitySet(rmScreenHandle, rmPauseId, GFUI_INVISIBLE);
	rmRacePaused = false;
	rmPreRacePause = false;

	// Re-initialize the progressive time modifier,
	// in case the race was exited while it was running.
	rmProgressiveTimeModifier.reset();

	// Initialize the movie capture system.
	rmInitMovieCapture();

    return rmScreenHandle;
}

void
RmScreenShutdown()
{
    schoolLogStop();
    schoolActionsStop();
    if(schoolDrivingKeysScreen){GfuiScreenRelease(schoolDrivingKeysScreen);schoolDrivingKeysScreen=nullptr;}
    if (schoolYawScreen) { GfuiScreenRelease(schoolYawScreen); schoolYawScreen=nullptr; }
    if(schoolBindingsScreen){GfuiScreenRelease(schoolBindingsScreen);schoolBindingsScreen=nullptr;}
    if(schoolLogScreen){GfuiScreenRelease(schoolLogScreen);schoolLogScreen=nullptr;}
    if(schoolSettingsScreen) {GfuiScreenRelease(schoolSettingsScreen);schoolSettingsScreen=nullptr;}

    if (rmScreenHandle) {
		GfuiScreenRelease(rmScreenHandle);
		rmScreenHandle = 0;
    }
}


static void
rmActivateReUpdateStateHook(void * /* dummy */)
{
    rmUpdateRaceEngine(0, 0);
}

static void	*pvUpdateStateHookHandle = 0;

void *
RmInitReUpdateStateHook()
{
    if (!pvUpdateStateHookHandle)
		pvUpdateStateHookHandle = GfuiHookCreate(0, rmActivateReUpdateStateHook);

    return pvUpdateStateHookHandle;
}

void
RmShutdownReUpdateStateHook()
{
	GfuiHookRelease(pvUpdateStateHookHandle);
	pvUpdateStateHookHandle = 0;
}

static void
RmReadyToRace(void * /* dummy */)
{
   if (GfuiRemoveKey(rmScreenHandle,GFUIK_RETURN,"Ready"))
   {
   		GfLogInfo("<Enter> key for Ready' removed \n");
   }
   else
   {
      GfLogInfo("FAILED to remove <Enter> to Start key \n");
   }

   // The menu changed.
   rmbMenuChanged = true;

   rmPreRacePause = false;

   // Enable the sound
   if (LegacyMenu::self().soundEngine())
   {
      LegacyMenu::self().soundEngine()->mute(false);
   }

   LmRaceEngine().stopPreracePause();
}

static void
RmOnJoystick(int joy, int button, int value)
{
	SDL_JoystickEventState(SDL_IGNORE);
	GfuiApp().eventLoop().setJoystickButtonCB(NULL);
	RmReadyToRace(NULL);
}

void
RmAddPreRacePauseItems()
{
   if(rmScreenHandle)
   {
      rmPreRacePause = true;
      GfuiAddKey(rmScreenHandle, GFUIK_RETURN,  "Ready", 0, RmReadyToRace, NULL);
	  SDL_JoystickEventState(SDL_ENABLE);
	  GfuiApp().eventLoop().setJoystickButtonCB(RmOnJoystick);

      // The menu changed.
      rmbMenuChanged = true;

      // Disable the sound
      if (LegacyMenu::self().soundEngine())
      {
         LegacyMenu::self().soundEngine()->mute(true);
      }
   }
}

static void
RmResultShow(void * /* dummy */)
{
   LmRaceEngine().stopCooldown();
}


void
RmAddCooldownItems()
{
   if(rmScreenHandle)
   {
      GfuiAddKey(rmScreenHandle, GFUIK_RETURN,  "Results", 0, RmResultShow, NULL);

      // The menu changed.
      rmbMenuChanged = true;
   }
}

/**************************************************************************
 * Result only screen (blind mode)
 */
static float rmColors[2][4]; // Initialized at menu-load time (2 RGBA float color arrays).

static void	*rmResScreenHdle = 0;

static int	rmResTitleId;
static int	rmResSubTitleId;
static int	rmResHeaderId;
static int*	rmResRowLabelId = 0; // Initialized at menu-load time.

static float** rmResRowColor = 0; // Initialized at menu-load time.
static char** rmResRowText = 0; // Initialized at menu-load time.

static int	rmCurRowIndex;

static int rmNMaxResRows = 0; // Initialized at menu-load time.

// Flag to know if the menu state has been changed (and thus needs a redraw+redisplay).
static bool rmbResMenuChanged = false;

static void
rmResRedisplay()
{
	// Redraw the menu part of the GUI if necessary.
	if (rmbResMenuChanged)
		GfuiRedraw();

	// Really do the display work.
	if (rmbResMenuChanged)
		GfuiSwapBuffers();

	// The menu changes has now been taken into account.
	rmbResMenuChanged = false;

	// Request an redisplay in the next event loop.
	GfuiApp().eventLoop().postRedisplay();
}

static void
rmResScreenActivate(void * /* dummy */)
{
	GfLogInfo("Entering Result menu ...\n");

	// Configure the event loop.
	GfuiApp().eventLoop().setRecomputeCB(rmUpdateRaceEngine, nullptr);
	GfuiApp().eventLoop().setRedisplayCB(rmResRedisplay);

	// Resynchronize the race engine.
	LmRaceEngine().start();

	// Request a redisplay for the next event loop.
	GfuiApp().eventLoop().postRedisplay();

	// The menu changed.
	rmbResMenuChanged = true;
}

// Used only in commented-out RmResShowCont (see below) : remove ?
// static void
// rmContDisplay()
// {
//     GfuiDisplay();

//     GfuiApp().eventLoop().postRedisplay();
// }

// static void
// rmResCont(void * /* dummy */)
// {
//     rmUpdateRaceEngine();
// }

static void
rmResScreenDeactivate(void * /* dummy */)
{
}

void
RmResScreenShutdown()
{
	freez(rmResRowLabelId);
	if (rmResRowText)
	{
		for (int i = 0; i < rmNMaxResRows; i++)
			free(rmResRowText[i]);
		freez(rmResRowText);
	}
	freez(rmResRowColor);
}

void*
RmResScreenInit()
{
	if (rmResScreenHdle)
		GfuiScreenRelease(rmResScreenHdle);

	tRmInfo* reInfo = LmRaceEngine().inData();

    // Create screen, load menu XML descriptor and create static controls.
    rmResScreenHdle = GfuiScreenCreate(black, 0, rmResScreenActivate, 0, rmResScreenDeactivate, 0);
    void *hmenu = GfuiMenuLoad("raceblindscreen.xml");
    GfuiMenuCreateStaticControls(rmResScreenHdle, hmenu);

    // Create variable main title (race session) label.
    rmResTitleId = GfuiMenuCreateLabelControl(rmResScreenHdle, hmenu, "Title");

    // Create background image if any specified.
    const char* img = GfParmGetStr(reInfo->params, RM_SECT_HEADER, RM_ATTR_RUNIMG, 0);
    if (img)
		GfuiScreenAddBgImg(rmResScreenHdle, img);

    // Create variable subtitle (driver and race name, lap number) label.
    rmResSubTitleId = GfuiMenuCreateLabelControl(rmResScreenHdle, hmenu, "SubTitle");

    // Create table header label.
    rmResHeaderId = GfuiMenuCreateLabelControl(rmResScreenHdle, hmenu, "Header");

	// Get layout properties, except for nMaxResultRows (see below).
    const int yTopRow = (int)GfuiMenuGetNumProperty(hmenu, "yTopRow", 400);
    const int yRowShift = (int)GfuiMenuGetNumProperty(hmenu, "yRowShift", 20);

	// Allocate row info arrays, if not already done.
	if (!rmResRowLabelId)
	{
		// Load nMaxResultRows/colors only the first time (ignore any later change,
		// otherwize, we'd have to realloc the row info arrays).
		rmNMaxResRows = (int)GfuiMenuGetNumProperty(hmenu, "nMaxResultRows", 20);
		const GfuiColor cNormal =
			GfuiColor::build(GfuiMenuGetStrProperty(hmenu, "rowColorNormal", "0x0000FF"));
		const GfuiColor cHighlighted =
			GfuiColor::build(GfuiMenuGetStrProperty(hmenu, "rowColorHighlighted", "0x00FF00"));
		memcpy(rmColors[0], cNormal.toFloatRGBA(), sizeof(rmColors[0]));
		memcpy(rmColors[1], cHighlighted.toFloatRGBA(), sizeof(rmColors[1]));

		rmResRowLabelId = (int*)calloc(rmNMaxResRows, sizeof(int));
		rmResRowText = (char**)calloc(rmNMaxResRows, sizeof(char*));
		rmResRowColor = (float**)calloc(rmNMaxResRows, sizeof(float*));
	}

    // Create result rows (1 label for each).
    int	y = yTopRow;
    for (int i = 0; i < rmNMaxResRows; i++)
	{
		freez(rmResRowText[i]);
		rmResRowColor[i] = rmColors[0];
		rmResRowLabelId[i] =
			GfuiMenuCreateLabelControl(rmResScreenHdle, hmenu, "Row", true, // from template
									   "", GFUI_TPL_X, y, GFUI_TPL_FONTID, GFUI_TPL_WIDTH,
									   GFUI_TPL_ALIGN, GFUI_TPL_MAXLEN, rmResRowColor[i]);
		y -= yRowShift;
    }

    // Close menu XML descriptor.
    GfParmReleaseHandle(hmenu);

    // Register keyboard shortcuts
    GfuiAddKey(rmResScreenHdle, GFUIK_ESCAPE, "Stop current race",
			   NULL, rmStateStop, NULL);
    GfuiAddKey(rmResScreenHdle, 'q', GFUIM_ALT, "Quit (without saving)",
			   NULL, rmStateExit, NULL);

    // Initialize current result row.
    rmCurRowIndex = 0;

    return rmResScreenHdle;
}

void
RmResScreenSetTitles(const char *pszTitle, const char *pszSubTitle)
{
    if (!rmResScreenHdle)
		return;

	GfuiLabelSetText(rmResScreenHdle, rmResTitleId, pszTitle);
	GfuiLabelSetText(rmResScreenHdle, rmResSubTitleId, pszSubTitle);

	// The menu changed.
	rmbResMenuChanged = true;
}

void
RmResScreenSetHeader(const char *pszHeader)
{
    if (!rmResScreenHdle)
		return;

	GfuiLabelSetText(rmResScreenHdle, rmResHeaderId, pszHeader);

	// The menu changed.
	rmbResMenuChanged = true;
}

// Cleanup the given row text :
// * replace leading zeros in non-time columns.
static char*
rmCleanRowText(const char* pszText)
{
	char* pszTargetText = strdup(pszText);
	char* pszSearchText = strdup(pszText);
	char* pszToken = strtok(pszSearchText, " ");
	while (pszToken)
	{
		if (!strchr(pszToken, ':')) // Leave time fields unchanged.
		{
			unsigned nLead0s = 0;
			int minus = 0;

			if (pszToken[0] == '-' && isdigit(pszToken[nLead0s+1])) {
				minus = 1;
				nLead0s++;
			}

			while (nLead0s + 1 < strlen(pszToken)
				   && pszToken[nLead0s] == '0' && isdigit(pszToken[nLead0s+1]))
				nLead0s++;

			while (nLead0s != 0)
			{
				if (minus == 1) {
                                	pszTargetText[pszToken - pszSearchText + nLead0s - 1] = '-';
					minus = 0;
				} else
                                	pszTargetText[pszToken - pszSearchText + nLead0s - 1] = ' ';
				nLead0s--;
			}
		}
		pszToken = strtok(0, " ");
	}
	free(pszSearchText);

	return pszTargetText;
}

void
RmResScreenAddText(const char *text)
{
    if (!rmResScreenHdle)
		return;

    if (rmCurRowIndex == rmNMaxResRows)
	{
		free(rmResRowText[0]);
		for (int i = 1; i < rmNMaxResRows; i++)
		{
			rmResRowText[i - 1] = rmResRowText[i];
			GfuiLabelSetText(rmResScreenHdle, rmResRowLabelId[i - 1], rmResRowText[i]);
		}
		rmCurRowIndex--;
    }
	else
	{
		free(rmResRowText[rmCurRowIndex]);
	}
    rmResRowText[rmCurRowIndex] = rmCleanRowText(text);
    GfuiLabelSetText(rmResScreenHdle, rmResRowLabelId[rmCurRowIndex], rmResRowText[rmCurRowIndex]);
    rmCurRowIndex++;

	// The menu changed.
	rmbResMenuChanged = true;
}

void
RmResScreenSetText(const char *text, int row, int clr)
{
    if (!rmResScreenHdle)
		return;

    if (row >= 0 && row < rmNMaxResRows)
	{
		free(rmResRowText[row]);
		rmResRowText[row] = rmCleanRowText(text);
		rmResRowColor[row] = (clr >= 0 && clr < 2) ? rmColors[clr] : rmColors[0];
		GfuiLabelSetText(rmResScreenHdle, rmResRowLabelId[row], rmResRowText[row]);
		GfuiLabelSetColor(rmResScreenHdle, rmResRowLabelId[row], rmResRowColor[row]);

		// The menu changed.
		rmbResMenuChanged = true;
    }
}

int
RmResGetRows()
{
    return rmNMaxResRows;
}

void
RmResEraseScreen()
{
	if (!rmResScreenHdle)
		return;

	for (int i = 0; i < rmNMaxResRows; i++)
		RmResScreenSetText("", i, 0);

	// The menu changed.
	rmbResMenuChanged = true;
}


void
RmResScreenRemoveText(int row)
{
	if (!rmResScreenHdle)
		return;

	if (row < rmNMaxResRows)
	{
		freez(rmResRowText[row]);
		GfuiLabelSetText(rmResScreenHdle, rmResRowLabelId[row], "");

		// The menu changed.
		rmbResMenuChanged = true;
    }
}

// Never used : remove ?
//void
//RmResShowCont()
//{
//    GfuiButtonCreate(rmResScreenHdle, "Continue", GFUI_FONT_LARGE_C,
//					 320, 15, GFUI_BTNSZ, GFUI_ALIGN_HC, 0, 0, rmResCont,
//					 NULL, (tfuiCallback)NULL, (tfuiCallback)NULL);
//    GfuiAddKey(rmResScreenHdle, GFUIK_RETURN,  "Continue", 0, rmResCont, NULL);
//    GfuiAddKey(rmResScreenHdle, GFUIK_ESCAPE,  "Continue", 0, rmResCont, NULL);
//
//    GfuiApp().eventLoop().setRedisplayCB(rmContDisplay);
//
//    GfuiApp().eventLoop().postRedisplay();
//}

