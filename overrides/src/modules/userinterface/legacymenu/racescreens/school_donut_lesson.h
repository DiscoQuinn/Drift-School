#pragma once
#include <algorithm>
#include <cmath>
#include <cstring>
#include "school_coach_progress.h"

namespace schoolDonut {
constexpr double pi = 3.141592653589793;
enum Cue : unsigned { Gear = 1, Wide = 2, Lap = 4, Lobe = 8, Eight = 16 };
constexpr double crossoverX = 985.0, centerY = 200.0, radiusFirst = 12.5;

struct Lesson {
    double time = -1, gearTime = 0, wideTime = 0, angle = 0, bearing = 0;
    double figureAngle = 0, figureBearing = 0, crossTime = -1;
    int side = 0, firstSide = 0, firstTurn = 0;
    bool figure = false, previousLobeSample = false;
    Run recording;
    bool running = false, spun = false, droveTooHard = false, liftedHard = false;
    double powerSurgeAt = -10, liftAt = -10;
    bool earlyFlip = false, lateFlip = false, movedThroughGate = false;
    int ring = 1, startGear = 0, slipSide = 0;
    double elapsedSlide = 0, outside = 0, yawChange = 0, lastYaw = 0;
    double entryRear = 0, previousGas = 0, gateTime = -1, gateSpeed = 0, flipDelay = 0;
    double sampledTransitionSpeed = 0;
    std::array<std::string, 9> report;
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

