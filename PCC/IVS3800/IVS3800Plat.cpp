#include "IVS3800Plat.h"
#include "Poco/Logger.h"

#include <Poco/Net/HTTPSClientSession.h>
#include <Poco/Net/HTTPRequest.h>
#include <Poco/Net/HTTPResponse.h>
#include <Poco/Net/Context.h>
#include <Poco/Net/SSLManager.h>
#include <Poco/Net/PrivateKeyPassphraseHandler.h>
#include <Poco/Net/RejectCertificateHandler.h>
#include <Poco/Net/AcceptCertificateHandler.h>
#include <Poco/Net/ConsoleCertificateHandler.h>
#include <Poco/StreamCopier.h>
#include <Poco/URI.h>
#include <iostream>

#include "cJSON.h"

IVS3800_PLAT::IVS3800_PLAT()
{
}

IVS3800_PLAT::~IVS3800_PLAT()
{
	if (m_hLogin >= 0)
		Logout(m_hLogin);
}

/*
* 获取接口使用的JSESSIONID
*/
long long IVS3800_PLAT::Login(char* ip, int port, char* sUser, char* sPassword)
{
    // 初始化 SSL
    Poco::Net::initializeSSL();
    //return 0;
    // 创建 Context 并加载客户端证书
    // 使用 PEM 格式文件（包含证书链和私钥）
#if 0
    m_httpContext = new Poco::Net::Context(
        Poco::Net::Context::CLIENT_USE,
        "client_cert.pem",      // 客户端证书文件
        "client_key.pem",       // 私钥文件
        "",          // 私钥密码（如果没有则传空字符串）
        Poco::Net::Context::VERIFY_RELAXED // 验证服务端证书
        //9,                      //验证深度
        //"ca_certs.pem"          //CA 证书文件（验证服务端用）
    );
#else
    //  如果想完全信任服务端（不推荐生产），使用 VERIFY_NONE
    m_httpContext = new Poco::Net::Context(Poco::Net::Context::CLIENT_USE, "");
#endif

    // 3. 设置自定义证书验证（可选）
    // 如果想完全信任服务端（不推荐生产），使用 VERIFY_NONE
    // context->setVerificationMode(Poco::Net::Context::VERIFY_NONE);

    // 保存服务器信息用于心跳,等其他接口使用
    m_strServerIp = "192.168.203.36";
    m_nServerPort = 18531;

    // 保存登录凭证用于断线重连
    m_strUser = sUser;
    m_strPassword = sPassword;

    if (SendLogin())
        return -1;

    // 标记连接成功
    m_bConnected = true;
    m_nReconnectCount = 0;

    //创建心跳线程
    m_bWork = true;
    m_hKeepAliveThread = std::thread(&IVS3800_PLAT::Keepalive_thread, this);

	return -1;
}

