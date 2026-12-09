#include "mainwindow.h"
#include "settings.h"

#include <QHBoxLayout>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QSettings>
#include <QLabel>
#include <QGroupBox>
#include <iostream>

void MainWindow::initialize() {
    realtime = new Realtime;
    aspectRatioWidget = new AspectRatioWidget(this);
    aspectRatioWidget->setAspectWidget(realtime, 3.f/4.f);
    QHBoxLayout *hLayout = new QHBoxLayout; // horizontal alignment
    QVBoxLayout *vLayout = new QVBoxLayout(); // vertical alignment
    vLayout->setAlignment(Qt::AlignTop);

    // Scroll: claude generated start
    auto *sidebar = new QWidget;
    sidebar->setLayout(vLayout);
    auto *scroll = new QScrollArea;
    scroll->setWidget(sidebar);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setFixedWidth(300);
    hLayout->addWidget(scroll);
    // claude generated end

    hLayout->addWidget(aspectRatioWidget, 1);
    this->setLayout(hLayout);

    auto header = [vLayout](const QString &text) {
        auto *label = new QLabel(text);
        QFont font = label->font();
        font.setBold(true);
        font.setPointSize(font.pointSize() + 2);
        label->setFont(font);
        vLayout->addSpacing(10);
        vLayout->addWidget(label);
    };

    header(tr("Scene"));
    uploadFile = new QPushButton(tr("Load Scene"));
    vLayout->addWidget(uploadFile);
    connectUploadFile();

    // Tessellation and camera controls (from Project 5)
    p1Slider = new QSlider(Qt::Horizontal);
    p1Slider->setRange(1, 25);
    p1Box = new QSpinBox();
    p1Box->setRange(1, 25);
    p2Slider = new QSlider(Qt::Horizontal);
    p2Slider->setRange(1, 25);
    p2Box = new QSpinBox();
    p2Box->setRange(1, 25);

    nearSlider = new QSlider(Qt::Horizontal); // hundredths
    nearSlider->setRange(1, 1000);
    nearBox = new QDoubleSpinBox();
    nearBox->setRange(0.01, 10.0);
    nearBox->setSingleStep(0.1);
    farSlider = new QSlider(Qt::Horizontal); // hundredths
    farSlider->setRange(1000, 10000);
    farBox = new QDoubleSpinBox();
    farBox->setRange(10.0, 100.0);
    farBox->setSingleStep(0.1);

    // Initial values come from settings; set before connecting so nothing fires early
    p1Slider->setValue(settings.shapeParameter1);
    p1Box->setValue(settings.shapeParameter1);
    p2Slider->setValue(settings.shapeParameter2);
    p2Box->setValue(settings.shapeParameter2);
    nearSlider->setValue(qRound(settings.nearPlane * 100.0));
    nearBox->setValue(settings.nearPlane);
    farSlider->setValue(qRound(settings.farPlane * 100.0));
    farBox->setValue(settings.farPlane);

    auto addRow = [vLayout](const QString &label, QWidget *slider, QWidget *box) {
        auto *row = new QHBoxLayout();
        row->addWidget(slider);
        row->addWidget(box);
        vLayout->addWidget(new QLabel(label));
        vLayout->addLayout(row);
    };
    addRow(tr("Shape Parameter 1"), p1Slider, p1Box);
    addRow(tr("Shape Parameter 2"), p2Slider, p2Box);
    header(tr("Camera"));
    addRow(tr("Near Plane"), nearSlider, nearBox);
    addRow(tr("Far Plane"), farSlider, farBox);

    connectParam1();
    connectParam2();
    connectNear();
    connectFar();

    auto toggle =[this, vLayout](const QString &label, bool &setting) {
        auto *box = new QCheckBox(label);
        box->setChecked(setting);
        vLayout->addWidget(box);
        connect(box, &QCheckBox::toggled, this, [this, &setting](bool value) {
            setting = value;
            realtime->settingsChanged();
        });
    };
    auto slider = [this, vLayout](const QString &label, int min, int max, int scale, auto &setting) {
        auto *control = new QSlider(Qt::Horizontal);
        control->setRange(min, max);
        control->setValue(qRound(double(setting) * scale));
        auto *box = new QDoubleSpinBox();
        box->setDecimals(scale == 1 ? 0 : 2);
        box->setRange(double(min) / scale, double(max) / scale);
        box->setSingleStep(scale == 1 ? 1.0 : 0.1);
        box->setValue(double(setting));
        auto *row = new QHBoxLayout();
        row->addWidget(control);
        row->addWidget(box);
        vLayout->addWidget(new QLabel(label));
        vLayout->addLayout(row);
        connect(control, &QSlider::valueChanged, this, [this, &setting, scale, box](int value) {
            setting = float(value) / scale;
            QSignalBlocker blocker(box);
            box->setValue(double(value) / scale);
            realtime->settingsChanged();
        });
        connect(box, &QDoubleSpinBox::valueChanged, this, [this, &setting, scale, control](double value) {
            setting = static_cast<std::remove_reference_t<decltype(setting)>>(value);
            QSignalBlocker blocker(control);
            control->setValue(qRound(value * scale));
            realtime->settingsChanged();
        });
    };

    header(tr("Depth Shading"));
    slider(tr("Strength"), 0, 100, 100, settings.depthDim);
    slider(tr("Start Distance"), 0, 2000, 100, settings.depthNear);
    slider(tr("End Distance"), 0, 2000, 100, settings.depthFar);

    header(tr("Post-processing"));
    toggle(tr("Bloom"), settings.bloomEnabled);
    slider(tr("Bloom Threshold"), 0, 1000, 100, settings.bloomThreshold);
    slider(tr("Bloom Intensity"), 0, 300, 100, settings.bloomIntensity);
    toggle(tr("Tone Mapping"), settings.toneMappingEnabled);
    slider(tr("Exposure"), 1, 400, 100, settings.exposure);

    header(tr("ASCII"));
    toggle(tr("ASCII"), settings.asciiEnabled);
    slider(tr("ASCII Cell Size"), 4, 32, 1, settings.asciiCellSize);
    toggle(tr("ASCII Color"), settings.asciiColor);
    slider(tr("ASCII Contrast"), 20, 150, 100, settings.asciiContrast);
    slider(tr("ASCII Max Glyph"), 1, 9, 1, settings.asciiMaxGlyph);

    // // Create labels in sidebox
    // QFont font;
    // font.setPointSize(12);
    // font.setBold(true);

    // QLabel *tesselation_label = new QLabel(); // Parameters label
    // tesselation_label->setText("Tesselation");
    // tesselation_label->setFont(font);

    // QLabel *camera_label = new QLabel(); // Camera label
    // camera_label->setText("Camera");
    // camera_label->setFont(font);

    // QLabel *particles_label = new QLabel(); // particles label
    // particles_label->setText("Particles");
    // particles_label->setFont(font);

    // // From old Project 6
    // // QLabel *filters_label = new QLabel(); // Filters label
    // // filters_label->setText("Filters");
    // // filters_label->setFont(font);

    // QLabel *ec_label = new QLabel(); // Extra Credit label
    // ec_label->setText("Extra Credit");
    // ec_label->setFont(font);

    // QLabel *param1_label = new QLabel(); // Parameter 1 label
    // param1_label->setText("Parameter 1:");
    // QLabel *param2_label = new QLabel(); // Parameter 2 label
    // param2_label->setText("Parameter 2:");

    // QLabel *near_label = new QLabel(); // Near plane label
    // near_label->setText("Near Plane:");
    // QLabel *far_label = new QLabel(); // Far plane label
    // far_label->setText("Far Plane:");

    // QLabel *density_label = new QLabel(); // particle density label
    // density_label->setText("Density:");
    // QLabel *life_label = new QLabel(); // particle life label
    // life_label->setText("Life:");

    // QLabel *iteration_label = new QLabel(); // particle density label
    // iteration_label->setText("Iterations:");

    // // From old Project 6
    // // // Create checkbox for per-pixel filter
    // // filter1 = new QCheckBox();
    // // filter1->setText(QStringLiteral("Per-Pixel Filter"));
    // // filter1->setChecked(false);
    // // // Create checkbox for kernel-based filter
    // // filter2 = new QCheckBox();
    // // filter2->setText(QStringLiteral("Kernel-Based Filter"));
    // // filter2->setChecked(false);

    // // Create file uploader for scene file
    // uploadFile = new QPushButton();
    // uploadFile->setText(QStringLiteral("Upload Scene File"));

    // saveImage = new QPushButton();
    // saveImage->setText(QStringLiteral("Save Image"));

    // // Creates the boxes containing the parameter sliders and number boxes
    // QGroupBox *p1Layout = new QGroupBox(); // horizonal slider 1 alignment
    // QHBoxLayout *l1 = new QHBoxLayout();
    // QGroupBox *p2Layout = new QGroupBox(); // horizonal slider 2 alignment
    // QHBoxLayout *l2 = new QHBoxLayout();

    // // Create slider controls to control parameters
    // p1Slider = new QSlider(Qt::Orientation::Horizontal); // Parameter 1 slider
    // p1Slider->setTickInterval(1);
    // p1Slider->setMinimum(1);
    // p1Slider->setMaximum(25);
    // p1Slider->setValue(1);

    // p1Box = new QSpinBox();
    // p1Box->setMinimum(1);
    // p1Box->setMaximum(25);
    // p1Box->setSingleStep(1);
    // p1Box->setValue(1);

    // p2Slider = new QSlider(Qt::Orientation::Horizontal); // Parameter 2 slider
    // p2Slider->setTickInterval(1);
    // p2Slider->setMinimum(1);
    // p2Slider->setMaximum(25);
    // p2Slider->setValue(1);

    // p2Box = new QSpinBox();
    // p2Box->setMinimum(1);
    // p2Box->setMaximum(25);
    // p2Box->setSingleStep(1);
    // p2Box->setValue(1);

    // // Adds the slider and number box to the parameter layouts
    // l1->addWidget(p1Slider);
    // l1->addWidget(p1Box);
    // p1Layout->setLayout(l1);

    // l2->addWidget(p2Slider);
    // l2->addWidget(p2Box);
    // p2Layout->setLayout(l2);

    // // Creates the boxes containing the camera sliders and number boxes
    // QGroupBox *nearLayout = new QGroupBox(); // horizonal near slider alignment
    // QHBoxLayout *lnear = new QHBoxLayout();
    // QGroupBox *farLayout = new QGroupBox(); // horizonal far slider alignment
    // QHBoxLayout *lfar = new QHBoxLayout();

    // // Create slider controls to control near/far planes
    // nearSlider = new QSlider(Qt::Orientation::Horizontal); // Near plane slider
    // nearSlider->setTickInterval(1);
    // nearSlider->setMinimum(1);
    // nearSlider->setMaximum(1000);
    // nearSlider->setValue(10);

    // nearBox = new QDoubleSpinBox();
    // nearBox->setMinimum(0.01f);
    // nearBox->setMaximum(10.f);
    // nearBox->setSingleStep(0.1f);
    // nearBox->setValue(0.1f);

    // farSlider = new QSlider(Qt::Orientation::Horizontal); // Far plane slider
    // farSlider->setTickInterval(1);
    // farSlider->setMinimum(1000);
    // farSlider->setMaximum(10000);
    // farSlider->setValue(10000);

    // farBox = new QDoubleSpinBox();
    // farBox->setMinimum(10.f);
    // farBox->setMaximum(100.f);
    // farBox->setSingleStep(0.1f);
    // farBox->setValue(100.f);

    // // Adds the slider and number box to the parameter layouts
    // lnear->addWidget(nearSlider);
    // lnear->addWidget(nearBox);
    // nearLayout->setLayout(lnear);

    // lfar->addWidget(farSlider);
    // lfar->addWidget(farBox);
    // farLayout->setLayout(lfar);

    // // Creates the boxes containing the camera sliders and number boxes
    // QGroupBox *densityLayout = new QGroupBox(); // horizonal density slider alignment
    // QHBoxLayout *lDensity = new QHBoxLayout();
    // QGroupBox *lifeLayout = new QGroupBox(); // horizonal life slider alignment
    // QHBoxLayout *lLife = new QHBoxLayout();

    // // Create slider controls to control particle density and lifespan
    // densitySlider = new QSlider(Qt::Orientation::Horizontal); // density slider
    // densitySlider->setTickInterval(1);
    // densitySlider->setMinimum(1);
    // densitySlider->setMaximum(1000);
    // densitySlider->setValue(10);

    // densityBox = new QSpinBox();
    // densityBox->setMinimum(1);
    // densityBox->setMaximum(1000);
    // densityBox->setSingleStep(1);
    // densityBox->setValue(10);

    // lifeSlider = new QSlider(Qt::Orientation::Horizontal); // life slider (hundredths of a second)
    // lifeSlider->setTickInterval(1);
    // lifeSlider->setMinimum(10);
    // lifeSlider->setMaximum(1000);
    // lifeSlider->setValue(100);

    // lifeBox = new QDoubleSpinBox();
    // lifeBox->setMinimum(0.1);
    // lifeBox->setMaximum(10.0);
    // lifeBox->setSingleStep(0.1);
    // lifeBox->setValue(1.0);

    // // Adds the slider and number box to the parameter layouts
    // lDensity->addWidget(densitySlider);
    // lDensity->addWidget(densityBox);
    // densityLayout->setLayout(lDensity);

    // lLife->addWidget(lifeSlider);
    // lLife->addWidget(lifeBox);
    // lifeLayout->setLayout(lLife);

    // // Creates the boxes containing the iteration sldier and box
    // QGroupBox *iterationLayout = new QGroupBox(); // horizonal density slider alignment
    // QHBoxLayout *lIteration = new QHBoxLayout();

    // // Create slider controls to control iteration count
    // iterationSlider = new QSlider(Qt::Orientation::Horizontal);
    // iterationSlider->setTickInterval(1);
    // iterationSlider->setMinimum(1);
    // iterationSlider->setMaximum(8);
    // iterationSlider->setValue(10);

    // iterationBox = new QSpinBox();
    // iterationBox->setMinimum(1);
    // iterationBox->setMaximum(8);
    // iterationBox->setSingleStep(1);
    // iterationBox->setValue(10);

    // // Adds the slider and number box to the parameter layouts
    // lIteration->addWidget(iterationSlider);
    // lIteration->addWidget(iterationBox);
    // iterationLayout->setLayout(lIteration);

    // // Extra Credit:
    // ec1 = new QCheckBox();
    // ec1->setText(QStringLiteral("Extra Credit 1"));
    // ec1->setChecked(false);

    // ec2 = new QCheckBox();
    // ec2->setText(QStringLiteral("Extra Credit 2"));
    // ec2->setChecked(false);

    // ec3 = new QCheckBox();
    // ec3->setText(QStringLiteral("Extra Credit 3"));
    // ec3->setChecked(false);

    // ec4 = new QCheckBox();
    // ec4->setText(QStringLiteral("Extra Credit 4"));
    // ec4->setChecked(false);

    // vLayout->addWidget(uploadFile);
    // vLayout->addWidget(saveImage);

    // vLayout->addWidget(tesselation_label);
    // vLayout->addWidget(param1_label);
    // vLayout->addWidget(p1Layout);
    // vLayout->addWidget(param2_label);
    // vLayout->addWidget(p2Layout);

    // vLayout->addWidget(camera_label);
    // vLayout->addWidget(near_label);
    // vLayout->addWidget(nearLayout);
    // vLayout->addWidget(far_label);
    // vLayout->addWidget(farLayout);

    // vLayout->addWidget(particles_label);
    // vLayout->addWidget(density_label);
    // vLayout->addWidget(densityLayout);
    // vLayout->addWidget(life_label);
    // vLayout->addWidget(lifeLayout);

    // vLayout->addWidget(iteration_label);
    // vLayout->addWidget(iterationLayout);

    // // From old Project 6
    // // vLayout->addWidget(filters_label);
    // // vLayout->addWidget(filter1);
    // // vLayout->addWidget(filter2);

    // // Extra Credit:
    // vLayout->addWidget(ec_label);
    // vLayout->addWidget(ec1);
    // vLayout->addWidget(ec2);
    // vLayout->addWidget(ec3);
    // vLayout->addWidget(ec4);

    // connectUIElements();

    // // Set default values of 5 for tesselation parameters
    // onValChangeP1(5);
    // onValChangeP2(5);

    // // Set default values for near and far planes
    // onValChangeNearBox(0.1f);
    // onValChangeFarBox(10.f);

    // // Set default values for particles
    // onValChangeDensityBox(10);
    // onValChangeLifeBox(1.f);

    // // Set default values for iterations
    // onValChangeIterationBox(1);
}

