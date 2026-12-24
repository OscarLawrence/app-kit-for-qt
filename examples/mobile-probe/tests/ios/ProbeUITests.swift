import XCTest

// Each test starts from a fresh install; the workflow reinstalls between them so
// that the notification permission is undetermined and no draft remains.
final class ProbeUITests: XCTestCase {
    private var app: XCUIApplication!
    private let springboard = XCUIApplication(bundleIdentifier: "com.apple.springboard")

    override func setUpWithError() throws {
        continueAfterFailure = false
        app = XCUIApplication(bundleIdentifier: "dev.nativeappkit.Probe")
        app.launchArguments = ["-AppleLanguages", "(en)", "-AppleLocale", "en_US"]
    }

    override func tearDownWithError() throws {
        attachScreenshot(named: "end-\(name.filter { $0.isLetter })")
        let hierarchy = XCTAttachment(string: app.debugDescription)
        hierarchy.lifetime = .keepAlways
        add(hierarchy)
        XCUIDevice.shared.orientation = .portrait
        app.terminate()
    }

    private func element(_ label: String) -> XCUIElement {
        app.descendants(matching: .any)[label].firstMatch
    }

    private func tap(_ label: String) {
        let target = element(label)
        XCTAssertTrue(target.waitForExistence(timeout: 15), "missing \(label)")
        target.tap()
    }

    private func expect(_ label: String, timeout: TimeInterval = 15) {
        XCTAssertTrue(element(label).waitForExistence(timeout: timeout), "missing \(label)")
    }

    // Qt's text input does not report keyboard focus to XCTest, so typeText
    // refuses it. Tap the on-screen keys instead.
    private func type(_ text: String) {
        let keyboard = app.keyboards.firstMatch
        XCTAssertTrue(keyboard.waitForExistence(timeout: 10), "no keyboard")
        // A new simulator covers the keyboard with a swipe-typing introduction.
        let introduction = app.buttons["Continue"]
        if introduction.waitForExistence(timeout: 2) {
            introduction.tap()
        }
        for character in text {
            switch character {
            case "\n": keyboard.buttons["Return"].tap()
            case " ": keyboard.keys["space"].tap()
            default:
                keyboard.keys
                    .matching(NSPredicate(format: "label ==[c] %@", String(character)))
                    .firstMatch.tap()
            }
        }
    }

    // The system picker opens in a folder, in Recents or at the Browse root,
    // and offers different controls in each.
    private func reveal(_ wanted: XCUIElement, byTapping steps: [String]) {
        for label in steps where !wanted.waitForExistence(timeout: 5) {
            let step = app.descendants(matching: .any)
                .matching(NSPredicate(format: "identifier == %@ OR label == %@", label, label))
                .firstMatch
            if step.exists {
                step.tap()
            }
        }
        XCTAssertTrue(wanted.waitForExistence(timeout: 15), "missing \(wanted)")
    }

    private func attachScreenshot(named name: String) {
        let attachment = XCTAttachment(screenshot: XCUIScreen.main.screenshot())
        attachment.name = name
        attachment.lifetime = .keepAlways
        add(attachment)
    }

    func testKeyboardAndDraftSurviveTermination() {
        app.launch()
        tap("Note text")
        type(String(repeating: "\n", count: 24) + "kept words")
        attachScreenshot(named: "keyboard-cursor")

        // Leave before the autosave timer can matter, then end the process.
        XCUIDevice.shared.press(.home)
        RunLoop.current.run(until: Date().addingTimeInterval(2))
        app.terminate()
        app.launch()
        let editor = element("Note text")
        XCTAssertTrue(editor.waitForExistence(timeout: 15))
        XCTAssertTrue((editor.value as? String ?? "").localizedCaseInsensitiveContains("kept words"))
    }

    func testDeniedRemindersAndCancelledExport() {
        app.launch()
        tap("Services")
        tap("Remind me shortly")
        let deny = springboard.buttons["Don’t Allow"]
        XCTAssertTrue(deny.waitForExistence(timeout: 15))
        deny.tap()
        expect("Notifications are off. Your note is unaffected.")

        tap("Export…")
        let cancel = app.buttons["Cancel"].firstMatch
        reveal(cancel, byTapping: ["BackButton"])
        attachScreenshot(named: "export-picker")
        cancel.tap()
        expect("Cancelled")
    }

    func testAllowedReminderArrivesInBackground() {
        app.launch()
        tap("Services")
        tap("Remind me shortly")
        let allow = springboard.buttons["Allow"]
        XCTAssertTrue(allow.waitForExistence(timeout: 15))
        allow.tap()
        expect("Reminder scheduled")
        XCUIDevice.shared.press(.home)
        let banner = springboard.descendants(matching: .any)
            .matching(NSPredicate(format: "label CONTAINS %@", "Your note is waiting.")).firstMatch
        XCTAssertTrue(banner.waitForExistence(timeout: 40))
        attachScreenshot(named: "reminder")
    }

    func testExportAndImport() {
        app.launch()
        tap("Note text")
        type("round trip")
        tap("Services")
        tap("Export…")
        let save = app.buttons["Save"].firstMatch
        XCTAssertTrue(save.waitForExistence(timeout: 20))
        attachScreenshot(named: "export-save")
        save.tap()
        let replace = app.buttons["Replace"].firstMatch
        if replace.waitForExistence(timeout: 3) {
            replace.tap()
        }
        expect("Exported", timeout: 20)

        // Change the note so that only the file can bring the old text back.
        tap("Note")
        tap("Note text")
        type(" extra")
        tap("Services")
        tap("Import…")
        tap("Replace")
        let file = app.cells.matching(NSPredicate(format: "label BEGINSWITH %@", "note")).firstMatch
        reveal(file, byTapping: ["Browse", "On My iPhone"])
        attachScreenshot(named: "import-picker")
        file.tap()
        expect("Imported", timeout: 20)
        tap("Note")
        let text = (element("Note text").value as? String ?? "").lowercased()
        XCTAssertTrue(text.contains("round trip"), text)
        XCTAssertFalse(text.contains("extra"), text)
    }

    func testRightToLeftAndRotation() {
        app.launchArguments = ["-AppleLanguages", "(ar)", "-AppleLocale", "ar_SA"]
        app.launch()
        expect("ملاحظة")
        expect("الخدمات")
        XCTAssertGreaterThan(element("ملاحظة").frame.midX, element("الخدمات").frame.midX)
        attachScreenshot(named: "probe-rtl")

        tap("الخدمات")
        XCUIDevice.shared.orientation = .landscapeLeft
        RunLoop.current.run(until: Date().addingTimeInterval(3))
        let window = app.windows.firstMatch.frame
        XCTAssertGreaterThan(window.width, window.height)
        let export = element("تصدير…")
        XCTAssertTrue(export.waitForExistence(timeout: 10))
        XCTAssertTrue(window.contains(export.frame))
        attachScreenshot(named: "probe-landscape")
    }
}
