set(CLIENT_LOGIC
  main.cpp
  Application.cpp
  Application.h
  Keychain.cpp
  Keychain.h
  Singleton.h)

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
  ui/view/NetworkView.cpp
  ui/view/NetworkView.h
  
  ui/model/Model.h
  ui/model/AccountModel.h
  ui/model/NetworkModel.h)

set(EERO_API
  api/eero/Request.cpp
  api/eero/Request.h
  api/eero/AuthenticatedRequest.cpp
  api/eero/AuthenticatedRequest.h
  
  api/eero/Service.cpp
  api/eero/Service.h
  api/eero/AccountService.cpp
  api/eero/AccountService.h
  api/eero/LoginService.cpp
  api/eero/LoginService.h
  api/eero/LoginVerifyService.cpp
  api/eero/LoginVerifyService.h
  api/eero/LogoutService.cpp
  api/eero/LogoutService.h
  api/eero/PushDeviceService.h
  api/eero/PushDeviceService.cpp
  api/eero/NetworkService.h
  api/eero/NetworkService.cpp)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME} ${CLIENT_LOGIC} ${CLIENT_UI} ${EERO_API})
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets Qt6::Network Qt6Keychain::Qt6Keychain)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(ASAN)
  target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=address)
  target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address)
endif()