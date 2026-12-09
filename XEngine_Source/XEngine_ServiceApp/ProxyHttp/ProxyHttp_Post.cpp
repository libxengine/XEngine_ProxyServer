#include "../XEngine_Hdr.h"

bool XEngine_ProxyHTTP_Post(LPCXSTR lpszClientAddr, LPCXSTR lpszAPIType, LPCXSTR lpszAPIName, LPCXSTR lpszMsgBuffer, int nMsgLen)
{
	int nSDLen = 0;
	LPCXSTR lpszAPIInsert = _X("insert");
	LPCXSTR lpszAPIDelete = _X("delete");
	LPCXSTR lpszAPIProxy = _X("proxy");
	XCHAR tszSDBuffer[XPATH_8MAX] = {};

	if (0 == _tcsxncmp(lpszAPIProxy, lpszAPIType, _tcsxlen(lpszAPIProxy)))
	{
		if (0 == _tcsxncmp(lpszAPIInsert, lpszAPIName, _tcsxlen(lpszAPIInsert)))
		{
			//http://127.0.0.1:5400/api?function=proxy&type=insert
			int nType = 0;
			XCHAR tszSrcAddr[XPATH_MIN] = {};
			XCHAR tszDstAddr[XPATH_MIN] = {};
			ModuleProtocol_Parse_Proxy(lpszMsgBuffer, nMsgLen, tszSrcAddr, tszDstAddr, &nType);

			if (0 == nType)
			{
				XCHAR tszIPAddr[XPATH_MID] = {};
				_xstprintf(tszIPAddr, _X("%s-%s"), tszSrcAddr, tszDstAddr);
				st_ProxyConfig.pStl_ListRuleAddr->push_back(tszIPAddr);
			}
			else if (1 == nType)
			{
				if (!ModuleSession_ProxyRule_Select(tszSrcAddr, st_ProxyConfig.nRuleMode, tszDstAddr))
				{
					ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen, ERROR_XENGINE_PROXY_PROTOCOL_SERVER, _X("select server failure"));
					XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
					XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_ERROR, _X("HTTP客户端:%s,代理转发规则地址未命中,使用模式:%d 选择服务器失败,错误:%lX"), lpszClientAddr, st_ProxyConfig.nRuleMode, ModuleSession_GetLastError());
					return false;
				}
			}
			else
			{
				ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen, ERROR_XENGINE_PROXY_PROTOCOL_FORMAT, _X("protocol load incorrect"));
				XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
				XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_ERROR, _X("HTTP客户端:%s,代理转发插入失败,负载内容错误:%s"), lpszClientAddr, lpszMsgBuffer);
				return false;
			}
			ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen);
			XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
			XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_INFO, _X("HTTP客户端:%s,代理转发插入成功,类型:%d,设置转发地址:%s-%s"), lpszClientAddr, nType, tszSrcAddr, tszDstAddr);
		}
		else if (0 == _tcsxncmp(lpszAPIDelete, lpszAPIName, _tcsxlen(lpszAPIDelete)))
		{
			//http://127.0.0.1:5400/api?function=proxy&type=delete
			int nType = 0;
			XCHAR tszSrcAddr[XPATH_MIN] = {};
			XCHAR tszDstAddr[XPATH_MIN] = {};
			ModuleProtocol_Parse_Proxy(lpszMsgBuffer, nMsgLen, tszSrcAddr, tszDstAddr, &nType);

			if (0 == nType)
			{
				XCHAR tszIPAddr[XPATH_MID] = {};
				_xstprintf(tszIPAddr, _X("%s-%s"), tszSrcAddr, tszDstAddr);
				for (auto stl_ListIterator = st_ProxyConfig.pStl_ListRuleAddr->begin(); stl_ListIterator != st_ProxyConfig.pStl_ListRuleAddr->end(); ++stl_ListIterator)
				{
					if (0 == _tcsxncmp(stl_ListIterator->c_str(), tszIPAddr, _tcsxlen(tszIPAddr)))
					{
						st_ProxyConfig.pStl_ListRuleAddr->erase(stl_ListIterator);
						break;
					}
				}
			}
			else if (1 == nType)
			{
				if (!ModuleSession_ProxyRule_Delete(tszSrcAddr, tszDstAddr))
				{
					ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen, ERROR_XENGINE_PROXY_PROTOCOL_SERVER, _X("select server failure"));
					XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
					XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_ERROR, _X("HTTP客户端:%s,删除代理转发地址未命中,删除失败,错误:%lX"), lpszClientAddr, ModuleSession_GetLastError());
					return false;
				}
			}
			else
			{
				ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen, ERROR_XENGINE_PROXY_PROTOCOL_FORMAT, _X("protocol load incorrect"));
				XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
				XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_ERROR, _X("HTTP客户端:%s,代理转发删除失败,负载内容错误:%s"), lpszClientAddr, lpszMsgBuffer);
				return false;
			}
			ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen);
			XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
			XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_INFO, _X("HTTP客户端:%s,代理转发删除成功,类型:%d,删除转发地址:%s-%s"), lpszClientAddr, nType, tszSrcAddr, tszDstAddr);
		}
	}
	else
	{
		ModuleProtocol_Packet_Comm(tszSDBuffer, &nSDLen, ERROR_XENGINE_PROXY_PROTOCOL_NOTSUPPORT, _X("unknow protocol"));
		XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen, XENGINE_CLIENT_NETTYPE_HTTP);
		XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_WARN, _X("HTTP客户端:%s,发送POST请求名称:%s,类型:%s,处理失败,不支持"), lpszClientAddr, lpszAPIName, lpszAPIType);
	}
	return true;
}