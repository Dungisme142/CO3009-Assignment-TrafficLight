#pragma once

enum TimerId {
    TIMER_TRAFFIC = 0,
    MAX_TIMER = 10
};

void setTimerCycle(int cycle_ms);
void setTimer(int index, int duration_ms);
int isTimerExpired(int index);
int getTimerRemainingSec(int index);
void timer_run(void);