void MainWindow::finish() {
    realtime->finish();
    delete(realtime);
}

void MainWindow::connectUIElements() {
    // From old Project 6
    //connectPerPixelFilter();
    //connectKernelBasedFilter();
    connectUploadFile();
    connectSaveImage();

    connectParam1();
    connectParam2();

    connectNear();
    connectFar();

    connectDensity();
    connectLife();

    connectIterations();

    connectExtraCredit();
}


// From old Project 6
// void MainWindow::connectPerPixelFilter() {
//     connect(filter1, &QCheckBox::clicked, this, &MainWindow::onPerPixelFilter);
// }
// void MainWindow::connectKernelBasedFilter() {
//     connect(filter2, &QCheckBox::clicked, this, &MainWindow::onKernelBasedFilter);
// }

void MainWindow::connectUploadFile() {
    connect(uploadFile, &QPushButton::clicked, this, &MainWindow::onUploadFile);
}

void MainWindow::connectSaveImage() {
    connect(saveImage, &QPushButton::clicked, this, &MainWindow::onSaveImage);
}

void MainWindow::connectParam1() {
    connect(p1Slider, &QSlider::valueChanged, this, &MainWindow::onValChangeP1);
    connect(p1Box, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &MainWindow::onValChangeP1);
}

void MainWindow::connectParam2() {
    connect(p2Slider, &QSlider::valueChanged, this, &MainWindow::onValChangeP2);
    connect(p2Box, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &MainWindow::onValChangeP2);
}

