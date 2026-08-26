#ifndef AOC_2025_COM_H
#define AOC_2025_COM_H

namespace aocc {
    int signum(int value);

    std::pair<long long, long long> parseRange(const std::string& s, char sep = '-');
}

#endif