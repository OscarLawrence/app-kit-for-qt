import XCTest

// The workflow reinstalls the app before each test, so permissions are
// undetermined and no private state remains, then seeds what a test needs.
class ReferenceTestCase: XCTestCase {
    var app: XCUIApplication!
    let springboard = XCUIApplication(bundleIdentifier: "com.apple.springboard")
    var bundleID: String { "" }

    override func setUpWithError() throws {
        continueAfterFailure = false
        app = XCUIApplication(bundleIdentifier: bundleID)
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

    func element(_ label: String) -> XCUIElement {
        app.descendants(matching: .any)[label].firstMatch
    }

    func tap(_ label: String) {
        let target = element(label)
        XCTAssertTrue(target.waitForExistence(timeout: 15), "missing \(label)")
        target.tap()
    }

    func expect(_ label: String, timeout: TimeInterval = 15) {
        XCTAssertTrue(element(label).waitForExistence(timeout: timeout), "missing \(label)")
    }

    // Qt's text input does not report keyboard focus to XCTest, so typeText
    // refuses it. Tap the on-screen keys instead.
    func type(_ text: String) {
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
    func reveal(_ wanted: XCUIElement, byTapping steps: [String]) {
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

    func attachScreenshot(named name: String) {
        let attachment = XCTAttachment(screenshot: XCUIScreen.main.screenshot())
        attachment.name = name
        attachment.lifetime = .keepAlways
        add(attachment)
    }

    func relaunch() {
        XCUIDevice.shared.press(.home)
        RunLoop.current.run(until: Date().addingTimeInterval(2))
        app.terminate()
        app.launch()
    }

    func rotateAndExpectInside(_ label: String, _ shot: String) {
        XCUIDevice.shared.orientation = .landscapeLeft
        RunLoop.current.run(until: Date().addingTimeInterval(3))
        let window = app.windows.firstMatch.frame
        XCTAssertGreaterThan(window.width, window.height)
        let target = element(label)
        XCTAssertTrue(target.waitForExistence(timeout: 10), "missing \(label)")
        XCTAssertTrue(window.contains(target.frame), "\(label) is outside the window")
        attachScreenshot(named: shot)
    }

    func savePicked() {
        let save = app.buttons["Save"].firstMatch
        XCTAssertTrue(save.waitForExistence(timeout: 20))
        attachScreenshot(named: "export-save")
        save.tap()
        let replace = app.buttons["Replace"].firstMatch
        if replace.waitForExistence(timeout: 3) {
            replace.tap()
        }
    }

    func pickFile(beginning prefix: String) {
        let file = app.cells.matching(NSPredicate(format: "label BEGINSWITH %@", prefix)).firstMatch
        reveal(file, byTapping: ["Browse", "On My iPhone"])
        attachScreenshot(named: "import-picker")
        // The cell's centre falls on the file name; aim at the thumbnail.
        let thumbnail = file.coordinate(withNormalizedOffset: CGVector(dx: 0.5, dy: 0.25))
        thumbnail.tap()
        // A picker that allows several files waits for Open.
        let open = app.buttons["Open"].firstMatch
        if open.waitForExistence(timeout: 3) {
            open.tap()
        } else if file.exists {
            // Logged so that a picker ignoring the first tap stays visible.
            NSLog("pickFile: the picker stayed open; tapping %@ again", prefix)
            thumbnail.tap()
        }
    }
}

// Phases are seeded to one minute.
final class FocusUITests: ReferenceTestCase {
    override var bundleID: String { "dev.nativeappkit.Focus" }

    func testReminderArrivesInBackgroundAndStateResumes() {
        app.launch()
        expect("Focus · Ready")
        tap("Start")
        let allow = springboard.buttons["Allow"]
        XCTAssertTrue(allow.waitForExistence(timeout: 15))
        allow.tap()
        expect("Focus · Running")
        expect("System notifications: on")
        attachScreenshot(named: "focus-running")

        relaunch()
        expect("Focus · Running")

        XCUIDevice.shared.press(.home)
        let banner = springboard.descendants(matching: .any)
            .matching(NSPredicate(format: "label CONTAINS %@", "Time for a break.")).firstMatch
        XCTAssertTrue(banner.waitForExistence(timeout: 90), "no focus reminder")
        attachScreenshot(named: "focus-reminder")
        app.activate()
        expect("Break · Running")
    }

    func testDeniedRemindersKeepTheTimer() {
        app.launch()
        tap("Start")
        let deny = springboard.buttons["Don’t Allow"]
        XCTAssertTrue(deny.waitForExistence(timeout: 15))
        deny.tap()
        expect("Focus · Running")
        expect("System notifications unavailable · in-app completion on")
        tap("Pause")
        expect("Focus · Paused")
        relaunch()
        expect("Focus · Paused")
        rotateAndExpectInside("Reset", "focus-landscape")
    }
}

final class MarkdownUITests: ReferenceTestCase {
    override var bundleID: String { "dev.nativeappkit.Markdown" }

    private var source: String {
        (element("Markdown source").value as? String ?? "").lowercased()
    }

    func testDraftSurvivesTerminationAndRotation() {
        app.launch()
        tap("Markdown source")
        type(String(repeating: "\n", count: 24) + "kept words")
        attachScreenshot(named: "markdown-keyboard")
        relaunch()
        XCTAssertTrue(element("Markdown source").waitForExistence(timeout: 15))
        XCTAssertTrue(source.contains("kept words"), source)
        expect("Not exported")
        rotateAndExpectInside("Export", "markdown-landscape")
    }

    func testExportCancelAndImport() {
        app.launch()
        tap("Markdown source")
        type("round trip")
        XCTAssertFalse(app.staticTexts["Select All"].exists, "the edit menu stayed open")

        tap("Export")
        let cancel = app.buttons["Cancel"].firstMatch
        reveal(cancel, byTapping: ["BackButton"])
        cancel.tap()
        expect("Not exported")

        tap("Export")
        savePicked()
        expect("Exported", timeout: 20)

        // Change the text so that only the file can bring the old one back.
        tap("Markdown source")
        type(" extra")
        tap("Import")
        tap("Discard")
        pickFile(beginning: "Untitled")
        expect("Exported", timeout: 20)
        XCTAssertTrue(source.contains("round trip"), source)
        XCTAssertFalse(source.contains("extra"), source)
    }

    // The same import from a new process with no keyboard, to tell whether the
    // picker ignoring the file above depends on what the app did before.
    func testImportAfterRelaunch() {
        app.launch()
        tap("Markdown source")
        type("fresh process")
        tap("Export")
        savePicked()
        expect("Exported", timeout: 20)

        relaunch()
        tap("File")
        tap("New")
        XCTAssertFalse(source.contains("fresh"), source)
        tap("Import")
        pickFile(beginning: "Untitled")
        expect("Exported", timeout: 20)
        XCTAssertTrue(source.contains("fresh process"), source)
    }

    // testImportAfterRelaunch passes and testExportCancelAndImport does not.
    // These change one thing at a time between the two.
    private func exportOnce() {
        app.launch()
        tap("Markdown source")
        type("same process")
        tap("Export")
        savePicked()
        expect("Exported", timeout: 20)
    }

    private func importExported(expecting text: String) {
        tap("File")
        tap("New")
        tap("Import")
        pickFile(beginning: "Untitled")
        expect("Exported", timeout: 20)
        XCTAssertTrue(source.contains(text), source)
    }

    func testImportSameProcess() {
        exportOnce()
        importExported(expecting: "same process")
    }

    func testImportSameProcessLater() {
        exportOnce()
        RunLoop.current.run(until: Date().addingTimeInterval(60))
        importExported(expecting: "same process")
    }

    func testImportSameProcessAfterCancel() {
        app.launch()
        tap("Markdown source")
        type("after cancel")
        tap("Export")
        let cancel = app.buttons["Cancel"].firstMatch
        reveal(cancel, byTapping: ["BackButton"])
        cancel.tap()
        expect("Not exported")
        tap("Export")
        savePicked()
        expect("Exported", timeout: 20)
        importExported(expecting: "after cancel")
    }

    func testImportSameProcessAfterEdit() {
        exportOnce()
        tap("Markdown source")
        type(" extra")
        tap("Import")
        tap("Discard")
        pickFile(beginning: "Untitled")
        expect("Exported", timeout: 20)
        XCTAssertFalse(source.contains("extra"), source)
    }

    func testImportAfterCancelAndRelaunch() {
        app.launch()
        tap("Markdown source")
        type("after cancel")
        tap("Export")
        let cancel = app.buttons["Cancel"].firstMatch
        reveal(cancel, byTapping: ["BackButton"])
        cancel.tap()
        expect("Not exported")
        tap("Export")
        savePicked()
        expect("Exported", timeout: 20)
        relaunch()
        importExported(expecting: "after cancel")
    }
}

// A session holding sample.png is seeded.
final class ImageConverterUITests: ReferenceTestCase {
    override var bundleID: String { "dev.nativeappkit.ImageConverter" }

    func testConvertExportImportAndRestore() {
        app.launch()
        expect("sample.png")
        tap("Convert")
        expect("Converted all 1 images.", timeout: 30)

        relaunch()
        tap("Export sample.png")
        savePicked()
        let exported = app.descendants(matching: .any)
            .matching(NSPredicate(format: "label CONTAINS %@", "Exported")).firstMatch
        XCTAssertTrue(exported.waitForExistence(timeout: 20))
        attachScreenshot(named: "converter-exported")

        tap("Open images")
        pickFile(beginning: "sample")
        expect("sample-2.png", timeout: 20)
        rotateAndExpectInside("Open images", "converter-landscape")
    }
}
