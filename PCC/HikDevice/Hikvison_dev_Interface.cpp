#include "Hikvison_dev_Interface.h"
#include <iostream>

#ifdef __linux__
#include <dlfcn.h>
#include <iostream>
#include <cstring>
#include <unistd.h>
#endif // __linux__
//对接海康的接口

namespace HIKVISION_DEVICE_SDK
{
	HINSTANCE					hDecodeSDK = nullptr;

	pDevSdk_Init					DevSdk_Init = nullptr;
	pDevSdk_DeInit					DevSdk_DeInit = nullptr;
	pDevSdk_SetAutoReconnect		DevSdk_SetAutoReconnect = nullptr;
	pDevSdk_SetNetworkParam			DevSdk_SetNetworkParam = nullptr;
	pDevSdk_Login					DevSdk_Login = nullptr;
	pDevSdk_Logout					DevSdk_Logout = nullptr;
	pDevGetSdkFactoryName			DevGetSdkFactoryName = nullptr;
	pDevSdk_SubDescribe				DevSdk_SubDescribe = nullptr;
	pDevSdk_SetGPSRecvCallback		DevSdk_SetGPSRecvCallback = nullptr;
	pDevSdk_QueryChannalCount		DevSdk_QueryChannalCount = nullptr;
	pDevSdk_QueryChannalState		DevSdk_QueryChannalState = nullptr;
	pDevSdk_QueryChannelName		DevSdk_QueryChannelName = nullptr;
	pDevSdk_Net_QueryDvrConfig		DevSdk_Net_QueryDvrConfig = nullptr;

	pDevSdk_Real_Play				DevSdk_Real_Play = nullptr;
	pDevSdk_Stop_Real_Play			DevSdk_Stop_Real_Play = nullptr;
	pDevSdk_Playback				DevSdk_Playback = nullptr;
	pDevSdk_StopPlayback			DevSdk_StopPlayback = nullptr;

	pDevSdk_Net_PausePlayBack		DevSdk_Net_PausePlayBack = nullptr;
	pDevSdk_Net_SetPlaySpeed		DevSdk_Net_SetPlaySpeed = nullptr;
	pDevSdk_Net_SeekPlayBack		DevSdk_Net_SeekPlayBack = nullptr;
	pDevSdk_Net_QueryRecordFile     DevSdk_Net_QueryRecordFile = nullptr;
	pDevSdk_GetPtz					DevSdk_GetPtz = nullptr;
	pDevSdk_SetPtz					DevSdk_SetPtz = nullptr;
	pDevSdk_PtzControlEx			DevSdk_PtzControlEx = nullptr;
	pDevSdk_PtzControl				DevSdk_PtzControl = nullptr;

