// The part of the DDK's cfgmgr32.h (and cfg.h) that JungleFlasher uses: VS .NET 2003's Platform SDK lacks
// cfg.h, so its cfgmgr32.h doesn't compile. Declarations as in the DDK; the functions are imported from
// setupapi.dll, as the reference's are.

#pragma once

#define CMAPI DECLSPEC_IMPORT

typedef DWORD RETURN_TYPE;
typedef RETURN_TYPE CONFIGRET;
typedef DWORD DEVNODE, DEVINST;
typedef DEVNODE *PDEVNODE, *PDEVINST;
typedef CHAR *DEVNODEID_A, *DEVINSTID_A;
typedef HANDLE HMACHINE;
typedef DWORD_PTR LOG_CONF, *PLOG_CONF;
typedef DWORD_PTR RES_DES, *PRES_DES;
typedef ULONG RESOURCEID, *PRESOURCEID;

#define CR_SUCCESS                  0x00000000
#define CM_LOCATE_DEVNODE_NORMAL    0x00000000
#define CM_REMOVE_NO_RESTART        0x00000002
#define DN_HAS_PROBLEM              0x00000400
#define CM_PROB_HARDWARE_DISABLED   0x0000001D
#define ALLOC_LOG_CONF              0x00000002
#define BOOT_LOG_CONF               0x00000003
#define FORCED_LOG_CONF             0x00000004
#define ResType_IO                  0x00000002

#include <pshpack1.h>

typedef struct IO_Des_s {
	DWORD IOD_Count;
	DWORD IOD_Type;
	DWORDLONG IOD_Alloc_Base;
	DWORDLONG IOD_Alloc_End;
	DWORD IOD_DesFlags;
} IO_DES, *PIO_DES;

typedef struct IO_Range_s {
	DWORDLONG IOR_Align;
	DWORD IOR_nPorts;
	DWORDLONG IOR_Min;
	DWORDLONG IOR_Max;
	DWORD IOR_RangeFlags;
	DWORDLONG IOR_Alias;
} IO_RANGE, *PIO_RANGE;

typedef struct IO_Resource_s {
	IO_DES IO_Header;
	IO_RANGE IO_Data[ANYSIZE_ARRAY];
} IO_RESOURCE, *PIO_RESOURCE;

#include <poppack.h>

typedef enum _PNP_VETO_TYPE {
	PNP_VetoTypeUnknown,
	PNP_VetoLegacyDevice,
	PNP_VetoPendingClose,
	PNP_VetoWindowsApp,
	PNP_VetoWindowsService,
	PNP_VetoOutstandingOpen,
	PNP_VetoDevice,
	PNP_VetoDriver,
	PNP_VetoIllegalDeviceRequest,
	PNP_VetoInsufficientPower,
	PNP_VetoNonDisableable,
	PNP_VetoLegacyDriver,
	PNP_VetoInsufficientRights
} PNP_VETO_TYPE, *PPNP_VETO_TYPE;

extern "C" {

CMAPI CONFIGRET WINAPI CM_Get_Parent(PDEVINST pdnDevInst, DEVINST dnDevInst, ULONG ulFlags);
CMAPI CONFIGRET WINAPI CM_Get_DevNode_Status_Ex(PULONG pulStatus, PULONG pulProblemNumber, DEVINST dnDevInst,
	ULONG ulFlags, HMACHINE hMachine);
CMAPI CONFIGRET WINAPI CM_Locate_DevNodeA(PDEVINST pdnDevInst, DEVINSTID_A pDeviceID, ULONG ulFlags);
CMAPI CONFIGRET WINAPI CM_Reenumerate_DevNode(DEVINST dnDevInst, ULONG ulFlags);
CMAPI CONFIGRET WINAPI CM_Query_And_Remove_SubTreeW(DEVINST dnAncestor, PPNP_VETO_TYPE pVetoType,
	LPWSTR pszVetoName, ULONG ulNameLength, ULONG ulFlags);
CMAPI CONFIGRET WINAPI CM_Get_DevNode_Status(PULONG pulStatus, PULONG pulProblemNumber, DEVINST dnDevInst,
	ULONG ulFlags);
CMAPI CONFIGRET WINAPI CM_Get_First_Log_Conf_Ex(PLOG_CONF plcLogConf, DEVINST dnDevInst, ULONG ulFlags,
	HMACHINE hMachine);
CMAPI CONFIGRET WINAPI CM_Free_Log_Conf_Handle(LOG_CONF lcLogConf);
CMAPI CONFIGRET WINAPI CM_Get_Next_Res_Des_Ex(PRES_DES prdResDes, RES_DES rdResDes, RESOURCEID ForResource,
	PRESOURCEID pResourceID, ULONG ulFlags, HMACHINE hMachine);
CMAPI CONFIGRET WINAPI CM_Free_Res_Des_Handle(RES_DES rdResDes);
CMAPI CONFIGRET WINAPI CM_Get_Res_Des_Data_Size_Ex(PULONG pulSize, RES_DES rdResDes, ULONG ulFlags,
	HMACHINE hMachine);
CMAPI CONFIGRET WINAPI CM_Get_Res_Des_Data_Ex(RES_DES rdResDes, PVOID Buffer, ULONG BufferLen, ULONG ulFlags,
	HMACHINE hMachine);

}

#define CM_Locate_DevNode CM_Locate_DevNodeA
