#ifndef PLAYLISTMODEL_H
#define PLAYLISTMODEL_H

#include <QObject>
#include <QAbstractListModel>
#include <QDir>
#include <QDebug>
#include <QFileInfo>
#include <QBuffer>
#include <QImage>
#include <QByteArray>
#include <QTextStream>

#include <taglib/fileref.h>
#include <taglib/tag.h>
#include <taglib/apetag.h>
#include <taglib/id3v2tag.h>
#include <taglib/mpegfile.h>
#include <taglib/attachedpictureframe.h>

struct SongItem {
    QString filePath;
    QString fileName;
    QString songTitle;
    QString songAlbum;
    QString songArtist;
    QString songImage;
};

class PlaylistModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        FilepathRole = Qt::UserRole + 1,
        FileNameRole,
        SongTitleRole,
        SongAlbumRole,
        SongArtistRole,
        SongImageRole
    };

    explicit PlaylistModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE QString getSongAt(int index) const;
    Q_INVOKABLE int songCount() const;
    Q_INVOKABLE void loadPlaylist(const QString &folderPath);

signals:
    void playlistUpdated();
    void currentIndexChanged(int index);

private:
    void populateModel(const QString &fileName);
    QString coverArtImage(const QString &fullPath);

    QList<SongItem> playlist;
    // QStringList songList;
    //QString songDir;
   // QString currentIndex ;
    QString songPath;
   //int m_currentIndex=0;
};

#endif // PLAYLISTMODEL_H


