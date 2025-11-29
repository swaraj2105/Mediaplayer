#ifndef METADATAMANAGEMENT_H
#define METADATAMANAGEMENT_H

#include <QObject>
#include <QMediaPlayer>
#include <QImage>
#include <QBuffer>
#include <QDebug>
#include <QMediaMetaData>

class MetadataManagement : public QObject
{
    Q_OBJECT

    // Exposed to QML
    Q_PROPERTY(QString albumTitle READ albumTitle NOTIFY albumTitleChanged)
    Q_PROPERTY(QString albumArtist READ albumArtist NOTIFY albumArtistChanged)
    Q_PROPERTY(QString albumName READ albumName NOTIFY albumNameChanged)
    Q_PROPERTY(QString albumART READ albumART NOTIFY albumARTChanged)

public:
    explicit MetadataManagement(QObject *parent = nullptr);

    void setPlayer(QMediaPlayer *player);

    QString albumTitle() const;
    QString albumArtist() const;
    QString albumName() const;
    QString albumART() const;

signals:
    // Notify signals for QML
    void albumTitleChanged();
    void albumArtistChanged();
    void albumNameChanged();
    void albumARTChanged();

private slots:
    void on_metadataChanged();
    void on_mediaStatusChanged(QMediaPlayer::MediaStatus status);

private:
    QMediaPlayer *player;

    QString m_albumTitle;
    QString m_albumArtist;
    QString m_albumName;
    QString m_albumART;
};

#endif // METADATAMANAGEMENT_H
