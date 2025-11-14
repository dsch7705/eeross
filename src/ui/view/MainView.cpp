#include "MainView.h"
#include "ui_MainView.h"

#include "AccountView.h"

MainView::MainView(QWidget* parent) : QWidget(parent), ui(new Ui::MainView)
{
  ui->setupUi(this);

  AccountView* accountView = new AccountView;
  ui->stackedWidget->addWidget(accountView);
}