#include "imageconfiguration.h"

Imageconfiguration::Imageconfiguration()
{

}
QString Imageconfiguration::toString() const {
    QString result;
    for (int i = 0; i < tags.size(); ++i) {
        result += tags[i] + " : " + values[i] + "\n";
    }

    for (auto it = attributes.begin(); it != attributes.end(); ++it) {
        result += "Attribute - " + it.key() + " : " + it.value() + "\n";
    }

    return result;
}
