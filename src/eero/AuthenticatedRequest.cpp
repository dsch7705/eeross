#include "AuthenticatedRequest.h"
#include "../Application.h"

namespace Eero {
AuthenticatedRequest::AuthenticatedRequest(const QString& path) : Request(path)
{
  setRawHeader("X-User-Token", Application::instance()->userToken());
}
}  // namespace Eero