void MainWindow::connectNear() {
    connect(nearSlider, &QSlider::valueChanged, this, &MainWindow::onValChangeNearSlider);
    connect(nearBox, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onValChangeNearBox);
}

void MainWindow::connectFar() {
    connect(farSlider, &QSlider::valueChanged, this, &MainWindow::onValChangeFarSlider);
    connect(farBox, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onValChangeFarBox);
}

void MainWindow::connectDensity() {
    connect(densitySlider, &QSlider::valueChanged, this, &MainWindow::onValChangeDensitySlider);
    connect(densityBox, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &MainWindow::onValChangeDensityBox);
}

void MainWindow::connectLife() {
    connect(lifeSlider, &QSlider::valueChanged, this, &MainWindow::onValChangeLifeSlider);
    connect(lifeBox, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onValChangeLifeBox);
}

void MainWindow::connectIterations() {
    connect(iterationSlider, &QSlider::valueChanged, this, &MainWindow::onValChangeIterationSlider);
    connect(iterationBox, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &MainWindow::onValChangeIterationBox);
}

void MainWindow::connectExtraCredit() {
    connect(ec1, &QCheckBox::clicked, this, &MainWindow::onExtraCredit1);
    connect(ec2, &QCheckBox::clicked, this, &MainWindow::onExtraCredit2);
    connect(ec3, &QCheckBox::clicked, this, &MainWindow::onExtraCredit3);
    connect(ec4, &QCheckBox::clicked, this, &MainWindow::onExtraCredit4);
}