	pDevSdk_GetViewRange			DevSdk_GetViewRange = nullptr;
	pDevSdk_SetViewRange			DevSdk_SetViewRange = nullptr;
	pDevSdk_CapturePicture			DevSdk_CapturePicture = nullptr;

#if _WIN32
	bool LoadDecodeSDK()
	{
		if (hDecodeSDK)
			return	false;
		else
		{
			//std::string strFile = Tool::CFileEx::GetExeDirectory();
			char buff[256] = { 0 };
			GetModuleFileName(NULL, buff, 256);

			std::string strFile = buff;
			strFile = strFile.substr(0, strFile.rfind('\\'));
			strFile += "\\sdk_plugins\\HIK_DEV\\SyzWarper_HIK_DEV.dll";
			std::cout << strFile.c_str() << std::endl;
			hDecodeSDK = ::LoadLibraryEx(strFile.c_str(), 0, LOAD_WITH_ALTERED_SEARCH_PATH);
			if (hDecodeSDK==nullptr)
				return	false;
		}

		DevSdk_Init = (pDevSdk_Init)GetProcAddress(hDecodeSDK, "DevSdk_Init");
		DevSdk_DeInit = (pDevSdk_DeInit)GetProcAddress(hDecodeSDK, "DevSdk_DeInit");

		DevSdk_SetAutoReconnect = (pDevSdk_SetAutoReconnect)GetProcAddress(hDecodeSDK, "DevSdk_SetAutoReconnect");
		DevSdk_SetNetworkParam = (pDevSdk_SetNetworkParam)GetProcAddress(hDecodeSDK, "DevSdk_SetNetworkParam");
		DevSdk_Login = (pDevSdk_Login)GetProcAddress(hDecodeSDK, "DevSdk_Login");
		DevSdk_Logout = (pDevSdk_Logout)GetProcAddress(hDecodeSDK, "DevSdk_Logout");
		DevGetSdkFactoryName = (pDevGetSdkFactoryName)GetProcAddress(hDecodeSDK, "DevGetSdkFactoryName");
		DevSdk_SubDescribe = (pDevSdk_SubDescribe)GetProcAddress(hDecodeSDK, "DevSdk_SubDescribe");
		DevSdk_SetGPSRecvCallback = (pDevSdk_SetGPSRecvCallback)GetProcAddress(hDecodeSDK, "DevSdk_SetGPSRecvCallback");
		DevSdk_QueryChannalCount = (pDevSdk_QueryChannalCount)GetProcAddress(hDecodeSDK, "DevSdk_QueryChannalCount");
		DevSdk_QueryChannalState = (pDevSdk_QueryChannalState)GetProcAddress(hDecodeSDK, "DevSdk_QueryChannalState");
		DevSdk_QueryChannelName = (pDevSdk_QueryChannelName)GetProcAddress(hDecodeSDK, "DevSdk_QueryChannelName");
		DevSdk_Net_QueryDvrConfig = (pDevSdk_Net_QueryDvrConfig)GetProcAddress(hDecodeSDK, "DevSdk_Net_QueryDvrConfig");

		DevSdk_Real_Play = (pDevSdk_Real_Play)GetProcAddress(hDecodeSDK, "DevSdk_Real_Play");
		DevSdk_Stop_Real_Play = (pDevSdk_Stop_Real_Play)GetProcAddress(hDecodeSDK, "DevSdk_Stop_Real_Play");

		DevSdk_Playback = (pDevSdk_Playback)GetProcAddress(hDecodeSDK, "DevSdk_Playback");
		DevSdk_StopPlayback = (pDevSdk_StopPlayback)GetProcAddress(hDecodeSDK, "DevSdk_StopPlayback");

		DevSdk_Net_PausePlayBack = (pDevSdk_Net_PausePlayBack)GetProcAddress(hDecodeSDK, "DevSdk_Net_PausePlayBack");
		DevSdk_Net_SetPlaySpeed = (pDevSdk_Net_SetPlaySpeed)GetProcAddress(hDecodeSDK, "DevSdk_Net_SetPlaySpeed");
		DevSdk_Net_SeekPlayBack = (pDevSdk_Net_SeekPlayBack)GetProcAddress(hDecodeSDK, "DevSdk_Net_SeekPlayBack");

		DevSdk_Net_QueryRecordFile = (pDevSdk_Net_QueryRecordFile)GetProcAddress(hDecodeSDK, "DevSdk_Net_QueryRecordFile");

		DevSdk_GetPtz = (pDevSdk_GetPtz)GetProcAddress(hDecodeSDK, "DevSdk_GetPtz");
		DevSdk_SetPtz = (pDevSdk_SetPtz)GetProcAddress(hDecodeSDK, "DevSdk_SetPtz");
		DevSdk_PtzControlEx = (pDevSdk_PtzControlEx)GetProcAddress(hDecodeSDK, "DevSdk_PtzControlEx");
		DevSdk_PtzControl = (pDevSdk_PtzControl)GetProcAddress(hDecodeSDK, "DevSdk_PtzControl");

		DevSdk_GetViewRange = (pDevSdk_GetViewRange)GetProcAddress(hDecodeSDK, "DevSdk_GetViewRange");
		DevSdk_SetViewRange = (pDevSdk_SetViewRange)GetProcAddress(hDecodeSDK, "DevSdk_SetViewRange");

		DevSdk_CapturePicture = (pDevSdk_CapturePicture)GetProcAddress(hDecodeSDK, "DevSdk_CapturePicture");
		return true;
	}
	bool FreeDecodeSDK()
	{
		if (hDecodeSDK)
		{
			FreeLibrary(hDecodeSDK);
			return true;
		}
		return false;
	}
#else //_linux_
    bool LoadDecodeSDK()
    {
        if (hDecodeSDK)
            return false;
        else
        {
            char buff[1024] = { 0 };
            ssize_t count = readlink("/proc/self/exe", buff, sizeof(buff) - 1);
            if (count <= 0)
            {
                std::cout << "Failed to get executable path: " << strerror(errno) << std::endl;
                return false;
            }

            buff[count] = '\0';
            std::string strFile = buff;
            size_t lastSlash = strFile.rfind('/');
            if (lastSlash != std::string::npos)
            {
                strFile = strFile.substr(0, lastSlash);
            }
            strFile += "/sdk_plugins/HIK_DEV/libSyzWarper_HIK_DEV.so";

            std::cout << "Loading library: " << strFile << std::endl;

            // 清除之前的错误信息
            dlerror();

            // 使用 RTLD_NOW 立即解析所有符号，RTLD_GLOBAL 使符号对后续加载的库可见
            //hDecodeSDK = dlopen(strFile.c_str(), RTLD_NOW | RTLD_GLOBAL);//使用RTLD_GLOBAL 会导致动态库符号冲突问题
            hDecodeSDK = dlopen(strFile.c_str(), RTLD_NOW | RTLD_LOCAL);
            if (!hDecodeSDK)
            {
                const char* error = dlerror();
                std::cout << "Failed to load library: " << (error ? error : "Unknown error") << std::endl;
                return false;
            }
        }

        // 清除之前的错误信息
        dlerror();

        // 获取函数指针
        DevSdk_Init = (pDevSdk_Init)dlsym(hDecodeSDK, "DevSdk_Init");
        DevSdk_DeInit = (pDevSdk_DeInit)dlsym(hDecodeSDK, "DevSdk_DeInit");

        DevSdk_SetAutoReconnect = (pDevSdk_SetAutoReconnect)dlsym(hDecodeSDK, "DevSdk_SetAutoReconnect");
        DevSdk_SetNetworkParam = (pDevSdk_SetNetworkParam)dlsym(hDecodeSDK, "DevSdk_SetNetworkParam");
        DevSdk_Login = (pDevSdk_Login)dlsym(hDecodeSDK, "DevSdk_Login");
        DevSdk_Logout = (pDevSdk_Logout)dlsym(hDecodeSDK, "DevSdk_Logout");
        DevGetSdkFactoryName = (pDevGetSdkFactoryName)dlsym(hDecodeSDK, "DevGetSdkFactoryName");
        DevSdk_SubDescribe = (pDevSdk_SubDescribe)dlsym(hDecodeSDK, "DevSdk_SubDescribe");
        DevSdk_SetGPSRecvCallback = (pDevSdk_SetGPSRecvCallback)dlsym(hDecodeSDK, "DevSdk_SetGPSRecvCallback");
        DevSdk_QueryChannalCount = (pDevSdk_QueryChannalCount)dlsym(hDecodeSDK, "DevSdk_QueryChannalCount");
        DevSdk_QueryChannalState = (pDevSdk_QueryChannalState)dlsym(hDecodeSDK, "DevSdk_QueryChannalState");
        DevSdk_QueryChannelName = (pDevSdk_QueryChannelName)dlsym(hDecodeSDK, "DevSdk_QueryChannelName");
        DevSdk_Net_QueryDvrConfig = (pDevSdk_Net_QueryDvrConfig)dlsym(hDecodeSDK, "DevSdk_Net_QueryDvrConfig");

        DevSdk_Real_Play = (pDevSdk_Real_Play)dlsym(hDecodeSDK, "DevSdk_Real_Play");
        DevSdk_Stop_Real_Play = (pDevSdk_Stop_Real_Play)dlsym(hDecodeSDK, "DevSdk_Stop_Real_Play");

        DevSdk_Playback = (pDevSdk_Playback)dlsym(hDecodeSDK, "DevSdk_Playback");
        DevSdk_StopPlayback = (pDevSdk_StopPlayback)dlsym(hDecodeSDK, "DevSdk_StopPlayback");

        DevSdk_Net_PausePlayBack = (pDevSdk_Net_PausePlayBack)dlsym(hDecodeSDK, "DevSdk_Net_PausePlayBack");
        DevSdk_Net_SetPlaySpeed = (pDevSdk_Net_SetPlaySpeed)dlsym(hDecodeSDK, "DevSdk_Net_SetPlaySpeed");
        DevSdk_Net_SeekPlayBack = (pDevSdk_Net_SeekPlayBack)dlsym(hDecodeSDK, "DevSdk_Net_SeekPlayBack");

        DevSdk_Net_QueryRecordFile = (pDevSdk_Net_QueryRecordFile)dlsym(hDecodeSDK, "DevSdk_Net_QueryRecordFile");

        DevSdk_GetPtz = (pDevSdk_GetPtz)dlsym(hDecodeSDK, "DevSdk_GetPtz");
        DevSdk_SetPtz = (pDevSdk_SetPtz)dlsym(hDecodeSDK, "DevSdk_SetPtz");
        DevSdk_PtzControlEx = (pDevSdk_PtzControlEx)dlsym(hDecodeSDK, "DevSdk_PtzControlEx");
        DevSdk_PtzControl = (pDevSdk_PtzControl)dlsym(hDecodeSDK, "DevSdk_PtzControl");

        DevSdk_GetViewRange = (pDevSdk_GetViewRange)dlsym(hDecodeSDK, "DevSdk_GetViewRange");
        DevSdk_SetViewRange = (pDevSdk_SetViewRange)dlsym(hDecodeSDK, "DevSdk_SetViewRange");

        DevSdk_CapturePicture = (pDevSdk_CapturePicture)dlsym(hDecodeSDK, "DevSdk_CapturePicture");

        // 检查函数是否加载成功
        const char* dlsym_error = dlerror();
        if (dlsym_error)
        {
            std::cout << "Error loading symbols: " << dlsym_error << std::endl;
            FreeDecodeSDK();
            return false;
        }

        // 检查关键函数是否加载成功
        if (!DevSdk_Init || !DevSdk_Login || !DevSdk_Real_Play)
        {
            std::cout << "Failed to load essential functions" << std::endl;
            if (!DevSdk_Init) std::cout << "  - DevSdk_Init" << std::endl;
            if (!DevSdk_Login) std::cout << "  - DevSdk_Login" << std::endl;
            if (!DevSdk_Real_Play) std::cout << "  - DevSdk_Real_Play" << std::endl;
            FreeDecodeSDK();
            return false;
        }

        return true;
    }

