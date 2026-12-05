#ifndef LSYSTEMMANAGER_H
#define LSYSTEMMANAGER_H

#include <string>
#include "lsystempreset.h"
#include <QString>

class lSystemManager {
private:
public:
    // Loads the preset named `name` from the presets file. Returns false if it isn't found or is invalid.
    bool loadPreset(const QString &path, const std::string &name);
    const systemPreset &preset() const { return m_preset; }

private:
    systemPreset m_preset;
    bool m_hasPreset = false;

};

#endif // LSYSTEMMANAGER_H
