#
# Modified by Ivan Jachny (SNC) on 2026-07-17
#
add_executable(sncvnc WIN32
  buildTime.cxx
  ControlPanel.cxx
  ManagedListener.cxx
  QueryConnectDialog.cxx
  STrayIcon.cxx
  VNCServerService.cxx
  VNCServerWin32.cxx
  winvnc.cxx
  winvnc.rc)

target_include_directories(sncvnc PUBLIC ${CMAKE_BINARY_DIR}/win)
target_include_directories(sncvnc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(sncvnc rfb rfb_win32 network rdr ws2_32.lib)

install(TARGETS sncvnc
  RUNTIME DESTINATION ${CMAKE_INSTALL_FULL_BINDIR}
)