    bool FreeDecodeSDK()
    {
        if (hDecodeSDK)
        {
            dlclose(hDecodeSDK);
            hDecodeSDK = nullptr;

            // 重置所有函数指针
            DevSdk_Init = nullptr;
            DevSdk_DeInit = nullptr;
            DevSdk_SetAutoReconnect = nullptr;
            DevSdk_SetNetworkParam = nullptr;
            DevSdk_Login = nullptr;
            DevSdk_Logout = nullptr;
            DevGetSdkFactoryName = nullptr;
            DevSdk_SubDescribe = nullptr;
            DevSdk_SetGPSRecvCallback = nullptr;
            DevSdk_QueryChannalCount = nullptr;
            DevSdk_QueryChannalState = nullptr;
            DevSdk_QueryChannelName = nullptr;
            DevSdk_Net_QueryDvrConfig = nullptr;
            DevSdk_Real_Play = nullptr;
            DevSdk_Stop_Real_Play = nullptr;
            DevSdk_Playback = nullptr;
            DevSdk_StopPlayback = nullptr;
            DevSdk_Net_PausePlayBack = nullptr;
            DevSdk_Net_SetPlaySpeed = nullptr;
            DevSdk_Net_SeekPlayBack = nullptr;
            DevSdk_Net_QueryRecordFile = nullptr;
            DevSdk_GetPtz = nullptr;
            DevSdk_SetPtz = nullptr;
            DevSdk_PtzControlEx = nullptr;
            DevSdk_PtzControl = nullptr;
            DevSdk_GetViewRange = nullptr;
            DevSdk_SetViewRange = nullptr;
            DevSdk_CapturePicture = nullptr;

            return true;
        }
        return false;
    }
#endif
}