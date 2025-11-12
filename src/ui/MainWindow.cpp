#include "MainWindow.h"
#include "LoginView.h"

#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
  resize(800, 600);
  setWindowTitle("eero Client");

  m_centralWidget = new QStackedWidget(this);

  m_centralWidget->addWidget(new LoginView);

  setCentralWidget(m_centralWidget);
}