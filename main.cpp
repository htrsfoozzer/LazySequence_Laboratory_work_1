#include <iostream>
#include <vector>
#include "collection/list/List.h"
#include "core/MarkovMachine.h"
#include "ui/Controller.h"
#include "ui/CommandProcessor.h"

int main() {
    Controller controller;
    CommandProcessor processor;
    Command command = Command{"help", Array<std::string>()};

    controller.executeCommand(command);

    while (controller.getState() == UiState::Started) {
        try {
            command = processor.getNext();
            CommandState state = controller.executeCommand(command);
            if (state != CommandState::SUCCESS) processor.onError(state);
        } catch (Exception &e) {
            processor.onError(CommandState::EXCEPTION, std::string(e.what()));
        } catch (std::invalid_argument &e) {
            processor.onError(CommandState::EXCEPTION, std::string(e.what()));
        }
    }

    return 0;
}
