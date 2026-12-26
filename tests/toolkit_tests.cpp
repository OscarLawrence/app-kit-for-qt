#include "application.h"
#include "document_io.h"
#include "preferences.h"
#include "theme.h"
#include "ui_language.h"

#ifdef NAK_HAS_OMARCHY
#include "omarchy.h"
#include <QDir>
#endif

#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

namespace {

QByteArray contents(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray{};
}

void checkContrast(const nak::ThemeColors &colors)
{
    using nak::contrastRatio;
    for (const auto &surface : {colors.background, colors.surface}) {
        QVERIFY(contrastRatio(colors.foreground, surface) >= 4.5);
        QVERIFY(contrastRatio(colors.mutedForeground, surface) >= 4.5);
        QVERIFY(contrastRatio(colors.border, surface) >= 3);
        QVERIFY(contrastRatio(colors.focus, surface) >= 3);
        QVERIFY(contrastRatio(colors.success, surface) >= 4.5);
        QVERIFY(contrastRatio(colors.warning, surface) >= 4.5);
        QVERIFY(contrastRatio(colors.error, surface) >= 4.5);
    }
    QVERIFY(contrastRatio(colors.accent, colors.background) >= 3);
    QVERIFY(contrastRatio(colors.accentForeground, colors.accent) >= 4.5);
    QVERIFY(contrastRatio(colors.selectionForeground, colors.selection) >= 4.5);
}

} // namespace

class ToolkitTests : public QObject
{
    Q_OBJECT

private slots:
    void preferences();
    void atomicFile();
    void documents();
    void palettePrecedence();
    void languages();
#ifdef NAK_HAS_OMARCHY
    void omarchyChanges();
#endif
};

void ToolkitTests::preferences()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath("one/preferences.ini");
    const nak::PreferenceStore store(path);
    QSettings::Status status;
    QCOMPARE(store.load(status), nak::Preferences{});
    QCOMPARE(status, QSettings::NoError);
    QVERIFY(!QFile::exists(path));

    const nak::Preferences desired{nak::ThemeMode::Dark, false, 1.5, QStringLiteral("pt-BR")};
    QCOMPARE(store.save(desired), QSettings::NoError);
    QCOMPARE(store.load(status), desired);
    QCOMPARE(status, QSettings::NoError);
    const auto original = contents(path);
    QVERIFY(!original.isEmpty());
    auto invalid = desired;
    invalid.textScale = 10;
    QCOMPARE(store.save(invalid), QSettings::FormatError);
    QCOMPARE(contents(path), original);

    const nak::PreferenceStore impossible(path + QStringLiteral("/preferences.ini"));
    QVERIFY(impossible.save(desired) != QSettings::NoError);
    QCOMPARE(contents(path), original);

    QVERIFY(nak::atomicSave(path, "[appearance]\ntheme=wrong\ntextScale=nan\n"
                                  "[integration]\nomarchy=maybe\n[interface]\nlanguage=../ar\n").isEmpty());
    QCOMPARE(store.load(status), nak::Preferences{});
    QCOMPARE(status, QSettings::NoError);
}

void ToolkitTests::atomicFile()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath(QStringLiteral("保存.txt"));
    QVERIFY(nak::atomicSave(path, "old bytes").isEmpty());
    QCOMPARE(contents(path), QByteArray("old bytes"));
    QVERIFY(nak::atomicSave(path, "new bytes").isEmpty());
    QCOMPARE(contents(path), QByteArray("new bytes"));

    QVERIFY(!nak::atomicSave(path + QStringLiteral("/invalid"), "lost").isEmpty());
    QVERIFY(!nak::atomicSave(directory.path(), "lost").isEmpty());
    QCOMPARE(contents(path), QByteArray("new bytes"));
#ifdef Q_OS_UNIX
    // Test failure against the file itself where directory permissions are enforced.
    const auto permissions = QFile::permissions(directory.path());
    QVERIFY(QFile::setPermissions(directory.path(), QFile::ReadOwner | QFile::ExeOwner));
    if (!QFileInfo(directory.path()).isWritable()) {
        const auto failure = nak::atomicSave(path, "must not truncate the existing file");
        QVERIFY(QFile::setPermissions(directory.path(), permissions));
        QVERIFY(!failure.isEmpty());
        QCOMPARE(contents(path), QByteArray("new bytes"));
    } else {
        QVERIFY(QFile::setPermissions(directory.path(), permissions));
    }
