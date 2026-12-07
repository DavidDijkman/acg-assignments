#include "mainwindow.h"

#include "ui_mainwindow.h"

/**
 * @brief MainWindow::MainWindow Creates a new Main Window UI.
 * @param parent Qt parent widget.
 */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  qDebug() << "✓✓ MainWindow constructor";
  ui->setupUi(this);
  ui->subdivDegree->setRange(2, 3);  ui->subdivDegree->setValue(3);
  ui->subdivLevel->setRange(1, 64);  ui->subdivLevel->setValue(2);

  // Set some default UI values
  Settings& settings = ui->mainView->settings;
  ui->controlNetCheckBox->setChecked(settings.showNet);
  ui->subdivCurveCheckBox->setChecked(settings.showSubdivisionCurve);

  // Input restrictions for the Mask
  ui->subdivMask->setValidator(new QRegularExpressionValidator(
      QRegularExpression("(-?\\d+\\s)+(-?\\d+\\s?)")));

  // Initialise mask
  ui->mainView->subCurve.setMask(ui->subdivMask->text());
}

/**
 * @brief MainWindow::~MainWindow Deconstructs the main window.
 */
MainWindow::~MainWindow() {
  qDebug() << "✗✗ MainWindow destructor";
  delete ui;
}

// Don't worry about adding documentation for the UI-related functions.

void MainWindow::on_controlNetCheckBox_toggled(bool checked) {
  ui->mainView->settings.showNet = checked;
  ui->mainView->update();
}

void MainWindow::on_subdivCurveCheckBox_toggled(bool checked) {
  ui->mainView->settings.showSubdivisionCurve = checked;
  ui->mainView->update();
}

void MainWindow::on_netPresets_currentIndexChanged(int index) {
  if (ui->mainView->isValid()) {
    ui->mainView->subCurve.presetNet(index);
  }
  ui->mainView->updateBuffers();
}

void MainWindow::on_subdivMask_returnPressed() {
  ui->mainView->setMask(ui->subdivMask->text());
  ui->mainView->update();
}

void MainWindow::on_subdivLevel_valueChanged(int numSteps) {
  ui->mainView->setLevel(numSteps);
  ui->mainView->updateInfRange();
  ui->mainView->update();
}

void MainWindow::on_subdivDegree_valueChanged(int degree) {
  ui->mainView->setDegree(degree);
  ui->mainView->update();
}

void MainWindow::on_curvatureCheckBox_toggled(bool checked) {
  ui->mainView->setShowCurvature(checked);
  ui->mainView->update();
}

void MainWindow::on_cpuCheckBox_toggled(bool checked) {
  ui->mainView->setUseGPU(!checked);
  ui->mainView->update();
}



