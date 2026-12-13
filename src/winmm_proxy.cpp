#include <windows.h>
#include "winmm_proxy.h"

extern "C" {
    FARPROC p_CloseDriver = nullptr;
    FARPROC p_DefDriverProc = nullptr;
    FARPROC p_DriverCallback = nullptr;
    FARPROC p_DrvGetModuleHandle = nullptr;
    FARPROC p_GetDriverModuleHandle = nullptr;
    FARPROC p_OpenDriver = nullptr;
    FARPROC p_PlaySound = nullptr;
    FARPROC p_PlaySoundA = nullptr;
    FARPROC p_PlaySoundW = nullptr;
    FARPROC p_SendDriverMessage = nullptr;
    FARPROC p_WOWAppExit = nullptr;
    FARPROC p_auxGetDevCapsA = nullptr;
    FARPROC p_auxGetDevCapsW = nullptr;
    FARPROC p_auxGetNumDevs = nullptr;
    FARPROC p_auxGetVolume = nullptr;
    FARPROC p_auxOutMessage = nullptr;
    FARPROC p_auxSetVolume = nullptr;
    FARPROC p_joyConfigChanged = nullptr;
    FARPROC p_joyGetDevCapsA = nullptr;
    FARPROC p_joyGetDevCapsW = nullptr;
    FARPROC p_joyGetNumDevs = nullptr;
    FARPROC p_joyGetPos = nullptr;
    FARPROC p_joyGetPosEx = nullptr;
    FARPROC p_joyGetThreshold = nullptr;
    FARPROC p_joyReleaseCapture = nullptr;
    FARPROC p_joySetCapture = nullptr;
    FARPROC p_joySetThreshold = nullptr;
    FARPROC p_mciDriverNotify = nullptr;
    FARPROC p_mciDriverYield = nullptr;
    FARPROC p_mciExecute = nullptr;
    FARPROC p_mciFreeCommandResource = nullptr;
    FARPROC p_mciGetCreatorTask = nullptr;
    FARPROC p_mciGetDeviceIDA = nullptr;
    FARPROC p_mciGetDeviceIDFromElementIDA = nullptr;
    FARPROC p_mciGetDeviceIDFromElementIDW = nullptr;
    FARPROC p_mciGetDeviceIDW = nullptr;
    FARPROC p_mciGetDriverData = nullptr;
    FARPROC p_mciGetErrorStringA = nullptr;
    FARPROC p_mciGetErrorStringW = nullptr;
    FARPROC p_mciGetYieldProc = nullptr;
    FARPROC p_mciLoadCommandResource = nullptr;
    FARPROC p_mciSendCommandA = nullptr;
    FARPROC p_mciSendCommandW = nullptr;
    FARPROC p_mciSendStringA = nullptr;
    FARPROC p_mciSendStringW = nullptr;
    FARPROC p_mciSetDriverData = nullptr;
    FARPROC p_mciSetYieldProc = nullptr;
    FARPROC p_midiConnect = nullptr;
    FARPROC p_midiDisconnect = nullptr;
    FARPROC p_midiInAddBuffer = nullptr;
    FARPROC p_midiInClose = nullptr;
    FARPROC p_midiInGetDevCapsA = nullptr;
    FARPROC p_midiInGetDevCapsW = nullptr;
    FARPROC p_midiInGetErrorTextA = nullptr;
    FARPROC p_midiInGetErrorTextW = nullptr;
    FARPROC p_midiInGetID = nullptr;
    FARPROC p_midiInGetNumDevs = nullptr;
    FARPROC p_midiInMessage = nullptr;
    FARPROC p_midiInOpen = nullptr;
    FARPROC p_midiInPrepareHeader = nullptr;
    FARPROC p_midiInReset = nullptr;
    FARPROC p_midiInStart = nullptr;
    FARPROC p_midiInStop = nullptr;
    FARPROC p_midiInUnprepareHeader = nullptr;
    FARPROC p_midiOutCacheDrumPatches = nullptr;
    FARPROC p_midiOutCachePatches = nullptr;
    FARPROC p_midiOutClose = nullptr;
    FARPROC p_midiOutGetDevCapsA = nullptr;
    FARPROC p_midiOutGetDevCapsW = nullptr;
    FARPROC p_midiOutGetErrorTextA = nullptr;
    FARPROC p_midiOutGetErrorTextW = nullptr;
    FARPROC p_midiOutGetID = nullptr;
    FARPROC p_midiOutGetNumDevs = nullptr;
    FARPROC p_midiOutGetVolume = nullptr;
    FARPROC p_midiOutLongMsg = nullptr;
    FARPROC p_midiOutMessage = nullptr;
    FARPROC p_midiOutOpen = nullptr;
    FARPROC p_midiOutPrepareHeader = nullptr;
    FARPROC p_midiOutReset = nullptr;
    FARPROC p_midiOutSetVolume = nullptr;
    FARPROC p_midiOutShortMsg = nullptr;
    FARPROC p_midiOutUnprepareHeader = nullptr;
    FARPROC p_midiStreamClose = nullptr;
    FARPROC p_midiStreamOpen = nullptr;
    FARPROC p_midiStreamOut = nullptr;
    FARPROC p_midiStreamPause = nullptr;
    FARPROC p_midiStreamPosition = nullptr;
    FARPROC p_midiStreamProperty = nullptr;
    FARPROC p_midiStreamRestart = nullptr;
    FARPROC p_midiStreamStop = nullptr;
    FARPROC p_mixerClose = nullptr;
    FARPROC p_mixerGetControlDetailsA = nullptr;
    FARPROC p_mixerGetControlDetailsW = nullptr;
    FARPROC p_mixerGetDevCapsA = nullptr;
    FARPROC p_mixerGetDevCapsW = nullptr;
    FARPROC p_mixerGetID = nullptr;
    FARPROC p_mixerGetLineControlsA = nullptr;
    FARPROC p_mixerGetLineControlsW = nullptr;
    FARPROC p_mixerGetLineInfoA = nullptr;
    FARPROC p_mixerGetLineInfoW = nullptr;
    FARPROC p_mixerGetNumDevs = nullptr;
    FARPROC p_mixerMessage = nullptr;
    FARPROC p_mixerOpen = nullptr;
    FARPROC p_mixerSetControlDetails = nullptr;
    FARPROC p_mmDrvInstall = nullptr;
    FARPROC p_mmGetCurrentTask = nullptr;
    FARPROC p_mmTaskBlock = nullptr;
    FARPROC p_mmTaskCreate = nullptr;
    FARPROC p_mmTaskSignal = nullptr;
    FARPROC p_mmTaskYield = nullptr;
    FARPROC p_mmioAdvance = nullptr;
    FARPROC p_mmioAscend = nullptr;
    FARPROC p_mmioClose = nullptr;
    FARPROC p_mmioCreateChunk = nullptr;
    FARPROC p_mmioDescend = nullptr;
    FARPROC p_mmioFlush = nullptr;
    FARPROC p_mmioGetInfo = nullptr;
    FARPROC p_mmioInstallIOProcA = nullptr;
    FARPROC p_mmioInstallIOProcW = nullptr;
    FARPROC p_mmioOpenA = nullptr;
    FARPROC p_mmioOpenW = nullptr;
    FARPROC p_mmioRead = nullptr;
    FARPROC p_mmioRenameA = nullptr;
    FARPROC p_mmioRenameW = nullptr;
    FARPROC p_mmioSeek = nullptr;
    FARPROC p_mmioSendMessage = nullptr;
    FARPROC p_mmioSetBuffer = nullptr;
    FARPROC p_mmioSetInfo = nullptr;
    FARPROC p_mmioStringToFOURCCA = nullptr;
    FARPROC p_mmioStringToFOURCCW = nullptr;
    FARPROC p_mmioWrite = nullptr;
    FARPROC p_mmsystemGetVersion = nullptr;
    FARPROC p_sndPlaySoundA = nullptr;
    FARPROC p_sndPlaySoundW = nullptr;
    FARPROC p_timeBeginPeriod = nullptr;
    FARPROC p_timeEndPeriod = nullptr;
    FARPROC p_timeGetDevCaps = nullptr;
    FARPROC p_timeGetSystemTime = nullptr;
    FARPROC p_timeGetTime = nullptr;
    FARPROC p_timeKillEvent = nullptr;
    FARPROC p_timeSetEvent = nullptr;
    FARPROC p_waveInAddBuffer = nullptr;
    FARPROC p_waveInClose = nullptr;
    FARPROC p_waveInGetDevCapsA = nullptr;
    FARPROC p_waveInGetDevCapsW = nullptr;
    FARPROC p_waveInGetErrorTextA = nullptr;
    FARPROC p_waveInGetErrorTextW = nullptr;
    FARPROC p_waveInGetID = nullptr;
    FARPROC p_waveInGetNumDevs = nullptr;
    FARPROC p_waveInGetPosition = nullptr;
    FARPROC p_waveInMessage = nullptr;
    FARPROC p_waveInOpen = nullptr;
    FARPROC p_waveInPrepareHeader = nullptr;
    FARPROC p_waveInReset = nullptr;
    FARPROC p_waveInStart = nullptr;
    FARPROC p_waveInStop = nullptr;
    FARPROC p_waveInUnprepareHeader = nullptr;
    FARPROC p_waveOutBreakLoop = nullptr;
    FARPROC p_waveOutClose = nullptr;
    FARPROC p_waveOutGetDevCapsA = nullptr;
    FARPROC p_waveOutGetDevCapsW = nullptr;
    FARPROC p_waveOutGetErrorTextA = nullptr;
    FARPROC p_waveOutGetErrorTextW = nullptr;
    FARPROC p_waveOutGetID = nullptr;
    FARPROC p_waveOutGetNumDevs = nullptr;
    FARPROC p_waveOutGetPitch = nullptr;
    FARPROC p_waveOutGetPlaybackRate = nullptr;
    FARPROC p_waveOutGetPosition = nullptr;
    FARPROC p_waveOutGetVolume = nullptr;
    FARPROC p_waveOutMessage = nullptr;
    FARPROC p_waveOutOpen = nullptr;
    FARPROC p_waveOutPause = nullptr;
    FARPROC p_waveOutPrepareHeader = nullptr;
    FARPROC p_waveOutReset = nullptr;
    FARPROC p_waveOutRestart = nullptr;
    FARPROC p_waveOutSetPitch = nullptr;
    FARPROC p_waveOutSetPlaybackRate = nullptr;
    FARPROC p_waveOutSetVolume = nullptr;
    FARPROC p_waveOutUnprepareHeader = nullptr;
    FARPROC p_waveOutWrite = nullptr;
}

