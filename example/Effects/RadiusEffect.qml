import QtQuick
import QtQuick.Controls
import QuickForge

Item {
    Rectangle {
        anchors.fill: parent
    }

    Rectangle {
        id: sourceA
        x: 20; y: 20
        width: 160; height: 160
        layer.enabled: true
        gradient: Gradient {
            orientation: Gradient.Horizontal
            GradientStop { position: 0.0; color: "#5c7cfa" }
            GradientStop { position: 1.0; color: "#cc5de8" }
        }
        Image {
            anchors.centerIn: parent
            width: 80; height: 80
            source: "https://www.qt.io/hubfs/Qt-logo-neon-small.png"
            fillMode: Image.PreserveAspectFit
            smooth: true
        }
    }

    Rectangle {
        id: sourceB
        x: 200; y: 20
        width: 160; height: 160
        layer.enabled: true
        layer.smooth: true
        color: "#f06595"
        Text {
            anchors.centerIn: parent
            text: "Qt\nQuick"
            color: "white"
            font.pixelSize: 28
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
        }
    }

    Column {
        x: 20
        y: 180
        spacing: 24

        Text {
            text: "RadiusEffect — SDF 圆角演示"
            color: "#cdd6f4"
            font.pixelSize: 18
            font.bold: true
            anchors.horizontalCenter: parent.horizontalCenter
        }

        Row {
            spacing: 32
            anchors.horizontalCenter: parent.horizontalCenter

            Column {
                spacing: 8
                RadiusEffect {
                    id: effect1
                    width: 160; height: 160
                    radius: radiusSlider.value
                    hideSource: true
                    sourceItem: sourceA
                }
                Text { text: "全局 radius: " + Math.round(radiusSlider.value); color: "#a6e3a1"; font.pixelSize: 12; anchors.horizontalCenter: parent.horizontalCenter }
                Slider {
                    id: radiusSlider
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 160
                    from: 0; to: 80; value: 20
                }
            }

            Column {
                spacing: 8
                RadiusEffect {
                    width: 160; height: 160
                    topLeftRadius:     40
                    topRightRadius:    0
                    bottomRightRadius: 40
                    bottomLeftRadius:  0
                    hideSource: true
                    sourceItem: sourceA
                }
                Text { text: "左40 / 右0 交替"; color: "#89dceb"; font.pixelSize: 12; anchors.horizontalCenter: parent.horizontalCenter }
            }

            Column {
                spacing: 8
                RadiusEffect {
                    width: 160; height: 160
                    topLeftRadius: 80
                    hideSource: true
                    sourceItem: sourceB
                }
                Text { text: "仅左上角 80"; color: "#f9e2af"; font.pixelSize: 12; anchors.horizontalCenter: parent.horizontalCenter }
            }

            Column {
                spacing: 8
                RadiusEffect {
                    width: 160; height: 160
                    radius: 80
                    hideSource: true
                    sourceItem: sourceB
                }
                Text { text: "radius=80（圆形）"; color: "#cba6f7"; font.pixelSize: 12; anchors.horizontalCenter: parent.horizontalCenter }
            }
        }

        Row {
            spacing: 32
            anchors.horizontalCenter: parent.horizontalCenter

            // ---- 5. 动画圆角 ----
            RadiusEffect {
                id: animEffect
                width: 200; height: 80
                hideSource: true
                sourceItem: sourceB

                SequentialAnimation on radius {
                    loops: Animation.Infinite
                    NumberAnimation { from: 0; to: 40; duration: 1200; easing.type: Easing.InOutQuad }
                    NumberAnimation { from: 40; to: 0; duration: 1200; easing.type: Easing.InOutQuad }
                }
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "动画圆角（往复）"
                color: "#f38ba8"
                font.pixelSize: 14
            }
        }
    }
}
