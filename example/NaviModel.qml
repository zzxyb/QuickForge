import QtQuick

ListModel {
    ListElement {
        name: qsTr("SDF Radius Texture Provider")
        source: "qrc:/ExampleProjectApp/example/Effects/RadiusEffect.qml"
        visible: false
        group: qsTr("Effects")
        groupOpen: true
    }
    ListElement {
        name: qsTr("SDF Radius Image")
        source: "qrc:/ExampleProjectApp/example/Effects/RadiusImage.qml"
        visible: false
        group: qsTr("Effects")
        groupOpen: true
    }
    ListElement {
        name: qsTr("Lame Radius Texture Provider")
        source: "qrc:/ExampleProjectApp/example/Effects/LameEffect.qml"
        visible: false
        group: qsTr("Effects")
        groupOpen: true
    }
    ListElement {
        name: qsTr("Lame Image")
        source: "qrc:/ExampleProjectApp/example/Effects/LameImage.qml"
        visible: false
        group: qsTr("Effects")
        groupOpen: true
    }

    function updateSection(section, isOpen) {
        for (var i = 0; i < count; ++i) {
            var obj = get(i)
            if (obj["group"] === section) {
                setProperty(i, "groupOpen", isOpen)
            }
        }
    }

    function getSectionOpen(section) {
        for (var i = 0; i < count; ++i) {
            var obj = get(i)
            if (obj["group"] === section) {
                return obj["groupOpen"]
            }
        }
        return true
    }
}
