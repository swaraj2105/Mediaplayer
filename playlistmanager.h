#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include "playlistmodel.h"

class PlaylistManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex NOTIFY currentIndexChanged FINAL)
    Q_PROPERTY(int loopMode READ loopMode NOTIFY loopModeChanged)
    Q_PROPERTY(bool ShuffleMode READ ShuffleMode NOTIFY shuffleModeChanged)


public:
    explicit PlaylistManager(PlaylistModel *model, QObject *parent = nullptr);

    void setPlayer(QMediaPlayer *player);

    int currentIndex() const;
    void setCurrentIndex(int index);

    Q_INVOKABLE QString currentSongImage() const;


    bool ShuffleMode() const { return m_shuffleMode; }
     Q_INVOKABLE void toggleShuffle();

    enum LoopMode {
        LoopOff = 0,
        LoopAll = 1,
        LoopOne = 2
    };
    Q_ENUM(LoopMode)

    int loopMode() const { return m_loopMode; }
    Q_INVOKABLE void nextLoopMode();

    Q_INVOKABLE void next();
    Q_INVOKABLE void prev();

private:
    void setSongIndex(int index);

private slots:
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);

signals:
    void currentIndexChanged();
    void shuffleModeChanged();
    void loopModeChanged();
    void songChanged(QString songPath);

private:
    PlaylistModel *playlistModel;
    QMediaPlayer *player;

    bool m_shuffleMode = false;
    int m_loopMode = LoopOff;
    int m_currentIndex = 0;
};

#endif // PLAYLISTMANAGER_H


