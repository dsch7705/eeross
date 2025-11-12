#include "Application.h"

int main(int argc, char** argv)
{
  QCoreApplication::setOrganizationName("eero");
  QCoreApplication::setApplicationName("eero-client");

  Application app(argc, argv);
  app.showMainWindow(false);

  return app.exec();
}