#endif
}

void ToolkitTests::palettePrecedence()
{
    nak::Theme theme;
    QSignalSpy paletteSpy(&theme, &nak::Theme::colorsChanged);
    QSignalSpy typeSpy(&theme, &nak::Theme::textScaleChanged);
    const auto light = theme.colors();
    checkContrast(light);
    nak::Preferences preferences;
    theme.update(preferences, Qt::ColorScheme::Dark);
    const auto dark = theme.colors();
    QVERIFY(light != dark);
    QCOMPARE(paletteSpy.count(), 1);
    checkContrast(dark);
    theme.update(preferences, Qt::ColorScheme::Dark);
    QCOMPARE(paletteSpy.count(), 1);

    nak::PaletteInput fixture{{{"background", QColor("#191522")}, {"foreground", QColor("#f2eafb")},
                               {"surface", QColor("#f3f0fa")}, {"accent", QColor("#d8a4ff")},
                               {"accentForeground", Qt::white}, {"selection", QColor("#fbdbff")},
                               {"selectionForeground", Qt::white}, {"mutedForeground", QColor("#221e29")}},
                              Qt::ColorScheme::Dark};
    theme.update(preferences, Qt::ColorScheme::Light, fixture);
    auto colors = theme.colors();
    QCOMPARE(colors.background, fixture.colors.value("background"));
    QCOMPARE(colors.accent, fixture.colors.value("accent"));
    QCOMPARE(colors.accentForeground, QColor(Qt::black));
    QCOMPARE(colors.selectionForeground, QColor(Qt::black));
    QVERIFY(colors.surface != fixture.colors.value("surface"));
    QVERIFY(colors.mutedForeground != fixture.colors.value("mutedForeground"));
    checkContrast(colors);

    fixture.colors.insert("foreground", QColor("#191522"));
    theme.update(preferences, Qt::ColorScheme::Light, fixture);
    QCOMPARE(theme.colors(), light);
    fixture.colors.insert("foreground", Qt::white);
    preferences.omarchy = false;
    theme.update(preferences, Qt::ColorScheme::Light, fixture);
    QCOMPARE(theme.colors(), light);
    preferences.omarchy = true;
    preferences.theme = nak::ThemeMode::System;
    theme.update(preferences, Qt::ColorScheme::Dark, fixture);
    QCOMPARE(theme.colors(), dark);
    preferences.theme = nak::ThemeMode::Light;
    theme.update(preferences, Qt::ColorScheme::Dark, fixture);
    QCOMPARE(theme.colors(), light);
    preferences.theme = nak::ThemeMode::Dark;
    theme.update(preferences, Qt::ColorScheme::Light, fixture);
    QCOMPARE(theme.colors(), dark);

    preferences.theme = nak::ThemeMode::Custom;
    preferences.textScale = 1.5;
    const nak::PaletteInput custom{{{"accent", QColor("#7346a6")}}, Qt::ColorScheme::Light};
    theme.update(preferences, Qt::ColorScheme::Dark, fixture, custom);
    QCOMPARE(theme.colors().background, light.background);
    QCOMPARE(theme.colors().accent, QColor("#7346a6"));
    QCOMPARE(theme.bodySize(), 24);
    QCOMPARE(typeSpy.count(), 1);
    checkContrast(theme.colors());
}

void ToolkitTests::languages()
{
    nak::UiLanguage language({}, {});
    QSignalSpy spy(&language, &nak::UiLanguage::changed);
    language.update({}, {}, {"C", "de-DE"});
    QCOMPARE(language.tag(), QStringLiteral("de-DE"));
    QVERIFY(!language.rightToLeft());
    language.update("invalid", "ar", {"de-DE"});
    QCOMPARE(language.tag(), QStringLiteral("ar"));
    QVERIFY(language.rightToLeft());
    language.update("pt_br", "ar", {"de-DE"});
    QCOMPARE(language.tag(), QStringLiteral("pt-BR"));
    QVERIFY(!language.rightToLeft());
    language.update("pt-BR", "he", {"de-DE"});
    QCOMPARE(spy.count(), 3);
    language.update({}, {}, {"C"});
    QCOMPARE(language.tag(), QStringLiteral("en"));
}

