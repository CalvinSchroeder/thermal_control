# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "C:/Users/Cal/.platformio/packages/framework-espidf/components/bootloader/subproject")
  file(MAKE_DIRECTORY "C:/Users/Cal/.platformio/packages/framework-espidf/components/bootloader/subproject")
endif()
file(MAKE_DIRECTORY
  "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader"
  "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix"
  "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix/tmp"
  "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix/src/bootloader-stamp"
  "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix/src"
  "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/src/thermal_control/thermal_control/.pio/build/esp32dev/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
