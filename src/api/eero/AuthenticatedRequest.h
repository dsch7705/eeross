#pragma once

#include "Request.h"

namespace Eero {

class AuthenticatedRequest : public Request {
 public:
  AuthenticatedRequest(const QString& path);
};

inline AuthenticatedRequest loginRequest() { return AuthenticatedRequest("/2.2/login"); }
inline AuthenticatedRequest logoutRequest() { return AuthenticatedRequest("/2.2/logout"); }
inline AuthenticatedRequest loginVerifyRequest() { return AuthenticatedRequest("/2.2/login/verify"); }
inline AuthenticatedRequest accountRequest() { return AuthenticatedRequest("/2.2/account"); }
inline AuthenticatedRequest pushDeviceRequest() { return AuthenticatedRequest("/2.2/account/pushdevices"); }

}  // namespace Eero