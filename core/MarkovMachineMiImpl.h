#ifndef MARKOVMACHINEMIIMPL_H
#define MARKOVMACHINEMIIMPL_H

#include "../lazy/LazySequenceMiImpl.h"
#include "MarkovExceptions.h"
#include "Rule.h"
#include "Result.h"
#include <string>
#include "../utils/exceptions/TapeLengthLimitReachedException.h"

class MarkovMachineMiImpl {
private:
    List<Rule> rules;
    ListSequence<char> initialTape;
    size_t tapeLengthLimit = 2000;
    bool isInitialized = false;

    std::shared_ptr<LazySequenceMiImpl<char>> currentTape;

    std::string sequenceToString(LazySequenceMiImpl<char> seq) {
        std::string result;
        size_t materializedCount = seq.getMaterializedCount();

        for (size_t i = 0; i < materializedCount && i < 1000; i++) {
            result += seq.get(i);
        }
        return result;
    }

    LazySequenceMiImpl<char> stringToSequence(const std::string &str) {
        ListSequence<char> initial;
        for (char c: str) {
            initial.append(c);
        }
        return LazySequenceMiImpl<char>(initial);
    }

    void initialize() {
        if (!isInitialized) {
            currentTape = std::make_shared<LazySequenceMiImpl<char>>(initialTape);
            for (auto &rule: rules) {
                currentTape = currentTape->replace(stringToSequence(rule.pattern), stringToSequence(rule.replacement));
            }
            isInitialized = true;
        }
    }

public:
    MarkovMachineMiImpl(const List<Rule> &rules) : rules(rules) {
        currentTape = std::make_shared<LazySequenceMiImpl<char>>();
    }

    MarkovMachineMiImpl() : rules(List<Rule>()) {
        currentTape = std::make_shared<LazySequenceMiImpl<char>>();
    }

    void addRule(Rule &rule) {
        rules.append(rule);
        isInitialized = false;
    }

    std::string getCurrent() {
        initialize();
        std::string resultTape;
        for (int i = 0; i < currentTape->getMaterializedCount(); i++) {
            resultTape += currentTape->get(i);
        }
        return resultTape;
    }

    List<Rule> getRules() const {
        return rules;
    }

    void setTapeLengthLimit(size_t limit) {
        tapeLengthLimit = limit;
    }

    void set(const std::string &input) {
        initialTape = ListSequence<char>();
        for (const char &c: input) {
            initialTape.append(c);
        }
        isInitialized = false;
    }

    Result execute() {
        initialize();
        try {
            std::string prev = " ";

            size_t tapeSymbolIndex = 0;
            while (prev != getCurrent()) {
                prev = getCurrent();
                if (tapeSymbolIndex > tapeLengthLimit) {
                    throw TapeLengthLimitReachedException();
                }
                Optional nextSymbol = currentTape->getOptional(tapeSymbolIndex++);
                if (!nextSymbol.hasValue()) {
                    throw FinishedException();
                }
            }
            throw FinishedException();

        } catch (const FinishedException &e) {
            std::string result = getCurrent();
            return Result::buildFinished(ListSequence({result}));
        } catch (const TapeLengthLimitReachedException &e) {
            std::string result = getCurrent();
            return Result::buildTapeLimit(ListSequence({result}));
        } catch (const Exception &e) {
            std::string result = getCurrent();
            return Result::buildInterrupted(ListSequence({result}));
        }
    }

    Result executeWithOutput() {
        initialize();
        ListSequence<std::string> output{sequenceToString(*currentTape)};

        try {
            std::string prev = " ";

            size_t tapeSymbolIndex = 0;
            while (prev != getCurrent()) {
                prev = getCurrent();
                output.append(prev);

                if (tapeSymbolIndex > tapeLengthLimit) {
                    throw TapeLengthLimitReachedException();
                }

                Optional nextSymbol = currentTape->getOptional(tapeSymbolIndex++);
                if (!nextSymbol.hasValue()) {
                    throw FinishedException();
                }
            }
            throw FinishedException();

        } catch (const FinishedException &e) {
            std::string result = getCurrent();
            return Result::buildFinished(output);
        } catch (const TapeLengthLimitReachedException &e) {
            std::string result = getCurrent();
            return Result::buildTapeLimit(output);
        } catch (const Exception &e) {
            std::string result = getCurrent();
            return Result::buildInterrupted(output);
        }
    }

    size_t getTapeLimit() const {
        return tapeLengthLimit;
    }
};

#endif