static HMODULE g_real_winmm = nullptr;

bool InitWinmmProxy() {
    if (g_real_winmm) return true;
    wchar_t sysDir[MAX_PATH] = {};
    if (!GetSystemDirectoryW(sysDir, MAX_PATH)) return false;
    wchar_t dllPath[MAX_PATH] = {};
    lstrcpynW(dllPath, sysDir, MAX_PATH);
    lstrcatW(dllPath, L"\\winmm.dll");
    g_real_winmm = LoadLibraryW(dllPath);
    if (!g_real_winmm) return false;
    p_CloseDriver = GetProcAddress(g_real_winmm, "CloseDriver");
    p_DefDriverProc = GetProcAddress(g_real_winmm, "DefDriverProc");
    p_DriverCallback = GetProcAddress(g_real_winmm, "DriverCallback");
    p_DrvGetModuleHandle = GetProcAddress(g_real_winmm, "DrvGetModuleHandle");
    p_GetDriverModuleHandle = GetProcAddress(g_real_winmm, "GetDriverModuleHandle");
    p_OpenDriver = GetProcAddress(g_real_winmm, "OpenDriver");
    p_PlaySound = GetProcAddress(g_real_winmm, "PlaySound");
    p_PlaySoundA = GetProcAddress(g_real_winmm, "PlaySoundA");
    p_PlaySoundW = GetProcAddress(g_real_winmm, "PlaySoundW");
    p_SendDriverMessage = GetProcAddress(g_real_winmm, "SendDriverMessage");
    p_WOWAppExit = GetProcAddress(g_real_winmm, "WOWAppExit");
    p_auxGetDevCapsA = GetProcAddress(g_real_winmm, "auxGetDevCapsA");
    p_auxGetDevCapsW = GetProcAddress(g_real_winmm, "auxGetDevCapsW");
    p_auxGetNumDevs = GetProcAddress(g_real_winmm, "auxGetNumDevs");
    p_auxGetVolume = GetProcAddress(g_real_winmm, "auxGetVolume");
    p_auxOutMessage = GetProcAddress(g_real_winmm, "auxOutMessage");
    p_auxSetVolume = GetProcAddress(g_real_winmm, "auxSetVolume");
    p_joyConfigChanged = GetProcAddress(g_real_winmm, "joyConfigChanged");
    p_joyGetDevCapsA = GetProcAddress(g_real_winmm, "joyGetDevCapsA");
    p_joyGetDevCapsW = GetProcAddress(g_real_winmm, "joyGetDevCapsW");
    p_joyGetNumDevs = GetProcAddress(g_real_winmm, "joyGetNumDevs");
    p_joyGetPos = GetProcAddress(g_real_winmm, "joyGetPos");
    p_joyGetPosEx = GetProcAddress(g_real_winmm, "joyGetPosEx");
    p_joyGetThreshold = GetProcAddress(g_real_winmm, "joyGetThreshold");
    p_joyReleaseCapture = GetProcAddress(g_real_winmm, "joyReleaseCapture");
    p_joySetCapture = GetProcAddress(g_real_winmm, "joySetCapture");
    p_joySetThreshold = GetProcAddress(g_real_winmm, "joySetThreshold");
    p_mciDriverNotify = GetProcAddress(g_real_winmm, "mciDriverNotify");
    p_mciDriverYield = GetProcAddress(g_real_winmm, "mciDriverYield");
    p_mciExecute = GetProcAddress(g_real_winmm, "mciExecute");
    p_mciFreeCommandResource = GetProcAddress(g_real_winmm, "mciFreeCommandResource");
    p_mciGetCreatorTask = GetProcAddress(g_real_winmm, "mciGetCreatorTask");
    p_mciGetDeviceIDA = GetProcAddress(g_real_winmm, "mciGetDeviceIDA");
    p_mciGetDeviceIDFromElementIDA = GetProcAddress(g_real_winmm, "mciGetDeviceIDFromElementIDA");
    p_mciGetDeviceIDFromElementIDW = GetProcAddress(g_real_winmm, "mciGetDeviceIDFromElementIDW");
    p_mciGetDeviceIDW = GetProcAddress(g_real_winmm, "mciGetDeviceIDW");
    p_mciGetDriverData = GetProcAddress(g_real_winmm, "mciGetDriverData");
    p_mciGetErrorStringA = GetProcAddress(g_real_winmm, "mciGetErrorStringA");
    p_mciGetErrorStringW = GetProcAddress(g_real_winmm, "mciGetErrorStringW");
    p_mciGetYieldProc = GetProcAddress(g_real_winmm, "mciGetYieldProc");
    p_mciLoadCommandResource = GetProcAddress(g_real_winmm, "mciLoadCommandResource");
    p_mciSendCommandA = GetProcAddress(g_real_winmm, "mciSendCommandA");
    p_mciSendCommandW = GetProcAddress(g_real_winmm, "mciSendCommandW");
    p_mciSendStringA = GetProcAddress(g_real_winmm, "mciSendStringA");
    p_mciSendStringW = GetProcAddress(g_real_winmm, "mciSendStringW");
    p_mciSetDriverData = GetProcAddress(g_real_winmm, "mciSetDriverData");
    p_mciSetYieldProc = GetProcAddress(g_real_winmm, "mciSetYieldProc");
    p_midiConnect = GetProcAddress(g_real_winmm, "midiConnect");
    p_midiDisconnect = GetProcAddress(g_real_winmm, "midiDisconnect");
    p_midiInAddBuffer = GetProcAddress(g_real_winmm, "midiInAddBuffer");
    p_midiInClose = GetProcAddress(g_real_winmm, "midiInClose");
    p_midiInGetDevCapsA = GetProcAddress(g_real_winmm, "midiInGetDevCapsA");
    p_midiInGetDevCapsW = GetProcAddress(g_real_winmm, "midiInGetDevCapsW");
    p_midiInGetErrorTextA = GetProcAddress(g_real_winmm, "midiInGetErrorTextA");
    p_midiInGetErrorTextW = GetProcAddress(g_real_winmm, "midiInGetErrorTextW");
    p_midiInGetID = GetProcAddress(g_real_winmm, "midiInGetID");
    p_midiInGetNumDevs = GetProcAddress(g_real_winmm, "midiInGetNumDevs");
    p_midiInMessage = GetProcAddress(g_real_winmm, "midiInMessage");
    p_midiInOpen = GetProcAddress(g_real_winmm, "midiInOpen");
    p_midiInPrepareHeader = GetProcAddress(g_real_winmm, "midiInPrepareHeader");
    p_midiInReset = GetProcAddress(g_real_winmm, "midiInReset");
    p_midiInStart = GetProcAddress(g_real_winmm, "midiInStart");
    p_midiInStop = GetProcAddress(g_real_winmm, "midiInStop");
    p_midiInUnprepareHeader = GetProcAddress(g_real_winmm, "midiInUnprepareHeader");
    p_midiOutCacheDrumPatches = GetProcAddress(g_real_winmm, "midiOutCacheDrumPatches");
    p_midiOutCachePatches = GetProcAddress(g_real_winmm, "midiOutCachePatches");
    p_midiOutClose = GetProcAddress(g_real_winmm, "midiOutClose");
    p_midiOutGetDevCapsA = GetProcAddress(g_real_winmm, "midiOutGetDevCapsA");
    p_midiOutGetDevCapsW = GetProcAddress(g_real_winmm, "midiOutGetDevCapsW");
    p_midiOutGetErrorTextA = GetProcAddress(g_real_winmm, "midiOutGetErrorTextA");
    p_midiOutGetErrorTextW = GetProcAddress(g_real_winmm, "midiOutGetErrorTextW");
    p_midiOutGetID = GetProcAddress(g_real_winmm, "midiOutGetID");
    p_midiOutGetNumDevs = GetProcAddress(g_real_winmm, "midiOutGetNumDevs");
    p_midiOutGetVolume = GetProcAddress(g_real_winmm, "midiOutGetVolume");
    p_midiOutLongMsg = GetProcAddress(g_real_winmm, "midiOutLongMsg");
    p_midiOutMessage = GetProcAddress(g_real_winmm, "midiOutMessage");
    p_midiOutOpen = GetProcAddress(g_real_winmm, "midiOutOpen");
    p_midiOutPrepareHeader = GetProcAddress(g_real_winmm, "midiOutPrepareHeader");
    p_midiOutReset = GetProcAddress(g_real_winmm, "midiOutReset");
    p_midiOutSetVolume = GetProcAddress(g_real_winmm, "midiOutSetVolume");
    p_midiOutShortMsg = GetProcAddress(g_real_winmm, "midiOutShortMsg");
    p_midiOutUnprepareHeader = GetProcAddress(g_real_winmm, "midiOutUnprepareHeader");
    p_midiStreamClose = GetProcAddress(g_real_winmm, "midiStreamClose");
    p_midiStreamOpen = GetProcAddress(g_real_winmm, "midiStreamOpen");
    p_midiStreamOut = GetProcAddress(g_real_winmm, "midiStreamOut");
    p_midiStreamPause = GetProcAddress(g_real_winmm, "midiStreamPause");
    p_midiStreamPosition = GetProcAddress(g_real_winmm, "midiStreamPosition");
    p_midiStreamProperty = GetProcAddress(g_real_winmm, "midiStreamProperty");
    p_midiStreamRestart = GetProcAddress(g_real_winmm, "midiStreamRestart");
    p_midiStreamStop = GetProcAddress(g_real_winmm, "midiStreamStop");
    p_mixerClose = GetProcAddress(g_real_winmm, "mixerClose");
    p_mixerGetControlDetailsA = GetProcAddress(g_real_winmm, "mixerGetControlDetailsA");
    p_mixerGetControlDetailsW = GetProcAddress(g_real_winmm, "mixerGetControlDetailsW");
    p_mixerGetDevCapsA = GetProcAddress(g_real_winmm, "mixerGetDevCapsA");
    p_mixerGetDevCapsW = GetProcAddress(g_real_winmm, "mixerGetDevCapsW");
    p_mixerGetID = GetProcAddress(g_real_winmm, "mixerGetID");
    p_mixerGetLineControlsA = GetProcAddress(g_real_winmm, "mixerGetLineControlsA");
    p_mixerGetLineControlsW = GetProcAddress(g_real_winmm, "mixerGetLineControlsW");
    p_mixerGetLineInfoA = GetProcAddress(g_real_winmm, "mixerGetLineInfoA");
    p_mixerGetLineInfoW = GetProcAddress(g_real_winmm, "mixerGetLineInfoW");
    p_mixerGetNumDevs = GetProcAddress(g_real_winmm, "mixerGetNumDevs");
    p_mixerMessage = GetProcAddress(g_real_winmm, "mixerMessage");
    p_mixerOpen = GetProcAddress(g_real_winmm, "mixerOpen");
    p_mixerSetControlDetails = GetProcAddress(g_real_winmm, "mixerSetControlDetails");
    p_mmDrvInstall = GetProcAddress(g_real_winmm, "mmDrvInstall");
    p_mmGetCurrentTask = GetProcAddress(g_real_winmm, "mmGetCurrentTask");
    p_mmTaskBlock = GetProcAddress(g_real_winmm, "mmTaskBlock");
    p_mmTaskCreate = GetProcAddress(g_real_winmm, "mmTaskCreate");
    p_mmTaskSignal = GetProcAddress(g_real_winmm, "mmTaskSignal");
    p_mmTaskYield = GetProcAddress(g_real_winmm, "mmTaskYield");
    p_mmioAdvance = GetProcAddress(g_real_winmm, "mmioAdvance");
    p_mmioAscend = GetProcAddress(g_real_winmm, "mmioAscend");
    p_mmioClose = GetProcAddress(g_real_winmm, "mmioClose");
    p_mmioCreateChunk = GetProcAddress(g_real_winmm, "mmioCreateChunk");
    p_mmioDescend = GetProcAddress(g_real_winmm, "mmioDescend");
    p_mmioFlush = GetProcAddress(g_real_winmm, "mmioFlush");
    p_mmioGetInfo = GetProcAddress(g_real_winmm, "mmioGetInfo");
    p_mmioInstallIOProcA = GetProcAddress(g_real_winmm, "mmioInstallIOProcA");
    p_mmioInstallIOProcW = GetProcAddress(g_real_winmm, "mmioInstallIOProcW");
    p_mmioOpenA = GetProcAddress(g_real_winmm, "mmioOpenA");
    p_mmioOpenW = GetProcAddress(g_real_winmm, "mmioOpenW");
    p_mmioRead = GetProcAddress(g_real_winmm, "mmioRead");
    p_mmioRenameA = GetProcAddress(g_real_winmm, "mmioRenameA");
    p_mmioRenameW = GetProcAddress(g_real_winmm, "mmioRenameW");
    p_mmioSeek = GetProcAddress(g_real_winmm, "mmioSeek");
    p_mmioSendMessage = GetProcAddress(g_real_winmm, "mmioSendMessage");
    p_mmioSetBuffer = GetProcAddress(g_real_winmm, "mmioSetBuffer");
    p_mmioSetInfo = GetProcAddress(g_real_winmm, "mmioSetInfo");
    p_mmioStringToFOURCCA = GetProcAddress(g_real_winmm, "mmioStringToFOURCCA");
    p_mmioStringToFOURCCW = GetProcAddress(g_real_winmm, "mmioStringToFOURCCW");
    p_mmioWrite = GetProcAddress(g_real_winmm, "mmioWrite");
    p_mmsystemGetVersion = GetProcAddress(g_real_winmm, "mmsystemGetVersion");
    p_sndPlaySoundA = GetProcAddress(g_real_winmm, "sndPlaySoundA");
    p_sndPlaySoundW = GetProcAddress(g_real_winmm, "sndPlaySoundW");
    p_timeBeginPeriod = GetProcAddress(g_real_winmm, "timeBeginPeriod");
    p_timeEndPeriod = GetProcAddress(g_real_winmm, "timeEndPeriod");
    p_timeGetDevCaps = GetProcAddress(g_real_winmm, "timeGetDevCaps");
    p_timeGetSystemTime = GetProcAddress(g_real_winmm, "timeGetSystemTime");
    p_timeGetTime = GetProcAddress(g_real_winmm, "timeGetTime");
    p_timeKillEvent = GetProcAddress(g_real_winmm, "timeKillEvent");
    p_timeSetEvent = GetProcAddress(g_real_winmm, "timeSetEvent");
    p_waveInAddBuffer = GetProcAddress(g_real_winmm, "waveInAddBuffer");
    p_waveInClose = GetProcAddress(g_real_winmm, "waveInClose");
    p_waveInGetDevCapsA = GetProcAddress(g_real_winmm, "waveInGetDevCapsA");
    p_waveInGetDevCapsW = GetProcAddress(g_real_winmm, "waveInGetDevCapsW");
    p_waveInGetErrorTextA = GetProcAddress(g_real_winmm, "waveInGetErrorTextA");
    p_waveInGetErrorTextW = GetProcAddress(g_real_winmm, "waveInGetErrorTextW");
    p_waveInGetID = GetProcAddress(g_real_winmm, "waveInGetID");
    p_waveInGetNumDevs = GetProcAddress(g_real_winmm, "waveInGetNumDevs");
    p_waveInGetPosition = GetProcAddress(g_real_winmm, "waveInGetPosition");
    p_waveInMessage = GetProcAddress(g_real_winmm, "waveInMessage");
    p_waveInOpen = GetProcAddress(g_real_winmm, "waveInOpen");
    p_waveInPrepareHeader = GetProcAddress(g_real_winmm, "waveInPrepareHeader");
    p_waveInReset = GetProcAddress(g_real_winmm, "waveInReset");
    p_waveInStart = GetProcAddress(g_real_winmm, "waveInStart");
    p_waveInStop = GetProcAddress(g_real_winmm, "waveInStop");
    p_waveInUnprepareHeader = GetProcAddress(g_real_winmm, "waveInUnprepareHeader");
    p_waveOutBreakLoop = GetProcAddress(g_real_winmm, "waveOutBreakLoop");
    p_waveOutClose = GetProcAddress(g_real_winmm, "waveOutClose");
    p_waveOutGetDevCapsA = GetProcAddress(g_real_winmm, "waveOutGetDevCapsA");
    p_waveOutGetDevCapsW = GetProcAddress(g_real_winmm, "waveOutGetDevCapsW");
    p_waveOutGetErrorTextA = GetProcAddress(g_real_winmm, "waveOutGetErrorTextA");
    p_waveOutGetErrorTextW = GetProcAddress(g_real_winmm, "waveOutGetErrorTextW");
    p_waveOutGetID = GetProcAddress(g_real_winmm, "waveOutGetID");
    p_waveOutGetNumDevs = GetProcAddress(g_real_winmm, "waveOutGetNumDevs");
    p_waveOutGetPitch = GetProcAddress(g_real_winmm, "waveOutGetPitch");
    p_waveOutGetPlaybackRate = GetProcAddress(g_real_winmm, "waveOutGetPlaybackRate");
    p_waveOutGetPosition = GetProcAddress(g_real_winmm, "waveOutGetPosition");
    p_waveOutGetVolume = GetProcAddress(g_real_winmm, "waveOutGetVolume");
    p_waveOutMessage = GetProcAddress(g_real_winmm, "waveOutMessage");
    p_waveOutOpen = GetProcAddress(g_real_winmm, "waveOutOpen");
    p_waveOutPause = GetProcAddress(g_real_winmm, "waveOutPause");
    p_waveOutPrepareHeader = GetProcAddress(g_real_winmm, "waveOutPrepareHeader");
    p_waveOutReset = GetProcAddress(g_real_winmm, "waveOutReset");
    p_waveOutRestart = GetProcAddress(g_real_winmm, "waveOutRestart");
    p_waveOutSetPitch = GetProcAddress(g_real_winmm, "waveOutSetPitch");
    p_waveOutSetPlaybackRate = GetProcAddress(g_real_winmm, "waveOutSetPlaybackRate");
    p_waveOutSetVolume = GetProcAddress(g_real_winmm, "waveOutSetVolume");
    p_waveOutUnprepareHeader = GetProcAddress(g_real_winmm, "waveOutUnprepareHeader");
    p_waveOutWrite = GetProcAddress(g_real_winmm, "waveOutWrite");
    return true;
}

