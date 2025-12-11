#include "oci_stream.h"

#include "ocilib.h"

OciStream::~OciStream()
{
    if (m_stmt != nullptr)
    {
        OCI_StatementFree(m_stmt);
        m_stmt = nullptr;
    }

    for (auto &lob : m_lobs)
    {
        OCI_LobFree(lob);
    }
}
