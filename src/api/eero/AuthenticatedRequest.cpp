#include "AuthenticatedRequest.h"

#include "Application.h"

#include <QSettings>

namespace Eero {
AuthenticatedRequest::AuthenticatedRequest(const QString& path) : Request(path)
{
  setRawHeader("X-User-Token", Application::instance()->userToken().toUtf8());
}
}  // namespace Eero