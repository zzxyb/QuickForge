import QtQuick

Rectangle {
    id: root

    required property string name
    required property string source
    required property bool groupOpen
    required property int index
    required property real delegateHeight

    signal itemClicked(int itemIndex, string itemSource)

    color: ListView.isCurrentItem ? "blue" : "transparent"
    height: groupOpen ? delegateHeight : 0
    visible: groupOpen

    Text {
        text: root.name
        anchors {
            left: parent.left
            leftMargin: 20
            verticalCenter: parent.verticalCenter
        }
        verticalAlignment: Text.AlignVCenter
        horizontalAlignment: Text.AlignLeft
        color: root.ListView.isCurrentItem ? "white" : "#333"
        font.pixelSize: 13
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.itemClicked(root.index, root.source)
    }
}
