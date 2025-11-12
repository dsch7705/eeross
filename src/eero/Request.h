#pragma once

#include <QtNetwork/QNetworkRequest>

namespace Eero {

static const QString Hostname = "https://api-user.e2ro.com";

class Request : public QNetworkRequest {
 public:
  Request(const QString& path);
};

}  // namespace Eero