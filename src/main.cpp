#include "Application.h"

#include <iostream>

void messageHandler(QtMsgType type, const QMessageLogContext& ctx, const QString& msg)
{
  QString typeStr;
  switch (type) {
    case QtInfoMsg:
      typeStr = "INFO";
      break;
    case QtDebugMsg:
      typeStr = "DEBUG";
      break;
    case QtWarningMsg:
      typeStr = "WARNING";
      break;
    case QtCriticalMsg:
      typeStr = "CRITICAL";
      break;
    case QtFatalMsg:
      typeStr = "FATAL";
      break;
  }

  QString typeColor;
  switch (type) {
    case QtInfoMsg:
      typeColor = "\033[92m";
      break;
    case QtDebugMsg:
      typeColor = "\033[94m";
      break;
    case QtWarningMsg:
      typeColor = "\033[93m";
      break;
    case QtCriticalMsg:
      typeColor = "\033[91m";
      break;
    case QtFatalMsg:
      typeColor = "\033[35m";
      break;
  }
  static const QString resetColor = "\033[0m";

  const char* file = ctx.file;
  const char* func = ctx.function;
  int line = ctx.line;

  QString output = QString("%1[%2]%3: \"%4\" in %5%6%7 at %8%9:%10%11")
                       .arg(typeColor)
                       .arg(typeStr)
                       .arg(resetColor)
                       .arg(msg)
                       .arg(typeColor)
                       .arg(func)
                       .arg(resetColor)
                       .arg(typeColor)
                       .arg(file)
                       .arg(line)
                       .arg(resetColor);

  if (type == QtInfoMsg || type == QtDebugMsg) {
    std::cout << output.toStdString() << std::endl;
  }
  else {
    std::cerr << output.toStdString() << std::endl;
  }
}

int main(int argc, char** argv)
{
  qInstallMessageHandler(messageHandler);

  QCoreApplication::setOrganizationName("eero");
  QCoreApplication::setApplicationName("eero-client");

  Application app(argc, argv);
  app.showMainWindow(false);

  return app.exec();
}