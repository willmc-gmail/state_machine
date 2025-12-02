#include <stdio.h>
#include "states.h"

void onEnterPowerSave() {
    printf("Entering PowerSave state\n");
}
void onEnterADV() {
    printf("Entering ADV state\n");
}
void onEnterBLETransition() {
    printf("Entering BLE Transition state\n");
}
void onEnterBLERanging() {
    printf("Entering BLE Ranging state\n");
}
void onEnterUWBTransition() {
    printf("Entering UWB Transition state\n");
}
void onEnterUWBRanging() {
    printf("Entering UWB Ranging state\n");
}
void onEnterDriving() {
    printf("Entering Driving state\n");
}
void onEnterDriveCheck() {
    printf("Entering DriveCheck state\n");
}