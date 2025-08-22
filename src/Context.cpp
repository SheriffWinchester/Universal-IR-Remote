#include "Context.h"

Context::Context(State* state) : currentState(state) {}

Context::~Context() {
    delete currentState;
}

void Context::setState(State* state) {
    if (currentState) {
        delete currentState;
    }
    currentState = state;
}

void Context::request() {
    if (currentState) {
        currentState->handle(*this);
    }
}
