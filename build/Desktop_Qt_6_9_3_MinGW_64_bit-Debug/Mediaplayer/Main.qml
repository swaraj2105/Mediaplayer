import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import Mediaplayer

Window {
    id: root
    visible: true
    width: 1280
    height: 760
    color: "#E8EEF5"          // main background (updated)
    title: "SP_Music Player"

    property string activeButton: ""

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        Rectangle {
            id: topArea
            Layout.fillWidth: true
            Layout.preferredHeight: parent.height * 0.62
            radius: 18
            color: "#E3EDF5"       // top section background (updated)
            border.color: "#C9D7E3"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 22
                spacing: 20

                // PLAYLIST (left) - hidden by default
                ListView {
                    id: playlistView
                    visible: true
                    Layout.preferredWidth: 300
                    Layout.fillHeight: true
                    clip: true
                    model: playlistmodel
                    spacing: 8



                    property int hoveredIndex: -1
                    property int playingIndex: playlistManager.currentIndex

                    delegate: Rectangle {
                        width: parent.width
                        height: 60
                        radius: 8

                        color: {
                            if (playlistView.playingIndex === index)
                                return "#343434";          // playing now
                            //else if (playlistView.hoveredIndex === index)
                            //  return "#C0C0C0";          // mouse hover
                            else
                                return "#90A1B9";        // default
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 10

                            Image {
                                id:icon
                                width: 40
                                height: 40
                                source: "c:/qt/Mediaplayer/icon"
                                fillMode: Image.PreserveAspectFit
                            }

                            Column {
                                spacing: 2

                                Text {
                                    text: songTitle !== "" ? songTitle : fileName
                                    font.pixelSize: 10
                                    font.bold: true
                                    color: "#FFFFFF"
                                    elide: Text.ElideRight
                                }
                                Text {
                                    text: songArtist !== "" ? songArtist : "unknown Artist"
                                    font.pixelSize: 6
                                    color: "#FFFFFF"
                                    elide: Text.ElideRight
                                }
                                Text {
                                    text: songAlbum !== "" ? songAlbum : "unknown Album"
                                    font.pixelSize: 6
                                    color: "#FFFFFF"
                                    elide: Text.ElideRight
                                }
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: {
                                playlistManager.setSongIndex(index)
                                playlistView.playingIndex = index
                            }
                            onEntered: playlistView.hoveredIndex = index
                            onExited: playlistView.hoveredIndex = -1
                        }
                    }
                }

                // ============================
                // RIGHT SIDE : SONG IMAGE + DETAILS
                // ============================
                RowLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 20

                    // Song Details
                    MediaData {
                        id: mediaData
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                    }

                    // -------------------------------
                    // SONG IMAGE (REAL MP3 IMAGE)
                    // -------------------------------
                    Rectangle {
                        id: rightSongImageBox
                        width: 300
                        height: 300
                        radius: 12
                        color: "transparent"
                        border.color: "#C7D7E5"

                        Image {
                            id: albumArt
                            anchors.centerIn: parent
                            width: parent.width
                            height: parent.height
                            fillMode: Image.PreserveAspectCrop
                            smooth: true
                            source: playlistManager.currentSongImage()
                        }
                    }
                }
            }
        }
        // Bottom control area
        PlayerControl {
            Layout.fillWidth: true
            //Layout.preferredHeight: parent.height * 0.25
            Layout.fillHeight: true
        }
    }
}


