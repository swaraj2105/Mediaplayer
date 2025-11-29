#ifndef MEDIACONTROLLER_H
#define MEDIACONTROLLER_H

#include <QObject>
#include <QQmlEngine>
#include <QMediaPlayer>
#include <QAudioOutput>

#include "metadatamanagement.h"
#include "playlistmanager.h"

class MediaController : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(qint64 position READ position WRITE setPosition NOTIFY positionChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(int volume READ volume WRITE setVolume NOTIFY volumeChanged)
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY playingChanged)
    Q_PROPERTY(double playbackSpeed READ playbackSpeed NOTIFY playbackSpeedChanged)


public:
    explicit MediaController(MetadataManagement *meta, PlaylistManager *listmanager,QObject *parent = nullptr);

    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void setVolume(int value);

    qint64 position() const { return m_position; }
    void setPosition(int newPosition);

    qint64 duration() const { return m_duration; }
    void setDuration(int newDuration);

    double playbackSpeed() const { return m_speed; }
    Q_INVOKABLE void cycleSpeed();

    int volume() const;

    bool isPlaying() const { return m_isplaying; }

signals:
    void positionChanged();
    void durationChanged();
    void volumeChanged();
    void playingChanged();
    void playbackSpeedChanged();

private slots:
    void on_positionchanged(qint64 position);
    void on_durationchanged(qint64 duration);
    void on_playbackStateChanged(QMediaPlayer::PlaybackState state);

private:
    QMediaPlayer *player;
    QAudioOutput *audioOutput;
    PlaylistManager *listmanager;
    MetadataManagement *metaManager;

    qint64 m_position = 0;
    qint64 m_duration = 0;
    bool m_isplaying = false;
    int m_volume = 100;
    double m_speed = 1.0;
};

#endif // MEDIACONTROLLER_H





