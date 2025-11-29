
#include "metadatamanagement.h"

MetadataManagement::MetadataManagement(QObject *parent)
    : QObject(parent), player(nullptr)
{
}

void MetadataManagement::setPlayer(QMediaPlayer *player)
{
    this->player = player;

    // Metadata in Qt6 appears only after mediaStatusChanged → LoadedMedia / BufferedMedia
    connect(player, &QMediaPlayer::mediaStatusChanged,
            this, &MetadataManagement::on_mediaStatusChanged);
}

QString MetadataManagement::albumTitle() const
{
    return m_albumTitle;
}

QString MetadataManagement::albumArtist() const
{
    return m_albumArtist;
}

QString MetadataManagement::albumName() const
{
    return m_albumName;
}

QString MetadataManagement::albumART() const
{
    return m_albumART;
}

void MetadataManagement::on_mediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::LoadedMedia ||
        status == QMediaPlayer::BufferedMedia)
    {
        on_metadataChanged();
    }
}

void MetadataManagement::on_metadataChanged()
{
    if (!player)
        return;

    // ---- Album Title ----
    m_albumTitle = player->metaData().stringValue(QMediaMetaData::Title);
    emit albumTitleChanged();

    // ---- Artist ----
    m_albumArtist = player->metaData().stringValue(QMediaMetaData::AlbumArtist);
    emit albumArtistChanged();

    // ---- Album Name ----
    m_albumName = player->metaData().stringValue(QMediaMetaData::AlbumTitle);
    emit albumNameChanged();

    // ---- Cover Art Extraction ----
    QImage image;

    QVariant coverArtVariant = player->metaData().value(QMediaMetaData::CoverArtImage);
    if (coverArtVariant.isValid()) {
        image = coverArtVariant.value<QImage>();
    }
    else {
        QVariant thumbVariant = player->metaData().value(QMediaMetaData::ThumbnailImage);
        if (thumbVariant.isValid()) {
            image = thumbVariant.value<QImage>();
        }
    }

    if (!image.isNull()) {

        QByteArray byteArray;
        QBuffer buffer(&byteArray);
        buffer.open(QIODevice::WriteOnly);
        image.save(&buffer, "PNG");

        m_albumART = "data:image/png;base64," + byteArray.toBase64();
        emit albumARTChanged();
        return;
    }

    // ---- Fallback ----
    m_albumART = "qrc:/icon/default_album.png";
    emit albumARTChanged();
}
