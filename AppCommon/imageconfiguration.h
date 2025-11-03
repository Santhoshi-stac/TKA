#ifndef IMAGECONFIGURATION_H
#define IMAGECONFIGURATION_H


#include <QDebug>
#include <QString>
#include <QList>
#include <QMap>
class Imageconfiguration
{
public:
    Imageconfiguration();
    QList<QString> tags;
    QList<QString> values;
    QMap<QString, QString> attributes;

    QString toString() const;
};
extern Imageconfiguration config;
#endif // IMAGECONFIGURATION_H
