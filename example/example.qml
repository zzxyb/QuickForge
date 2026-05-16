import QtQuick
import QtQuick.Layouts

Window {
    width: 970
    height: 560
    visible: true
    color: "#1e1e2e"
    title: qsTr("QuickForge")

    RowLayout {
         anchors.fill: parent
         Rectangle {
             Layout.minimumWidth: 200
             Layout.preferredWidth: 200
             Layout.maximumWidth: 200
             Layout.fillHeight: true
             color: Qt.rgba(240 / 250, 240 / 250, 240 / 250, 1)
             NaviView {
                 anchors.fill: parent
                 onLoadContent: {
                     loaderView.source = path
                 }
             }
         }

         Loader {
             id: loaderView

             Layout.fillWidth: true
             Layout.fillHeight: true
         }
     }
}
