#pragma once

#include "AuthenticatedRequest.h"

namespace Eero {

class LoginVerifyRequest : public AuthenticatedRequest {
 public:
  LoginVerifyRequest() : AuthenticatedRequest("/2.2/login/verify") {}
};

}  // namespace Eero