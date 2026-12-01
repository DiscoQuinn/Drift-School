#pragma once
#include <algorithm>
#include <cmath>
#include <cstring>

namespace schoolDonut {
constexpr double pi = 3.141592653589793;
enum Cue : unsigned { Gear = 1, Wide = 2, Lap = 4, Lobe = 8, Eight = 16 };
constexpr double crossoverX = 985.0, centerY = 200.0, radiusFirst = 12.5;

struct Lesson {
    double time = -1, gearTime = 0, wideTime = 0, angle = 0, bearing = 0;
    double figureAngle = 0, figureBearing = 0, crossTime = -1;
    int side = 0, firstSide = 0, firstTurn = 0;
    bool figure = false, previousLobeSample = false;
    double alignedTime = 0;
    bool alignedExit = false, lostExit = false, exitFinished = false;
    unsigned pending = 0, seen = 0;
    bool orbit = false, stopped = true;
    const char* note = nullptr;

    void queue(Cue cue)
    {
        if (!(seen & cue)) pending |= cue;
        seen |= cue;
    }

    void sampleFigure(double x, double y, double speed, double slip, int gear)
    {
        const double offset = x - crossoverX;
        const bool insideCrossover = std::abs(offset) < 3 && std::abs(y - centerY) < 5;
        if (insideCrossover) crossTime = time;
        const int nextSide = offset < -1 ? -1 : offset > 1 ? 1 : side;
        const double dx = offset - nextSide * radiusFirst;
        const double dy = y - centerY;
        const double radius = std::sqrt(dx * dx + dy * dy);
        const bool onLobe = nextSide && std::abs(radius - radiusFirst) <= 4 &&
                            speed >= 2 && slip >= .16 && slip <= 1.2 && gear == 1;
        if (nextSide != side) {
            if (time - crossTime > 1 || crossTime < 0) firstSide = firstTurn = 0;
            side = nextSide;
            figureAngle = 0;
            previousLobeSample = false;
        }
        if (!onLobe) {
            previousLobeSample = false;
            if (!insideCrossover) {
                figureAngle = 0;
                if (time - crossTime > 1) firstSide = firstTurn = 0;
            }
            return;
        }
        const double nextBearing = std::atan2(dy, dx);
        if (previousLobeSample)
            figureAngle += std::remainder(nextBearing - figureBearing, 2 * pi);
        figureBearing = nextBearing;
        previousLobeSample = true;
        // The crossover corridor is shared. Allow for its width at each end.
        if (std::abs(figureAngle) < 5.25 || !insideCrossover) return;
        const int turn = figureAngle < 0 ? -1 : 1;
        if (firstSide == -side && firstTurn == -turn) {
            pending &= ~Lobe;
            queue(Eight);
        } else {
            firstSide = side;
            firstTurn = turn;
            queue(Lobe);
        }
    }

    void sample(double now, const tCarElt& car)
    {
        const double vx = car._speed_x, vy = car._speed_y;
        const double speed = std::sqrt(vx * vx + vy * vy);
        const double slip = std::abs(std::atan2(car._speed_y, car._speed_x));
        // The center cone and 25 m diameter match scripts/create_skidpad.py.
        const double x = car._pos_X - 800, y = car._pos_Y - 200;
        const double radius = std::sqrt(x * x + y * y);
        if (!std::isfinite(now) || !std::isfinite(radius) || !std::isfinite(speed)) return;
        if (now < time) *this = Lesson{};
        const double dt = time < 0 ? 0 : std::min(now - time, .1);
        time = now;
        stopped = speed < .7;
        if (!stopped) note = nullptr;

        // A lap queues the cue. Keep observing the exit until the driver reviews it.
        if ((pending & Lap) && !exitFinished) {
            if (stopped) {
                exitFinished = true;
                orbit = false;
                angle = 0;
            }
            constexpr double alignedSlip = .12; // About seven degrees.
            if (speed >= 2.0 && slip <= alignedSlip) {
                alignedTime += dt;
                if (alignedTime >= .35) alignedExit = true;
            } else {
                alignedTime = 0;
            }
            if (!alignedExit && speed >= 2.0 && slip > 1.2) lostExit = true;
            return;
        }

        if (stopped) {
            previousLobeSample = false;
            firstSide = firstTurn = side = 0;
            figureAngle = 0;
            crossTime = -1;
        }
        const double worldX = car._pos_X, worldY = car._pos_Y;
        if (std::abs(worldX - crossoverX) <= 32 && std::abs(worldY - centerY) <= 20) {
            if (!figure) {
                pending = seen = 0;
                angle = gearTime = wideTime = 0;
                orbit = false;
            }
            figure = true;
            sampleFigure(worldX, worldY, speed, slip, car._gear);
            return;
        }
        if (figure && radius > 22) {
            previousLobeSample = false;
            figureAngle = 0;
            return;
        }
        if (figure) {
            pending = seen = 0;
            firstSide = firstTurn = side = 0;
            crossTime = -1;
            figure = false;
        }

        const bool sliding = radius >= 5 && radius <= 22 && speed >= 2 &&
                             slip >= .16 && slip <= 1.2;
        gearTime = sliding && car._gear != 1 ? gearTime + dt : 0;
        if (gearTime >= .6) queue(Gear);
        if (!sliding || car._gear != 1) {
            orbit = false;
            angle = wideTime = 0;
            return;
        }
        wideTime = radius > 16.5 ? wideTime + dt : 0;
        if (wideTime >= .8) queue(Wide);

        const double next = std::atan2(y, x);
        const bool onRing = std::abs(radius - 12.5) <= 4;
        if (onRing && orbit) angle += std::remainder(next - bearing, 2 * pi);
        if (!onRing) angle = 0;
        if (std::abs(angle) >= 2 * pi) {
            if (exitFinished) {
                alignedTime = 0;
                alignedExit = lostExit = exitFinished = false;
            }
            queue(Lap);
            orbit = false;
            angle = 0;
            return;
        }
        orbit = onRing;
        bearing = next;
    }

