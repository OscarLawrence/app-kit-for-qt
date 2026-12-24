#include "Backend.h"

bool Backend::active() const
{
    return active_;
}

void Backend::toggle()
{
    active_ = !active_;
    emit activeChanged();
}
