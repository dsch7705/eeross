#include "AccountView.h"
#include "ui_AccountView.h"

#include "api/eero/LogoutService.h"

#include "ui/model/AccountModel.h"

AccountView::AccountView(QWidget* parent) : ui(new Ui::AccountView)
{
  ui->setupUi(this);

  connect(AccountModel::instance(), &AccountModel::modelChanged, this, &AccountView::updateView);

  connect(ui->logoutButton, &QPushButton::pressed, this, &AccountView::onLogoutPressed);
}

void AccountView::updateView_impl()
{
  auto modelData = AccountModel::instance()->data();
  ui->nameLabel->setText(modelData.name);
  ui->phoneLabel->setText(modelData.phone);
  ui->emailLabel->setText(modelData.email);
}

void AccountView::onLogoutPressed()
{
  LogoutService::instance()->sendRequest();
}