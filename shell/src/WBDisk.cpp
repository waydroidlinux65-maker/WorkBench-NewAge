#include "WBDisk.hpp"
#include "WBPath.hpp"

#include <QDir>


WBDisk::WBDisk()
{

}



void WBDisk::registerVolume(
    const QString &volumeName,
    const QString &hostPath,
    bool isReadOnly,
    bool isRemovable
)
{

    VolumeInfo info;

    info.name = volumeName;
    info.hostPath = QDir(hostPath).absolutePath();
    info.isReadOnly = isReadOnly;
    info.isRemovable = isRemovable;


    volumes[volumeName] = info;
}



void WBDisk::unregisterVolume(
    const QString &volumeName
)
{

    volumes.remove(volumeName);
}



QString WBDisk::getHostPath(
    const QString &volumeName
) const
{

    auto it = volumes.find(volumeName);


    if(it != volumes.end())
    {
        return it->hostPath;
    }


    return QString();
}



QString WBDisk::getHostPathFromAmigaPath(
    const QString &amigaPath
) const
{

    QString volume = WBPath::getVolume(amigaPath);


    if(volume.isEmpty())
    {
        return QString();
    }


    QString hostPath = getHostPath(volume);


    if(hostPath.isEmpty())
    {
        return QString();
    }


    QString relativePath = WBPath::removeVolume(amigaPath);


    if(relativePath.isEmpty() || relativePath == "/")
    {
        return hostPath;
    }


    return WBPath::join(hostPath, relativePath);
}



QStringList WBDisk::getVolumeNames() const
{

    return volumes.keys();
}



bool WBDisk::hasVolume(
    const QString &volumeName
) const
{

    return volumes.contains(volumeName);
}



WBDisk::VolumeInfo WBDisk::getVolumeInfo(
    const QString &volumeName
) const
{

    auto it = volumes.find(volumeName);


    if(it != volumes.end())
    {
        return it.value();
    }


    return VolumeInfo();
}



WBDisk &WBDisk::getInstance()
{

    static WBDisk instance;

    return instance;
}
