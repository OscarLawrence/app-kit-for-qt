package dev.nativeappkit.kit;

import android.Manifest;
import android.app.Activity;
import android.app.AlarmManager;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;

public final class Notifications {
    private static final String STORE = "nak-notifications";

    private Notifications() {}

    // 0 not determined, 1 granted, 2 denied.
    public static int permission(Context context) {
        NotificationManager manager = context.getSystemService(NotificationManager.class);
        if (manager.areNotificationsEnabled())
            return 1;
        if (Build.VERSION.SDK_INT < 33)
            return 2;
        boolean asked = context.getSharedPreferences(STORE, Context.MODE_PRIVATE)
                .getBoolean("asked", false);
        return asked ? 2 : 0;
    }

    public static void request(Context context) {
        if (Build.VERSION.SDK_INT < 33 || !(context instanceof Activity))
            return;
        context.getSharedPreferences(STORE, Context.MODE_PRIVATE)
                .edit().putBoolean("asked", true).apply();
        ((Activity) context).requestPermissions(
                new String[] { Manifest.permission.POST_NOTIFICATIONS }, 0x6e616b);
    }

    // Returns an empty string on success. The alarm is exact only if the app may
    // schedule exact alarms (USE_EXACT_ALARM or SCHEDULE_EXACT_ALARM from API 31);
    // otherwise the system can delay it by many minutes. It does not survive a
    // reboot or a forced stop.
    public static String schedule(Context context, String id, String title, String body, long when) {
        try {
            Intent intent = intent(context, id).putExtra("title", title).putExtra("body", body);
            PendingIntent pending = PendingIntent.getBroadcast(context, id.hashCode(), intent,
                    PendingIntent.FLAG_UPDATE_CURRENT | PendingIntent.FLAG_IMMUTABLE);
            AlarmManager alarms = context.getSystemService(AlarmManager.class);
            if (Build.VERSION.SDK_INT < 31 || alarms.canScheduleExactAlarms())
                alarms.setExactAndAllowWhileIdle(AlarmManager.RTC_WAKEUP, when, pending);
            else
                alarms.setAndAllowWhileIdle(AlarmManager.RTC_WAKEUP, when, pending);
            return "";
        } catch (RuntimeException error) {
            return String.valueOf(error.getMessage());
        }
    }

    public static void cancel(Context context, String id) {
        PendingIntent pending = PendingIntent.getBroadcast(context, id.hashCode(),
                intent(context, id), PendingIntent.FLAG_NO_CREATE | PendingIntent.FLAG_IMMUTABLE);
        if (pending != null) {
            context.getSystemService(AlarmManager.class).cancel(pending);
            pending.cancel();
        }
        context.getSystemService(NotificationManager.class).cancel(id, 0);
    }

    private static Intent intent(Context context, String id) {
        // The data URI keeps pending intents distinct per id.
        return new Intent(context, NotificationReceiver.class)
                .setData(Uri.fromParts("nak-notification", id, null));
    }
}
