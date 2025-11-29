#include "playlistmodel.h"
#include <QDebug>


PlaylistModel::PlaylistModel(QObject *parent)
    : QAbstractListModel(parent)
{

    loadPlaylist("C:/Users/HP/Music/");
   // m_currentIndex=0;
}

int PlaylistModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return playlist.count();
}

QVariant PlaylistModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= playlist.size())
        return QVariant();


    const SongItem &song = playlist.at(index.row());

    switch (role) {
    case FilepathRole: return song.filePath;
    case FileNameRole: return song.fileName;
    case SongTitleRole: return song.songTitle;
    case SongAlbumRole: return song.songAlbum;
    case SongArtistRole: return song.songArtist;
    case SongImageRole: return song.songImage;
    default: return QVariant();
    }
}

QHash<int, QByteArray> PlaylistModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[FilepathRole]   = "filePath";
    roles[FileNameRole]   = "fileName";
    roles[SongTitleRole]  = "songTitle";
    roles[SongAlbumRole]  = "songAlbum";
    roles[SongArtistRole] = "songArtist";
    roles[SongImageRole]  = "songImage";
    return roles;

}

QString PlaylistModel::getSongAt(int index) const
{
    return (index >= 0 && index < playlist.size())
    ? playlist.at(index).filePath
    : QString();

}

int PlaylistModel::songCount() const
{
    return playlist.size();
}

void PlaylistModel::loadPlaylist(const QString &folderPath)
{
    beginResetModel();
    playlist.clear();

    songPath = folderPath;

    QDir dir(songPath);
    QStringList files = dir.entryList({"*.mp3"}, QDir::Files);

    for (const QString &file : files)
        populateModel(file);

    endResetModel();
}

void PlaylistModel::populateModel(const QString &fileName)
{
    QString fullPath = songPath + fileName;

    QString title, artist, album;

    TagLib::FileRef file(fullPath.toUtf8().constData());
    if (!file.isNull() && file.tag()) {
        TagLib::Tag *tag = file.tag();
        title  = QString::fromStdString(tag->title().to8Bit());
        artist = QString::fromStdString(tag->artist().to8Bit());
        album  = QString::fromStdString(tag->album().to8Bit());
    }

    QString art = coverArtImage(fullPath);


    playlist.append({fullPath, fileName, title, album, artist, art});
}

QString PlaylistModel::coverArtImage(const QString &fullPath)
{
    TagLib::MPEG::File file(fullPath.toUtf8().constData());

    if (!file.isValid()) {
        qDebug() << "[AlbumArt] Invalid MP3:" << fullPath;
        return "qrc:/icon/default_album.png";
    }

    TagLib::ID3v2::Tag *tag = file.ID3v2Tag();
    if (!tag) {
        qDebug() << "[AlbumArt] No ID3v2 tag:" << fullPath;
        return "qrc:/icon/default_album.png";
    }

    auto frames = tag->frameList("APIC");
    if (frames.isEmpty()) {
        qDebug() << "[AlbumArt] No APIC frame:" << fullPath;
        return "qrc:/icon/default_album.png";
    }

    auto *picFrame = dynamic_cast<TagLib::ID3v2::AttachedPictureFrame *>(frames.front());
    if (!picFrame) {
        qDebug() << "[AlbumArt] APIC frame invalid:" << fullPath;
        return "qrc:/icon/default_album.png";
    }

    QByteArray data(picFrame->picture().data(), picFrame->picture().size());
    QImage img = QImage::fromData(data);
    if (img.isNull()) {
        qDebug() << "[AlbumArt] Image decode failed:" << fullPath;
        return "qrc:/icon/default_album.png";
    }

    QByteArray base64;
    QBuffer buffer(&base64);
    buffer.open(QIODevice::WriteOnly);
    img.save(&buffer, "PNG");

    return "data:image/png;base64," + base64.toBase64();
}