    void review()
    {
        if (!stopped || !pending) return;
        const unsigned cue = pending & Eight ? Eight : pending & Lobe ? Lobe :
                             pending & Lap ? Lap : pending & Gear ? Gear : Wide;
        if (cue == Eight) note = "You linked both loops through the crossover in opposite directions.";
        if (cue == Lobe) note = "One loop completed. Link the other side through the crossover.";
        if (cue == Gear) note = "Stay in first gear for the inner circle.";
        if (cue == Wide) note = "Aim to hold your distance from the center cone.";
        if (cue == Lap) {
            if (lostExit) note = "Full circle. The car rotated past control on the exit.";
            else if (alignedExit) note = "Full circle. You straightened the car while still rolling.";
            else note = "Full circle. I couldn't confirm a rolling exit on this run.";
            alignedTime = 0;
            alignedExit = lostExit = exitFinished = false;
            orbit = false;
            angle = wideTime = gearTime = 0;
        }
        pending = seen = 0;
    }
};

static Lesson lesson;
static bool enabled = false, available = false;
static int toggleButton = -1;
static int button = -1, label = -1;
static const char* shownNote = nullptr;
static bool shownCue = false;

static void review(void*) { if (available && enabled) lesson.review(); }

static void toggle(void*)
{
    if (!available) return;
    enabled = !enabled;
    lesson = Lesson{};
}

static void sample(double time, const tCarElt& car)
{
    if (enabled) lesson.sample(time, car);
}

static void refresh(void* screen)
{
    static const char* on = "Coaching on (Ctrl+J)";
    static const char* off = "Coaching off (Ctrl+J)";
    GfuiButtonSetText(screen, toggleButton, enabled ? on : off);
    GfuiVisibilitySet(screen, toggleButton, available ? GFUI_VISIBLE : GFUI_INVISIBLE);
    const bool cue = available && enabled && lesson.pending != 0;
    if (cue != shownCue) {
        shownCue = cue;
        GfuiVisibilitySet(screen, button, cue ? GFUI_VISIBLE : GFUI_INVISIBLE);
    }
    if (shownNote != lesson.note) {
        shownNote = lesson.note;
        if (shownNote) GfuiLabelSetText(screen, label, shownNote);
        GfuiVisibilitySet(screen, label, shownNote ? GFUI_VISIBLE : GFUI_INVISIBLE);
    }
}

static void init(void* screen)
{
    lesson = Lesson{};
    available = false;
    enabled = false;
    toggleButton = GfuiButtonCreate(screen, "Coaching off (Ctrl+J)", GFUI_FONT_SMALL_C,
                                    535, 390, 165, GFUI_ALIGN_HC, GFUI_MOUSE_UP,
                                    nullptr, toggle, nullptr, nullptr, nullptr);
    GfuiVisibilitySet(screen, toggleButton, GFUI_INVISIBLE);
    shownCue = false;
    shownNote = nullptr;
    button = GfuiButtonCreate(screen, "Coach (Ctrl+K)", GFUI_FONT_SMALL_C, 535, 365, 120,
                              GFUI_ALIGN_HC, GFUI_MOUSE_UP, nullptr, review,
                              nullptr, nullptr, nullptr);
    label = GfuiLabelCreate(screen, "", GFUI_FONT_SMALL_C, 15, 341, 590, GFUI_ALIGN_HL, 100);
    GfuiVisibilitySet(screen, button, GFUI_INVISIBLE);
    GfuiVisibilitySet(screen, label, GFUI_INVISIBLE);
}
}
