#pragma once

#include <QMainWindow>

class QStackedWidget;

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(QWidget* parent = nullptr);

 private:
  QStackedWidget* m_centralWidget;

 private slots:
  void onLoginDialogReady();

  void onLoginStatusChanged(int status);
};