
#pragma  once

#define Max_SendBuf  1024*10
#define Max_ReceiveBuf 1024*10
#define KEY_LEN  500
#define INI_NO_ERROR             0                   
#define INI_ERROR_LESS_PARA      1                   
#define INI_ERROR_LESS_STR       2                   
#define INI_ERROR_LESS_FORMAT    3                   
#define INI_ERROR_FORMAT         4                   

#include <iostream>
#include <list>
#include <vector>
#include <string>
using namespace  std;

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif


class UTILS_API_EXPORT CConvertStr
{
public:
	CConvertStr();
	 ~CConvertStr();

    
    static bool GetHexSendBuf(std::string &str /*"AA BB 10.... "*/,char *pbuf,int& size); 

	
	static bool GetStremSendBuf( std::string &str/*123AB22..*/,char *pbuf,int& size);

	static void ConvertBufToHexstr(const unsigned char* pBuf,int len,std::string &strret); 


	static int ConvertBufToHexstr2(const unsigned char* pBuf,int len,char* hexbuf, int size); 
	

	static bool SaveStrToText(const char* savePath,char* buf, int len);

    static int FormatStrVals(std::string &  strAllVals,char SepChar, const char* Format,...);

	static int FormatStrVals(char* strAllVals,char SepChar, const char* Format,...);


	static int HexStringToInt(char *HexadecimalNum);


    static void StrTrim(char*pStr) ;
		

    static void StrRTrim(char *pStr)  ;

  
    static void StrLTrim(char *pStr) ;

    static void strtrimlr(char* Buf);


	static char ConvertHexChar(char ch);


	static int str2ints(char* src, char* sep, list<int>& vInts);
	static int str2ints(const char* src, const char* sep, vector<int>& vInts);
	
	static void str2strs(char* src, char* sep, list<string>& vecStr);

	static void str2strs(char* src, char* sep, vector<string>& vecStr);


	static bool strRange2ints(const char * src, const char * sep, list<int>& vInts);

	static int IsNumber(const char * cpInput);

private:
	
	static int  strscanf(char* Buf,char SepChar,char* Format,va_list marker);

public:
	static void upperstr(char* Buf);


	static void lowstr(char* Buf);

	static void trim(std::string& str);

	static std::vector<std::string> split(const std::string& str, const std::string gap = ",", bool skipEmptyPart = true);

};

