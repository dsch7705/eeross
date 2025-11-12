#include "AccountView.h"
#include "ui_AccountView.h"

AccountView::AccountView(QWidget* parent) : QWidget(parent), ui(new Ui::AccountView)
{
  ui->setupUi(this);
}