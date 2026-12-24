#include "counter.h"

#include <limits>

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
