/*
Name: Swaraj S patil
Date: 2025-11-26
Description:A customizable media player application that supports audio playback.
It features an intuitive UI with controls for play, pause, next, previous,shuffle,loop,speed, volume, and playlists.
The player supports multiple file formats and offers smooth, high-quality playback.
Designed for efficiency, it provides a seamless multimedia experience across devices.
*/
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "mediacontroller.h"
#include "metadatamanagement.h"
#include "playlistmanager.h"
#include "playlistmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    // C++ backend objects
    PlaylistModel songModel;
    PlaylistManager playlistManager(&songModel);
    MetadataManagement metaManager;
    MediaController mediaController(&metaManager, &playlistManager);

    // Expose to QML
    engine.rootContext()->setContextProperty("playerController", &mediaController);
    engine.rootContext()->setContextProperty("metaManager", &metaManager);
    engine.rootContext()->setContextProperty("playlistManager", &playlistManager);
    engine.rootContext()->setContextProperty("playlistmodel", &songModel);


    // Load QML
    engine.loadFromModule("Mediaplayer", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}



