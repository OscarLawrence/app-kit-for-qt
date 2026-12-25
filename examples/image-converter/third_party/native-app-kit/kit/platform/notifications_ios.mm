#include "notifications.h"

#include <QCoreApplication>
#include <QGuiApplication>
#include <QPointer>

#import <UserNotifications/UserNotifications.h>

// Shows a reminder that fires while the app is in the foreground.
@interface NakNotificationDelegate : NSObject <UNUserNotificationCenterDelegate>
@end

@implementation NakNotificationDelegate
- (void)userNotificationCenter:(UNUserNotificationCenter *)center
       willPresentNotification:(UNNotification *)notification
         withCompletionHandler:(void (^)(UNNotificationPresentationOptions))completionHandler
{
    Q_UNUSED(center);
    Q_UNUSED(notification);
    completionHandler(UNNotificationPresentationOptionBanner | UNNotificationPresentationOptionList);
}
@end

namespace nak {
namespace {

class IosNotifications final : public Notifications
{
public:
    IosNotifications()
    {
        static NakNotificationDelegate *delegate = [[NakNotificationDelegate alloc] init];
        UNUserNotificationCenter.currentNotificationCenter.delegate = delegate;
        connect(qGuiApp, &QGuiApplication::applicationStateChanged, this,
                [this](Qt::ApplicationState state) {
                    if (state == Qt::ApplicationActive)
                        refresh();
                });
        refresh();
    }

    Permission permission() const override { return permission_; }

    void refresh() override
    {
        QPointer<IosNotifications> self(this);
        [UNUserNotificationCenter.currentNotificationCenter
            getNotificationSettingsWithCompletionHandler:^(UNNotificationSettings *settings) {
                const auto status = settings.authorizationStatus;
                dispatch_async(dispatch_get_main_queue(), ^{
                    if (!self)
                        return;
                    self->update(status == UNAuthorizationStatusNotDetermined ? Permission::NotDetermined
                                 : status == UNAuthorizationStatusDenied ? Permission::Denied
                                                                         : Permission::Granted);
                });
            }];
    }

    void requestPermission() override
    {
        QPointer<IosNotifications> self(this);
        [UNUserNotificationCenter.currentNotificationCenter
            requestAuthorizationWithOptions:UNAuthorizationOptionAlert | UNAuthorizationOptionSound
                          completionHandler:^(BOOL, NSError *) {
                              dispatch_async(dispatch_get_main_queue(), ^{
                                  if (self)
                                      self->refresh();
                              });
                          }];
    }

    QString schedule(const QString &id, const QString &title, const QString &body,
                     const QDateTime &when) override
    {
        UNMutableNotificationContent *content = [[[UNMutableNotificationContent alloc] init] autorelease];
        content.title = title.toNSString();
        content.body = body.toNSString();
        const NSTimeInterval delay = qMax<qint64>(1, QDateTime::currentDateTime().secsTo(when));
        UNNotificationRequest *request = [UNNotificationRequest
            requestWithIdentifier:id.toNSString()
                          content:content
                          trigger:[UNTimeIntervalNotificationTrigger triggerWithTimeInterval:delay
                                                                                    repeats:NO]];
        QPointer<IosNotifications> self(this);
        [UNUserNotificationCenter.currentNotificationCenter
            addNotificationRequest:request
             withCompletionHandler:^(NSError *error) {
                 if (!error)
                     return;
                 const QString message = QString::fromNSString(error.localizedDescription);
                 dispatch_async(dispatch_get_main_queue(), ^{
                     if (self)
                         emit self->failed(message);
                 });
             }];
        return {};
    }

    void cancel(const QString &id) override
    {
        NSArray<NSString *> *ids = @[ id.toNSString() ];
        auto *center = UNUserNotificationCenter.currentNotificationCenter;
        [center removePendingNotificationRequestsWithIdentifiers:ids];
        [center removeDeliveredNotificationsWithIdentifiers:ids];
    }

private:
    void update(Permission next)
    {
        if (next == permission_)
            return;
        permission_ = next;
        emit permissionChanged();
    }

    Permission permission_ = Permission::NotDetermined;
};

} // namespace

std::unique_ptr<Notifications> createNotifications()
{
    return std::make_unique<IosNotifications>();
}

} // namespace nak
