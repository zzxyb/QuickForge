import QtQuick

ListView {
    id: listView

    property real delegateHeight: 30

    signal loadContent(string path)

    currentIndex: -1
    model: NaviModel{
        id: demoModel
    }
    section.property: "group"
    delegate: NaviDelegate {
        anchors.left: parent.left
        width: parent.width
        delegateHeight: listView.delegateHeight
        onItemClicked: function(itemIndex, itemSource) {
            listView.currentIndex = itemIndex
            listView.loadContent(itemSource)
        }
    }

    section.delegate: NaviSectionDelegate {
        anchors.left: parent.left
        width: parent.width
        height: listView.delegateHeight
        isOpen: demoModel.getSectionOpen(section)
        onFoldClicked: {
            isOpen = !isOpen
            demoModel.updateSection(section, isOpen)
        }
    }
}