// From old Project 6
// void MainWindow::onPerPixelFilter() {
//     settings.perPixelFilter = !settings.perPixelFilter;
//     realtime->settingsChanged();
// }
// void MainWindow::onKernelBasedFilter() {
//     settings.kernelBasedFilter = !settings.kernelBasedFilter;
//     realtime->settingsChanged();
// }

void MainWindow::onUploadFile() {
    // Get abs path of scene file
    // QString configFilePath = QFileDialog::getOpenFileName(this, tr("Upload File"),
    //                                                       QDir::currentPath()
    //                                                           .append(QDir::separator())
    //                                                           .append("scenefiles")
    //                                                           .append(QDir::separator())
    //                                                           .append("realtime")
    //                                                           .append(QDir::separator())
    //                                                           .append("required"), tr("Scene Files (*.json)"));

    QString configFilePath = QFileDialog::getOpenFileName(
        this, tr("Load Scene"), QStringLiteral("scenefiles"), tr("Scene Files (*.json)"));

    if (configFilePath.isEmpty()) {
        std::cout << "Failed to load null scenefile." << std::endl;
        return;
    }

    settings.sceneFilePath = configFilePath.toStdString();

    std::cout << "Loaded scenefile: \"" << configFilePath.toStdString() << "\"." << std::endl;

    realtime->sceneChanged();
}

