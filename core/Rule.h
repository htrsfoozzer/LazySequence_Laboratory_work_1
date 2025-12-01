#ifndef LABA3_1_RULE_H
#define LABA3_1_RULE_H

#include <iostream>

struct Rule {
    std::string pattern;
    std::string replacement;
    bool terminal;
};

inline std::ostream& operator<<(std::ostream &os, const Rule &rule) {
    std::string pat = rule.pattern;
    std::string rep = rule.replacement;
    if (rule.pattern == "") pat = "^";
    if (rule.replacement == "") rep = "^";
    os << pat << " -> " << rep;
    if (rule.terminal) {
        os << " .";
    }
    return os;
}

#endif //LABA3_1_RULE_H
