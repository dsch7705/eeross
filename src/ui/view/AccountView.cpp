#include "AccountView.h"
#include "ui_AccountView.h"

#include "../../api/LogoutService.h"

#include "../model/AccountModel.h"

AccountView::AccountView(QWidget* parent) : ui(new Ui::AccountView)
{
  ui->setupUi(this);

  connect(AccountModel::instance(), &AccountModel::modelChanged, this, &AccountView::updateView);

  connect(ui->logoutButton, &QPushButton::pressed, this, &AccountView::onLogoutPressed);
}

void AccountView::updateView()
{
  ui->nameLabel->setText(AccountModel::instance()->name());
  ui->phoneLabel->setText(AccountModel::instance()->phone());
  ui->emailLabel->setText(AccountModel::instance()->email());
}

void AccountView::onLogoutPressed()
{
  LogoutService::instance()->sendRequest();
}