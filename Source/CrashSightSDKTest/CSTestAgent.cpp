// Fill out your copyright notice in the Description page of Project Settings.

// #define USE_CRASHSIGHT 


#ifdef USE_CRASHSIGHT

#if PLATFORM_ANDROID

#elif PLATFORM_IOS

#elif PLATFORM_WINDOWS

#endif


#include "CSTestAgent.h"
#include "CrashSightAgent.h"
#include "UQMCrash.h"

using namespace UQM;
using namespace GCloud::CrashSight;

CSTestAgent::CSTestAgent()
{
}

CSTestAgent::~CSTestAgent()
{
}


void CSTestAgent::TestInitCS() {
    UE_LOG(LogTemp, Warning, TEXT("Init CrashSight!"));
    GEngine->AddOnScreenDebugMessage(0, 1.0f, FColor::Red, TEXT("Init CrashSight!"));

#if PLATFORM_ANDROID
    CrashSightAgent::ConfigDebugMode (true);
    CrashSightAgent::SetAppVersion("android appVersion");
    CrashSightAgent::ConfigCrashServerUrl("https://android.crashsight.qq.com/pb/async");
    CrashSightAgent::InitWithAppId("39bdeb63a2");
#elif PLATFORM_IOS
    CrashSightAgent::ConfigDebugMode (true);
    CrashSightAgent::SetAppVersion("ios appVersion");
    CrashSightAgent::ConfigCrashServerUrl("https://ios.crashsight.qq.com/pb/sync");
    CrashSightAgent::InitWithAppId("1f29ad1a5a");
#elif PLATFORM_WINDOWS
    // CrashSightAgent::ConfigDebugMode (true);
    CrashSightAgent::SetAppVersion("windows appVersion");
    CrashSightAgent::ConfigCrashServerUrl("pc.crashsight.qq.com");
    CrashSightAgent::InitWithAppId("b9d1753475"); 
    CrashSightAgent::SetVehEnable(true);
    CrashSightAgent::UnrealCriticalErrorEnable(true);
#endif

}

void CSTestAgent::TestReportException()
{
    UE_LOG(LogTemp, Warning, TEXT("Report Exception!"));
    GEngine->AddOnScreenDebugMessage(0, 1.0f, FColor::Red, TEXT("Report Exception!"));

    //不带附件的上报错误
#if PLATFORM_ANDROID
    CrashSightAgent::ReportException(4,"AndroidRepeortException", "TestReason", "TestStackTrace", "TestExtras", false, 1);
#elif PLATFORM_IOS
    CrashSightAgent::ReportException(5,"iOSReportException", "TestReason", "TestStackTrace", "TestExtras", false, 1);
#elif PLATFORM_WINDOWS
    CrashSightAgent::ReportException(6,"WindowsReportException", "TestReason", "TestStackTrace", "TestExtras", false, 1);
#endif

    //带附件的上报错误
#if PLATFORM_ANDROID
    // Android: 使用应用专用外部存储
    FString AndroidAttachmentPath = FPaths::Combine(
        FPlatformMisc::ProjectDir(), 
        TEXT("Saved"),
        TEXT("test_attachment_android.txt")
    );
    FPlatformFileManager::Get().GetPlatformFile().CreateDirectoryTree(*FPaths::GetPath(AndroidAttachmentPath));
    FFileHelper::SaveStringToFile(TEXT("Android test attachment content"), *AndroidAttachmentPath);
    
    CrashSightAgent::ReportException(4, "AndroidRepeortAttachmentException", "TestAttachmentReason", "TestAttachmentStackTrace", "TestAttachmentExtras", false, 1, true, TCHAR_TO_UTF8(*AndroidAttachmentPath));
#elif PLATFORM_IOS
    // iOS: 使用文档目录
    FString IOSAttachmentPath = FPaths::Combine(
        FPlatformProcess::UserDir(), 
        TEXT("Documents"),
        TEXT("test_attachment_ios.txt")
    );
    FPlatformFileManager::Get().GetPlatformFile().CreateDirectoryTree(*FPaths::GetPath(IOSAttachmentPath));
    FFileHelper::SaveStringToFile(TEXT("iOS test attachment content"), *IOSAttachmentPath);
    
    CrashSightAgent::ReportException(5, "iOSReportAttachmentException", "TestAttachmentReason", "TestAttachmentStackTrace", "TestAttachmentExtras", false, 1, true, TCHAR_TO_UTF8(*IOSAttachmentPath));

#elif PLATFORM_WINDOWS
    // 创建Windows附件文件 - 使用项目根目录下的Saved目录
    FString WindowsAttachmentPath = FPaths::Combine(
        FPaths::ProjectDir(), 
        TEXT("Saved"),
        TEXT("test_attachment_windows.txt")
    );
    
    // 确保目录存在
    FPlatformFileManager::Get().GetPlatformFile().CreateDirectoryTree(*FPaths::GetPath(WindowsAttachmentPath));
    FFileHelper::SaveStringToFile(TEXT("Windows test attachment content"), *WindowsAttachmentPath);
    
    // 添加路径日志以便调试
    UE_LOG(LogTemp, Warning, TEXT("Attachment path: %s"), *WindowsAttachmentPath);
    GEngine->AddOnScreenDebugMessage(0, 1.0f, FColor::Red, FString::Printf(TEXT("Attachment path: %s"), *WindowsAttachmentPath));
    
    CrashSightAgent::ReportException(6, "WindowsReportAttachmentException", "TestAttachmentReason", "TestAttachmentStackTrace", "TestAttachmentExtras", false, 1, true, TCHAR_TO_UTF8(*WindowsAttachmentPath));
#endif
}

void CSTestAgent::TestPrintLog()
{
    int errorCode = 404;
    FString errorMsg = TEXT("Test %errorMsg Not F%oun%d");
#if PLATFORM_ANDROID
    CrashSightAgent::PrintLog(LogSeverity::LogError, "Error code: %d, message: %s %f %c %u", errorCode, TCHAR_TO_UTF8(*errorMsg)); 
#elif PLATFORM_IOS
    CrashSightAgent::PrintLog(LogSeverity::LogError, "Error code: %d, message: %s %f %c %u", errorCode, TCHAR_TO_UTF8(*errorMsg)); 
#elif PLATFORM_WINDOWS
    CrashSightAgent::PrintLog(LogSeverity::LogError, "Error code: %d, message: %s %f %c %u", errorCode, TCHAR_TO_UTF8(*errorMsg)); 
#endif
}

void CSTestAgent::TestPlatformCrash()
{
#if PLATFORM_ANDROID
    CrashSightAgent::TestJavaCrash();
#elif PLATFORM_IOS
    CrashSightAgent::TestOcCrash();
#elif PLATFORM_WINDOWS

#endif
}

void CSTestAgent::TestNativeCrash()
{
    CrashSightAgent::TestNativeCrash();
}

void CSTestAgent::TestOOMCrash()
{
#if PLATFORM_IOS || PLATFORM_ANDROID
    CrashSightAgent::TestOomCrash();
#endif
}

void CSTestAgent::TestANR()
{
#if PLATFORM_IOS || PLATFORM_ANDROID
    CrashSightAgent::TestANR();
#endif
}

 

#endif