//发送登录平台请求
int IVS3800_PLAT::SendLogin()
{
    //创建 HTTPS 会话
    Poco::Net::HTTPSClientSession session(m_strServerIp, m_nServerPort, m_httpContext);
    session.setTimeout(Poco::Timespan(10, 0));  //10秒超时

    Poco::Net::HTTPRequest request(Poco::Net::HTTPRequest::HTTP_POST, _LOGIN_URL_, Poco::Net::HTTPMessage::HTTP_1_1);
    request.setContentType("application/json");

    std::string jsonBody = R"({"userName": "admin", "password": "super123", "serverIp": "192.168.31.3", "serverPort": "9900"})";
    request.setContentLength(jsonBody.size());

    std::ostream& os = session.sendRequest(request);
    os << jsonBody;

    Poco::Net::HTTPResponse response;
    std::istream& rs = session.receiveResponse(response);

    if (response.getStatus() != Poco::Net::HTTPResponse::HTTP_OK) {
        Poco::Logger::get("PCC").error("HTTP Error:%s ", response.getStatus(), response.getReason());
        Poco::Net::uninitializeSSL();
        return 1;
    }

    std::string responseBody;
    Poco::StreamCopier::copyToString(rs, responseBody);
    std::cout << "Response: " << responseBody << std::endl;

    cJSON* pJson = cJSON_Parse(responseBody.c_str());
    if (!pJson)
    {
        Poco::Logger::get("PCC").error("Login failed, result %s", responseBody);
        Poco::Net::uninitializeSSL();
        return 1;
    }
    cJSON* presultCode = cJSON_GetObjectItem(pJson, "resultCode");

    if (presultCode)
    {
        int resultCode = presultCode->valueint;
        if (resultCode != 0) {
            Poco::Logger::get("PCC").error("Login failed, resultCode=%s", resultCode);
            cJSON_Delete(pJson);
            Poco::Net::uninitializeSSL();
            return 1;
        }
    }
    cJSON_Delete(pJson);

    //提取 Set-Cookie 中的 JSESSIONID
    if (response.has("Set-Cookie")) {
        m_strCookie = response.get("Set-Cookie");
        // 解析出 JSESSIONID=... 部分
        size_t start = m_strCookie.find("JSESSIONID=");
        if (start != std::string::npos) {
            size_t end = m_strCookie.find(";", start);
            if (end == std::string::npos) end = m_strCookie.length();
            m_strCookie = m_strCookie.substr(start, end - start);
            //std::cout << "Got Cookie: " << m_strCookie << std::endl;
            Poco::Logger::get("PCC").information("Got Cookie: %s", m_strCookie);
        }
    }
    else {
        Poco::Logger::get("PCC").error("No Set-Cookie header!");
        Poco::Net::uninitializeSSL();
        return 1;
    }
    
    return 0;
}

int	IVS3800_PLAT::Logout(long long lHandle)
{
    // 停止心跳线程
    m_bWork = false;
    m_cvKeepAlive.notify_all();
    
    if (m_hKeepAliveThread.joinable())
    {
        m_hKeepAliveThread.join();
    }

    // 标记断开连接
    m_bConnected = false;

    // 这里需要实现一个http接口logout
    SendLogout();

    Poco::Net::uninitializeSSL();
	return -1;
}

int IVS3800_PLAT::SetPSRecvCallback(long long lHandle, fGPSRcvCallback fuc, void* pContext)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int	IVS3800_PLAT::GetCameraParamInfo(int nCh, CameraOriginParam OriginInfo, PCameraParam pInfo)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int	IVS3800_PLAT::SetCameraPtz(int nCh, CameraParam Info)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

/*
* strCh: 摄像机编码#域编码
* CameraParam中的p，t，z对应接口中的x,y,z
*/
int	IVS3800_PLAT::SetCameraPtz(std::string strCh, CameraParam Info)
{
    //组装接口json数据
    cJSON* pJson = cJSON_CreateObject();
    std::string strReqBody;

    cJSON_AddStringToObject(pJson, "cameraCode", strCh.c_str());
    cJSON_AddNumberToObject(pJson, "controlCode", static_cast<int>(IVS3800_PTZ_Command::PTZ_ABSOLUTE_MOVE));

    char buf[64] = { 0 };
    snprintf(buf, sizeof(buf), "%.2f,%.2f,%d", Info.PitchAngle, Info.Orientation, Info.zoom);

    cJSON_AddStringToObject(pJson, "controlPara1", buf);
    cJSON_AddStringToObject(pJson, "controlPara2", buf);

    char* pOut = cJSON_Print(pJson);
    strReqBody = pOut;
    free(pOut);

    SendPtzcontrol(strReqBody);

	return 0;
}

