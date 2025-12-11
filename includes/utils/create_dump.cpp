#include <windows.h>
#include <DbgHelp.h>

#pragma comment(lib, "dbghelp.lib")

#include <string>

static std::string g_dumpFile = "";

static std::string getCurrentName()
{
    char fileFullPath[256];
    ::GetModuleFileNameA(NULL, fileFullPath, 256);
    std::string processName(fileFullPath);
    size_t nPos = processName.rfind('\\');
    processName = processName.substr(nPos + 1, processName.length() - 1);

    return processName;
}

static long WINAPI unhandleExceptionFilter(_EXCEPTION_POINTERS *exceptioninfo)
{
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);

    HANDLE file = CreateFileA(g_dumpFile.c_str(), GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE)
    {
        MINIDUMP_EXCEPTION_INFORMATION exInfo;
        exInfo.ThreadId = ::GetCurrentThreadId();
        exInfo.ExceptionPointers = exceptioninfo;
        exInfo.ClientPointers = FALSE;
        //   write   the   dump
        BOOL ok = MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), file, MiniDumpNormal, &exInfo, NULL, NULL);
        CloseHandle(file);

        if (!ok)
        {
            DWORD dw = GetLastError();
            // 写dump文件出错处理,异常交给windows处理
            return EXCEPTION_CONTINUE_SEARCH;
        }
        else
        { // 在异常处结束
            return EXCEPTION_EXECUTE_HANDLER;
        }
    }
    else
    {
        return EXCEPTION_CONTINUE_SEARCH;
    }

    return EXCEPTION_EXECUTE_HANDLER;
}

static bool preventSetUnhandledExceptionFilter()
{
    HMODULE hKernel32 = LoadLibrary("kernel32.dll");
    if (hKernel32 == NULL)
        return FALSE;
    void *pOrgEntry = GetProcAddress(hKernel32, "SetUnhandledExceptionFilter");
    if (pOrgEntry == NULL)
        return FALSE;

#ifdef _M_IX86
    // Code for x86:
    // 33 C0                xor         eax,eax
    // C2 04 00             ret         4
    unsigned char szExecute[] = {0x33, 0xC0, 0xC2, 0x04, 0x00};
#elif _M_X64
    // 33 C0                xor         eax,eax
    // C3                   ret
    unsigned char szExecute[] = {0x33, 0xC0, 0xC3};
#else
#error "The following code only works for x86 and x64!"
#endif

    SIZE_T bytesWritten = 0;
    BOOL bRet = WriteProcessMemory(GetCurrentProcess(), pOrgEntry, szExecute, sizeof(szExecute), &bytesWritten);
    return bRet;
}

static bool declarDumpFile(std::string dmpFileName)
{
    SYSTEMTIME syt;
    GetLocalTime(&syt);

    char c[MAX_PATH];
    sprintf_s(c, MAX_PATH, "%04d%02d%02d%02d%02d%02d", syt.wYear, syt.wMonth, syt.wDay, syt.wHour, syt.wMinute, syt.wSecond);
    g_dumpFile = std::string(c);
    if (!dmpFileName.empty())
    {
        g_dumpFile += dmpFileName;
    }
    g_dumpFile += std::string(".dmp");

    SetUnhandledExceptionFilter(unhandleExceptionFilter);

    preventSetUnhandledExceptionFilter();
    return true;
}

// 加入dump文件
static bool g_createDump = declarDumpFile(getCurrentName());