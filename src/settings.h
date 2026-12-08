#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>

struct Settings {
    std::string sceneFilePath;
    int shapeParameter1 = 5;
    int shapeParameter2 = 5;

    float nearPlane = 1;
    float farPlane = 10;

    int density = 10;
    float life = 1.f;

    int iterations = 6;

    bool bloomEnabled = false;
    bool toneMappingEnabled = false;
    bool asciiEnabled = false;
    bool asciiColor = true;
    float exposure = 0.5f;
    float bloomThreshold = 1.0f;
    float bloomIntensity = 0.6f;
    int asciiCellSize = 8;

    bool perPixelFilter = false;
    bool kernelBasedFilter = false;
    bool extraCredit1 = false;
    bool extraCredit2 = false;
    bool extraCredit3 = false;
    bool extraCredit4 = false;
};


// The global Settings object, will be initialized by MainWindow
extern Settings settings;

#endif // SETTINGS_H
