#include "ControllerMi.h"

void printHelp() {
    std::cout << "+---------------------------------------------------------------------+" << std::endl;
    std::cout << "|                           Markov Machine                            |" << std::endl;
    std::cout << "+---------------------------------------------------------------------+" << std::endl;
    std::cout << "| help: prints documentation                                          |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| set <tape>: set new tape for Markov machine                         |" << std::endl;
    std::cout << "|   usage: set <string>                                               |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| clear: reset Markov machine (clear rules and tape)                  |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| execute: run Markov machine until no rules can be applied           |" << std::endl;
    std::cout << "|   optional: -o (show step-by-step execution)                        |" << std::endl;
    std::cout << "|   usage: execute [-o]                                               |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| nextStep: execute one step of Markov machine                        |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| addRule: add new rule to Markov machine                             |" << std::endl;
    std::cout << "|   required: -p <pattern> -r <replacement>                           |" << std::endl;
    std::cout << "|   optional: -t (terminal rule)                                      |" << std::endl;
    std::cout << "|   usage: addRule -p <pattern> -r <replacement> [-t]                 |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| showRules: display all current rules                                |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| currentTape: show current state of the tape                         |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| setTapeLimit: set new limit of tape length                          |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| tapeLimit: show tape limit of current markov machine                |" << std::endl;
    std::cout << "|                                                                     |" << std::endl;
    std::cout << "| exit: quit the program                                              |" << std::endl;
    std::cout << "+---------------------------------------------------------------------+" << std::endl;
}

CommandState ControllerMi::set(Command &command) {
    try {
        std::string tape = command.optional.get(0);
        machine.set(tape);
        return CommandState::SUCCESS;
    } catch (Exception &e) {
        return CommandState::WRONG_SYNTAX;
    }
}

CommandState ControllerMi::addRule(Command &command) {
    try {
        if (command.optional.get(0) != "-p") {
            return CommandState::WRONG_SYNTAX;
        }
        if (command.optional.get(2) != "-r") {
            return CommandState::WRONG_SYNTAX;
        }

        bool isTerminal = false;
        try {
            if (command.optional.get(4) == "-t") {
                isTerminal = true;
            }
        } catch (Exception &e) {}

        //-p 445 -r 66 -t
        std::string pattern = command.optional.get(1);
        std::string replace = command.optional.get(3);
        if (pattern == "_l") pattern = "";
        if (replace == "_l") replace = "";
        Rule rule{pattern, replace, isTerminal};
        machine.addRule(rule);
        return CommandState::SUCCESS;
    } catch (Exception &e) {
        return CommandState::WRONG_SYNTAX;
    }
}
CommandState ControllerMi::showRules(Command &command) {
    auto rules = machine.getRules();
    std::cout << rules << "\n";
    return CommandState::SUCCESS;
}
CommandState ControllerMi::execute(Command &command) {
    bool isOutput = command.optional.isContains("-o");
    Result result;
    if (isOutput) {
        result = machine.executeWithOutput();
    } else {
        result = machine.execute();
    }

    for (int step = 0; step < result.data.size() - 1; step++) {
        std::cout << step << " - " << result.data[step];
    }
    std::cout << "Result: " << result.data.getLast() << std::endl;
    std::cout << "Execution details: " << result.details << std::endl;

    return CommandState::SUCCESS;
}
CommandState ControllerMi::clear(Command &command) {
    machine = MarkovMachineMiImpl();
    return CommandState::SUCCESS;
}
CommandState ControllerMi::currentTape(Command &command)  {
    std::cout << machine.getCurrent() << "\n";
    return CommandState::SUCCESS;
}

CommandState ControllerMi::setTapeLimit(Command &command) {
    size_t limit = std::stoul(command.optional.get(0));
    machine.setTapeLengthLimit(limit);
    return CommandState::SUCCESS;
}

CommandState ControllerMi::tapeLimit(Command &command) {
    std::cout << machine.getTapeLimit() << "\n";
    return CommandState::SUCCESS;
}

CommandState ControllerMi::executeCommand(Command &command) {
    if (command.operation == "help") {
        printHelp();
    } else if (command.operation == "exit") {
        state = UiState::Stopped;
    } else if (command.operation == "set") {
        return set(command);
    } else if (command.operation == "addRule") {
        return addRule(command);
    } else if (command.operation == "showRules") {
        return showRules(command);
    } else if (command.operation == "execute") {
        return execute(command);
    } else if (command.operation == "clear") {
        return clear(command);
    } else if (command.operation == "currentTape") {
        return currentTape(command);
    } else if (command.operation == "setTapeLimit") {
        return setTapeLimit(command);
    } else if (command.operation == "tapeLimit") {
        return tapeLimit(command);
    }
    return SUCCESS;
}