import XCTest

final class CounterUITests: XCTestCase {
    private let bundleIdentifier = "dev.nativeappkit.Counter"
    private var app: XCUIApplication!

    override func setUpWithError() throws {
        continueAfterFailure = false
        app = XCUIApplication(bundleIdentifier: bundleIdentifier)
    }

    override func tearDownWithError() throws {
        XCUIDevice.shared.orientation = .portrait
        app.terminate()
    }

    private func attachScreenshot(named name: String) {
        let attachment = XCTAttachment(screenshot: XCUIScreen.main.screenshot())
        attachment.name = name
        attachment.lifetime = .keepAlways
        add(attachment)
    }

    private func waitUntil(timeout: TimeInterval = 15, _ condition: @escaping () -> Bool) {
        let deadline = Date().addingTimeInterval(timeout)
        while Date() < deadline {
            if condition() {
                return
            }
            RunLoop.current.run(until: Date().addingTimeInterval(0.25))
        }
        XCTFail("Timed out after \(timeout) seconds")
    }

    func testTapIncrementAndBackgroundSave() {
        app.launch()
        let countSeven = app.staticTexts["Total count: 7"]
        XCTAssertTrue(countSeven.waitForExistence(timeout: 15))
        let button = app.buttons["Count"]
        XCTAssertTrue(button.waitForExistence(timeout: 5))
        XCTAssertTrue(button.isHittable)
        XCTAssertEqual(app.keyboards.count, 0)
        XCTAssertEqual(app.textFields.count, 0)

        button.tap()
        let countEight = app.staticTexts["Total count: 8"]
        XCTAssertTrue(countEight.waitForExistence(timeout: 5))
        attachScreenshot(named: "tapped-count-8")

        XCUIDevice.shared.press(.home)
        RunLoop.current.run(until: Date().addingTimeInterval(2))
        attachScreenshot(named: "home-screen")
    }

    func testSystemLanguageRtl() {
        app.launchArguments = ["-AppleLanguages", "(en)", "-AppleLocale", "en_US"]
        app.launch()
        XCTAssertTrue(app.staticTexts["Counter"].waitForExistence(timeout: 15))
        let englishButton = app.buttons["Count"]
        XCTAssertTrue(englishButton.waitForExistence(timeout: 5))
        XCTAssertTrue(englishButton.isHittable)
        attachScreenshot(named: "language-en")

        app.terminate()
        app.launchArguments = ["-AppleLanguages", "(ar)", "-AppleLocale", "ar_SA"]
        app.launch()
        XCTAssertTrue(app.staticTexts["العدّاد"].waitForExistence(timeout: 15))
        let arabicButton = app.buttons["أضف واحدًا"]
        XCTAssertTrue(arabicButton.waitForExistence(timeout: 5))
        XCTAssertTrue(arabicButton.isHittable)
        XCTAssertEqual(app.keyboards.count, 0)
        attachScreenshot(named: "rtl-ar")
    }

    func testRotationSafeAreaAndKeyboard() {
        app.launch()
        XCTAssertTrue(app.staticTexts["Total count: 7"].waitForExistence(timeout: 15))
        let button = app.buttons["Count"]
        XCTAssertTrue(button.waitForExistence(timeout: 5))
        XCTAssertTrue(button.isHittable)
        XCTAssertTrue(app.frame.contains(button.frame))
        XCTAssertLessThan(button.frame.maxY, app.frame.maxY - 8)
        XCTAssertEqual(app.keyboards.count, 0)
        XCTAssertEqual(app.textFields.count, 0)
        attachScreenshot(named: "portrait-safe-area")

        XCUIDevice.shared.orientation = .landscapeLeft
        waitUntil(timeout: 10) {
            let frame = self.app.windows.firstMatch.frame
            return frame.width > frame.height
        }
        let windowFrame = app.windows.firstMatch.frame
        XCTAssertTrue(button.waitForExistence(timeout: 5))
        XCTAssertTrue(button.isHittable)
        XCTAssertTrue(windowFrame.contains(button.frame))
        XCTAssertLessThan(button.frame.maxY, windowFrame.maxY - 8)
        XCTAssertGreaterThan(button.frame.minX, windowFrame.minX + 8)
        XCTAssertLessThan(button.frame.maxX, windowFrame.maxX - 8)
        XCTAssertEqual(app.keyboards.count, 0)
        XCTAssertEqual(app.textFields.count, 0)
        attachScreenshot(named: "landscape-safe-area")

        button.tap()
        XCTAssertTrue(app.staticTexts["Total count: 8"].waitForExistence(timeout: 5))
        XCTAssertEqual(app.keyboards.count, 0)
    }
}