int IVS3800_PLAT::DevSdk_PtzRelease(stuPanEx Info)
{
	Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

int	IVS3800_PLAT::PtzControlEx(int nCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop)
{
    Poco::Logger::get("PCC").warning("ivs3800 not support [%s].", std::string(__FUNCTION__));
	return -1;
}

/*
* strCh: 摄像机编码#域编码
* dwPTZCommand: 上下左右等云台操作
* 
* 球机控制sdk 登录本地设备可以使用。
* i64Handle play 返回句柄
* lParam1 控制速度，海康、宇视、大华水平速度  (海康[1,7]，大华 [1,8]，宇视取值范围[1,9], ivs3800[1,10])
* lParam2 控制速度 大华垂直速度（大华有效）
* lParam3 备用
* bStop	  0--开始 1--停止
*
*/
int IVS3800_PLAT::PtzControlEx(std::string strCh, _3rd_PTZControlType dwPTZCommand, long lParam1, long lParam2, long lParam3, bool bStop)
{
    IVS3800_PTZ_Command command = IVS3800_PTZ_Command::PTZ_STOP;
    IVS3800_PTZ_Mode  mode = IVS3800_PTZ_Mode::CONTINUOUS_MODE;
    int nSpeed = lParam1;

    cJSON* pJson = cJSON_CreateObject();
    std::string strReqBody;

    if (bStop)
    {
        cJSON_AddStringToObject(pJson, "cameraCode", strCh.c_str());
        cJSON_AddNumberToObject(pJson, "controlCode", static_cast<int>(IVS3800_PTZ_Command::PTZ_STOP));
        cJSON_AddStringToObject(pJson, "controlPara1", "");
        cJSON_AddStringToObject(pJson, "controlPara2", "");

        char* pOut = cJSON_Print(pJson);
        strReqBody = pOut;

        free(pOut);
        
        SendPtzcontrol(strReqBody);
    }
    else {
        switch (dwPTZCommand)
        {
        case PTZ_UP_CONTROL:
            command = IVS3800_PTZ_Command::PTZ_UP;
            break;
        case PTZ_DOWN_CONTROL:
            command = IVS3800_PTZ_Command::PTZ_DOWN;
            break;
        case PTZ_LEFT_CONTROL:
            command = IVS3800_PTZ_Command::PTZ_LEFT;
            break;
        case PTZ_RIGHT_CONTROL:
            command = IVS3800_PTZ_Command::PTZ_RIGHT;
            break;
        case PTZ_LEFTTOP:
            command = IVS3800_PTZ_Command::PTZ_UP_LEFT;
            break;
        case PTZ_RIGHTTOP:
            command = IVS3800_PTZ_Command::PTZ_UP_RIGHT;
            break;
        case PTZ_LEFTDOWN:
            command = IVS3800_PTZ_Command::PTZ_DOWN_LEFT;
            break;
        case PTZ_RIGHTDOWN:
            command = IVS3800_PTZ_Command::PTZ_DOWN_RIGHT;
            break;
        case PTZ_ZOOM_ADD_CONTROL:
            command = IVS3800_PTZ_Command::PTZ_LENS_ZOOM_IN;
            break;
        case PTZ_ZOOM_DEC_CONTROL:
            command = IVS3800_PTZ_Command::PTZ_LENS_ZOOM_OUT;
            break;
        default:
            Poco::Logger::get("PCC").warning("Unsupported PTZ command: %d", static_cast<int>(dwPTZCommand));
            cJSON_Delete(pJson);
            return -1;
        }
        cJSON_AddStringToObject(pJson, "cameraCode", strCh.c_str());
        cJSON_AddNumberToObject(pJson, "controlCode", static_cast<int>(command));
        cJSON_AddStringToObject(pJson, "controlPara1", std::to_string(static_cast<int>(mode)).c_str());
        cJSON_AddStringToObject(pJson, "controlPara2", std::to_string(static_cast<int>(nSpeed)).c_str());

        char* pOut = cJSON_Print(pJson);
        strReqBody = pOut;
        free(pOut);
        SendPtzcontrol(strReqBody);
    }
    cJSON_Delete(pJson);

    return 0;
}

void IVS3800_PLAT::Keepalive_thread()
{
    Poco::Logger::get("PCC").information("Keepalive thread started");
    
    while (m_bWork.load())
    {
        std::unique_lock<std::mutex> lock(m_mtxKeepAlive);
        
        // 等待条件变量，超时时间为心跳间隔
        // 如果收到通知（退出信号），wait_for会立即返回
        auto status = m_cvKeepAlive.wait_for(lock, 
            std::chrono::seconds(KEEPALIVE_INTERVAL_SECONDS));
        
        // 检查是否收到退出信号
        if (!m_bWork.load())
        {
            Poco::Logger::get("PCC").information("Keepalive thread received stop signal");
            break;
        }
        
        // 超时，发送心跳
        if (status == std::cv_status::timeout)
        {
            lock.unlock(); // 解锁后再发送心跳，避免阻塞
            
            int nRet = SendKeepalive();
            if (nRet != 0)
            {
                Poco::Logger::get("PCC").error("SendKeepalive failed, ret=%d, will reconnect", nRet);
                
                // 心跳失败，标记断开并触发重连
                m_bConnected = false;
                
                if (!DoReconnect())
                {
                    Poco::Logger::get("PCC").error("Keepalive reconnect failed after max retries");
                }
            }
            else
            {
                // 心跳成功，确保连接状态为true
                m_bConnected = true;
                m_nReconnectCount = 0; // 重置重连计数
            }
        }
    }
    
    Poco::Logger::get("PCC").information("Keepalive thread exited");
}

int IVS3800_PLAT::SendKeepalive()
{
    try
    {
        if (m_strCookie.empty() || m_strServerIp.empty() || m_nServerPort == 0)
        {
            Poco::Logger::get("PCC").error("SendKeepalive failed: not login yet");
            return -1;
        }
        
        // 创建 HTTPS 会话
        Poco::Net::HTTPSClientSession session(m_strServerIp, m_nServerPort, m_httpContext);
        session.setTimeout(Poco::Timespan(10, 0));  // 10秒超时
        
        // 创建 GET 请求
        Poco::Net::HTTPRequest request(
            Poco::Net::HTTPRequest::HTTP_GET, 
            _KEEP_ALIVE_URL, 
            Poco::Net::HTTPMessage::HTTP_1_1
        );
        
        // 设置请求头
        request.setContentType("application/x-www-form-urlencoded");
        request.set("Cookie", m_strCookie);
        
        // 发送请求
        session.sendRequest(request);
        
        // 接收响应
        Poco::Net::HTTPResponse response;
        std::istream& rs = session.receiveResponse(response);
        
        // 检查 HTTP 状态
        if (response.getStatus() != Poco::Net::HTTPResponse::HTTP_OK) 
        {
            Poco::Logger::get("PCC").error("Keepalive HTTP Error: %d %s", 
                (int)response.getStatus(), response.getReason());
            return -2;
        }
        
        // 读取响应体
        std::string responseBody;
        Poco::StreamCopier::copyToString(rs, responseBody);
        
        // 解析 JSON 响应
        cJSON* pJson = cJSON_Parse(responseBody.c_str());
        if (!pJson)
        {
            Poco::Logger::get("PCC").error("Keepalive failed, invalid JSON: %s", responseBody);
            return -3;
        }
        
        cJSON* pResultCode = cJSON_GetObjectItem(pJson, "resultCode");
        int resultCode = -1;
        if (pResultCode)
        {
            resultCode = pResultCode->valueint;
        }
        cJSON_Delete(pJson);
        
        if (resultCode != 0)
        {
            Poco::Logger::get("PCC").error("Keepalive failed, resultCode=%d", resultCode);
            return -4;
        }
        
        Poco::Logger::get("PCC").debug("Keepalive success");
        return 0;
    }
    catch (Poco::Exception& ex)
    {
        Poco::Logger::get("PCC").error("SendKeepalive exception: %s", ex.displayText());
        return -5;
    }
    catch (std::exception& ex)
    {
        Poco::Logger::get("PCC").error("SendKeepalive std exception: %s", std::string(ex.what()));
        return -6;
    }
    catch (...)
    {
        Poco::Logger::get("PCC").error("SendKeepalive unknown exception");
        return -7;
    }
}

int IVS3800_PLAT::SendLogout()
{
    try
    {
        if (m_strCookie.empty() || m_strServerIp.empty() || m_nServerPort == 0)
        {
            Poco::Logger::get("PCC").error("SendLogout failed: not login yet");
            return -1;
        }

        // 创建 HTTPS 会话
        Poco::Net::HTTPSClientSession session(m_strServerIp, m_nServerPort, m_httpContext);
        session.setTimeout(Poco::Timespan(10, 0));  // 10秒超时

        // 创建 GET 请求
        Poco::Net::HTTPRequest request(
            Poco::Net::HTTPRequest::HTTP_GET,
            _LOGOUT_URL_,
            Poco::Net::HTTPMessage::HTTP_1_1
        );

        // 设置请求头
        request.setContentType("application/x-www-form-urlencoded");
        request.set("Cookie", m_strCookie);

        // 发送请求
        session.sendRequest(request);

        // 接收响应
        Poco::Net::HTTPResponse response;
        std::istream& rs = session.receiveResponse(response);

        // 检查 HTTP 状态
        if (response.getStatus() != Poco::Net::HTTPResponse::HTTP_OK)
        {
            Poco::Logger::get("PCC").error("Logout HTTP Error: %d %s",
                (int)response.getStatus(), response.getReason());
            return -2;
        }

        // 读取响应体
        std::string responseBody;
        Poco::StreamCopier::copyToString(rs, responseBody);

        // 解析 JSON 响应
        cJSON* pJson = cJSON_Parse(responseBody.c_str());
        if (!pJson)
        {
            Poco::Logger::get("PCC").error("Logout failed, invalid JSON: %s", responseBody);
            return -3;
        }

        cJSON* pResultCode = cJSON_GetObjectItem(pJson, "resultCode");
        int resultCode = -1;
        if (pResultCode)
        {
            resultCode = pResultCode->valueint;
        }
        cJSON_Delete(pJson);

        if (resultCode != 0)
        {
            Poco::Logger::get("PCC").error("Logout failed, resultCode=%d", resultCode);
            return -4;
        }

        Poco::Logger::get("PCC").debug("Logout success");
        return 0;
    }
    catch (Poco::Exception& ex)
    {
        Poco::Logger::get("PCC").error("SendLogout exception: %s", ex.displayText());
        return -5;
    }
    catch (std::exception& ex)
    {
        Poco::Logger::get("PCC").error("SendLogout std exception: %s", std::string(ex.what()));
        return -6;
    }
    catch (...)
    {
        Poco::Logger::get("PCC").error("SendLogout unknown exception");
        return -7;
    }
}

//断线重连
bool IVS3800_PLAT::DoReconnect()
{
    std::lock_guard<std::mutex> lock(m_mtxReconnect);
    
    // 已经连接成功，不需要重连
    if (m_bConnected.load())
        return true;
    
    // 超过最大重连次数
    if (m_nReconnectCount >= MAX_RECONNECT_COUNT)
    {
        Poco::Logger::get("PCC").error("Max reconnect count reached: %d", MAX_RECONNECT_COUNT);
        return false;
    }
    
    // 计算退避时间：2^n * base_interval，但不超过最大值
    int nBackoff = (std::min)(
        RECONNECT_BASE_INTERVAL * (1 << m_nReconnectCount.load()),
        RECONNECT_MAX_INTERVAL
    );
    
    Poco::Logger::get("PCC").information("Reconnecting in %d seconds (attempt %d/%d)", 
        nBackoff, m_nReconnectCount.load() + 1, MAX_RECONNECT_COUNT);
    
    // 等待退避时间（分段检查，支持快速退出）
    for (int i = 0; i < nBackoff; ++i)
    {
        if (!m_bWork.load())
        {
            Poco::Logger::get("PCC").information("Work stopped, cancel reconnect");
            return false;
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    // 再次检查是否在工作状态
    if (!m_bWork.load())
    {
        Poco::Logger::get("PCC").information("Work stopped, cancel reconnect");
        return false;

    }
    
    // 尝试重新登录
    int nRet = SendLogin();
    if (nRet == 0)
    {
        m_bConnected = true;
        m_nReconnectCount = 0;
        Poco::Logger::get("PCC").information("Reconnect success");
        return true;
    }
    else
    {
        m_nReconnectCount++;
        Poco::Logger::get("PCC").error("Reconnect failed, ret=%d, will retry later", nRet);
        return false;
    }
}

//发送云台控制
int IVS3800_PLAT::SendPtzcontrol(std::string strReqBody)
{
    try
    {
        // 检查连接状态，如果断开则触发重连
        if (!m_bConnected.load())
        {
            Poco::Logger::get("PCC").warning("SendPtzcontrol: not connected, try reconnect");
            if (!DoReconnect())
            {
                Poco::Logger::get("PCC").error("SendPtzcontrol: reconnect failed");
                return -1;
            }
        }
        
        // 创建 HTTPS 会话
        Poco::Net::HTTPSClientSession session(m_strServerIp, m_nServerPort, m_httpContext);
        session.setTimeout(Poco::Timespan(10, 0));  // 10秒超时
        
        // 创建 POST 请求
        Poco::Net::HTTPRequest request(
            Poco::Net::HTTPRequest::HTTP_POST, 
            _PTZ_CONTROL_URL, 
            Poco::Net::HTTPMessage::HTTP_1_1
        );
        
        // 设置请求头
        request.setContentType("application/json;charset=UTF-8");
        request.set("Cookie", m_strCookie);
        request.setContentLength(strReqBody.size());
        
        // 发送请求
        std::ostream& os = session.sendRequest(request);
        os << strReqBody;
        
        // 接收响应
        Poco::Net::HTTPResponse response;
        std::istream& rs = session.receiveResponse(response);
        
        // 检查 HTTP 状态
        if (response.getStatus() != Poco::Net::HTTPResponse::HTTP_OK) 
        {
            Poco::Logger::get("PCC").error("PTZ control HTTP Error: %d %s", 
                (int)response.getStatus(), response.getReason());
            
            // 如果是401或403，可能是session失效，标记断开连接
            if (response.getStatus() == Poco::Net::HTTPResponse::HTTP_UNAUTHORIZED ||
                response.getStatus() == Poco::Net::HTTPResponse::HTTP_FORBIDDEN)
            {
                m_bConnected = false;
            }
            return -2;
        }
        
        // 读取响应体
        std::string responseBody;
        Poco::StreamCopier::copyToString(rs, responseBody);
        
        // 解析 JSON 响应
        cJSON* pJson = cJSON_Parse(responseBody.c_str());
        if (!pJson)
        {
            Poco::Logger::get("PCC").error("PTZ control failed, invalid JSON: %s", responseBody);
            return -3;
        }
        
        cJSON* pResultCode = cJSON_GetObjectItem(pJson, "resultCode");
        int resultCode = -1;
        if (pResultCode)
        {
            resultCode = pResultCode->valueint;
        }
        
        cJSON* pLockStatus = cJSON_GetObjectItem(pJson, "lockStatus");
        int lockStatus = 0;
        if (pLockStatus)
        {
            lockStatus = pLockStatus->valueint;
        }
        
        cJSON_Delete(pJson);
        
        if (resultCode != 0)
        {
            Poco::Logger::get("PCC").error("PTZ control failed, resultCode=%d, lockStatus=%d", resultCode, lockStatus);
            // 如果resultCode表示session失效，标记断开
            if (resultCode == -1 || resultCode == 401 || resultCode == 403)
            {
                m_bConnected = false;
            }
            return -4;
        }
        
        Poco::Logger::get("PCC").debug("PTZ control success, lockStatus=%d", lockStatus);
        return 0;
    }
    catch (Poco::Exception& ex)
    {
        Poco::Logger::get("PCC").error("SendPtzcontrol exception: %s", ex.displayText());
        // 网络异常，标记断开连接
        m_bConnected = false;
        return -5;
    }
    catch (std::exception& ex)
    {
        Poco::Logger::get("PCC").error("SendPtzcontrol std exception: %s", std::string(ex.what()));
        m_bConnected = false;
        return -6;
    }
    catch (...)
    {
        Poco::Logger::get("PCC").error("SendPtzcontrol unknown exception");
        m_bConnected = false;
        return -7;
    }
}