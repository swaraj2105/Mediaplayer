import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Mediaplayer

Rectangle {
    id: root
    radius: 20
    color: "#E3F1F9"
    border.color: "#C7D7E5"
    border.width: 1

    property int lastVolume: 100
    property bool isFavorite: false


    function formatTime(milliseconds)
    {
        var seconds = Math.floor(milliseconds / 1000)
        var minutes = Math.floor(seconds / 60)
        seconds = seconds % 60
        return (minutes < 10 ? "0" : "") +
                minutes + ":" + (seconds < 10 ? "0" : "") + seconds
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 15

        // ----------------------------
        //   TIME + SONG SLIDER
        // ----------------------------
        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter
            spacing: 15

            Text {
                text: formatTime(playerController.position)
                color: "#0A1A33"
                font.pixelSize: 14
            }

            Slider {
                id: progressSlider
                Layout.fillWidth: true
                from: 0
                to: playerController.duration
                value: playerController.position
                live:true

                height: 24//


                background: Rectangle {
                    x: 0
                    y: progressSlider.height / 2 - 3
                    width: progressSlider.width
                    height: 6
                    radius: 3
                    color: "#D0DCE5"   // groove color


                Rectangle {
                    width: progressSlider.visualPosition * parent.width
                    height: parent.height
                    radius: 3
                    color: "#2979FF"   // blue accent (same as play button)
                }
                }

                handle: Rectangle {
                    width: 14
                    height: 14
                    radius: 7
                    color: "#2979FF"          // match theme
                    border.color: "#1A1A1A10" // soft border
                    border.width: 1

                    anchors.verticalCenter: parent.verticalCenter
                }

                onMoved: playerController.setPosition(value)
            }

            Text {
                text: formatTime(playerController.duration)
                color: "#0A1A33"
                font.pixelSize: 14
            }
        }

        // ----------------------------
        //   MAIN CONTROL BUTTONS
        // ----------------------------
        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter
            spacing: 30

            // PLAYLIST BUTTON
            Button {
                id:listButton
                Layout.leftMargin: 70
                width: 45; height: 45
                background: Rectangle { color: "transparent"; radius: 22 }
                icon.source: "qrc:/icon/playlist.png"
                icon.color: iconColor
                onClicked: playlistView.visible = !playlistView.visible
            }

            Button {
                width: 45; height: 45
                background: Rectangle { color: "transparent"; radius: 22 }

                icon.source: {
                    if (playerController.playbackSpeed === 1.0) return "qrc:/icon/speed-1x.png"
                    if (playerController.playbackSpeed === 1.5) return "qrc:/icon/speed-1_5x.png"
                    return "qrc:/icon/speed-2x.png"
                }

                icon.color: iconColor

                onClicked: playerController.cycleSpeed()
            }


            Button {
                width: 45; height: 45
                background: Rectangle { color: "transparent"; radius: 22 }
                icon.source: isFavorite ? "qrc:/icon/heart (1).png" : "qrc:/icon/heart.png"
                icon.color: iconColor

                onClicked: {
                    isFavorite = !isFavorite
                }
            }

            // SHUFFLE BUTTON
            Button {
                id:shuffleButton
                width: 45; height: 45

               background: Rectangle { color: "transparent"; radius: 22 }

               icon.source: playlistManager.ShuffleMode ?
                                 "qrc:/icon/shuffle-on.png" :
                                 "qrc:/icon/shuffle.png"
                icon.color: playlistManager.ShuffleMode ? "#2979FF" : iconColor
                onClicked: playlistManager.toggleShuffle()
            }

            Button {
                width: 45; height: 45
                background: Rectangle { color: "transparent"; radius: 22 }
                icon.source: {
                        if (playlistManager.loopMode === 1) return "qrc:/icon/loop-all.png"
                        if (playlistManager.loopMode === 2) return "qrc:/icon/loop-one.png"
                        return "qrc:/icon/loop.png"
                    }

                icon.color: playlistManager.loopMode === 0 ? iconColor : "#2979FF"

                onClicked: playlistManager.nextLoopMode()
            }

            // PREVIOUS
            Button {
                id:prevButton
                Layout.leftMargin: 50
                width: 45; height: 45
                background: Rectangle { color: "transparent"; radius: 22 }
                icon.source: "qrc:/icon/back.png"
                icon.color: iconColor
                onClicked: playlistManager.prev()
            }

            // PLAY / PAUSE (BIG BUTTON)
            Button {
                width: 75; height: 75
                icon.width: 60
                icon.height: 60
                background: Rectangle {
                        color: "transparent"
                    }
                icon.source: playerController.isPlaying ?
                                 "qrc:/icon/pause.png" :
                                 "qrc:/icon/play.png"
                icon.color: "#2979FF"

                onClicked: {
                    if (playerController.isPlaying)
                        playerController.pause()
                    else
                        playerController.play()
                }
            }

            // NEXT
            Button {
                width: 45; height: 45
                background: Rectangle { color: "transparent"; radius: 22 }
                icon.source: "qrc:/icon/next.png"
                icon.color: iconColor
                onClicked: playlistManager.next()
            }

            // SPEAKER
            Button {
                id: speakerButton
                Layout.leftMargin : 50
                width: 45; height: 45

                icon.source: playerController.volume === 0 ? "qrc:/icon/mute.png" : "qrc:/icon/speaker-filled-audio-tool.png"
                background: Rectangle { color: "transparent"; radius: 22 }
                icon.color: iconColor

                onClicked : {
                    if (playerController.volume === 0) {
                        // Restore previous volume
                        playerController.setVolume(lastVolume)
                    } else {
                        // Save current volume and mute
                        lastVolume = playerController.volume
                        playerController.setVolume(0)
                    }
                }
            }

            // VOLUME SLIDER (Styled)
            Slider {
                id: volumeSlider
                Layout.preferredWidth: 150
                from: 0
                to: 100
                value: playerController.volume
                height: 24
                live: true

                // --- Groove + Fill (Same Style) ---
                background: Rectangle {
                    x: 0
                    y: volumeSlider.height / 2 - 3
                    width: volumeSlider.width
                    height: 6
                    radius: 3
                    color: "#D0DCE5"

                    Rectangle {
                        width: volumeSlider.visualPosition * parent.width
                        height: parent.height
                        radius: 3
                        color: "#2979FF"
                    }
                }

                // --- Handle (Same Style) ---
                handle: Rectangle {
                    width: 14
                    height: 14
                    radius: 7
                    color: "#2979FF"
                    border.color: "#1A1A1A10"
                    border.width: 1
                    anchors.verticalCenter: parent.verticalCenter
                }

                onMoved: playerController.setVolume(value)
            }


            Text {
                text: Math.round(volumeSlider.value)
                color: textColor
                font.pixelSize: 14
            }
        }

    }
}