    void finish()
    {
        if (!running) return;
        running = false;
        if (elapsedSlide < .45) return;
        const bool complete = figure ? (pending & Eight) != 0 : (pending & Lap) != 0;
        const double driftWide = outside / elapsedSlide;
        const bool correctGear = startGear == (figure ? 1 : ring) && !(pending & Gear);
        const bool clean = complete && correctGear && !spun && !lostExit &&
                           driftWide < .2 && (!figure || (movedThroughGate && !earlyFlip && !lateFlip));
        int score = complete ? 60 : std::min(45, int(elapsedSlide * 8));
        score += correctGear ? 12 : 0;
        score += int(18 * (1 - std::min(1.0, driftWide)));
        if (spun || lostExit) score -= 20;
        if (figure && movedThroughGate && !earlyFlip && !lateFlip) score += 10;
        if (!figure && stopped && !spun && !lostExit) score += 10;

        const auto saved = retain(figure ? "figure-eight-1" : "donut-"+std::to_string(ring),
                                  score, clean, recording);
        report[0] = correctGear ? "Setup: Good gear choice for that ring." :
            "Setup: Use gear " + std::to_string(figure ? 1 : ring) + " for that ring before you start.";
        report[1] = entryRear > 2 ? "Initiation: The rear tires sped up and broke loose." :
                    entryRear < -2 ? "Initiation: The rear tires slowed as the car started to come around." :
                    "Initiation: The rear stepped out with wheel speed close to road speed.";
        report[2] = "Catch the front wheels early and point them where you want to go next.";
        report[3] = spun || lostExit ? "Control: You spun out." : driftWide > .2 ?
            "Control: You drifted off the painted radius." :
            complete ? "Control: Nice work holding the slide around the ring." :
            "Control: You got it sliding. Try holding the same arc a bit longer.";
        report[4] = spun || lostExit ?
            (droveTooHard ? "Rear wheel speed jumped first. Try a smaller squeeze on the gas." :
             liftedHard ? "The gas dropped fast before the spin. Try easing out of it." :
             "The cause wasn't clear. Try catching the steering earlier and keeping the gas steadier.") :
            (yawChange / elapsedSlide > 3 ? "The body kept swinging. Try smaller steering and gas corrections." :
             driftWide > .2 ? "Look a quarter-circle ahead and make small corrections to hold the line." :
             "Keep enough gas to spin the rears and still push the car around.");
        if (!figure) {
            report[5] = spun || lostExit ? "Exit: Settle the car before you try to drive away." :
                        alignedExit ? "Exit: Good rolling exit. You let the angle come out before stopping." :
                        "Exit: A deliberate stop is a good way to finish this drill.";
        } else {
            report[5] = complete ? "Exit / Transition: You linked both loops. Nice work." :
                        "Exit / Transition: Keep the first slide going to the crossover.";
            report[6] = earlyFlip ? "You changed sides early. Hold the first slide to the line." :
                        lateFlip ? "You changed sides late. Start the switch closer to the line." :
                        movedThroughGate ? "Good timing. You switched sides near the line." :
                        "Once it flips, catch the new slide and get back on the gas.";
            if (movedThroughGate && gateSpeed > 0 && sampledTransitionSpeed < gateSpeed * .7)
                report[7] = "You gave up speed in the switch. Try a shorter lift, then get back on drive.";
            else if (movedThroughGate && flipDelay > 0)
                report[7] = "Crossover to opposite slide: " +
                    std::to_string(int(flipDelay * 1000)) + " ms. Catch it, then settle onto the new ring.";
        }
        report[8] = saved.passed ? "Passed: Your successful replay is saved." :
                    clean ? "Good run. Repeat it to show you can do it consistently." :
                    saved.kept ? "Replay kept with your best attempts." : "";
        if (!pending) pending = Wide; // A partial attempt can still earn feedback.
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
        if (stopped && running) {
            recording.sample(now, car);
            if (pending & Lap) exitFinished = true;
            finish();
            return;
        }
        const double worldX = car._pos_X, worldY = car._pos_Y;
        const bool inFigure = std::abs(worldX-crossoverX) <= 32 && std::abs(worldY-centerY) <= 20;
        const bool inDonut = radius >= 3 && radius <= 62;
        const double signedSlip = std::atan2(vy, vx);
        const bool activeSlide = speed >= 2 && slip >= .16 && slip < 1.2;
        const double rear = (car._wheelSpinVel(REAR_RGT)*car._wheelRadius(REAR_RGT) +
                            car._wheelSpinVel(REAR_LFT)*car._wheelRadius(REAR_LFT)) * .5 - vx;
        if (!running) {
            if (!activeSlide || (!inFigure && !inDonut) || stopped) return;
            // Preserve the displayed report until motion starts a new attempt.
            const int selectedRing = radius < 18.75 ? 1 : radius < 37.5 ? 2 : 3;
            *this = Lesson{};
            time = now;
            stopped = false;
            running = true;
            figure = inFigure;
            ring = selectedRing;
            startGear = car._gear;
            entryRear = rear;
            lastYaw = car._yaw_rate;
            previousGas = car._accelCmd;
            recording.reset(now);
        }
        recording.sample(now, car);
        if (activeSlide) {
            elapsedSlide += dt;
            const double measuredRadius = figure ?
                std::sqrt(std::pow(worldX-(crossoverX+(worldX<crossoverX?-radiusFirst:radiusFirst)),2)
                          + std::pow(worldY-centerY,2)) : radius;
            const double target = figure ? radiusFirst : 12.5 * (ring == 3 ? 4 : ring);
            if (std::abs(measuredRadius-target) > target * .28) outside += dt;
            const int sideNow = signedSlip > 0 ? 1 : -1;
            if (figure) {
                if (!movedThroughGate && gateTime < 0 && std::abs(worldX-crossoverX) < 2 &&
                    std::abs(worldY-centerY) < 5 && elapsedSlide > .8) {
                    gateTime = now;
                    gateSpeed = speed;
                }
                if (!movedThroughGate && slipSide && sideNow != slipSide && elapsedSlide > .8) {
                    movedThroughGate = true;
                    earlyFlip = gateTime < 0 && std::abs(worldX-crossoverX) > 2;
                    flipDelay = gateTime >= 0 ? now-gateTime : 0;
                    lateFlip = flipDelay > 1 || (gateTime >= 0 && std::abs(worldX-crossoverX) > 6);
                    sampledTransitionSpeed = speed;
                }
                if (car._gear != 1 && dt > 0) queue(Gear);
            }
            slipSide = sideNow;
            yawChange += std::abs(car._yaw_rate-lastYaw);
        }
        if (elapsedSlide > .3 && speed > 2.5 && slip > 1.35 && std::abs(car._yaw_rate) > .5) {
            if (!spun) {
                droveTooHard = now-powerSurgeAt < .5;
                liftedHard = now-liftAt < .5;
            }
            spun = true;
            queue(Wide);
        }
        if (!spun && rear > 4 && car._accelCmd > .65) powerSurgeAt = now;
        if (!spun && previousGas - car._accelCmd > .22) liftAt = now;
        lastYaw = car._yaw_rate;
        previousGas = car._accelCmd;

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
        if (figure && inFigure) {
            sampleFigure(worldX, worldY, speed, slip, car._gear);
            return;
        }
        if (figure) {
            previousLobeSample = false;
            figureAngle = 0;
            return;
        }

        const double targetRadius = 12.5 * (ring == 3 ? 4 : ring);
        const bool sliding = radius >= targetRadius*.5 && radius <= targetRadius*1.45 && speed >= 2 &&
                             slip >= .16 && slip <= 1.2;
        gearTime = sliding && car._gear != ring ? gearTime + dt : 0;
        if (gearTime >= .6) queue(Gear);
        if (!sliding || car._gear != ring) {
            orbit = false;
            angle = wideTime = 0;
            return;
        }
        wideTime = radius > targetRadius * 1.28 ? wideTime + dt : 0;
        if (wideTime >= .8) queue(Wide);

        const double next = std::atan2(y, x);
        const bool onRing = std::abs(radius - targetRadius) <= targetRadius * .32;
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
        note = "review";
        pending = seen = 0;
    }
};

static Lesson lesson;
static bool enabled = false, available = false;
static int toggleButton = -1;
static int button = -1;
static std::array<int, 9> labels;
static const char* shownNote = nullptr;
static bool shownCue = false;

static void review(void*) { if (available) lesson.review(); }

static void toggle(void*)
{
    if (!available) return;
    if (enabled) lesson.finish();
    enabled = !enabled;
    if (enabled) lesson = Lesson{};
}

static void sample(double time, const tCarElt& car)
{
    if (enabled) lesson.sample(time, car);
    else lesson.stopped = car._speed_x*car._speed_x + car._speed_y*car._speed_y < .49;
}

static void refresh(void* screen)
{
    static const char* on = "Stop Record / Coach";
    static const char* off = "Start Record / Coach";
    GfuiButtonSetText(screen, toggleButton, enabled ? on : off);
    GfuiVisibilitySet(screen, toggleButton, available ? GFUI_VISIBLE : GFUI_INVISIBLE);
    const bool cue = available && lesson.pending != 0;
    if (cue != shownCue) {
        shownCue = cue;
        GfuiVisibilitySet(screen, button, cue ? GFUI_VISIBLE : GFUI_INVISIBLE);
    }
    if (shownNote != lesson.note) {
        shownNote = lesson.note;
        for (unsigned i=0; i<labels.size(); ++i) {
            const bool visible = shownNote && !lesson.report[i].empty();
            if (visible) GfuiLabelSetText(screen, labels[i], lesson.report[i].c_str());
            GfuiVisibilitySet(screen, labels[i], visible ? GFUI_VISIBLE : GFUI_INVISIBLE);
        }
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
    for (unsigned i=0; i<labels.size(); ++i) {
        labels[i] = GfuiLabelCreate(screen, "", GFUI_FONT_SMALL_C, 15, 345-17*i, 605, GFUI_ALIGN_HL, 128);
        GfuiVisibilitySet(screen, labels[i], GFUI_INVISIBLE);
    }
    GfuiVisibilitySet(screen, button, GFUI_INVISIBLE);
}
}
