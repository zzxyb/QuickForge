import QtQuick
import QtQuick.Controls
import QuickForge

Item {
    Rectangle {
        anchors.fill: parent
    }

    readonly property url landscapeSource: "https://picsum.photos/seed/quickforge-lame-image/960/540"
    readonly property url portraitSource: "https://picsum.photos/seed/quickforge-lame-portrait/540/820"

    Column {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        Text {
            text: "LameImage"
            color: "#cdd6f4"
            font.pixelSize: 22
            font.bold: true
        }

        Row {
            spacing: 20

            Repeater {
                model: [
                    { title: "Stretch", mode: LameImage.Stretch },
                    { title: "PreserveAspectFit", mode: LameImage.PreserveAspectFit },
                    { title: "PreserveAspectCrop", mode: LameImage.PreserveAspectCrop }
                ]

                Column {
                    spacing: 8

                    Rectangle {
                        width: 190
                        height: 126
                        color: "transparent"
                        border.color: "#313244"

                        LameImage {
                            anchors.fill: parent
                            source: landscapeSource
                            fillMode: modelData.mode
                            lameN: nSlider.value
                            lameA: 0.5
                            lameB: 0.5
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

                LameImage {
                    width: 190
                    height: 190
                    source: portraitSource
                    fillMode: LameImage.PreserveAspectCrop
                    lameN: 2
                    lameA: 0.5
                    lameB: 0.5
                    smooth: true
                    asynchronous: true
                }

                Text {
                    width: 190
                    text: "n=2 ellipse"
                    color: "#89dceb"
                    font.pixelSize: 13
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Column {
                spacing: 8

                LameImage {
                    width: 190
                    height: 190
                    source: portraitSource
                    fillMode: LameImage.PreserveAspectCrop
                    lameN: 7
                    lameA: 0.42
                    lameB: 0.5
                    smooth: true
                    asynchronous: true
                }

                Text {
                    width: 190
                    text: "n=7, narrower a"
                    color: "#cba6f7"
                    font.pixelSize: 13
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Column {
                spacing: 8

                LameImage {
                    width: 260
                    height: 120
                    source: landscapeSource
                    fillMode: LameImage.PreserveAspectCrop
                    lameA: 0.5
                    lameB: 0.5
                    smooth: true
                    asynchronous: true

                    SequentialAnimation on lameN {
                        loops: Animation.Infinite
                        NumberAnimation { from: 1.4; to: 8; duration: 1200; easing.type: Easing.InOutQuad }
                        NumberAnimation { from: 8; to: 1.4; duration: 1200; easing.type: Easing.InOutQuad }
                    }
                }

                Text {
                    width: 260
                    text: "animated n"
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
                text: "n"
                color: "#cdd6f4"
                font.pixelSize: 13
            }
            Slider {
                id: nSlider
                width: 260
                from: 1.2
                to: 8
                value: 4
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: nSlider.value.toFixed(1)
                color: "#a6e3a1"
                font.pixelSize: 13
            }
        }
    }
}
