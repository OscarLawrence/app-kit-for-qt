#pragma once

#include "preferences.h"

#include <QSize>

#include <functional>

class QCommandLineParser;
class QQuickWindow;

namespace nak {

struct CaptureOptions {
    QString output;
    QSize size;
    Preferences preferences;

    static void enableHeadless(int argc, char *argv[]);
    static void addOptions(QCommandLineParser &parser);
    // An empty error means success; output is empty for an interactive launch.
    [[nodiscard]] QString parse(const QCommandLineParser &parser);
};

// Wait only in the opt-in capture process. Returns an error on timeout, grab,
// encode or save failure. The parent directory must already exist.
[[nodiscard]] QString captureWindow(QQuickWindow &window, const QString &output,
                                    const std::function<bool()> &ready);

} // namespace nak
