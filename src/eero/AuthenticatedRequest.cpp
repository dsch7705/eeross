#include "AuthenticatedRequest.h"
#include "../Application.h"

#include <QSettings>

namespace Eero {
AuthenticatedRequest::AuthenticatedRequest(const QString& path) : Request(path)
{
  QSettings settings;
  setRawHeader("X-User-Token", settings.value("eero/userToken", "").toByteArray());
}
}  // namespace Eero