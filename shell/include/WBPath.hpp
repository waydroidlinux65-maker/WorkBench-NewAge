#ifndef WBPATH_HPP
#define WBPATH_HPP

#include <QString>
#include <vector>


class WBPath
{

public:


    static QString normalize(
        const QString &path
    );


    static QString join(
        const QString &path1,
        const QString &path2
    );


    static QString join(
        const std::vector<QString> &parts
    );


    static QString getVolume(
        const QString &path
    );


    static QString getDirectory(
        const QString &path
    );


    static QString getFileName(
        const QString &path
    );


    static QString getBaseName(
        const QString &path
    );


    static QString getExtension(
        const QString &path
    );


    static bool isAbsolute(
        const QString &path
    );


    static bool isVolumePath(
        const QString &path
    );


    static QString removeVolume(
        const QString &path
    );


    static QString addTrailingSlash(
        const QString &path
    );


    static QString removeTrailingSlash(
        const QString &path
    );


    static QString getParentPath(
        const QString &path
    );

};


#endif
