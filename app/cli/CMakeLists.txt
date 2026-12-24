add_executable(port_extract
  "main.cpp"
  "CliOptions.h"
  "CliOptions.cpp"
  "CliLlm.h"
  "CliLlm.cpp"
)
target_link_libraries(port_extract PRIVATE vpe_core vpe_net Qt6::Core)
if(WIN32)
  target_link_libraries(port_extract PRIVATE Advapi32)
endif()
