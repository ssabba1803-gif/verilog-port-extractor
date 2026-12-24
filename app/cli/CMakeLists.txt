add_executable(port_extract
  "main.cpp"
  "CliOptions.h"
  "CliOptions.cpp"
)
target_link_libraries(port_extract PRIVATE vpe_core Qt6::Core)
