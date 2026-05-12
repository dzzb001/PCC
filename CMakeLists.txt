# CMakeList.txt: cloud_injector 的 CMake 项目，在此处包括源代码并定义
# 项目特定的逻辑。
#
cmake_minimum_required (VERSION 3.16)

project ("PCC")

if(NOT DEFINED POCO_PATH)
    message(FATAL_ERROR "POCO_PATH is not defined. Please pass -DPOCO_PATH=your_poco_path to cmake.")
endif()

SET(CMAKE_POCO_DIR ${POCO_PATH})

set(CMAKE_CXX_STANDARD 17) #poco 需要c++ 17支持

set(CMAKE_CURRENT_SOURCE_DIR PCC)

# 主目录文件
file(GLOB MAIN_SOURCES "./PCC/*.cpp" "./PCC/*.h")
source_group("src" FILES ${MAIN_SOURCES})

#udp server
file(GLOB GLOBUdpServer "./PCC/Net/*.cpp" "./PCC/Net/*.h")
source_group("Net" FILES ${GLOBUdpServer})

#thdsdk
file(GLOB GLOBThrdSdk "./PCC/ThrdSdk/*.cpp" "./PCC/ThrdSdk/*.h")
source_group("ThrdSdk" FILES ${GLOBThrdSdk})

#海康设备
file(GLOB GLOBHikDev "./PCC/HikDevice/*.cpp" "./PCC/HikDevice/*.h")
source_group("HikDev" FILES ${GLOBHikDev})


#大华设备
file(GLOB GLOBDahuaDev "./PCC/DahuaDev/*.cpp" "./PCC/DahuaDev/*.h")
source_group("DahuaDev" FILES ${GLOBDahuaDev})

#华为IVS3800平台
file(GLOB GLOBIVS3800 "./PCC/IVS3800/*.cpp" "./PCC/IVS3800/*.h")
source_group("IVS3800" FILES ${GLOBIVS3800})


add_executable (PCC ${MAIN_SOURCES}
							${GLOBThrdSdk}
							${GLOBUdpServer}
							${GLOBHikDev}
							${GLOBDahuaDev}
							${GLOBIVS3800}
							)

target_include_directories(PCC PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
${CMAKE_CURRENT_SOURCE_DIR}/Net
${CMAKE_POCO_DIR}/include
"C:/Program Files/OpenSSL-Win64/include"
)

target_compile_definitions(PCC PRIVATE _CONSOLE WIN32_LEAN_AND_MEAN _WINSOCKAPI_)
	
if(WIN32)
	# 暂时使用 Release 库进行测试
	set(POCO_LIBS
		"${CMAKE_POCO_DIR}/lib/PocoFoundation.lib"
		"${CMAKE_POCO_DIR}/lib/PocoNet.lib"
		"${CMAKE_POCO_DIR}/lib/PocoNetSSL.lib"
		"${CMAKE_POCO_DIR}/lib/PocoCrypto.lib"
		"${CMAKE_POCO_DIR}/lib/PocoUtil.lib"
		"${CMAKE_POCO_DIR}/lib/PocoJSON.lib"
		"${CMAKE_POCO_DIR}/lib/PocoXML.lib"
	)
	
	target_link_libraries(PCC PUBLIC
		${POCO_LIBS}
		"C:/Program Files/OpenSSL-Win64/lib/libssl.lib"
		"C:/Program Files/OpenSSL-Win64/lib/libcrypto.lib"
	)
elseif(UNIX)
target_link_libraries(PCC PUBLIC
	${CMAKE_POCO_DIR}/lib/libPocoFoundation.so
	${CMAKE_POCO_DIR}/lib/libPocoNet.so
	${CMAKE_POCO_DIR}/lib/libPocoUtil.so
	${CMAKE_POCO_DIR}/lib/libPocoJSON.so
	${CMAKE_POCO_DIR}/lib/libPocoXML.so
	-lpthread
	-ldl
	)
endif()

# 设置安装目标 - 可执行文件
install(TARGETS PCC
    RUNTIME DESTINATION bin
#    LIBRARY DESTINATION lib
    LIBRARY DESTINATION bin
)


# Windows 平台依赖库安装
if(WIN32)
	
	  # 使用 file 命令复制，避免权限问题
    install(CODE "
        message(STATUS \"Copying Poco DLLs...\")
        file(COPY 
            \"${CMAKE_POCO_DIR}/bin/PocoFoundation.dll\"
            \"${CMAKE_POCO_DIR}/bin/PocoNet.dll\"
            \"${CMAKE_POCO_DIR}/bin/PocoUtil.dll\"
            \"${CMAKE_POCO_DIR}/bin/PocoJSON.dll\"
            \"${CMAKE_POCO_DIR}/bin/PocoXML.dll\"
            DESTINATION \"\${CMAKE_INSTALL_PREFIX}/bin\"
        )
    ")
    
    # 复制 SDK 插件
    if(EXISTS ${CMAKE_SOURCE_DIR}/sdk_plugins)
        install(CODE "
            message(STATUS \"Copying SDK plugins...\")
            file(COPY \"${CMAKE_SOURCE_DIR}/sdk_plugins/\"
                DESTINATION \"\${CMAKE_INSTALL_PREFIX}/bin/sdk_plugins\"
            )
        ")
    endif()

#    # 安装 Poco DLL 运行时库
#    install(FILES
#        ${CMAKE_POCO_DIR}/bin/PocoFoundation.dll
#        ${CMAKE_POCO_DIR}/bin/PocoNet.dll
#        ${CMAKE_POCO_DIR}/bin/PocoUtil.dll
#        DESTINATION bin
#    )
#    
#    # 复制 SDK 插件目录（如果需要）
#    if(EXISTS ${CMAKE_SOURCE_DIR}/windows_plugins/sdk_plugins)
#        install(DIRECTORY ${CMAKE_SOURCE_DIR}/windows_plugins/sdk_plugins/
#            DESTINATION bin/sdk_plugins
#        )
#    endif()
    
# Linux/Unix 平台依赖库安装
elseif(UNIX)

	if(EXISTS ${CMAKE_SOURCE_DIR}/PCC/config)
		install(DIRECTORY ${CMAKE_SOURCE_DIR}/PCC/config
			DESTINATION bin/config
		)
	endif()
    # 安装 Poco 共享库
    install(FILES
        ${CMAKE_POCO_DIR}/lib/libPocoFoundation.so
        ${CMAKE_POCO_DIR}/lib/libPocoNet.so
        ${CMAKE_POCO_DIR}/lib/libPocoUtil.so
        ${CMAKE_POCO_DIR}/lib/libPocoJSON.so
        ${CMAKE_POCO_DIR}/lib/libPocoXML.so
        DESTINATION bin
    )
    
    # 设置运行时路径为当前目录（bin目录）
    set_target_properties(PCC PROPERTIES
        INSTALL_RPATH "$ORIGIN"
    )
    
    # 复制 SDK 插件目录（如果需要）
    if(EXISTS ${CMAKE_SOURCE_DIR}/linux_plugins/sdk_plugins)
        install(DIRECTORY ${CMAKE_SOURCE_DIR}/linux_plugins/sdk_plugins/
            DESTINATION  bin/sdk_plugins
            USE_SOURCE_PERMISSIONS
        )
    endif()
endif()

