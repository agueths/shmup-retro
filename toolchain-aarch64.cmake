set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_C_COMPILER   aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)

set(CMAKE_SYSROOT /home/$ENV{USER}/sdmup/sysroot)
set(CMAKE_FIND_ROOT_PATH /home/$ENV{USER}/sdmup/sysroot)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

# Diz ao linker onde as libs estarão no R36S em runtime
set(CMAKE_EXE_LINKER_FLAGS 
    "-Wl,-rpath-link,/home/$ENV{USER}/sdmup/sysroot/usr/lib \
     -Wl,--allow-shlib-undefined")
