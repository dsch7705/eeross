set(CLIENT_LOGIC
  main.cpp
  Application.cpp
  Application.h
  Singleton.h
  )

set(CLIENT_UI
  ui/LoginDialog.ui
  ui/view/LoginView.ui
  ui/view/AccountView.ui

  ui/MainWindow.cpp
  ui/MainWindow.h
  ui/LoginDialog.cpp
  ui/LoginDialog.h

  ui/view/View.h
  ui/view/LoginView.cpp
  ui/view/LoginView.h
  ui/view/MainView.cpp
  ui/view/MainView.h
  ui/view/AccountView.cpp
  ui/view/AccountView.h
  
  ui/model/Model.h
  ui/model/AccountModel.cpp
  ui/model/AccountModel.h)

set(EERO_API
  api/eero/Request.cpp
  api/eero/Request.h
  api/eero/AuthenticatedRequest.cpp
  api/eero/AuthenticatedRequest.h
  
  api/Service.cpp
  api/Service.h
  api/AccountService.cpp
  api/AccountService.h
  api/LoginService.cpp
  api/LoginService.h
  api/LoginVerifyService.cpp
  api/LoginVerifyService.h
  api/LogoutService.cpp
  api/LogoutService.h
  api/PushDeviceService.h
  api/PushDeviceService.cpp)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(eero-client ${CLIENT_LOGIC} ${CLIENT_UI} ${EERO_API})
target_link_libraries(eero-client PRIVATE Qt6::Core Qt6::Widgets Qt6::Network)
target_include_directories(eero-client PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(ASAN)
  target_compile_options(eero-client PRIVATE -fsanitize=address)
  target_link_options(eero-client PRIVATE -fsanitize=address)
endif()