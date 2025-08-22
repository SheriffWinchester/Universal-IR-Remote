#ifndef CONTEXT_H
#define CONTEXT_H

#include "State.h"

class Context {
private:
    State* currentState;
public:
    Context(State* state);
    ~Context();
    void setState(State* state);
    void request();
};

#endif // CONTEXT_H
