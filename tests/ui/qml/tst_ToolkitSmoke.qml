import QtQuick
import QtTest

Item {
    width: 1
    height: 1

    TestCase {
        name: "ToolkitSmoke"

        function test_qmltestrunner_is_operational() {
            verify(true)
        }
    }
}
