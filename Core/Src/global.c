#include "global.h"

enum Mode mode = AUTOMATIC;
enum Field field = RED_TIME;
int phase = PHASE_RG;
int seconds[FIELD_COUNT] = { 5, 3, 2 };
int draft[FIELD_COUNT];
int invalid_time = 0;

const PhaseConfig phases[PHASE_COUNT] = {
    [PHASE_RG] = { RED,   GREEN, GREEN_TIME, "R/G" },
    [PHASE_RY] = { RED,   AMBER, AMBER_TIME, "R/Y" },
    [PHASE_GR] = { GREEN, RED,   GREEN_TIME, "G/R" },
    [PHASE_YR] = { AMBER, RED,   AMBER_TIME, "Y/R" },
};

void phase_apply(int next) {
    phase = ((next % PHASE_COUNT) + PHASE_COUNT) % PHASE_COUNT;
    traffic_pair(phases[phase].road1, phases[phase].road2);
}
