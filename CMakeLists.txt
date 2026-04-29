cmake_minimum_required(VERSION 3.16)
project(pdf_editor)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_library(pdfmerge
  src/backend/QpdfCliMerger.cpp
  src/backend/PdfMergeWorker.cpp
)
target_include_directories(pdfmerge PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pdfmerge PUBLIC Qt6::Core Qt6::Widgets)

add_executable(pdfeditor
  src/main.cpp
  src/MainWindow.cpp
)
target_link_libraries(pdfeditor PRIVATE pdfmerge Qt6::Widgets)

add_executable(test_pdfmerge tests/test_qpdf_cli_merger.cpp)
target_link_libraries(test_pdfmerge PRIVATE pdfmerge)

install(TARGETS pdfeditor RUNTIME DESTINATION bin)
install(FILES qpdf.exe DESTINATION bin OPTIONAL)
