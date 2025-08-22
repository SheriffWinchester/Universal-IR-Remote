#ifndef RECEIVESIGNALSTATE_H
#define RECEIVESIGNALSTATE_H

#include "State.h"
#include "Context.h"

class ReceiveSignalState : public State {
public:
    void handle(Context& context) override;
};

#endif // RECEIVESIGNALSTATE_H
