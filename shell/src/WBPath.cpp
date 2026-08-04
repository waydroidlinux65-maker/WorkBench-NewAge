#include "WBPath.hpp"

#include <QStringList>


QString WBPath::normalize(
    const QString &path
)
{

    if(path.isEmpty())
    {
        return path;
    }


    QString normalized = path;


    normalized.replace('\\', '/');



    if(normalized.endsWith('/'))
    {
        normalized.chop(1);
    }


    return normalized;
}



QString WBPath::join(
    const QString &path1,
    const QString &path2
)
{

    if(path1.isEmpty())
    {
        return normalize(path2);
    }

    if(path2.isEmpty())
    {
        return normalize(path1);
    }


    QString result = path1;


    if(!result.endsWith('/'))
    {
        result += '/';
    }


    if(path2.startsWith('/'))
    {
        result += path2.mid(1);
    }
    else
    {
        result += path2;
    }


    return normalize(result);
}



QString WBPath::join(
    const std::vector<QString> &parts
)
{

    if(parts.empty())
    {
        return QString();
    }


    QString result = parts[0];


    for(size_t i = 1; i < parts.size(); ++i)
    {
        result = join(result, parts[i]);
    }


    return normalize(result);
}



QString WBPath::getVolume(
    const QString &path
)
{

    QString normalized = normalize(path);


    int colonIndex = normalized.indexOf(':');


    if(colonIndex >= 0)
    {
        return normalized.left(colonIndex + 1);
    }


    return QString();
}



QString WBPath::getDirectory(
    const QString &path
)
{

    QString normalized = normalize(path);


    QString volume = getVolume(normalized);


    if(!volume.isEmpty())
    {
        normalized = normalized.mid(volume.length());
    }


    int lastSlash = normalized.lastIndexOf('/');


    if(lastSlash >= 0)
    {
        return volume + normalized.left(lastSlash);
    }


    return volume;
}



QString WBPath::getFileName(
    const QString &path
)
{

    QString normalized = normalize(path);


    QString volume = getVolume(normalized);


    if(!volume.isEmpty())
    {
        normalized = normalized.mid(volume.length());
    }


    int lastSlash = normalized.lastIndexOf('/');


    if(lastSlash >= 0 && lastSlash < normalized.length() - 1)
    {
        return normalized.mid(lastSlash + 1);
    }


    return normalized;
}



QString WBPath::getBaseName(
    const QString &path
)
{

    QString fileName = getFileName(path);


    int lastDot = fileName.lastIndexOf('.');


    if(lastDot >= 0)
    {
        return fileName.left(lastDot);
    }


    return fileName;
}



QString WBPath::getExtension(
    const QString &path
)
{

    QString fileName = getFileName(path);


    int lastDot = fileName.lastIndexOf('.');


    if(lastDot >= 0 && lastDot < fileName.length() - 1)
    {
        return fileName.mid(lastDot + 1);
    }


    return QString();
}



bool WBPath::isAbsolute(
    const QString &path
)
{

    if(path.isEmpty())
    {
        return false;
    }


    QString normalized = normalize(path);


    return isVolumePath(normalized) || normalized.startsWith('/');
}



bool WBPath::isVolumePath(
    const QString &path
)
{

    if(path.isEmpty())
    {
        return false;
    }


    int colonIndex = path.indexOf(':');


    return colonIndex >= 0;
}



QString WBPath::removeVolume(
    const QString &path
)
{

    QString volume = getVolume(path);


    if(volume.isEmpty())
    {
        return path;
    }


    return path.mid(volume.length());
}



QString WBPath::addTrailingSlash(
    const QString &path
)
{

    QString normalized = normalize(path);


    if(!normalized.endsWith('/'))
    {
        return normalized + '/';
    }


    return normalized;
}



QString WBPath::removeTrailingSlash(
    const QString &path
)
{

    QString normalized = normalize(path);


    if(normalized.endsWith('/'))
    {
        return normalized.left(normalized.length() - 1);
    }


    return normalized;
}



QString WBPath::getParentPath(
    const QString &path
)
{

    QString directory = getDirectory(path);


    if(directory.isEmpty())
    {
        return QString();
    }


    return directory;
}
