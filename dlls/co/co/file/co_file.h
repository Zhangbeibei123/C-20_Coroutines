#ifndef __CO_FILE_H__
#define __CO_FILE_H__

#include "defer.h"
#include "../co_coroutine.h"

#include <vector>
#include <string>

#include <assert.h>

#include <Windows.h>

class CoFile
{
public:
    CoFile() : m_handle{ INVALID_HANDLE_VALUE }
    {
    }

    ~CoFile()
    {
        close();
    }

    CoFile(const CoFile &other) = delete;

    CoFile &operator=(const CoFile &other) = delete;

    bool open(const char *path)
    {
        return open(path, GENERIC_READ | GENERIC_WRITE, OPEN_ALWAYS);
    }

    bool open(const char *path, uint32_t access, uint32_t create)
    {
        HANDLE h = CreateFile(path, access, 0, nullptr, create, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr);
        if (h == INVALID_HANDLE_VALUE)
        {
            errno = GetLastError();
            
            return false;
        }

        assert(isLoopThread());
        if (CreateIoCompletionPort(h, threadLoop()->iocp, (ULONG_PTR)h, 0) == nullptr)
        {
            errno = GetLastError();
            CloseHandle(h);
            return false;
        }

        m_handle = h;

        return true;
    }

    bool open(const char* path, uint32_t access, uint32_t dwShareMode, uint32_t create)
    {
        HANDLE h = CreateFile(path, access, dwShareMode, nullptr, create, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr);
        if (h == INVALID_HANDLE_VALUE)
        {
            errno = GetLastError();
            return false;
        }

        assert(isLoopThread());
        if (CreateIoCompletionPort(h, threadLoop()->iocp, (ULONG_PTR)h, 0) == nullptr)
        {
            errno = GetLastError();
            CloseHandle(h);
            return false;
        }

        m_handle = h;

        return true;
    }

    void close()
    {
        if (m_handle != INVALID_HANDLE_VALUE)
        {
            CloseHandle(m_handle);
            m_handle = INVALID_HANDLE_VALUE;
        }
    }

    auto read(char *buf, uint32_t size, uint64_t offset)
    {
        struct Awaitable
        {
            CoFile *file;
            char *buf;
            uint32_t size;
            uint64_t offset;

            LoopIo io;
            std::coroutine_handle<> handle;
            int len;

            Awaitable(CoFile *file, char *buf, uint32_t size, uint64_t offset)
                : file{ file }, buf{ buf }, size{ size }, offset{ offset }, len{ -1 }
            {
                assert(isLoopThread());
                loopIoInit(&io, threadLoop());
            }

            ~Awaitable()
            {
                loopIoClose(&io);
            }

            bool await_ready()
            {
                if (file->m_handle == INVALID_HANDLE_VALUE)
                {
                    errno = EINVAL;
                    len = -1;
                    return true;
                }

                return false;
            }

            bool await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;

                loopIoStart(&io, file->m_handle, io_callback);
                io.req.overlapped.Offset = (DWORD)offset;
                io.req.overlapped.OffsetHigh = (DWORD)(offset >> 32);

                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_IO;
                loopCo.childAddress = &io;

                DWORD numberRead = 0;
                if (!ReadFile(file->m_handle, buf, size, &numberRead, &io.req.overlapped))
                {
                    int error = GetLastError();
                    if (error != ERROR_IO_PENDING)
                    {
                        errno = error;
                        len = -1;
                        return false;
                    }
                }

                return true;
            }

            int await_resume()
            {
                if (handle)
                {
                    auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                    loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                    loopCo.childAddress = nullptr;

                    if (loopCo.terminate)
                    {
                        throw CoroutineInterruptException();
                    }
                }

                return len;
            }

            static void io_callback(LoopIo *io)
            {
                Awaitable *wait = MEMBER_TO_TYPE(io, Awaitable, io);

                DWORD bytes = 0;
                BOOL result = GetOverlappedResult((HANDLE)wait->file->m_handle, &io->req.overlapped, &bytes, TRUE);

                if (result)
                {
                    errno = 0;
                    wait->len = bytes;
                }
                else
                {
                    errno = GetLastError();
                    wait->len = -1;
                }

                wait->handle.resume();
            }
        };

