#include "counter.h"

#include <limits>

Counter::Counter(int initialCount) : count_(qMax(0, initialCount))
{
}

int Counter::count() const
{
    return count_;
}

void Counter::increment()
{
    if (count_ == std::numeric_limits<int>::max())
        return;

    ++count_;
    emit countChanged();
}
