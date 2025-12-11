#ifndef __OCI_POOL_H__
#define __OCI_POOL_H__

#include "macro.h"
#include "oci_binder.h"
#include "oci_batch.h"
#include "oci_stream.h"
#include "orm/orm_result.h"

#include "loop/loop_worker.h"

#ifdef _OCI_API_EXPORT
#define OCI_API_EXPORT API_EXPORT
#else
#define OCI_API_EXPORT
#endif

class OCI_API_EXPORT OciPool
{
    friend class OciTransaction;

public:
    OciPool(const char *db, const char *user, const char *pwd);
    ~OciPool();

    void execSql(LoopWorker *worker, OciBinder *binder, OrmResult *result, void (*callback)(OrmResult *result));

    void execBatch(LoopWorker *worker, OciBatch *batch, OrmResult *result, void (*callback)(OrmResult *result));

    void execStream(LoopWorker *worker, OciStream *stream, OrmResult *result, void (*callback)(OrmResult *result));

private:
    struct Impl;
    Impl *m_impl;
};

class OCI_API_EXPORT OciTransaction
{
public:
    OciTransaction(OciPool *pool);
    ~OciTransaction();

    void execSql(LoopWorker *worker, OciBinder *binder, OrmResult *result, void (*callback)(OrmResult *result));

    void execBatch(LoopWorker *worker, OciBatch *batch, OrmResult *result, void (*callback)(OrmResult *result));

    void begin(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result));

    void commit(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result));

    void rollback(LoopWorker *worker, OrmResult *result, void (*callback)(OrmResult *result));

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __OCI_POOL_H__
