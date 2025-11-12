#pragma once

#include "AuthenticatedRequest.h"

namespace Eero {

class AccountRequest : public AuthenticatedRequest {
 public:
  AccountRequest() : AuthenticatedRequest("/2.2/account") {}
};

}  // namespace Eero