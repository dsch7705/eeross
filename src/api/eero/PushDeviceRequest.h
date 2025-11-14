#pragma once

#include "AuthenticatedRequest.h"

namespace Eero {

class PushDeviceRequest : public AuthenticatedRequest {
 public:
  PushDeviceRequest() : AuthenticatedRequest("/2.2/account/pushdevices") {}
};

}  // namespace Eero