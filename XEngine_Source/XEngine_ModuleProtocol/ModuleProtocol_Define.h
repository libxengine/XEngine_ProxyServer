#pragma once
/********************************************************************
//    Created:     2022/06/08  11:28:19
//    File Name:   D:\XEngine_ProxyServer\XEngine_Source\XEngine_ModuleProtocol\ModuleProtocol_Define.h
//    File Path:   D:\XEngine_ProxyServer\XEngine_Source\XEngine_ModuleProtocol
//    File Base:   ModuleProtocol_Define
//    File Ext:    h
//    Project:     XEngine(网络通信引擎)
//    Author:      qyt
//    Purpose:     导出定义
//    History:
*********************************************************************/
//////////////////////////////////////////////////////////////////////////
//                        导出函数
//////////////////////////////////////////////////////////////////////////
extern "C" XLONG ModuleProtocol_GetLastError(int* pInt_SysError = NULL);
/************************************************************************/
/*                        封包导出函数                                  */
/************************************************************************/
/********************************************************************
函数名称：ModuleProtocol_Packet_Comm
函数功能：打包一个通用回复消息
 参数.一：ptszMSGBuffer
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出打好包的JSON数据信息
 参数.二：pInt_MSGLen
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出打包大小
 参数.三：nCode
  In/Out：In
  类型：整数型
  可空：Y
  意思：输入返回的错误码
 参数.四：lpszMSGBuffer
  In/Out：In
  类型：常量字符指针
  可空：Y
  意思：输入错误信息
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
extern "C" bool ModuleProtocol_Packet_Comm(XCHAR* ptszMSGBuffer, int* pInt_MSGLen, int nCode = 0, LPCXSTR lpszMSGBuffer = _X("success"));
/********************************************************************
函数名称：ModuleProtocol_Packet_ForwardList
函数功能：转发协议封装请求
 参数.一：ptszMsgBuffer
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出封装好的包
 参数.二：pInt_Len
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出封装大小
 参数.三：pppSt_ListUser
  In/Out：In
  类型：三级指针
  可空：N
  意思：输入要处理的列表
 参数.四：nCount
  In/Out：In
  类型：整数型
  可空：N
  意思：输入列表个数
 参数.五：pSt_ProtocolHdr
  In/Out：In
  类型：协议头
  可空：N
  意思：输入请求的头
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
extern "C" bool ModuleProtocol_Packet_ForwardList(XCHAR* ptszMsgBuffer, int* pInt_Len, SESSION_FORWARD * **pppSt_ListUser, int nCount, XENGINE_PROTOCOLHDR* pSt_ProtocolHdr = NULL);
/********************************************************************
函数名称：ModuleProtocol_Packet_GetProxyRuleList
函数功能：代理转发规则列表信息
 参数.一：ptszMSGBuffer
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出封装好的包
 参数.二：pInt_MSGLen
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出封装大小
 参数.三：pppSt_IPCount
  In/Out：In
  类型：三级指针
  可空：N
  意思：输入要处理的列表
 参数.四：nListCount
  In/Out：In
  类型：整数型
  可空：N
  意思：输入列表个数
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
extern "C" bool ModuleProtocol_Packet_GetProxyRuleList(XCHAR* ptszMSGBuffer, int* pInt_MSGLen, SESSION_IPCONUT*** pppSt_IPCount, int nListCount);
/********************************************************************
函数名称：ModuleProtocol_Packet_GetIPAddrList
函数功能：获取IP地址列表
 参数.一：ptszMSGBuffer
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出封装好的包
 参数.二：pInt_MSGLen
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出封装大小
 参数.三：pppSt_IPListAddr
  In/Out：In
  类型：三级指针
  可空：N
  意思：输入要处理的列表
 参数.四：nListCount
  In/Out：In
  类型：整数型
  可空：N
  意思：输入列表个数
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
extern "C" bool ModuleProtocol_Packet_GetIPAddrList(XCHAR* ptszMSGBuffer, int* pInt_MSGLen, XCHAR*** pppSt_IPListAddr, int nListCount);
/************************************************************************/
/*                        解析导出函数                                  */
/************************************************************************/
/********************************************************************
函数名称：ModuleProtocol_Parse_ForwardBind
函数功能：转发协议解析
 参数.一：lpszMsgBuffer
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：输入要解析的缓冲区
 参数.二：nMsgLen
  In/Out：In
  类型：整数型
  可空：N
  意思：输入解析的大小
 参数.三：ptszSrcAddr
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出解析的原始地址
 参数.四：ptszDstAddr
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出解析的目的地址
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
extern "C" bool ModuleProtocol_Parse_ForwardBind(LPCXSTR lpszMsgBuffer, int nMsgLen, XCHAR * ptszSrcAddr, XCHAR * ptszDstAddr);
/********************************************************************
函数名称：ModuleProtocol_Parse_Proxy
函数功能：代理协议解析
 参数.一：lpszMsgBuffer
  In/Out：In
  类型：常量字符指针
  可空：N
  意思：输入要解析的缓冲区
 参数.二：nMsgLen
  In/Out：In
  类型：整数型
  可空：N
  意思：输入解析的大小
 参数.三：ptszSrcAddr
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出解析的原始地址
 参数.四：ptszDstAddr
  In/Out：Out
  类型：字符指针
  可空：N
  意思：输出解析的目的地址
 参数.五：pInt_Type
  In/Out：Out
  类型：整数型指针
  可空：N
  意思：输出解析的类型
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
extern "C" bool ModuleProtocol_Parse_Proxy(LPCXSTR lpszMsgBuffer, int nMsgLen, XCHAR* ptszSrcAddr, XCHAR* ptszDstAddr, int* pInt_Type);