void ShutdownWinmmProxy() {
    if (g_real_winmm) { FreeLibrary(g_real_winmm); g_real_winmm = nullptr; }
}

// ABI-safe C++ lazy-init forwarding wrappers for all winmm.dll APIs imported by stellaris.exe
// plus common timer/joystick/audio entry points.
extern "C" {

MMRESULT WINAPI proxy_timeBeginPeriod(UINT uPeriod) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::timeBeginPeriod);
    return p_timeBeginPeriod ? reinterpret_cast<Fn>(p_timeBeginPeriod)(uPeriod) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_timeEndPeriod(UINT uPeriod) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::timeEndPeriod);
    return p_timeEndPeriod ? reinterpret_cast<Fn>(p_timeEndPeriod)(uPeriod) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_timeGetDevCaps(LPTIMECAPS ptc, UINT cbtc) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::timeGetDevCaps);
    return p_timeGetDevCaps ? reinterpret_cast<Fn>(p_timeGetDevCaps)(ptc, cbtc) : MMSYSERR_ERROR;
}

DWORD WINAPI proxy_timeGetTime() {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::timeGetTime);
    return p_timeGetTime ? reinterpret_cast<Fn>(p_timeGetTime)() : 0;
}

MMRESULT WINAPI proxy_timeKillEvent(UINT uTimerID) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::timeKillEvent);
    return p_timeKillEvent ? reinterpret_cast<Fn>(p_timeKillEvent)(uTimerID) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_timeSetEvent(UINT uDelay, UINT uResolution, LPTIMECALLBACK fptc, DWORD_PTR dwUser, UINT fuEvent) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::timeSetEvent);
    return p_timeSetEvent ? reinterpret_cast<Fn>(p_timeSetEvent)(uDelay, uResolution, fptc, dwUser, fuEvent) : 0;
}

