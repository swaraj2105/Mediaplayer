import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Mediaplayer

Rectangle {
    id: container
    Layout.fillWidth: true
    Layout.fillHeight: true
    color: "transparent"

    RowLayout {
        anchors.fill: parent
        anchors.margins: 30
        spacing: 40

        // -----------------------------------
        //   SONG DETAILS (RIGHT)
        // -----------------------------------
        ColumnLayout {
            id: infoBox
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 30

            Text {
                text: metaManager.albumTitle === "" ? "Unknown Title" : metaManager.albumTitle
                font.pixelSize: 20
                font.bold: true
                color: "#0b152e"
                wrapMode: Text.WordWrap
            }

            Text {
                text: metaManager.albumArtist === "" ? "Unknown Artist" : metaManager.albumArtist
                font.pixelSize: 15
                color: "#2c3e50"
                wrapMode: Text.WordWrap
            }

            Text {
                text: metaManager.albumName === "" ? "" : metaManager.albumName
                font.pixelSize: 14
                color: "#5c6b7a"
                wrapMode: Text.WordWrap
            }
        }

        // -----------------------------------
        //   ALBUM ART (LEFT)
        // -----------------------------------
        Rectangle {
            id: coverBox
            width: Math.min(parent.width * 0.28, 320)
            height: width
            radius: 18
            color: "#07284A"

            Image {
                anchors.fill: parent
                anchors.margins: 10
                fillMode: Image.PreserveAspectFit
                source: metaManager.albumART
                asynchronous: false
                cache: false
            }
        }
    }
}
