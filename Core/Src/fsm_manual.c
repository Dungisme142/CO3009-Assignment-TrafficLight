#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"

void manual_start(void) {
    mode = MANUAL;
    phase_apply(PHASE_RG); // Manual starts with road 1 red and road 2 green.
    setTimer(TIMER_TRAFFIC, 0);
}

void fsm_manual_run(void) {
    if (isButtonPressed(MODE_KEY)) {
        tuning_start();
    } else if (isButtonPressed(NEXT_KEY) || isButtonPressed(UP_KEY) || isButtonPressed(DOWN_KEY)) {
        phase_apply(phase + 1);
    }
}
