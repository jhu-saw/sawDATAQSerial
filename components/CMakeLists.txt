#
# (C) Copyright 2016-2019 Johns Hopkins University (JHU), All Rights Reserved.
#
# --- begin cisst license - do not edit ---
#
# This software is provided "as is" under an open source license, with
# no warranty.  The complete license can be found in license.txt and
# http://www.cisst.org/cisst/license.txt.
#
# --- end cisst license ---

cmake_minimum_required (VERSION 3.16)
project (sawDATAQSerial VERSION 1.0.0)

find_package (cisst 1.5 REQUIRED COMPONENTS
  cisstCommon
  cisstOSAbstraction
  cisstMultiTask
  cisstParameterTypes)

cisst_set_output_path ()
if (NOT LIBRARY_OUTPUT_PATH)
  set (LIBRARY_OUTPUT_PATH "${sawDATAQSerial_BINARY_DIR}/lib")
endif ()

set (sawDATAQSerial_INCLUDE_DIR "${sawDATAQSerial_SOURCE_DIR}/include"
                                "${sawDATAQSerial_BINARY_DIR}/include")
set (sawDATAQSerial_HEADER_DIR "${sawDATAQSerial_SOURCE_DIR}/include/sawDATAQSerial")
set (sawDATAQSerial_LIBRARY_DIR "${LIBRARY_OUTPUT_PATH}")
set (sawDATAQSerial_LIBRARIES sawDATAQSerial)
if (CISST_HAS_QT)
  list (APPEND sawDATAQSerial_LIBRARIES sawDATAQSerialQt)
endif ()

cisst_add_config_files (sawDATAQSerial)

add_library (sawDATAQSerial ${IS_SHARED}
  code/mtsDATAQSerial.cpp
  "${sawDATAQSerial_HEADER_DIR}/sawDATAQSerialExport.h"
  "${sawDATAQSerial_HEADER_DIR}/mtsDATAQSerial.h"
  "${sawDATAQSerial_BINARY_DIR}/include/sawDATAQSerial/sawDATAQSerialRevision.h")
set_target_properties (sawDATAQSerial PROPERTIES
  VERSION ${sawDATAQSerial_VERSION}
  FOLDER "sawDATAQSerial")

target_include_directories (sawDATAQSerial PUBLIC
  $<BUILD_INTERFACE:${sawDATAQSerial_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${sawDATAQSerial_BINARY_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries (sawDATAQSerial PUBLIC ${cisst_LIBRARIES})

if (CISST_HAS_QT)
  add_subdirectory (code/Qt)
endif ()

install (DIRECTORY "${sawDATAQSerial_SOURCE_DIR}/include/sawDATAQSerial"
                   "${sawDATAQSerial_BINARY_DIR}/include/sawDATAQSerial"
  DESTINATION include)
install (TARGETS sawDATAQSerial
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib)
