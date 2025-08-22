#include "OtherState.h"
#include "ReceiveSignalState.h"
#include "Context.h"
#include <Arduino.h>

void OtherState::handle(Context& context) {
    Serial.println("State: Others");
    // Add other logic here
    // Switch back to ReceiveSignalState for demonstration
    context.setState(new ReceiveSignalState());
}
