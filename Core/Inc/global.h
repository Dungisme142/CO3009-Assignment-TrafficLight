#pragma once
#include "traffic_light.h"

enum Mode  { AUTOMATIC, MANUAL, TUNING };
enum Field { RED_TIME, GREEN_TIME, AMBER_TIME, FIELD_COUNT };
enum Phase { PHASE_RG, PHASE_RY, PHASE_GR, PHASE_YR, PHASE_COUNT };

typedef struct {
    enum Color road1;
    enum Color road2;
    enum Field duration;
    const char *name;
} PhaseConfig;

extern enum Mode mode;
extern enum Field field;
extern int phase;
extern int seconds[FIELD_COUNT];
extern int draft[FIELD_COUNT];
extern int invalid_time;
extern const PhaseConfig phases[PHASE_COUNT];

void phase_apply(int next);
