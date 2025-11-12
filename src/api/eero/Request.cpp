#include "Request.h"

namespace Eero {
Request::Request(const QString& path) : QNetworkRequest(Hostname + path)
{
  setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/json");
}
}  // namespace Eero