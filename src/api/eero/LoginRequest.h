#pragma once

#include "Request.h"

namespace Eero {

class LoginRequest : public Request {
 public:
  LoginRequest() : Request("/2.2/login") {}
};

}  // namespace Eero