#ifndef LABA4_COMMANDPARSER_H
#define LABA4_COMMANDPARSER_H

#include <iostream>
#include <sstream>
#include <chrono>
#include <thread>
#include "Command.h"
#include "CommandState.h"
#include "../collection/array/Array.h"


static Array<std::string> allowedOperations(
        {
                "help",
                "set",
                "clear",
                "execute",
                "nextStep",
                "addRule",
                "showRules",
                "currentTape",
                "tapeLimit",
                "setTapeLimit",
                "exit"
        }
);



class CommandProcessor {
private:
    std::string lastRawCommand;
    Command command;
    bool isWaitForValidCommand;

    void onParse() {
        std::getline(std::cin, lastRawCommand);
        std::stringstream stream(lastRawCommand);

        command = Command();


        std::string part;
        int index = 0;
        while (stream >> part) {
            if (index == 0) {
                if (!allowedOperations.isContains(part)) {
                    onError(CommandState::UNSUPPORTED_OPERATION, part);
                    return;
                }
                command.operation = part;
            } else {
                command.optional.append(part);
            }
            index++;
        }
        if (index == 0) {
            onError(CommandState::WRONG_SYNTAX);
            return;
        }
        isWaitForValidCommand = false;
    }

public:
    void onError(CommandState code, std::string message = "") {
        isWaitForValidCommand = true;
        std::cout << "Error during executing command: " << lastRawCommand << std::endl;
        switch (code) {
            case CommandState::UNSUPPORTED_OPERATION:
                std::cout << "\t" << "Operation '" << message << "' is not supported";
                break;
            case CommandState::EXCEPTION:
                std::cout << "\t" << "Caught exception: " << message;
                break;
            case CommandState::INVALID_OPTIONAL_PARAMETER:
                std::cout << "\t" << "Invalid parameter";
                break;
            case CommandState::WRONG_SYNTAX:
                std::cout << "\t"
                          << "Wrong syntax: command should contain at least 1 word and contain only allowed parameters";
                break;
            default:
                break;
        }
        std::cout << "\n" << "To see full documentation enter: 'help'\n";

    }

    Command getNext() {
        isWaitForValidCommand = true;
        while (isWaitForValidCommand) {
            std::cout << "> ";
            onParse();
        }
        return command;
    }
};

#endif //LABA4_COMMANDPARSER_H
