#ifndef MARKOVMACHINEMIIMPL_H
#define MARKOVMACHINEMIIMPL_H

#include "../lazy/LazySequenceMiImpl.h"
#include "MarkovExceptions.h"
#include "Rule.h"
#include <string>
#include <stdexcept>
#include <iostream>

class MarkovMachineMiImpl {
private:
    List<Rule> rules;
    LazySequenceMiImpl<char> *currentTape;

    std::string sequenceToString(LazySequenceMiImpl<char> seq) {
        std::string result;
        size_t materializedCount = seq.getMaterializedCount();

        for (size_t i = 0; i < materializedCount && i < 1000; i++) {
            result += seq.get(i);
        }
        return result;
    }

    LazySequenceMiImpl<char> stringToSequence(const std::string& str) {
        ListSequence<char> initial;
        for (char c : str) {
            initial.append(c);
        }
        return LazySequenceMiImpl<char>(initial);
    }

public:
    MarkovMachineMiImpl(const List<Rule> &rules) : rules(rules) {
        currentTape = new LazySequenceMiImpl<char>();
    }

    MarkovMachineMiImpl() : rules(List<Rule>()) {
        currentTape = new LazySequenceMiImpl<char>();
    }

    void addRule(Rule &rule) {
        rules.append(rule);
    }

    std::string getCurrent() {
        char item;
        int i = -1;
        while (item != '^') {
            i++;
            item = currentTape->get(i);
        }
        return sequenceToString(currentTape->getSubsequence(0, i - 1));
    }

    List<Rule> getRules() const {
        return rules;
    }

    void set(const std::string &input) {
        delete currentTape;
        currentTape = new LazySequenceMiImpl<char>();
        for (const char &symbol : input) {
            currentTape->append(symbol);
        }
    }

    std::string execute() {
        for (auto &rule : rules) {
            currentTape->replace(stringToSequence(rule.pattern), stringToSequence(rule.replacement));
        }
        int i = 0;
        try {
            while (i < 20) {
                currentTape->get(i);
                i++;
                std::string result = getCurrent();
                std::cout << result << std::endl;
            }
            throw FinishedException();
        } catch (const IndexOutOfRangeException& e) {
            currentTape->append('^');
            std::string result = getCurrent();
            std::cout << "Result: " << result << std::endl;
        } catch (const FinishedException& e) {
            std::string result = getCurrent();
            std::cout << "Result: " << result << std::endl;
        }
        return getCurrent();
    }

    std::string executeWithOutput() {
        std::cout << "executeWithOutput is not implemented. Running without option -o execute..." << std::endl;
        return execute();
    }
};

#endif