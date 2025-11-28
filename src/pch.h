#ifndef MYADKAPP_SRC_PCH_H_INCLUDED
#define MYADKAPP_SRC_PCH_H_INCLUDED

//#include <assert.h>
#include <cctype>
#include <clocale>
#include <cstddef>
#ifndef _VRXEVO
#include <cwctype>
#endif
#include <fcntl.h>
#include <ios>
#include <istream>
#include <list>
#include <map>
#ifndef _VRXEVO
#include <netinet/in.h>
#endif
#include <pthread.h>
#include <sstream>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#ifndef _VRXEVO
#include <sys/select.h>
#include <sys/socket.h>
#endif
#include <unistd.h>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
#include <html/gui.h>
#include <html/prt.h>
#include <log/liblog.h>
#include <msr/msr.h>
#include <sysinfo/sysbeep.h>
#include <tinyXML/tinyxml.h>
#include <tec/tec.h>
// jbf tempo #include <svcmgr/svc_mplayer.h>
#include <svcmgr/svc_mplayer.h>
// core headers
#include <Application/Context.h>
#include <Application/Error.h>
#include <Application/Task.h>
#include <Application/Application.h>
#include <Application/Events.h>
#include <Application/Workflow.h>
#include <Database/Database.h>
#include <Database/Row.h>
#include <Database/Table.h>
#include <EMV/EMVManager.h>
#include <Comms/SerialComm.h>
#include <ISO8583/ISO8583Defs.h>
#include <ISO8583/ISO8583FieldDef.h>
#include <ISO8583/ISO8583Message.h>
#include <Memory/HeapManagement.h>
#include <Print/PrinterManager.h>
#include <Print/Receipt.h>
#include <Security/SecurityManager.h>
#include <UI/ScrollListView.h>
#include <UI/WaitView.h>
#include <UI/YesNoCancelView.h>
#include <Utils/utils.h>
#include <version.h>

#endif
