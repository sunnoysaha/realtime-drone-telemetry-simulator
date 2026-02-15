#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "../core/DroneSimulatorFactory.h"
#include "../core/Strategies.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model_(std::make_shared<DroneModel>())
{
    ui->setupUi(this);

    ui->comboStrategy->addItem("RandomWalk");
    ui->comboStrategy->addItem("Hover");

    connect(ui->btnStartStop, &QPushButton::clicked, this, &MainWindow::onStartStop);
    connect(ui->chkFailure, &QCheckBox::toggled, this, &MainWindow::onFailureToggled);
    connect(ui->comboStrategy, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onStrategyChanged);

    // // Observer -> emit Qt signal -> applyTelemetry in UI thread
    // connect(this, &MainWindow::telemetryArrived, this, &MainWindow::applyTelemetry);

    connect(this, &MainWindow::telemetryArrived,
        this, &MainWindow::applyTelemetry,
        Qt::QueuedConnection);

    model_->addObserver(this);

    // create simulator (Factory)
    sim_ = DroneSimulatorFactory::create(model_, "RandomWalk");
    updateUi(model_->state());
}

MainWindow::~MainWindow() {
    if (sim_) sim_->stop();
    model_->removeObserver(this);
    delete ui;
}

void MainWindow::onTelemetryUpdated(const DroneState& state) {
    // called from worker thread -> push to UI thread safely
    emit telemetryArrived(state);
}

void MainWindow::applyTelemetry(const DroneState& state) {
    updateUi(state);
}

void MainWindow::updateUi(const DroneState& s) {
    ui->lblDroneId->setText(QString::number(s.droneId));
    ui->lblLat->setText(QString::number(s.latitude, 'f', 6));
    ui->lblLon->setText(QString::number(s.longitude, 'f', 6));
    ui->lblAlt->setText(QString::number(s.altitude, 'f', 1));
    ui->lblHeading->setText(QString::number(s.headingDeg, 'f', 1));
    ui->lblSpeed->setText(QString::number(s.speedMps, 'f', 2));
    ui->lblBattery->setText(QString::number(s.batteryPct, 'f', 1) + "%");
    ui->lblGps->setText(QString::fromStdString(to_string(s.gpsFix)));
}

void MainWindow::onStartStop() {
    if (!sim_) return;

    running_ = !running_;
    if (running_) {
        sim_->start();
        ui->btnStartStop->setText("Stop");
    } else {
        sim_->stop();
        ui->btnStartStop->setText("Start");
    }
}

void MainWindow::onFailureToggled(bool on) {
    if (sim_) sim_->setFailureMode(on);
}

void MainWindow::onStrategyChanged(int idx) {
    if (!sim_) return;
    const QString name = ui->comboStrategy->itemText(idx);
    if (name == "Hover") {
        sim_->setStrategy(std::make_unique<HoverStrategy>());
    } else {
        sim_->setStrategy(std::make_unique<RandomWalkStrategy>());
    }
}