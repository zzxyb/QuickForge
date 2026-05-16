import QtQuick
import QtQuick.Controls
import QuickForge

Item {
    Rectangle {
        anchors.fill: parent
    }

    readonly property url landscapeSource: "https://picsum.photos/seed/quickforge-radius-image/960/540"
    readonly property url portraitSource: "https://picsum.photos/seed/quickforge-radius-portrait/540/820"

    Column {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        Text {
            text: "RadiusImage"
            color: "#cdd6f4"
            font.pixelSize: 22
            font.bold: true
        }

        Row {
            spacing: 20

            Repeater {
                model: [
                    { title: "Stretch", mode: RadiusImage.Stretch },
                    { title: "PreserveAspectFit", mode: RadiusImage.PreserveAspectFit },
                    { title: "PreserveAspectCrop", mode: RadiusImage.PreserveAspectCrop }
                ]

                Column {
                    spacing: 8

                    Rectangle {
                        width: 190
                        height: 126
                        color: "transparent"
                        border.color: "#313244"

                        RadiusImage {
                            anchors.fill: parent
                            source: landscapeSource
                            fillMode: modelData.mode
                            radius: radiusSlider.value
                            smooth: true
                            asynchronous: true
                            cache: true
                        }
                    }

                    Text {
                        width: 190
                        text: modelData.title
                        color: "#bac2de"
                        font.pixelSize: 13
                        horizontalAlignment: Text.AlignHCenter
                    }
                }
            }
        }

        Row {
            spacing: 20

            Column {
                spacing: 8

                RadiusImage {
                    width: 190
                    height: 190
                    source: portraitSource
                    fillMode: RadiusImage.PreserveAspectCrop
                    topLeftRadius: 64
                    topRightRadius: 8
                    bottomLeftRadius: 8
                    bottomRightRadius: 64
                    smooth: true
                    asynchronous: true
                }

                Text {
                    width: 190
                    text: "per-corner radius"
                    color: "#89dceb"
                    font.pixelSize: 13
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Column {
                spacing: 8

                RadiusImage {
                    width: 260
                    height: 120
                    source: landscapeSource
                    fillMode: RadiusImage.PreserveAspectCrop
                    smooth: true
                    asynchronous: true

                    SequentialAnimation on radius {
                        loops: Animation.Infinite
                        NumberAnimation { from: 0; to: 60; duration: 1200; easing.type: Easing.InOutQuad }
                        NumberAnimation { from: 60; to: 0; duration: 1200; easing.type: Easing.InOutQuad }
                    }
                }

                Text {
                    width: 260
                    text: "animated radius"
                    color: "#f9e2af"
                    font.pixelSize: 13
                    horizontalAlignment: Text.AlignHCenter
                }
            }
        }

        Row {
            spacing: 12
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "radius"
                color: "#cdd6f4"
                font.pixelSize: 13
            }
            Slider {
                id: radiusSlider
                width: 260
                from: 0
                to: 64
                value: 24
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: Math.round(radiusSlider.value)
                color: "#a6e3a1"
                font.pixelSize: 13
            }
        }
    }
}
