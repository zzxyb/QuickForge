import QtQuick
import QtQuick.Controls
import QuickForge

Item {
    Rectangle {
        anchors.fill: parent
    }

    Rectangle {
        id: sourceA
        x: 20
        y: 20
        width: 160
        height: 160
        layer.enabled: true
        layer.smooth: true
        gradient: Gradient {
            orientation: Gradient.Horizontal
            GradientStop { position: 0.0; color: "#5c7cfa" }
            GradientStop { position: 1.0; color: "#cc5de8" }
        }
        Image {
            anchors.centerIn: parent
            width: 80
            height: 80
            source: "https://www.qt.io/hubfs/Qt-logo-neon-small.png"
            fillMode: Image.PreserveAspectFit
            smooth: true
        }
    }

    Rectangle {
        id: sourceB
        x: 200
        y: 20
        width: 160
        height: 160
        layer.enabled: true
        layer.smooth: true
        color: "#f06595"
        Text {
            anchors.centerIn: parent
            text: "Lamé\nCurve"
            color: "white"
            font.pixelSize: 26
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
        }
    }

    Column {
        x: 20
        y: 180
        spacing: 24

        Text {
            text: "LameEffect — QSGTextureProvider 演示"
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
                LameEffect {
                    width: 160
                    height: 160
                    lameN: nSlider.value
                    lameA: 0.5
                    lameB: 0.5
                    hideSource: true
                    sourceItem: sourceA
                }
                Text {
                    text: "n: " + nSlider.value.toFixed(1)
                    color: "#a6e3a1"
                    font.pixelSize: 12
                    anchors.horizontalCenter: parent.horizontalCenter
                }
                Slider {
                    id: nSlider
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 160
                    from: 1.2
                    to: 8
                    value: 4
                }
            }

            Column {
                spacing: 8
                LameEffect {
                    width: 160
                    height: 160
                    lameN: 2
                    lameA: 0.5
                    lameB: 0.5
                    hideSource: true
                    sourceItem: sourceA
                }
                Text {
                    text: "n=2 椭圆"
                    color: "#89dceb"
                    font.pixelSize: 12
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }

            Column {
                spacing: 8
                LameEffect {
                    width: 160
                    height: 160
                    lameN: 5
                    lameA: 0.44
                    lameB: 0.5
                    hideSource: true
                    sourceItem: sourceB
                }
                Text {
                    text: "a=0.44 / b=0.5"
                    color: "#f9e2af"
                    font.pixelSize: 12
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }

            Column {
                spacing: 8
                LameEffect {
                    width: 160
                    height: 160
                    lameN: 8
                    lameA: 0.5
                    lameB: 0.5
                    hideSource: true
                    sourceItem: sourceB
                }
                Text {
                    text: "n=8 接近圆角矩形"
                    color: "#cba6f7"
                    font.pixelSize: 12
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        Row {
            spacing: 32
            anchors.horizontalCenter: parent.horizontalCenter

            LameEffect {
                width: 220
                height: 88
                hideSource: true
                sourceItem: sourceB
                lameA: 0.5
                lameB: 0.5

                SequentialAnimation on lameN {
                    loops: Animation.Infinite
                    NumberAnimation { from: 1.4; to: 8; duration: 1300; easing.type: Easing.InOutQuad }
                    NumberAnimation { from: 8; to: 1.4; duration: 1300; easing.type: Easing.InOutQuad }
                }
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "动画 n 值（Lamé 曲线形变）"
                color: "#f38ba8"
                font.pixelSize: 14
            }
        }
    }
}
