cmake_minimum_required(VERSION 3.20)
project(AgentMonitorQt VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network Sql)
include(GNUInstallDirs)

add_executable(agent_monitor
    src/main.cpp
    src/HttpUtil.hpp
    src/I18nManager.hpp
    src/I18nManager.cpp
    src/AppSettings.hpp
    src/AppSettings.cpp
    src/ThemeManager.hpp
    src/ThemeManager.cpp
    src/LogHighlighter.hpp
    src/LogHighlighter.cpp
    src/SecurityGuard.hpp
    src/SecurityGuard.cpp
    src/SparklineWidget.hpp
    src/SparklineWidget.cpp
    src/GpuMonitor.hpp
    src/GpuMonitor.cpp
    src/ProcMonitor.hpp
    src/ProcMonitor.cpp
    src/EventServer.hpp
    src/EventServer.cpp
    src/LlmProxyServer.hpp
    src/LlmProxyServer.cpp
    src/DbRetentionManager.hpp
    src/DbRetentionManager.cpp
    src/StatsExporter.hpp
    src/StatsExporter.cpp
    src/TraceHistoryWidget.hpp
    src/TraceHistoryWidget.cpp
    src/SettingsDialog.hpp
    src/SettingsDialog.cpp
    src/AgentConnectDialog.hpp
    src/AgentConnectDialog.cpp
    src/MainWindow.hpp
    src/MainWindow.cpp
)

target_link_libraries(agent_monitor PRIVATE
    Qt6::Widgets
    Qt6::Network
    Qt6::Sql
)

install(TARGETS agent_monitor
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES packaging/agent_monitor.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
)

install(FILES packaging/agent_monitor.svg
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps
)

install(FILES cloud_sdk/cloud_agent_reporter.py
    DESTINATION ${CMAKE_INSTALL_DATADIR}/agent_monitor/cloud_sdk
)

set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
set(CPACK_PACKAGE_NAME "agent-monitor")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_CONTACT "Ali Al-Kazaly (aLi GeNiUs) <contact@thehackers.dev>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Native 20-language Qt6 command center & LLM proxy for local and cloud AI agents")
set(CPACK_PACKAGE_DESCRIPTION
    "Clean-slate C++20/Qt6 desktop utility built natively for 20 global languages (full RTL/LTR), "
    "Dual Dark/Light themes, /proc & GPU VRAM telemetry, multi-backend streaming LLM proxy, "
    "Secret Redaction, Loop Guard, Cloud Agent heartbeats (Colab/Kaggle/RunPod), and SQLite/Markdown reporting."
)

set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libqt6sql6-sqlite")

include(CPack)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
