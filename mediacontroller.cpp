#include "mediacontroller.h"


MediaController::MediaController(MetadataManagement *meta, PlaylistManager *listmanager, QObject *parent)
    : QObject{parent}
{
    m_position = 0;
    m_duration = 0;

    player = new QMediaPlayer(this);//
    audioOutput = new QAudioOutput(this);//

    metaManager = meta;
    this->listmanager = listmanager;

    metaManager->setPlayer(player);
    listmanager->setPlayer(player);

    connect(player,&QMediaPlayer::positionChanged,this,&MediaController::on_positionchanged);
    connect(player,&QMediaPlayer::durationChanged,this,&MediaController::on_durationchanged);
    connect(player, &QMediaPlayer::playbackStateChanged,this, &MediaController::on_playbackStateChanged);


    player->setAudioOutput(audioOutput);

    audioOutput->setVolume(1.0);

    m_volume = 0.1;
    emit volumeChanged();

    m_isplaying = 0;
    emit playingChanged();

    player->setPlaybackRate(m_speed);

}

void MediaController::play()
{
    player->play();
    m_isplaying = 1;
    emit playingChanged();
}

void MediaController::pause()
{
    player->pause();
    m_isplaying = 0;
    emit playingChanged();
}

void MediaController::on_positionchanged(qint64 position)
{
    if (m_position == position) return;

    m_position = position;//
    emit positionChanged();
}

void MediaController::on_durationchanged(qint64 duration)
{
   // setDuration(duration);
    if (m_duration == duration) return;
    m_duration = duration;
    emit durationChanged();
}

void MediaController::setDuration(int newDuration)
{
    if (m_duration == newDuration)
        return;

    m_duration = newDuration;
    emit durationChanged();
}

void MediaController::cycleSpeed()
{
    if (m_speed == 1.0)
        m_speed = 1.5;
    else if (m_speed == 1.5)
        m_speed = 2.0;
    else
        m_speed = 1.0;

    player->setPlaybackRate(m_speed);
    emit playbackSpeedChanged();
}

void MediaController::setPosition(int newPosition)
{
    if (m_position == newPosition) return;
    m_position = newPosition;
    //player->setPosition(newPosition);
    emit positionChanged();
}

int MediaController::volume() const
{
    return audioOutput->volume() * 100;
   // return static_cast<int>(audioOutput->volume() * 100);//
}

void MediaController::setVolume(int value)
{
    float v = value / 100.0f;
    audioOutput->setVolume(v);
    emit volumeChanged();
}

void MediaController::on_playbackStateChanged(QMediaPlayer::PlaybackState state)
{
    bool newState = (state == QMediaPlayer::PlayingState);

    if (m_isplaying != newState) {
        m_isplaying = newState;
        emit playingChanged();
    }
}