        return Awaitable{ this, buf, size, offset };
    }

    auto write(char *buf, uint32_t size, uint64_t offset)
    {
        struct Awaitable
        {
            CoFile *file;
            char *buf;
            uint32_t size;
            uint64_t offset;

            LoopIo io;
            std::coroutine_handle<> handle;
            int len;

            Awaitable(CoFile *file, char *buf, uint32_t size, uint64_t offset)
                : file{ file }, buf{ buf }, size{ size }, offset{ offset }, len{ -1 }
            {
                assert(isLoopThread());
                loopIoInit(&io, threadLoop());
            }

            ~Awaitable()
            {
                loopIoClose(&io);
            }

            bool await_ready()
            {
                if (file->m_handle == INVALID_HANDLE_VALUE)
                {
                    errno = EINVAL;
                    len = -1;
                    return true;
                }

                return false;
            }

            bool await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;

                loopIoStart(&io, file->m_handle, io_callback);
                io.req.overlapped.Offset = (DWORD)offset;
                io.req.overlapped.OffsetHigh = (DWORD)(offset >> 32);

                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_IO;
                loopCo.childAddress = &io;

                DWORD numberWrite = 0;
                if (!WriteFile(file->m_handle, buf, size, &numberWrite, &io.req.overlapped))
                {
                    int error = GetLastError();
                    if (error != ERROR_IO_PENDING)
                    {
                        errno = error;
                        len = -1;
                        return false;
                    }
                }

                return true;
            }

            int await_resume()
            {
                if (handle)
                {
                    auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                    loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                    loopCo.childAddress = nullptr;

                    if (loopCo.terminate)
                    {
                        throw CoroutineInterruptException();
                    }
                }

                return len;
            }

            static void io_callback(LoopIo *io)
            {
                Awaitable *wait = MEMBER_TO_TYPE(io, Awaitable, io);

                DWORD bytes = 0;
                BOOL result = GetOverlappedResult((HANDLE)wait->file->m_handle, &io->req.overlapped, &bytes, TRUE);

                if (result)
                {
                    errno = 0;
                    wait->len = bytes;
                }
                else
                {
                    errno = GetLastError();
                    wait->len = -1;
                }

                wait->handle.resume();
            }
        };

        return Awaitable{ this, buf, size, offset };
    }

    auto append(char *buf, uint32_t size)
    {
        return write(buf, size, UINT64_MAX);
    }

    Coroutine<bool> readData(char *buf, uint32_t size, uint64_t offset)
    {
        int len;
        int readOffset = 0;
        do
        {
            len = co_await read(buf + readOffset, size - readOffset, offset + readOffset);
            if (len <= 0)
            {
                co_return false;
            }

            readOffset += len;
        } while (readOffset != size);

        co_return true;
    }

    Coroutine<bool> writeData(char *buf, uint32_t size, uint64_t offset)
    {
        int len;
        int writeOffset = 0;
        do
        {
            len = co_await write(buf + writeOffset, size - writeOffset, offset + writeOffset);
            if (len <= 0)
            {
                co_return false;
            }

            writeOffset += len;
        } while (writeOffset != size);

        co_return true;
    }

    Coroutine<bool> appendData(char *buf, uint32_t size)
    {
        int len;
        int writeOffset = 0;

        do
        {
            len = co_await write(buf + writeOffset, size - writeOffset, UINT64_MAX);
            if (len <= 0)
            {
                co_return false;
            }

            writeOffset += len;
        } while (writeOffset != size);

        co_return true;
    }

    Coroutine<std::vector<std::string>> readAllLines()
    {
        std::vector<std::string> lines;

        uint32_t fileOffset = 0;
        uint32_t bufOffset = 0;

        constexpr uint32_t bufSize = 20 * 1024 * 1024;

        char *buf = new char[bufSize + 1];
        defer(delete[] buf;);

        do
        {
            int len = co_await read(buf + bufOffset, bufSize - bufOffset, fileOffset);
            if (len <= 0)
            {
                break;
            }
            fileOffset += len;

            buf[bufOffset + len] = 0;

            char *pBuf = buf;
            char *pDelim = nullptr;

            while ((pDelim = strchr(pBuf, '\n')))
            {
                *pDelim = 0;
                auto &val = lines.emplace_back(pBuf);
                if (val.back() == '\r')
                {
                    val.resize(val.size() - 1);
                }

                pBuf = pDelim + 1;
                pDelim = nullptr;
            }

            if (bufOffset < bufSize - len)
            {
                lines.emplace_back(pBuf);
            }
            else
            {
                bufOffset = (uint32_t)(bufSize - std::distance(buf, pBuf));
                memmove(buf, pBuf, bufOffset);
            }
        } while (true);

        co_return lines;
    }

private:
    HANDLE m_handle;
};

#endif // __CO_FILE_H__