UINT WINAPI proxy_joyGetNumDevs() {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::joyGetNumDevs);
    return p_joyGetNumDevs ? reinterpret_cast<Fn>(p_joyGetNumDevs)() : 0;
}

MMRESULT WINAPI proxy_waveInAddBuffer(HWAVEIN hwi, LPWAVEHDR pwh, UINT cbwh) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInAddBuffer);
    return p_waveInAddBuffer ? reinterpret_cast<Fn>(p_waveInAddBuffer)(hwi, pwh, cbwh) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveInClose(HWAVEIN hwi) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInClose);
    return p_waveInClose ? reinterpret_cast<Fn>(p_waveInClose)(hwi) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveInGetDevCapsW(UINT_PTR uDeviceID, LPWAVEINCAPSW pwic, UINT cbwic) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInGetDevCapsW);
    return p_waveInGetDevCapsW ? reinterpret_cast<Fn>(p_waveInGetDevCapsW)(uDeviceID, pwic, cbwic) : MMSYSERR_ERROR;
}

UINT WINAPI proxy_waveInGetNumDevs() {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInGetNumDevs);
    return p_waveInGetNumDevs ? reinterpret_cast<Fn>(p_waveInGetNumDevs)() : 0;
}

MMRESULT WINAPI proxy_waveInOpen(LPHWAVEIN phwi, UINT uDeviceID, LPCWAVEFORMATEX pwfx, DWORD_PTR dwCallback, DWORD_PTR dwInstance, DWORD fdwOpen) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInOpen);
    return p_waveInOpen ? reinterpret_cast<Fn>(p_waveInOpen)(phwi, uDeviceID, pwfx, dwCallback, dwInstance, fdwOpen) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveInPrepareHeader(HWAVEIN hwi, LPWAVEHDR pwh, UINT cbwh) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInPrepareHeader);
    return p_waveInPrepareHeader ? reinterpret_cast<Fn>(p_waveInPrepareHeader)(hwi, pwh, cbwh) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveInReset(HWAVEIN hwi) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInReset);
    return p_waveInReset ? reinterpret_cast<Fn>(p_waveInReset)(hwi) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveInStart(HWAVEIN hwi) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInStart);
    return p_waveInStart ? reinterpret_cast<Fn>(p_waveInStart)(hwi) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveInUnprepareHeader(HWAVEIN hwi, LPWAVEHDR pwh, UINT cbwh) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveInUnprepareHeader);
    return p_waveInUnprepareHeader ? reinterpret_cast<Fn>(p_waveInUnprepareHeader)(hwi, pwh, cbwh) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutClose(HWAVEOUT hwo) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutClose);
    return p_waveOutClose ? reinterpret_cast<Fn>(p_waveOutClose)(hwo) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutGetDevCapsW(UINT_PTR uDeviceID, LPWAVEOUTCAPSW pwoc, UINT cbwoc) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutGetDevCapsW);
    return p_waveOutGetDevCapsW ? reinterpret_cast<Fn>(p_waveOutGetDevCapsW)(uDeviceID, pwoc, cbwoc) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutGetErrorTextW(MMRESULT mmrError, LPWSTR pszText, UINT cchText) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutGetErrorTextW);
    return p_waveOutGetErrorTextW ? reinterpret_cast<Fn>(p_waveOutGetErrorTextW)(mmrError, pszText, cchText) : MMSYSERR_ERROR;
}

