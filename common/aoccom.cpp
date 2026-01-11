#include "aoccom.h"

namespace aocc {
    int signum(int value) {
        return (value > 0) - (value < 0);
    }
}