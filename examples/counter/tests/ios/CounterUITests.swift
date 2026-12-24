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

    private func screenshotPixelSize() -> CGSize {
        let header = [UInt8](XCUIScreen.main.screenshot().pngRepresentation.prefix(24))
        guard header.count == 24, header.starts(with: [0x89, 0x50, 0x4E, 0x47]) else {
            return .zero
        }
        func bigEndian(_ index: Int) -> Int {
            return Int(header[index]) << 24 | Int(header[index + 1]) << 16
                | Int(header[index + 2]) << 8 | Int(header[index + 3])
        }
        return CGSize(width: bigEndian(16), height: bigEndian(20))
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
        RunLoop.current.run(until: Date().addingTimeInterval(2))
        let landscapePixels = screenshotPixelSize()
        let appFrame = app.frame
        let buttonFrame = button.frame
        let windowFrame = app.windows.firstMatch.frame
        print("Landscape pixels=\(landscapePixels) app=\(appFrame) window=\(windowFrame) button=\(buttonFrame)")
        attachScreenshot(named: "landscape-safe-area")
        XCTAssertGreaterThan(landscapePixels.width, landscapePixels.height,
                             "The app stayed in portrait: pixels \(landscapePixels), app \(appFrame), window \(windowFrame), button \(buttonFrame)")
        XCTAssertTrue(button.waitForExistence(timeout: 5))
        XCTAssertTrue(button.isHittable)
        if appFrame.width > appFrame.height {
            XCTAssertTrue(appFrame.contains(buttonFrame))
            XCTAssertLessThan(buttonFrame.maxY, appFrame.maxY - 8)
        }

        button.tap()
        XCTAssertTrue(app.staticTexts["Total count: 8"].waitForExistence(timeout: 5))
        XCTAssertEqual(app.keyboards.count, 0)
    }
}
