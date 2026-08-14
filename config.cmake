set(PROJECT_NAME "p101_transition")
set(PROJECT_VERSION "0.0.1")
set(PROJECT_DESCRIPTION "Allocation-free deterministic transition lookup")
set(PROJECT_LANGUAGE "C")

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(STANDARD_FLAGS -Werror)
set(DARWIN_STANDARD_FLAGS "")
set(LINUX_STANDARD_FLAGS "")
set(BSD_STANDARD_FLAGS "")

set(LIBRARY_TARGETS p101_transition)
set(p101_transition_SOURCES src/transition.c)
set(p101_transition_HEADERS include/p101_transition/transition.h)
set(p101_transition_LINK_LIBRARIES "")
