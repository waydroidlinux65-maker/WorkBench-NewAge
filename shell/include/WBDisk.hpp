#ifndef WBDISK_HPP
#define WBDISK_HPP

#include <QString>
#include <QMap>
#include <vector>


class WBDisk
{

public:


    struct VolumeInfo
    {
        QString name;
        QString hostPath;
        bool isReadOnly;
        bool isRemovable;
    };


    WBDisk();


    void registerVolume(
        const QString &volumeName,
        const QString &hostPath,
        bool isReadOnly = false,
        bool isRemovable = false
    );


    void unregisterVolume(
        const QString &volumeName
    );


    QString getHostPath(
        const QString &volumeName
    ) const;


    QString getHostPathFromAmigaPath(
        const QString &amigaPath
    ) const;


    QStringList getVolumeNames() const;


    bool hasVolume(
        const QString &volumeName
    ) const;


    VolumeInfo getVolumeInfo(
        const QString &volumeName
    ) const;


    static WBDisk &getInstance();


private:


    QMap<QString, VolumeInfo> volumes;

};


#endif
