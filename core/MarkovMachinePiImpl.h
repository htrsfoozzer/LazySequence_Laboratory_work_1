#ifndef MARKOVMACHINE_H
#define MARKOVMACHINE_H

#include "../lazy/LazySequencePiImpl.h"
#include "MarkovExceptions.h"
#include "Rule.h"
#include <string>
#include <stdexcept>
#include <iostream>

class MarkovMachinePiImpl {
private:
    List<Rule> rules;
    std::string currentTape;
    bool interrupted = false;
    int n = 0;

    std::string iterationFunction(Sequence<std::string>* seq) {
        if (interrupted) {
            throw FinishedException();
        }

        if (seq->size() > 0) {
            currentTape = seq->getLast();
        }

        bool isAnyRuleApplied = false;
        for (int i = 0; i < rules.size(); i++) {
            auto rule = rules.get(i);
            size_t pos = currentTape.find(rule.pattern);

            if (pos != std::string::npos) {
                isAnyRuleApplied = true;
                currentTape.replace(pos, rule.pattern.length(), rule.replacement);
                if (rule.terminal) {
                    interrupted = true;
                }
                break;
            }
        }

        if (!isAnyRuleApplied) {
            interrupted = true;
        }

        return currentTape;
    }

public:
    MarkovMachinePiImpl(const List<Rule> &rules) : rules(rules) {}

    MarkovMachinePiImpl(): rules(List<Rule>()) {}

    void addRule(Rule &rule) {
        rules.append(rule);
    }

    std::string getCurrent() const {
        return currentTape;
    }

    List<Rule> getRules() const {
        return rules;
    }

    void set(const std::string &input) {
        currentTape = input;
        interrupted = false;
    }

    std::string execute() {
        auto initial = ListSequence<std::string>({currentTape});
        auto lazySequence = LazySequencePiImpl<std::string>(
                [this](Sequence<std::string>* seq) -> std::string {
                    return this->iterationFunction(seq);
                },
                &initial
        );

        try {
            while (true) {
                std::string result = lazySequence.get(n);
                n++;
                if (n > 500) throw IterationsLimitException();
            }
        } catch (Exception& e) {
            std::cout << e.what() << std::endl;
        }
        return currentTape;
    }

    std::string executeWithOutput() {
        auto initial = ListSequence<std::string>({currentTape});
        auto lazySequence = LazySequencePiImpl<std::string>(
                [this](Sequence<std::string>* seq) {
                    return this->iterationFunction(seq);
                },
                &initial
        );
        try {
            while (true) {
                std::string result = lazySequence.get(n);
                n++;
                std::cout << n << " - " << result << std::endl;
                if (n > 500) throw IterationsLimitException();
            }
        } catch (FinishedException &e) {
            std::cout << e.what() << std::endl;
            std::cout << "Result: " << currentTape << std::endl;
        } catch (IterationsLimitException &e) {
            std::cout << e.what() << std::endl;
            std::cout << "Result: " << currentTape << std::endl;
        } catch (Exception& e) {
            std::cout << e.what() << std::endl;
        }
        interrupted = true;
        n = 0;
        return currentTape;
    }

    void nextStep() {
        auto initial = new ListSequence<std::string>({currentTape});
        try {
            currentTape = iterationFunction(initial);
            n++;
            std::cout << n << " - " << currentTape << std::endl;
            if (n > 500) throw IterationsLimitException();
        } catch (Exception &e) {
            interrupted = true;
            n = 0;
            std::cout << e.what() << std::endl;
        }

    }
};

#endif //MARKOVMACHINE_H