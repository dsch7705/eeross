#pragma once

#include "Request.h"

namespace Eero {

class AuthenticatedRequest : public Request {
 public:
  AuthenticatedRequest(const QString& path);
};

}  // namespace Eero