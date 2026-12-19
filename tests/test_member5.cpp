#include "ranking_engine.h"
#include "advanced_sorts.h"
#include <cassert>
#include <cstring>
#include <sstream>
#include <iostream>

int main() {
    SortMetrics m;
    assert(!m.comparisons && !m.swaps);
}
