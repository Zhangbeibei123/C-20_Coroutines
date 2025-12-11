#ifndef __OCI_UTILS_H__
#define __OCI_UTILS_H__

#include <string>
#include <iostream>

#include "macro.h"
#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT oci_utils
{
public:
	
	static const std::string getOciInCondtionSql();

	static const std::string getOciInCondtionSql(const std::string & filedStr);

};

#endif
