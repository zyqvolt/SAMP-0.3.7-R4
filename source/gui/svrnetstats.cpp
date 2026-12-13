#include "gui/svrnetstats.h"
#include <NetworkTypes.h>

#include <string.h>
// R4 reserves two DWORDs before the history buffer, as in R3.
static DWORD g_srvNetStatsReserved[2] = {0};
// 0x0012e7e0
DWORD g_srvNetStatsHistory[74] = {0};
// R5 0x0012ea90..0x00136e90 (0x8400 bytes, same buffers as CNetStats)
char g_srvNetStatsLine[1024] = {0};
char g_srvNetStatsScratch[16384] = {0};
char g_srvNetStatsDisplay[16384] = {0};
// 0x00071220
CSrvNetStats::CSrvNetStats(IDirect3DDevice9* device)
{
    DWORD* state = (DWORD*)nativeState;
    state[2] = GetTickCount();
    state[1] = 0;
    state[0] = 0;
    state[4] = 0;
    state[3] = 0;
    state[5] = (DWORD)device;
    memset(g_srvNetStatsHistory, 0, sizeof(g_srvNetStatsHistory));
}

// The original returns without drawing.
// 0x00071260
void CSrvNetStats::Draw() {}
