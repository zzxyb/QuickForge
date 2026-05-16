import QtQuick

Rectangle {
    id: rect

    required property string section
    property bool isOpen: true

    color: "lightGray"

    signal foldClicked()

    Text {
        id: title
        text: rect.section
        anchors {
            left: parent.left
            leftMargin: 10
            verticalCenter: parent.verticalCenter
        }
    }

    Text {
        id: arrowText
        text: "▲"
        anchors {
            right: parent.right
            verticalCenter: parent.verticalCenter
            rightMargin: 14
        }
        font.pixelSize: 12
        color: "#555"
        rotation: rect.isOpen ? 0 : 180
        Behavior on rotation {
            NumberAnimation {
                duration: 200
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: rect.foldClicked()
        }
    }
}
