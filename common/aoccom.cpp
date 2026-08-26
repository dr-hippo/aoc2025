#include <string>
#include "aoccom.h"

namespace aocc {
    int signum(int value) {
        return (value > 0) - (value < 0);
    }

    std::pair<long long, long long> parseRange(const std::string& s, char sep) {
        size_t sepPos = s.find(sep);

        return std::make_pair(std::stoll(s.substr(0, sepPos)), std::stoll(s.substr(sepPos+1)));
    }
}