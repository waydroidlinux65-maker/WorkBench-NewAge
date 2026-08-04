#include "WBFileManager.hpp"
#include "WBDisk.hpp"
#include "WBPath.hpp"

#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QStringList>
#include <QDebug>


WBFileManager::WBFileManager()
{
    defaultIconPath = "./assets/icons/system.png";
}


std::vector<WBFileManager::FileInfo> WBFileManager::scanDirectory(
    const QString &path
)
{
    std::vector<FileInfo> files;

    QDir dir(path);

    if(!dir.exists())
    {
        return files;
    }

    dir.setFilter(QDir::AllEntries | QDir::NoDotAndDotDot);
    dir.setSorting(QDir::DirsFirst | QDir::Name);

    QFileInfoList entries = dir.entryInfoList();

    int x = 40;
    int y = 80;
    const int iconSpacing = 80;
    const int iconsPerRow = 8;

    for(const QFileInfo &entry : entries)
    {
        FileInfo info;

        info.name = entry.fileName();
        info.path = entry.absoluteFilePath();
        info.amigaPath = info.path;
        info.isDirectory = entry.isDir();
        info.iconPath = getIconForFile(info.name, info.isDirectory);
        info.position = QPoint(x, y);

        files.push_back(info);

        x += iconSpacing;

        if((files.size() % iconsPerRow) == 0)
        {
            x = 40;
            y += iconSpacing;
        }
    }

    return files;
}


std::vector<WBFileManager::FileInfo> WBFileManager::scanDirectoryWithIcons(
    const QString &path,
    const QString &iconBasePath
)
{
    std::vector<FileInfo> files;

    QDir dir(path);

    if(!dir.exists())
    {
        return files;
    }

    dir.setFilter(QDir::AllEntries | QDir::NoDotAndDotDot);
    dir.setSorting(QDir::DirsFirst | QDir::Name);

    QFileInfoList entries = dir.entryInfoList();

    int x = 40;
    int y = 80;
    const int iconSpacing = 80;
    const int iconsPerRow = 8;

    for(const QFileInfo &entry : entries)
    {
        FileInfo info;

        info.name = entry.fileName();
        info.path = entry.absoluteFilePath();
        info.amigaPath = info.path;
        info.isDirectory = entry.isDir();
        info.iconPath = getIconForFile(info.name, info.isDirectory, iconBasePath);
        info.position = QPoint(x, y);

        files.push_back(info);

        x += iconSpacing;

        if((files.size() % iconsPerRow) == 0)
        {
            x = 40;
            y += iconSpacing;
        }
    }

    return files;
}


std::vector<WBFileManager::FileInfo> WBFileManager::scanAmigaDirectory(
    const QString &amigaPath,
    const QString &iconBasePath
)
{
    std::vector<FileInfo> files;

    QString hostPath = WBDisk::getInstance().getHostPathFromAmigaPath(amigaPath);

    qDebug() << "scanAmigaDirectory:" << amigaPath << "-> hostPath:" << hostPath;


    if(hostPath.isEmpty())
    {
        qDebug() << "ERROR: hostPath is empty for" << amigaPath;

        return files;
    }


    QDir dir(hostPath);


    qDebug() << "QDir path:" << dir.path() << "exists:" << dir.exists();


    if(!dir.exists())
    {
        qDebug() << "ERROR: Directory does not exist:" << hostPath;

        return files;
    }


    dir.setFilter(QDir::AllEntries | QDir::NoDotAndDotDot);
    dir.setSorting(QDir::DirsFirst | QDir::Name);

    QFileInfoList entries = dir.entryInfoList();


    qDebug() << "Found" << entries.size() << "entries in" << hostPath;


    int x = 40;
    int y = 80;
    const int iconSpacing = 80;
    const int iconsPerRow = 8;

    QString volume = WBPath::getVolume(amigaPath);
    QString relativePath = WBPath::removeVolume(amigaPath);


    for(const QFileInfo &entry : entries)
    {
        FileInfo info;

        info.name = entry.fileName();
        info.path = entry.absoluteFilePath();
        info.amigaPath = volume + relativePath + "/" + info.name;
        info.isDirectory = entry.isDir();
        info.iconPath = getIconForFile(info.name, info.isDirectory, iconBasePath);
        info.position = QPoint(x, y);

        files.push_back(info);

        x += iconSpacing;

        if((files.size() % iconsPerRow) == 0)
        {
            x = 40;
            y += iconSpacing;
        }
    }


    qDebug() << "Returning" << files.size() << "files";

    return files;
}


QString WBFileManager::getIconForFile(
    const QString &fileName,
    bool isDirectory,
    const QString &iconBasePath
)
{

    if(isDirectory)
    {
        QString iconName = "folder.png";

        QString resolved = resolveIconPath(iconName, iconBasePath);

        if(!resolved.isEmpty())
        {
            return resolved;
        }

        return defaultIconPath;
    }


    QString extension = getFileExtension(fileName).toLower();


    if(extension == "png" || extension == "jpg" || extension == "jpeg" || extension == "gif" || extension == "bmp")
    {
        QString iconName = "image.png";

        QString resolved = resolveIconPath(iconName, iconBasePath);

        if(!resolved.isEmpty())
        {
            return resolved;
        }
    }

    if(extension == "txt" || extension == "md" || extension == "csv")
    {
        QString iconName = "document.png";

        QString resolved = resolveIconPath(iconName, iconBasePath);

        if(!resolved.isEmpty())
        {
            return resolved;
        }
    }

    if(extension == "cpp" || extension == "hpp" || extension == "h" || extension == "c")
    {
        QString iconName = "code.png";

        QString resolved = resolveIconPath(iconName, iconBasePath);

        if(!resolved.isEmpty())
        {
            return resolved;
        }
    }

    if(extension == "exe" || extension == "bin")
    {
        QString iconName = "executable.png";

        QString resolved = resolveIconPath(iconName, iconBasePath);

        if(!resolved.isEmpty())
        {
            return resolved;
        }
    }


    return defaultIconPath;
}


QString WBFileManager::getDefaultIconPath() const
{
    return defaultIconPath;
}


bool WBFileManager::isDirectory(
    const QString &path
) const
{
    QFileInfo info(path);

    return info.isDir();
}


QString WBFileManager::getParentDirectory(
    const QString &path
) const
{
    QFileInfo info(path);

    return info.absolutePath();
}


QString WBFileManager::getFileName(
    const QString &path
) const
{
    QFileInfo info(path);

    return info.fileName();
}


QString WBFileManager::getFileExtension(
    const QString &fileName
) const
{
    int dotIndex = fileName.lastIndexOf('.');

    if(dotIndex > 0 && dotIndex < fileName.length() - 1)
    {
        return fileName.mid(dotIndex + 1);
    }

    return "";
}


QString WBFileManager::resolveIconPath(
    const QString &iconName,
    const QString &iconBasePath
) const
{
    QDir iconDir(iconBasePath);

    if(iconDir.exists(iconName))
    {
        return iconDir.absoluteFilePath(iconName);
    }

    return "";
}
