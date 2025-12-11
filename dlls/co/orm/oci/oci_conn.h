#ifndef __OCI_CONN_H__
#define __OCI_CONN_H__

#include "macro.h"
#include "oci_binder.h"
#include "oci_batch.h"
#include "oci_stream.h"

#include "orm/orm_result.h"

#ifdef _OCI_API_EXPORT
#define OCI_API_EXPORT API_EXPORT
#else
#define OCI_API_EXPORT
#endif

class OCI_API_EXPORT OciConn
{
public:
    OciConn(const char *db, const char *user, const char *pwd, bool autoCommit, uint32_t fetchSize);
    ~OciConn();

    void exeSql(OciBinder *binder, OrmResult *result);

    void exeBatch(OciBatch *batch, OrmResult *result);

    void exeStream(OciStream *stream, OrmResult *result);

    void begin(OrmResult *result);

    void commit(OrmResult *result);

    void rollback(OrmResult *result);

private:
    bool checkConnection();

private:
    struct Impl;
    Impl *m_impl;
};

#endif // __OCI_CONN_H__
