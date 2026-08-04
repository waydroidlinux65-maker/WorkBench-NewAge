#ifndef WBFILEMANAGER_HPP
#define WBFILEMANAGER_HPP

#include <QString>
#include <QPoint>
#include <vector>
#include <QDir>

class WBIcon;

class WBFileManager
{

public:

    struct FileInfo
    {
        QString name;
        QString path;
        QString amigaPath;
        bool isDirectory;
        QString iconPath;
        QPoint position;
    };


    WBFileManager();


    std::vector<FileInfo> scanDirectory(
        const QString &path
    );


    std::vector<FileInfo> scanDirectoryWithIcons(
        const QString &path,
        const QString &iconBasePath = "../assets/icons/"
    );


    std::vector<FileInfo> scanAmigaDirectory(
        const QString &amigaPath,
        const QString &iconBasePath = "../assets/icons/"
    );


    QString getIconForFile(
        const QString &fileName,
        bool isDirectory,
        const QString &iconBasePath = "../assets/icons/"
    );


    QString getDefaultIconPath() const;


    bool isDirectory(
        const QString &path
    ) const;


    QString getParentDirectory(
        const QString &path
    ) const;


    QString getFileName(
        const QString &path
    ) const;


    QString getFileExtension(
        const QString &fileName
    ) const;


private:

    QString defaultIconPath;


    QString resolveIconPath(
        const QString &iconName,
        const QString &iconBasePath
    ) const;

};

#endif
