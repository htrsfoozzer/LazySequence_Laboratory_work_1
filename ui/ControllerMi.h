#ifndef LABA4_CONTROLLER_H
#define LABA4_CONTROLLER_H

#include "iostream"
#include "UiState.h"
#include "Command.h"
#include "CommandState.h"
#include "../core/MarkovMachineMiImpl.h"


class ControllerMi {
private:
    MarkovMachineMiImpl machine = MarkovMachineMiImpl();
    UiState state = UiState::Started;

public:
    UiState getState() {
        return state;
    }

    CommandState executeCommand(Command&);

private:
    CommandState set(Command&);

    CommandState execute(Command&);

    CommandState clear(Command&);

    CommandState addRule(Command&);

    CommandState showRules(Command&);

    CommandState currentTape(Command&);

    CommandState setTapeLimit(Command &command);

    CommandState tapeLimit(Command &command);
};

#endif //LABA4_CONTROLLER_H
