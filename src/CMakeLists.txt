set(CLIENT_SRC
  main.cpp
  Application.cpp
  Application.h
  ui/MainWindow.cpp
  ui/MainWindow.h
  ui/LoginDialog.cpp
  ui/LoginDialog.h
  ui/LoginView.cpp
  ui/LoginView.h)

set(CLIENT_UI
  ui/MainWindow.ui
  ui/LoginDialog.ui
  ui/LoginView.ui)

set(EERO_SRC
  eero/Request.cpp
  eero/Request.h
  eero/AuthenticatedRequest.cpp
  eero/AuthenticatedRequest.h
  eero/LoginRequest.h
  eero/LoginVerifyRequest.h)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(eero-client ${CLIENT_SRC} ${CLIENT_UI} ${EERO_SRC})
target_link_libraries(eero-client PRIVATE Qt6::Core Qt6::Widgets Qt6::Network)
target_include_directories(eero-client PRIVATE ${CMAKE_SOURCE_DIR}/include)