#ifdef NAK_HAS_OMARCHY
void ToolkitTests::omarchyChanges()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString current = directory.filePath("state/current");
    const QString languagePath = directory.filePath("config/language");
    const QString theme = current + QStringLiteral("/theme");
    const QString colors = theme + QStringLiteral("/colors.toml");
    nak::OmarchyDesktop disabled({current, languagePath}, false);
    nak::OmarchyDesktop enabled({current, languagePath}, true);
    QSignalSpy disabledSpy(&disabled, &nak::OmarchyDesktop::changed);
    QCOMPARE(enabled.palette().scheme, Qt::ColorScheme::Unknown);
    QVERIFY(enabled.language().isEmpty());
    QVERIFY(QDir().mkpath(theme));
    QVERIFY(QDir().mkpath(QFileInfo(languagePath).path()));
    QVERIFY(nak::atomicSave(colors, "theme_type='dark' # comment\nbg = #161820\n"
                                    "color7 = \"#eeeeee\"\ncolor4 = '#91b5ff'\n").isEmpty());
    QVERIFY(nak::atomicSave(languagePath, "ar\n").isEmpty());
    QTRY_COMPARE(enabled.language(), QStringLiteral("ar"));
    QTRY_COMPARE(enabled.palette().scheme, Qt::ColorScheme::Dark);
    QCOMPARE(enabled.palette().colors.value("background"), QColor("#161820"));
    QCOMPARE(enabled.palette().colors.value("foreground"), QColor("#eeeeee"));
    QCOMPARE(enabled.palette().colors.value("accent"), QColor("#91b5ff"));

    QVERIFY(QDir().rename(theme, current + QStringLiteral("/old")));
    const auto target = directory.filePath("replacement");
    QVERIFY(QDir().mkpath(target));
    QVERIFY(nak::atomicSave(target + QStringLiteral("/colors.toml"),
                            "mode = light\nbackground = '#fbf7f0'\nforeground = #232323\n").isEmpty());
    QVERIFY(QFile::link(target, theme));
    QVERIFY(nak::atomicSave(current + QStringLiteral("/theme.generation"), "2\n").isEmpty());
    QVERIFY(nak::atomicSave(languagePath, "de\n").isEmpty());
    QTRY_COMPARE(enabled.palette().scheme, Qt::ColorScheme::Light);
    QTRY_COMPARE(enabled.language(), QStringLiteral("de"));
    QCOMPARE(enabled.palette().colors.value("background"), QColor("#fbf7f0"));

    // Atomic overwrite through the canonical path must re-arm subsequent edits.
    QVERIFY(nak::atomicSave(target + QStringLiteral("/colors.toml"), "garbage").isEmpty());
    QTRY_VERIFY(enabled.palette().colors.isEmpty());
    QVERIFY(nak::atomicSave(target + QStringLiteral("/colors.toml"), "bg=#000000\nfg=#ffffff\n").isEmpty());
    QTRY_COMPARE(enabled.palette().colors.value("foreground"), QColor(Qt::white));
    QVERIFY(QFile::remove(languagePath));
    QTRY_VERIFY(enabled.language().isEmpty());
    QCOMPARE(disabledSpy.count(), 0);
    QVERIFY(disabled.palette().colors.isEmpty());
    QVERIFY(disabled.language().isEmpty());
}
#endif

void ToolkitTests::documents()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const auto path = directory.filePath("grün note.txt");
    const auto url = QUrl::fromLocalFile(path);

    QCOMPARE(nak::exportDocument(url, "a longer first version"), QString{});
    QCOMPARE(nak::exportDocument(url, "short"), QString{});
    QCOMPARE(contents(path), QByteArray("short"));
    QCOMPARE(nak::readDocument(url, 5).bytes, QByteArray("short"));
    QVERIFY(!nak::readDocument(url, 4).error.isEmpty());
    QVERIFY(!nak::readDocument(QUrl::fromLocalFile(directory.filePath("absent")), 5).error.isEmpty());
    QVERIFY(!nak::readDocument(QUrl("https://example.invalid/a.txt"), 5).error.isEmpty());
    QVERIFY(!nak::exportDocument(QUrl("https://example.invalid/a.txt"), "x").isEmpty());
    QVERIFY(!nak::exportDocument(QUrl::fromLocalFile(directory.path()), "x").isEmpty());

    // A provider may open without truncating; the tail must not survive.
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadWrite));
    QCOMPARE(nak::overwriteDevice(file, "ab"), QString{});
    file.close();
    QCOMPARE(contents(path), QByteArray("ab"));
}

QTEST_GUILESS_MAIN(ToolkitTests)
#include "toolkit_tests.moc"
