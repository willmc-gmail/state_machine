#include <stdio.h>
#include "state_machine.h"
#include "states.h"

static State currentState;

void initStateMachine() {
    currentState = STATE_POWERSAVE;
    printf("Initial State: PowerSave");
}

void handleEvent(Event e) {
    switch(currentState) {
        case STATE_POWERSAVE:
            if(e == EVENT_TIMEOUT) {
                currentState = STATE_ADV;
                printf("Transition to ADV\n");
            }
            break;
        case STATE_ADV:
            if(e == EVENT_KEY_IN_RANGE) {
                currentState = STATE_BLE_TRANSITION;
                printf("Transition to BLE_Transition\n");
                printf("www-check-www-check-www-check-Entering ADV state-www-check-www-check\n");
            }
            break;
        case STATE_BLE_TRANSITION:
            if(e == EVENT_BLE_READY) {
                currentState = STATE_BLE_RANGING;
                printf("Transition to BLE_Ranging\n");
            }
            break;
        case STATE_BLE_RANGING:
            if(e == EVENT_UWB_READY) {
                currentState = STATE_UWB_TRANSITION;
                printf("Transition to UWB_Transition\n");
            }
            break;
        case STATE_BLE_IDLE:
            if (e == EVENT_UWB_READY) {
                currentState = STATE_UWB_TRANSITION;
                printf("Transition: BLE_IDLE -> UWB_TRANSITION\n");
            } else if (e == EVENT_KEY_OUT_RANGE) {
                currentState = STATE_POWERSAVE;
                printf("Transition: BLE_IDLE -> POWERSAVE\n");
            }
            break;
        case STATE_UWB_TRANSITION:
            if(e == EVENT_TIMEOUT) {
                currentState = STATE_UWB_RANGING;
                printf("Transition to UWB_Ranging\n");
            }
            break;
        case STATE_UWB_RANGING:
            if(e == EVENT_DRIVE_START) {
                currentState = STATE_DRIVING;
                printf("Transition to Driving\n");
            }
            break;
        case STATE_DRIVING:
            if(e == EVENT_DRIVE_STOP) {
                currentState = STATE_DRIVECHECK;
                printf("Transition to DriveCheck\n");
            }
            break;
        case STATE_DRIVECHECK:
            if(e == EVENT_TIMEOUT) {
                currentState = STATE_POWERSAVE;
                printf("Transition to PowerSave\n");
            }
            break;
    }
}

void checkStateActions() {
    if(currentState == STATE_ADV) {
        getchar(); // Simulate waiting for user input
        printf("www-check-www-check-www-check-Exiting ADV state-www-check-www-check\n");
        
    }
}
