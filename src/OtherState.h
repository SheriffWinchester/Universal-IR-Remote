#ifndef OTHERSTATE_H
#define OTHERSTATE_H

#include "State.h"
#include "Context.h"

class OtherState : public State {
public:
    void handle(Context& context) override;
};

#endif // OTHERSTATE_H
