#include "oci_conn.h"

#include "ocilib.h"

#include "defer.h"

#include <unordered_map>

#include <mutex>
#include <format>
#include <string_view>

#include <assert.h>

#define RESULT_ERR()                                \
    OCI_Error *err = OCI_GetLastError();            \
    result->success = false;                        \
    result->errCode = OCI_ErrorGetOCICode(err);     \
    result->errMsg = OCI_ErrorGetString(err)

#define ERR_RETURN(_func) if(!_func){RESULT_ERR(); return;}

#define CHECK_RETURN(_ele) if(_ele == nullptr){RESULT_ERR(); return;}

#define ELEM_ERR_RETURN(_func) if(!_func){RESULT_ERR(); OCI_ElemFree(em);return;}


void ociExeSql(OCI_Connection *conn, OciBinder *binder, OrmResult *result, uint32_t fetchSize)
{
    // stmt
    OCI_Statement *stmt = OCI_StatementCreate(conn);
    CHECK_RETURN(stmt);

    defer(OCI_StatementFree(stmt););

    // prepare
    ERR_RETURN(OCI_Prepare(stmt, binder->m_sql.data()));

    // fetch
    if (fetchSize > 0)
    {
        ERR_RETURN(OCI_SetFetchSize(stmt, fetchSize));
    }

    std::vector<OCI_Lob *> lobs;
    defer(for (auto &lob : lobs) {
        OCI_LobFree(lob);
    });

    for (auto &bindParam : binder->m_params)
    {
        // data
        switch (bindParam.type)
        {
        case OCI_BINDER_TYPE_BOOL:
            ERR_RETURN(OCI_BindShort(stmt, bindParam.placeholder.data(), &bindParam.s16));
            break;
        case OCI_BINDER_TYPE_INT8:
            ERR_RETURN(OCI_BindShort(stmt, bindParam.placeholder.data(), &bindParam.s16));
            break;
        case OCI_BINDER_TYPE_INT16:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindShort(stmt, bindParam.placeholder.data(), (short *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_INT32:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindInt(stmt, bindParam.placeholder.data(), (int *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_INT64:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindBigInt(stmt, bindParam.placeholder.data(), (big_int *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_UINT8:
            ERR_RETURN(OCI_BindUnsignedShort(stmt, bindParam.placeholder.data(), &bindParam.u16));
            break;
        case OCI_BINDER_TYPE_UINT16:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindUnsignedShort(stmt, bindParam.placeholder.data(), (unsigned short *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_UINT32:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindUnsignedInt(stmt, bindParam.placeholder.data(), (unsigned int *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_UINT64:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindUnsignedBigInt(stmt, bindParam.placeholder.data(), (big_uint *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_FLOAT:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindFloat(stmt, bindParam.placeholder.data(), (float *)bindParam.data));
            break;
        case OCI_BINDER_TYPE_DOUBLE:
            assert(bindParam.data != nullptr);
            ERR_RETURN(OCI_BindDouble(stmt, bindParam.placeholder.data(), (double *)bindParam.data));

            break;
        case OCI_BINDER_TYPE_RAW:
        {
            if (bindParam.data == nullptr)
            {
                ERR_RETURN(OCI_BindRaw(stmt, bindParam.placeholder.data(), (void *)"", 2000));
            }
            else
            {
                ERR_RETURN(OCI_BindRaw(stmt, bindParam.placeholder.data(), (void *)bindParam.data, 2000));
            }

            auto bind = OCI_GetBind2(stmt, bindParam.placeholder.data());
            CHECK_RETURN(bind);

            if (bindParam.len > 0)
            {
                ERR_RETURN(OCI_BindSetDataSize(bind, bindParam.len));
            }
            else
            {
                ERR_RETURN(OCI_BindSetNull(bind));
            }
        }
        break;
        case OCI_BINDER_TYPE_TEXT:
            if (bindParam.data == nullptr)
            {
                ERR_RETURN(OCI_BindString(stmt, bindParam.placeholder.data(), (otext *)"", 0));
            }
            else
            {
                ERR_RETURN(OCI_BindString(stmt, bindParam.placeholder.data(), (otext *)bindParam.data, bindParam.len));
            }
            break;
        case OCI_BINDER_TYPE_BLOB:
        {
            OCI_Lob *lob = OCI_LobCreate(conn, OCI_BLOB);
            CHECK_RETURN(lob);

            lobs.emplace_back(lob);

            if (bindParam.data == nullptr || bindParam.len == 0)
            {
                ERR_RETURN(OCI_BindLob(stmt, bindParam.placeholder.data(), lob));
            }
            else
            {
                unsigned int charCount = 0;
                ERR_RETURN(OCI_LobWrite2(lob, (void *)bindParam.data, &charCount, &bindParam.len));
                ERR_RETURN(OCI_BindLob(stmt, bindParam.placeholder.data(), lob));
            }
        }
        break;
        default:
            assert(false);
            break;
        }
    }

    std::vector<OCI_Coll *> colls;
    defer(for (auto &coll : colls) {
        OCI_CollClear(coll);
        OCI_CollFree(coll);
    });

    for (auto &binderColl : binder->m_colls)
    {
        OCI_TypeInfo *typeInfo = OCI_TypeInfoGet(conn, binderColl.collName.data(), OCI_TIF_TYPE);
        CHECK_RETURN(typeInfo);

        OCI_Coll *coll = OCI_CollCreate(typeInfo);
        CHECK_RETURN(coll);

        colls.emplace_back(coll);

        ERR_RETURN(OCI_BindColl(stmt, binderColl.placeholder.data(), coll));

        // data
        switch (binderColl.type)
        {
        case OCI_BINDER_TYPE_BOOL:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                bool *val = (bool *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetBoolean(em, val[i] ? TRUE : FALSE));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_INT8:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int8_t *val = (int8_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetShort(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_INT16:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int16_t *val = (int16_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetShort(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_INT32:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int32_t *val = (int32_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetInt(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }

            break;
        case OCI_BINDER_TYPE_INT64:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int64_t *val = (int64_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetBigInt(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }

            break;
        case OCI_BINDER_TYPE_UINT8:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int8_t *val = (int8_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetUnsignedShort(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_UINT16:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int16_t *val = (int16_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetUnsignedShort(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_UINT32:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int32_t *val = (int32_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetUnsignedInt(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_UINT64:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                int64_t *val = (int64_t *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetUnsignedBigInt(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_FLOAT:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                float *val = (float *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetFloat(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_DOUBLE:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                double *val = (double *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetDouble(em, val[i]));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_RAW:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                ELEM_ERR_RETURN(OCI_ElemSetRaw(em, (void *)binderColl.data, binderColl.size));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_TEXT:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                std::string *val = (std::string *)binderColl.data;
                ELEM_ERR_RETURN(OCI_ElemSetString(em, val[i].c_str()));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        case OCI_BINDER_TYPE_BLOB:
            for (uint32_t i = 0; i < binderColl.size; i++)
            {
                OCI_Elem *em = OCI_ElemCreate(typeInfo);
                CHECK_RETURN(em);

                OCI_Lob *lob = OCI_LobCreate(conn, OCI_BLOB);
                CHECK_RETURN(lob);

                lobs.emplace_back(lob);

                unsigned int charCount = 0;
                ELEM_ERR_RETURN(OCI_LobWrite2(lob, (void *)binderColl.data, &charCount, &binderColl.size));

                ELEM_ERR_RETURN(OCI_ElemSetLob(em, lob));

                ELEM_ERR_RETURN(OCI_CollAppend(coll, em));
            }
            break;
        default:
            assert(false);
            break;
        }
    }

    // exec
    ERR_RETURN(OCI_Execute(stmt));

    result->success = true;

    // result
    OCI_Resultset *rs = OCI_GetResultset(stmt);
    if (rs == nullptr)
    {
        return;
    }

    // get types once
    std::vector<OrmResultType> types;
    uint32_t count = OCI_GetColumnCount(rs);
    for (uint32_t i = 1; i <= count; i++)
    {
        OCI_Column *col = OCI_GetColumn(rs, i);
        CHECK_RETURN(col);

        uint32_t type = OCI_ColumnGetType(col);
        switch (type)
        {
        case OCI_CDT_NUMERIC:
            if (OCI_ColumnGetScale(col) > 0)
            {
                types.emplace_back(ORM_RESULT_TYPE_DOUBLE);
            }
            else
            {
                types.emplace_back(ORM_RESULT_TYPE_INTEGER);
            }
            break;
        case OCI_CDT_TEXT:
            types.emplace_back(ORM_RESULT_TYPE_TEXT);
            break;
        case OCI_CDT_RAW:
            types.emplace_back(ORM_RESULT_TYPE_RAW);
            break;
        case OCI_CDT_LOB:
            if (uint32_t subType = OCI_ColumnGetSubType(col); subType == OCI_BLOB)
            {
                types.emplace_back(ORM_RESULT_TYPE_BLOB);
            }
            else
            {
                types.emplace_back(ORM_RESULT_TYPE_UNKNOWN);
                assert(false);
            }
            break;
        default:
            // not support type
            types.emplace_back(ORM_RESULT_TYPE_UNKNOWN);
            assert(false);
            break;
        }
    }

    if (types.empty())
    {
        return;
    }

    // fetch results
    while (OCI_FetchNext(rs))
    {
        OrmResultRow *row = new OrmResultRow();
        row->size = (uint32_t)types.size();
        row->cols = new OrmResultCol[types.size()];
        for (int i = 0; i < types.size(); i++)
        {
            OrmResultCol *col = row->cols + i;
            col->type = types[i];
            switch (col->type)
            {
            case ORM_RESULT_TYPE_INTEGER:
                col->u64 = OCI_GetUnsignedBigInt(rs, i + 1);
                break;
            case ORM_RESULT_TYPE_DOUBLE:
                col->d = OCI_GetDouble(rs, i + 1);
                break;
            case ORM_RESULT_TYPE_TEXT:
                col->len = OCI_GetDataLength(rs, i + 1);
                if (col->len > 0)
                {
                    col->data = new char[col->len];
                    memcpy_s(col->data, col->len, OCI_GetString(rs, i + 1), col->len);
                }
                else
                {
                    col->data = nullptr;
                }
                break;
            case ORM_RESULT_TYPE_RAW:
                col->len = OCI_GetDataLength(rs, i + 1);
                if (col->len > 0)
                {
                    col->data = new char[col->len];
                    OCI_GetRaw(rs, i + 1, col->data, col->len);
                }
                else
                {
                    col->data = nullptr;
                }
                break;
            case ORM_RESULT_TYPE_BLOB:
            {
                OCI_Lob *lob = OCI_GetLob(rs, i + 1);
                col->len = (uint32_t)OCI_LobGetLength(lob);
                if (col->len > 0)
                {
                    unsigned int charCount = 0;
                    col->data = new char[col->len];
                    OCI_LobRead2(lob, col->data, &charCount, &col->len);
                }
                else
                {
                    col->data = 0;
                }
            }
            break;
            default:
                assert(false);
                break;
            }
        }

        result->rows.emplace_back(row);
    }
}

void ociExeBatch(OCI_Connection *conn, OciBatch *batch, OrmResult *result)
{
    // new stmt
    OCI_Statement *stmt = OCI_StatementCreate(conn);
    CHECK_RETURN(stmt);

    defer(OCI_StatementFree(stmt););

    // prepare
    ERR_RETURN(OCI_Prepare(stmt, batch->m_sql.data()));

    // bind params
    assert(batch->m_size > 0);
    ERR_RETURN(OCI_BindArraySetSize(stmt, batch->m_size));

    std::vector<OCI_Lob **> lobs;
    defer(for (auto &lob : lobs) {
        OCI_LobArrayFree(lob);
    });

    for (auto &param : batch->m_params)
    {
        switch (param.type)
        {
        case OCI_BATCH_TYPE_INT16_ARRAY:
            ERR_RETURN(OCI_BindArrayOfShorts(stmt, param.placeholder.data(), (short *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_INT32_ARRAY:
            ERR_RETURN(OCI_BindArrayOfInts(stmt, param.placeholder.data(), (int *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_INT64_ARRAY:
            ERR_RETURN(OCI_BindArrayOfBigInts(stmt, param.placeholder.data(), (big_int *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_UINT16_ARRAY:
            ERR_RETURN(OCI_BindArrayOfUnsignedShorts(stmt, param.placeholder.data(), (unsigned short *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_UINT32_ARRAY:
            ERR_RETURN(OCI_BindArrayOfUnsignedInts(stmt, param.placeholder.data(), (unsigned int *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_UINT64_ARRAY:
            ERR_RETURN(OCI_BindArrayOfUnsignedBigInts(stmt, param.placeholder.data(), (big_uint *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_FLOAT_ARRAY:
            ERR_RETURN(OCI_BindArrayOfFloats(stmt, param.placeholder.data(), (float *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_DOUBLE_ARRAY:
            ERR_RETURN(OCI_BindArrayOfDoubles(stmt, param.placeholder.data(), (double *)param.data, 0));
            break;
        case OCI_BATCH_TYPE_TEXT_ARRAY:
            ERR_RETURN(OCI_BindArrayOfStrings(stmt, param.placeholder.data(), (char *)param.data, param.len, 0));
            break;
        case OCI_BATCH_TYPE_RAW_ARRAY:
        {
            ERR_RETURN(OCI_BindArrayOfRaws(stmt, param.placeholder.data(), param.data, param.len, 0));

            OCI_Bind *bind = OCI_GetBind2(stmt, param.placeholder.data());
            CHECK_RETURN(bind);

            for (uint32_t i = 0; i < batch->m_size; i++)
            {
                if (param.size[i] > 0)
                {
                    ERR_RETURN(OCI_BindSetDataSizeAtPos(bind, i + 1, param.size[i]));
                }
                else
                {
                    ERR_RETURN(OCI_BindSetNullAtPos(bind, i + 1));
                }
            }
        }
        break;
        case OCI_BATCH_TYPE_BLOB_ARRAY:
        {
            auto lob = OCI_LobArrayCreate(conn, OCI_BLOB, batch->m_size);
            CHECK_RETURN(lob);

            lobs.emplace_back(lob);

            unsigned int charCount = 0;
            void **data = (void **)param.data;
            for (uint32_t i = 0; i < batch->m_size; i++)
            {
                if (param.size[i] > 0)
                {
                    ERR_RETURN(OCI_LobWrite2(lob[i], data[i], &charCount, param.size + i));
                }
            }

            ERR_RETURN(OCI_BindArrayOfLobs(stmt, param.placeholder.data(), lob, OCI_BLOB, 0));
        }
        break;
        default:
            assert(false);
            break;
        }
    }

    // exec
    if (!OCI_Execute(stmt))
    {
        RESULT_ERR();

        auto batchErr = OCI_GetBatchError(stmt);
        if (batchErr != nullptr)
        {
            result->errCode = OCI_ErrorGetOCICode(batchErr);
            result->errMsg = OCI_ErrorGetString(batchErr);
        }

        return;
    }

    // success
    result->success = true;
}

void ociExeStream(OCI_Connection *conn, OciStream *stream, OrmResult *result, uint32_t fetchSize)
{
    if (stream->m_state == OCI_STREAM_STATE_FINISH)
    {
        result->success = true;
        return;
    }

    if (stream->m_state == OCI_STREAM_STATE_INIT)
    {
        // stmt
        OCI_Statement *stmt = OCI_StatementCreate(conn);
        CHECK_RETURN(stmt);

        stream->m_stmt = stmt;

        // prepare
        ERR_RETURN(OCI_Prepare(stream->m_stmt, stream->m_sql.data()));

        // fetch
        if (fetchSize > 0)
        {
            ERR_RETURN(OCI_SetFetchSize(stream->m_stmt, fetchSize));
        }

        for (auto &bindParam : stream->m_params)
        {
            // data
            switch (bindParam.type)
            {
            case OCI_BINDER_TYPE_BOOL:
                ERR_RETURN(OCI_BindShort(stmt, bindParam.placeholder.data(), &bindParam.s16));
                break;
            case OCI_BINDER_TYPE_INT8:
                ERR_RETURN(OCI_BindShort(stmt, bindParam.placeholder.data(), &bindParam.s16));
                break;
            case OCI_BINDER_TYPE_INT16:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindShort(stmt, bindParam.placeholder.data(), (short *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_INT32:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindInt(stmt, bindParam.placeholder.data(), (int *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_INT64:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindBigInt(stmt, bindParam.placeholder.data(), (big_int *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_UINT8:
                ERR_RETURN(OCI_BindUnsignedShort(stmt, bindParam.placeholder.data(), &bindParam.u16));
                break;
            case OCI_BINDER_TYPE_UINT16:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindUnsignedShort(stmt, bindParam.placeholder.data(), (unsigned short *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_UINT32:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindUnsignedInt(stmt, bindParam.placeholder.data(), (unsigned int *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_UINT64:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindUnsignedBigInt(stmt, bindParam.placeholder.data(), (big_uint *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_FLOAT:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindFloat(stmt, bindParam.placeholder.data(), (float *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_DOUBLE:
                assert(bindParam.data != nullptr);
                ERR_RETURN(OCI_BindDouble(stmt, bindParam.placeholder.data(), (double *)bindParam.data));
                break;
            case OCI_BINDER_TYPE_RAW:
            {
                if (bindParam.data == nullptr)
                {
                    ERR_RETURN(OCI_BindRaw(stmt, bindParam.placeholder.data(), (void*)"", 2000));
                }
                else
                {
                    ERR_RETURN(OCI_BindRaw(stmt, bindParam.placeholder.data(), (void *)bindParam.data, 2000));
                }

                auto bind = OCI_GetBind2(stmt, bindParam.placeholder.data());
                CHECK_RETURN(bind);

                if (bindParam.len > 0)
                {
                    ERR_RETURN(OCI_BindSetDataSize(bind, bindParam.len));
                }
                else
                {
                    ERR_RETURN(OCI_BindSetNull(bind));
                }
            }
            break;
            case OCI_BINDER_TYPE_TEXT:
                if (bindParam.data == nullptr)
                {
                    ERR_RETURN(OCI_BindString(stmt, bindParam.placeholder.data(), (otext *)"", 0));
                }
                else
                {
                    ERR_RETURN(OCI_BindString(stmt, bindParam.placeholder.data(), (otext *)bindParam.data, bindParam.len));
                }
                break;
            case OCI_BINDER_TYPE_BLOB:
            {
                OCI_Lob *lob = OCI_LobCreate(conn, OCI_BLOB);
                CHECK_RETURN(lob);

                stream->m_lobs.emplace_back(lob);

                if (bindParam.data == nullptr || bindParam.len == 0)
                {
                    ERR_RETURN(OCI_BindLob(stmt, bindParam.placeholder.data(), lob));
                }
                else
                {
                    unsigned int charCount = 0;
                    ERR_RETURN(OCI_LobWrite2(lob, (void *)bindParam.data, &charCount, &bindParam.len));

                    ERR_RETURN(OCI_BindLob(stmt, bindParam.placeholder.data(), lob));
                }
            }
            break;
            default:
                assert(false);
                break;
            }
        }

        // exec
        ERR_RETURN(OCI_Execute(stmt));

        stream->m_state = OCI_STREAM_STATE_QUERY;
    }

    assert(stream->m_state == OCI_STREAM_STATE_QUERY);
    result->success = true;

    if (stream->m_result == nullptr)
    {
        // result
        OCI_Resultset *rs = OCI_GetResultset(stream->m_stmt);
        if (rs == nullptr)
        {
            stream->m_state = OCI_STREAM_STATE_FINISH;
            return;
        }

        // get types once
        std::vector<OrmResultType> types;
        uint32_t count = OCI_GetColumnCount(rs);
        for (uint32_t i = 1; i <= count; i++)
        {
            OCI_Column *col = OCI_GetColumn(rs, i);
            CHECK_RETURN(col);

            uint32_t type = OCI_ColumnGetType(col);
            switch (type)
            {
            case OCI_CDT_NUMERIC:
                if (OCI_ColumnGetScale(col) > 0)
                {
                    types.emplace_back(ORM_RESULT_TYPE_DOUBLE);
                }
                else
                {
                    types.emplace_back(ORM_RESULT_TYPE_INTEGER);
                }
                break;
            case OCI_CDT_TEXT:
                types.emplace_back(ORM_RESULT_TYPE_TEXT);
                break;
            case OCI_CDT_RAW:
                types.emplace_back(ORM_RESULT_TYPE_RAW);
                break;
            case OCI_CDT_LOB:
                if (uint32_t subType = OCI_ColumnGetSubType(col); subType == OCI_BLOB)
                {
                    types.emplace_back(ORM_RESULT_TYPE_BLOB);
                }
                else
                {
                    types.emplace_back(ORM_RESULT_TYPE_UNKNOWN);
                    assert(false);
                }
                break;
            default:
                // not support type
                types.emplace_back(ORM_RESULT_TYPE_UNKNOWN);
                assert(false);
                break;
            }
        }

        if (types.empty())
        {
            stream->m_state = OCI_STREAM_STATE_FINISH;
            return;
        }

        stream->m_result = rs;
        stream->m_types = std::move(types);
    }

    assert(stream->m_result != nullptr);

    // fetch results
    uint32_t count = 0;
    while (OCI_FetchNext(stream->m_result) && count++ < stream->m_fetchSize)
    {
        OrmResultRow *row = new OrmResultRow();
        row->size = (uint32_t)stream->m_types.size();
        row->cols = new OrmResultCol[stream->m_types.size()];
        for (int i = 0; i < stream->m_types.size(); i++)
        {
            OrmResultCol *col = row->cols + i;
            col->type = stream->m_types[i];
            switch (col->type)
            {
            case ORM_RESULT_TYPE_INTEGER:
                col->u64 = OCI_GetUnsignedBigInt(stream->m_result, i + 1);
                break;
            case ORM_RESULT_TYPE_DOUBLE:
                col->d = OCI_GetDouble(stream->m_result, i + 1);
                break;
            case ORM_RESULT_TYPE_TEXT:
                col->len = OCI_GetDataLength(stream->m_result, i + 1);
                if (col->len > 0)
                {
                    col->data = new char[col->len];
                    memcpy_s(col->data, col->len, OCI_GetString(stream->m_result, i + 1), col->len);
                }
                else
                {
                    col->data = nullptr;
                }
                break;
            case ORM_RESULT_TYPE_RAW:
                col->len = OCI_GetDataLength(stream->m_result, i + 1);
                if (col->len > 0)
                {
                    col->data = new char[col->len];
                    OCI_GetRaw(stream->m_result, i + 1, col->data, col->len);
                }
                else
                {
                    col->data = nullptr;
                }
                break;
            case ORM_RESULT_TYPE_BLOB:
            {
                OCI_Lob *lob = OCI_GetLob(stream->m_result, i + 1);
                col->len = (uint32_t)OCI_LobGetLength(lob);
                if (col->len > 0)
                {
                    unsigned int charCount = 0;
                    col->data = new char[col->len];
                    OCI_LobRead2(lob, col->data, &charCount, &col->len);
                }
                else
                {
                    col->data = 0;
                }
            }
            break;
            default:
                assert(false);
                break;
            }
        }

        result->rows.emplace_back(row);
    }

    if (count < stream->m_fetchSize)
    {
        stream->m_state = OCI_STREAM_STATE_FINISH;
    }
}

void ociCommit(OCI_Connection *conn, OrmResult *result)
{
    ERR_RETURN(OCI_Commit(conn));

    result->success = true;
}

void ociRollback(OCI_Connection *conn, OrmResult *result)
{
    ERR_RETURN(OCI_Rollback(conn));

    result->success = true;
}

struct OciConn::Impl
{
    std::mutex mutex;
    OCI_Connection *conn;
    std::string db;
    std::string user;
    std::string pwd;
    bool autoCommit;
    uint32_t fetchSize;
};

OciConn::OciConn(const char *db, const char *user, const char *pwd, bool autoCommit, uint32_t fetchSize)
{
    m_impl = new Impl();
    m_impl->conn = nullptr;
    m_impl->db = db;
    m_impl->user = user;
    m_impl->pwd = pwd;
    m_impl->autoCommit = autoCommit;
    m_impl->fetchSize = fetchSize;
}

OciConn::~OciConn()
{
    if (m_impl->conn != nullptr)
    {
        OCI_ConnectionFree(m_impl->conn);
        m_impl->conn = nullptr;
    }
    delete m_impl;
}

void OciConn::exeSql(OciBinder *binder, OrmResult *result)
{
    ERR_RETURN(checkConnection())

    ociExeSql(m_impl->conn, binder, result, m_impl->fetchSize);
}

void OciConn::exeBatch(OciBatch *batch, OrmResult *result)
{
    ERR_RETURN(checkConnection())

    ociExeBatch(m_impl->conn, batch, result);
}

void OciConn::exeStream(OciStream *stream, OrmResult *result)
{
    ERR_RETURN(checkConnection())

    ociExeStream(m_impl->conn, stream, result, m_impl->fetchSize);
}

void OciConn::begin(OrmResult *result)
{
    ERR_RETURN(checkConnection())
}

void OciConn::commit(OrmResult *result)
{
    ERR_RETURN(checkConnection())

    ociCommit(m_impl->conn, result);
}

void OciConn::rollback(OrmResult *result)
{
    ERR_RETURN(checkConnection())

    ociRollback(m_impl->conn, result);
}

bool OciConn::checkConnection()
{
    if (m_impl->conn == nullptr)
    {
        std::unique_lock<std::mutex> locker(m_impl->mutex);
        if (m_impl->conn != nullptr)
        {
            return true;
        }

        OCI_Connection *conn = OCI_ConnectionCreate(m_impl->db.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), OCI_SESSION_DEFAULT);
        if (conn == nullptr)
        {
            return false;
        }

        if (!OCI_SetAutoCommit(conn, m_impl->autoCommit ? TRUE : FALSE))
        {
            OCI_ConnectionFree(conn);
            return false;
        }

        m_impl->conn = conn;
        return true;
    }

    if (!OCI_IsConnected(m_impl->conn))
    {
        std::unique_lock<std::mutex> locker(m_impl->mutex);
        if (m_impl->conn != nullptr && OCI_IsConnected(m_impl->conn))
        {
            return true;
        }

        if (m_impl->conn != nullptr)
        {
            // close
            OCI_ConnectionFree(m_impl->conn);
            m_impl->conn = nullptr;
        }

        OCI_Connection *conn = OCI_ConnectionCreate(m_impl->db.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(), OCI_SESSION_DEFAULT);
        if (conn == nullptr)
        {
            return false;
        }

        if (!OCI_SetAutoCommit(conn, m_impl->autoCommit ? TRUE : FALSE))
        {
            OCI_ConnectionFree(conn);
            return false;
        }

        m_impl->conn = conn;
        return true;
    }

    return true;
}
