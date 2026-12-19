#include "software_timer.h"

static int timer_cycle_ms = 10; // Default TIM2 tick = 10 ms
static int timer_counter[MAX_TIMER];
static int timer_flag[MAX_TIMER];

void setTimerCycle(int cycle_ms) {
    if (cycle_ms > 0) {
        timer_cycle_ms = cycle_ms;
    }
}

void setTimer(int index, int duration_ms) {
    if (index < 0 || index >= MAX_TIMER) {
        return;
    }
    int ticks = duration_ms / timer_cycle_ms;
    if (duration_ms > 0 && ticks == 0) {
        ticks = 1;
    }
    timer_counter[index] = ticks;
    timer_flag[index] = 0;
}

int isTimerExpired(int index) {
    if (index < 0 || index >= MAX_TIMER) {
        return 0;
    }
    return timer_flag[index];
}

int getTimerRemainingSec(int index) {
    if (index < 0 || index >= MAX_TIMER || timer_counter[index] <= 0) {
        return 0;
    }
    int remaining_ms = timer_counter[index] * timer_cycle_ms;
    return (remaining_ms + 999) / 1000;
}

void timer_run(void) {
    for (int i = 0; i < MAX_TIMER; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
