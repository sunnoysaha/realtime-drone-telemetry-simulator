#pragma once
#include <QMainWindow>
#include <QMetaType> 
#include <memory>
#include "../core/DroneModel.h"
#include "../core/DroneSimulator.h"
#include "../core/IDroneObserver.h"
#include "../core/DroneState.h" 

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public IDroneObserver {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void onTelemetryUpdated(const DroneState& state) override;

signals:
    void telemetryArrived(const DroneState& state);

private slots:
    void applyTelemetry(const DroneState& state);
    void onStartStop();
    void onFailureToggled(bool on);
    void onStrategyChanged(int idx);

private:
    void updateUi(const DroneState& s);

    Ui::MainWindow *ui;
    std::shared_ptr<DroneModel> model_;
    std::unique_ptr<DroneSimulator> sim_;
    bool running_{false};
};