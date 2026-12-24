#include "notifications.h"

#include <QCoreApplication>

namespace nak {
namespace {

class NoNotifications final : public Notifications
{
public:
    Permission permission() const override { return Permission::Unsupported; }
    void refresh() override {}
    void requestPermission() override {}
    QString schedule(const QString &, const QString &, const QString &, const QDateTime &) override
    {
        return QCoreApplication::translate("Notifications", "Notifications are not available here.");
    }
    void cancel(const QString &) override {}
};

} // namespace

std::unique_ptr<Notifications> createNotifications()
{
    return std::make_unique<NoNotifications>();
}

} // namespace nak
