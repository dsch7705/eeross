#include "MainView.h"
#include "ui_MainView.h"

#include "NetworkView.h"

#include "AccountView.h"

MainView::MainView(QWidget* parent) : QWidget(parent), ui(new Ui::MainView)
{
  ui->setupUi(this);

  auto setStackView = [this](auto view) { ui->stackedWidget->setCurrentWidget(view); };

  auto networkView = new NetworkView;
  ui->stackedWidget->addWidget(networkView);
  connect(ui->networksButton, &QPushButton::pressed, [=] { setStackView(networkView); });

  auto accountView = new AccountView;
  ui->stackedWidget->addWidget(accountView);
  connect(ui->accountButton, &QPushButton::pressed, [=] { setStackView(accountView); });
}