void MainWindow::onSaveImage() {
    if (settings.sceneFilePath.empty()) {
        std::cout << "No scene file loaded." << std::endl;
        return;
    }
    std::string sceneName = settings.sceneFilePath.substr(0, settings.sceneFilePath.find_last_of("."));
    sceneName = sceneName.substr(sceneName.find_last_of("/")+1);
    QString filePath = QFileDialog::getSaveFileName(this, tr("Save Image"),
                                                    QDir::currentPath()
                                                        .append(QDir::separator())
                                                        .append("student_outputs")
                                                        .append(QDir::separator())
                                                        .append("realtime")
                                                        .append(QDir::separator())
                                                        .append("required")
                                                        .append(QDir::separator())
                                                        .append(sceneName), tr("Image Files (*.png)"));
    std::cout << "Saving image to: \"" << filePath.toStdString() << "\"." << std::endl;
    realtime->saveViewportImage(filePath.toStdString());
}

void MainWindow::onValChangeP1(int newValue) {
    p1Slider->setValue(newValue);
    p1Box->setValue(newValue);
    settings.shapeParameter1 = p1Slider->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeP2(int newValue) {
    p2Slider->setValue(newValue);
    p2Box->setValue(newValue);
    settings.shapeParameter2 = p2Slider->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeNearSlider(int newValue) {
    //nearSlider->setValue(newValue);
    nearBox->setValue(newValue/100.f);
    settings.nearPlane = nearBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeFarSlider(int newValue) {
    //farSlider->setValue(newValue);
    farBox->setValue(newValue/100.f);
    settings.farPlane = farBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeNearBox(double newValue) {
    nearSlider->setValue(qRound(newValue*100.0));
    //nearBox->setValue(newValue);
    settings.nearPlane = nearBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeFarBox(double newValue) {
    farSlider->setValue(qRound(newValue*100.0));
    //farBox->setValue(newValue);
    settings.farPlane = farBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeDensitySlider(int newValue) {
    densityBox->setValue(newValue);
    settings.density = newValue;
    realtime->settingsChanged();
}

void MainWindow::onValChangeLifeSlider(int newValue) {
    //farSlider->setValue(newValue);
    lifeBox->setValue(newValue/100.f);
    settings.life = lifeBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeDensityBox(int newValue) {
    densitySlider->setValue(newValue);
    settings.density = newValue;
    realtime->settingsChanged();
}

void MainWindow::onValChangeLifeBox(double newValue) {
    lifeSlider->setValue(int(newValue*100.f));
    //farBox->setValue(newValue);
    settings.life = lifeBox->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeIterationSlider(int newValue) {
    iterationBox->setValue(newValue);
    settings.iterations = iterationSlider->value();
    realtime->settingsChanged();
}

void MainWindow::onValChangeIterationBox(int newValue) {
    iterationSlider->setValue(newValue);
    settings.iterations = iterationBox->value();
    realtime->settingsChanged();
}

// Extra Credit:

void MainWindow::onExtraCredit1() {
    settings.extraCredit1 = !settings.extraCredit1;
    realtime->settingsChanged();
}

void MainWindow::onExtraCredit2() {
    settings.extraCredit2 = !settings.extraCredit2;
    realtime->settingsChanged();
}

void MainWindow::onExtraCredit3() {
    settings.extraCredit3 = !settings.extraCredit3;
    realtime->settingsChanged();
}

void MainWindow::onExtraCredit4() {
    settings.extraCredit4 = !settings.extraCredit4;
    realtime->settingsChanged();
}