UINT WINAPI proxy_waveOutGetNumDevs() {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutGetNumDevs);
    return p_waveOutGetNumDevs ? reinterpret_cast<Fn>(p_waveOutGetNumDevs)() : 0;
}

MMRESULT WINAPI proxy_waveOutOpen(LPHWAVEOUT phwo, UINT uDeviceID, LPCWAVEFORMATEX pwfx, DWORD_PTR dwCallback, DWORD_PTR dwInstance, DWORD fdwOpen) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutOpen);
    return p_waveOutOpen ? reinterpret_cast<Fn>(p_waveOutOpen)(phwo, uDeviceID, pwfx, dwCallback, dwInstance, fdwOpen) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutPrepareHeader(HWAVEOUT hwo, LPWAVEHDR pwh, UINT cbwh) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutPrepareHeader);
    return p_waveOutPrepareHeader ? reinterpret_cast<Fn>(p_waveOutPrepareHeader)(hwo, pwh, cbwh) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutReset(HWAVEOUT hwo) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutReset);
    return p_waveOutReset ? reinterpret_cast<Fn>(p_waveOutReset)(hwo) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutUnprepareHeader(HWAVEOUT hwo, LPWAVEHDR pwh, UINT cbwh) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutUnprepareHeader);
    return p_waveOutUnprepareHeader ? reinterpret_cast<Fn>(p_waveOutUnprepareHeader)(hwo, pwh, cbwh) : MMSYSERR_ERROR;
}

MMRESULT WINAPI proxy_waveOutWrite(HWAVEOUT hwo, LPWAVEHDR pwh, UINT cbwh) {
    FleetSort_OnWinmmCall();
    using Fn = decltype(&::waveOutWrite);
    return p_waveOutWrite ? reinterpret_cast<Fn>(p_waveOutWrite)(hwo, pwh, cbwh) : MMSYSERR_ERROR;
}

} // extern "C"
