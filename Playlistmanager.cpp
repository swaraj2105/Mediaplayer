#include "playlistmanager.h"
#include <QRandomGenerator>

PlaylistManager::PlaylistManager(PlaylistModel *model,QObject *parent)
    :QObject(parent),playlistModel(model)
//player(nullptr),shuffleMode(false),loopMode(0)

{
    connect(playlistModel,&PlaylistModel::currentIndexChanged,this,&PlaylistManager::setSongIndex);
}

void PlaylistManager::setPlayer(QMediaPlayer *player)
{
    this->player = player;

    if (playlistModel->songCount() > 0)
        player->setSource(playlistModel->getSongAt(0));

    connect(player,&QMediaPlayer::mediaStatusChanged,this,&PlaylistManager::onMediaStatusChanged);
}

int PlaylistManager::currentIndex() const
{
    return m_currentIndex;
}

void PlaylistManager::setCurrentIndex(int index)
{
    if (!playlistModel || index < 0 || index >= playlistModel->songCount())
        return;

    if (m_currentIndex == index) return;

    setSongIndex(index);
}

QString PlaylistManager::currentSongImage() const
{
    if (!playlistModel)
        return "qrc:/icon/default_album.png";   // <-- use your default image

    int index = m_currentIndex;

    if (index < 0 || index >= playlistModel->songCount())
        return "qrc:/icon/default_album.png";

    QString img = playlistModel->data(
                                   playlistModel->index(index),
                                   PlaylistModel::SongImageRole
                                   ).toString();

    if (img.isEmpty())
        return "qrc:/icon/default_album.png";

    return img;
}


void PlaylistManager::toggleShuffle()
{
    m_shuffleMode = !m_shuffleMode;
    emit shuffleModeChanged();
}

void PlaylistManager::nextLoopMode()
{
    m_loopMode = (m_loopMode + 1) % 3;
    emit loopModeChanged();
}

void PlaylistManager::next()
{
    if (!playlistModel || !player) return;

    int Count = playlistModel->songCount();
    if (Count == 0) return;

    int nextIndex = 0;

    if (m_shuffleMode)
    {
        nextIndex = QRandomGenerator::global()->bounded(Count);
    }
    else if (m_loopMode == LoopOne)
    {
        nextIndex = m_currentIndex;      // repeat same
    }
    else
    {
        nextIndex = (m_currentIndex +1) % Count;  // go forwar
    }

    setSongIndex(nextIndex);
}

void PlaylistManager::prev()
{
    if (!playlistModel || !player) return;

    int Count = playlistModel->songCount();
    if (Count == 0) return;

    int prevIndex = m_currentIndex - 1;
    if (prevIndex < 0)
        prevIndex = Count - 1;

    setSongIndex(prevIndex);
}

void PlaylistManager::setSongIndex(int index)
{
    if (!player || !playlistModel) return;
    if (index < 0 || index >= playlistModel->songCount()) return;

    m_currentIndex = index;

    QString song = playlistModel->getSongAt(index);
    player->setSource(song);
    //player->setSource(QUrl::fromLocalFile(song));
    player->play();

    emit currentIndexChanged();
    emit songChanged(song);
}


void PlaylistManager::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        // advance depending on loopMode
        if (m_loopMode == LoopOne)
        {
            // repeat same
            player->setPosition(0);
            player->play();
        }
        else
        {
            // default: go to next
            next();
        }
    }
}

