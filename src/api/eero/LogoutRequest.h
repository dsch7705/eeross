#pragma once

#include "AuthenticatedRequest.h"

namespace Eero {

class LogoutRequest : public AuthenticatedRequest {
 public:
  LogoutRequest() : AuthenticatedRequest("/2.2/logout") {}
};

}  // namespace Eero