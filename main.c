#include <stdio.h>
#include "state_machine.h"

int main() {
    initStateMachine();
    handleEvent(EVENT_TIMEOUT);
    handleEvent(EVENT_KEY_IN_RANGE);
    handleEvent(EVENT_BLE_READY);
    handleEvent(EVENT_UWB_READY);
    handleEvent(EVENT_TIMEOUT);
    handleEvent(EVENT_DRIVE_START);
    handleEvent(EVENT_DRIVE_STOP);
    handleEvent(EVENT_TIMEOUT);
    return 0;
}
