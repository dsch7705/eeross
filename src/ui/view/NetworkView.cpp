#include "NetworkView.h"
#include "ui_NetworkView.h"

#include "AccountView.h"

NetworkView::NetworkView(QWidget* parent) : QWidget(parent), ui(new Ui::NetworkView)
{
  ui->setupUi(this);
}