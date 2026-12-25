#include "system_ui.h"

#import <UIKit/UIKit.h>

namespace nak {

double systemTextScale()
{
    // How far Dynamic Type scales the 17-point body size.
    return [UIFontMetrics.defaultMetrics scaledValueForValue:17.0] / 17.0;
}

void setSystemBarsForBackground(bool) {}

} // namespace nak
