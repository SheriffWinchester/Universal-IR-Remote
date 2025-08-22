#include "ReceiveSignalState.h"
#include "OtherState.h"
#include "Context.h"
#include <Arduino.h>

void ReceiveSignalState::handle(Context& context) {
    Serial.println("State: Receive Signal");
    // Add IR receive logic here
    // After receiving, switch to OtherState for demonstration
    context.setState(new OtherState());
}
