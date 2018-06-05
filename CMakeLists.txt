cmake_minimum_required( VERSION 2.6 )
project(gui)

set(CMAKE_BUILD_TYPE Release)
find_package( Qt4 REQUIRED COMPONENTS QtCore QtGui QtSql)

include( ${QT_USE_FILE} )

IF( ${CMAKE_SYSTEM_NAME} MATCHES "Darwin" )
	set(CONFIG config.cmake.darwin)
ENDIF(${CMAKE_SYSTEM_NAME} MATCHES "Darwin" )

IF(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
	set(CONFIG config.cmake.linux)
ENDIF(${CMAKE_SYSTEM_NAME} MATCHES "Linux")

IF(${CMAKE_SYSTEM_NAME} MATCHES "Windows")
	set(CONFIG config.cmake.win32)
ENDIF(${CMAKE_SYSTEM_NAME} MATCHES "Windows")

if(EXISTS ${PROJECT_SOURCE_DIR}/${CONFIG} )
	include( ${PROJECT_SOURCE_DIR}/${CONFIG} )
endif(EXISTS ${PROJECT_SOURCE_DIR}/${CONFIG} )

if(EXISTS ${PROJECT_SOURCE_DIR}/config.cmake )
	include( ${PROJECT_SOURCE_DIR}/config.cmake )
endif(EXISTS ${PROJECT_SOURCE_DIR}/config.cmake )


include_directories(	${PROJECT_SOURCE_DIR}
						${PROJECT_SOURCE_DIR}/sources 
						${PROJECT_BINARY_DIR}
					)

link_directories(${PROJECT_BINARY_DIR})

set( HEADERS sources/About.h sources/Extensions.h sources/Home.h)
set( SOURCES sources/About.cpp sources/Extensions.cpp sources/Home.cpp release/startup.cpp)
set( FORMS 	 gui/About.ui gui/Extensions.ui gui/Home.ui)
set( RESOURCES gui/resources.qrc )

set( LIBS ${VISIT_LIBS} ${QT_LIBRARIES} )

qt4_wrap_cpp( MOC_SOURCES ${HEADERS} )
qt4_wrap_ui( UI_FORMS ${FORMS})

add_library( ${PROJECT_NAME} MODULE ${SOURCES} ${MOC_SOURCES} ${UI_FORMS})
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD COMMAND rcc -binary -o resources.rcc ${PROJECT_SOURCE_DIR}/${RESOURCES} )
target_link_libraries ( ${PROJECT_NAME} ${LIBS})
install(TARGETS ${PROJECT_NAME} DESTINATION ${PROJECT_SOURCE_DIR})
install(FILES ${PROJECT_BINARY_DIR}/resources.rcc DESTINATION ${PROJECT_SOURCE_DIR})

IF( ${CMAKE_SYSTEM_NAME} MATCHES "Darwin" )
	set_target_properties( ${PROJECT_NAME} PROPERTIES LINK_FLAGS "-undefined dynamic_lookup")
ENDIF(${CMAKE_SYSTEM_NAME} MATCHES "Darwin" )

IF(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
	set_target_properties( ${PROJECT_NAME} PROPERTIES LINK_FLAGS "-shared")
ENDIF(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
