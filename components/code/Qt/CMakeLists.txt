# SPDX-License-Identifier: MIT OR LicenseRef-CISST

find_package (cisst 1.5 REQUIRED COMPONENTS
  cisstMultiTaskQt
  cisstParameterTypesQt)

add_library (sawDATAQSerialQt ${IS_SHARED}
  "${sawDATAQSerial_HEADER_DIR}/mtsDATAQSerialQtWidget.h"
  "${sawDATAQSerial_HEADER_DIR}/sawDATAQSerialQtExport.h"
  mtsDATAQSerialQtWidget.cpp)
set_target_properties (sawDATAQSerialQt PROPERTIES
  AUTOMOC ON
  VERSION ${sawDATAQSerial_VERSION}
  FOLDER "sawDATAQSerial")
target_link_libraries (sawDATAQSerialQt PUBLIC sawDATAQSerial ${cisst_LIBRARIES})

install (TARGETS sawDATAQSerialQt
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib)
