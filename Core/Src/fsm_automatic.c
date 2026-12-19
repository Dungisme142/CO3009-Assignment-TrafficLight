#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"

static void start_phase(int next) {
    phase_apply(next);
    setTimer(TIMER_TRAFFIC, 1000 * seconds[phases[phase].duration]);
}

void automatic_start(void) {
    mode = AUTOMATIC;
    start_phase(PHASE_RG);
}

void fsm_automatic_run(void) {
    if (isButtonPressed(MODE_KEY)) {
        manual_start();
    } else if (isTimerExpired(TIMER_TRAFFIC)) {
        start_phase(phase + 1);
    }
}
