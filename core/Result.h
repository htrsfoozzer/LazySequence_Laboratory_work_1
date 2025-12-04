#ifndef LABA3_1_RESULT_H
#define LABA3_1_RESULT_H

#include <string>

struct Result {
    ListSequence<std::string> data;

    std::string details;

    static Result buildFinished(const ListSequence<std::string>& result, const std::string& details = "Execution completed successfully!") {
        return { result, details};
    }

    static Result buildInterrupted(const ListSequence<std::string>& result, const std::string& details = "Interrupted due to unexpected reason!") {
        return { result, details};
    }

    static Result buildTapeLimit(const ListSequence<std::string>& result) {
        return { result, "Tape length limit reached!"};
    }
};

#endif //LABA3_1_RESULT_H
