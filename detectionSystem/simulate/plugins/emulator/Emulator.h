#ifndef __EMULATOR_H__
#define __EMULATOR_H__

#include "macro.h"

#include "co/co_coroutine.h"
#include "co/notify/co_notify.h"

#ifdef _EMULATOR_API_EXPORT
#define EMULATOR_API_EXPORT API_EXPORT
#else
#define EMULATOR_API_EXPORT
#endif

#include <QWidget>

class EMULATOR_API_EXPORT Emulator
{
public:
    virtual const char *name() = 0; // 模拟器名称

    virtual const char *systemName() = 0; // 系统名称

    virtual QWidget *widget() = 0; // 存储界面

    virtual Coroutine<void> initStation(const char *path) = 0;

    virtual Coroutine<void> run() { co_return; };

    virtual Coroutine<void> stop() { co_return; };
};

class EMULATOR_API_EXPORT EmulatorManager
{
public:
    using EmulatorBuilder = std::function<Emulator *(int)>;

public:
    static EmulatorManager *getInstance();

public:
    EmulatorManager();
    ~EmulatorManager();

public:
    Coroutine<void> init();

    Coroutine<void> run();

    Coroutine<void> stop();

public:
    void clearEmulators();

    const std::vector<Emulator *> &emulators();

    void addEmulator(Emulator *emulator);

    const std::map<std::string, EmulatorBuilder> &emulatorBuilders();

    void addEmulatorBuilder(const std::string &name, EmulatorBuilder builder);

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __EMULATOR_H__
