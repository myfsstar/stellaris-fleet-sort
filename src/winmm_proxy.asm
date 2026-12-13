.data
EXTERN p_CloseDriver : QWORD
EXTERN p_DefDriverProc : QWORD
EXTERN p_DriverCallback : QWORD
EXTERN p_DrvGetModuleHandle : QWORD
EXTERN p_GetDriverModuleHandle : QWORD
EXTERN p_OpenDriver : QWORD
EXTERN p_PlaySound : QWORD
EXTERN p_PlaySoundA : QWORD
EXTERN p_PlaySoundW : QWORD
EXTERN p_SendDriverMessage : QWORD
EXTERN p_WOWAppExit : QWORD
EXTERN p_auxGetDevCapsA : QWORD
EXTERN p_auxGetDevCapsW : QWORD
EXTERN p_auxGetNumDevs : QWORD
EXTERN p_auxGetVolume : QWORD
EXTERN p_auxOutMessage : QWORD
EXTERN p_auxSetVolume : QWORD
EXTERN p_joyConfigChanged : QWORD
EXTERN p_joyGetDevCapsA : QWORD
EXTERN p_joyGetDevCapsW : QWORD
EXTERN p_joyGetPos : QWORD
EXTERN p_joyGetPosEx : QWORD
EXTERN p_joyGetThreshold : QWORD
EXTERN p_joyReleaseCapture : QWORD
EXTERN p_joySetCapture : QWORD
EXTERN p_joySetThreshold : QWORD
EXTERN p_mciDriverNotify : QWORD
EXTERN p_mciDriverYield : QWORD
EXTERN p_mciExecute : QWORD
EXTERN p_mciFreeCommandResource : QWORD
EXTERN p_mciGetCreatorTask : QWORD
EXTERN p_mciGetDeviceIDA : QWORD
EXTERN p_mciGetDeviceIDFromElementIDA : QWORD
EXTERN p_mciGetDeviceIDFromElementIDW : QWORD
EXTERN p_mciGetDeviceIDW : QWORD
EXTERN p_mciGetDriverData : QWORD
EXTERN p_mciGetErrorStringA : QWORD
EXTERN p_mciGetErrorStringW : QWORD
EXTERN p_mciGetYieldProc : QWORD
EXTERN p_mciLoadCommandResource : QWORD
EXTERN p_mciSendCommandA : QWORD
EXTERN p_mciSendCommandW : QWORD
EXTERN p_mciSendStringA : QWORD
EXTERN p_mciSendStringW : QWORD
EXTERN p_mciSetDriverData : QWORD
EXTERN p_mciSetYieldProc : QWORD
EXTERN p_midiConnect : QWORD
EXTERN p_midiDisconnect : QWORD
EXTERN p_midiInAddBuffer : QWORD
EXTERN p_midiInClose : QWORD
EXTERN p_midiInGetDevCapsA : QWORD
EXTERN p_midiInGetDevCapsW : QWORD
EXTERN p_midiInGetErrorTextA : QWORD
EXTERN p_midiInGetErrorTextW : QWORD
EXTERN p_midiInGetID : QWORD
EXTERN p_midiInGetNumDevs : QWORD
EXTERN p_midiInMessage : QWORD
EXTERN p_midiInOpen : QWORD
EXTERN p_midiInPrepareHeader : QWORD
EXTERN p_midiInReset : QWORD
EXTERN p_midiInStart : QWORD
EXTERN p_midiInStop : QWORD
EXTERN p_midiInUnprepareHeader : QWORD
EXTERN p_midiOutCacheDrumPatches : QWORD
EXTERN p_midiOutCachePatches : QWORD
EXTERN p_midiOutClose : QWORD
EXTERN p_midiOutGetDevCapsA : QWORD
EXTERN p_midiOutGetDevCapsW : QWORD
EXTERN p_midiOutGetErrorTextA : QWORD
EXTERN p_midiOutGetErrorTextW : QWORD
EXTERN p_midiOutGetID : QWORD
EXTERN p_midiOutGetNumDevs : QWORD
EXTERN p_midiOutGetVolume : QWORD
EXTERN p_midiOutLongMsg : QWORD
EXTERN p_midiOutMessage : QWORD
EXTERN p_midiOutOpen : QWORD
EXTERN p_midiOutPrepareHeader : QWORD
EXTERN p_midiOutReset : QWORD
EXTERN p_midiOutSetVolume : QWORD
EXTERN p_midiOutShortMsg : QWORD
EXTERN p_midiOutUnprepareHeader : QWORD
EXTERN p_midiStreamClose : QWORD
EXTERN p_midiStreamOpen : QWORD
EXTERN p_midiStreamOut : QWORD
EXTERN p_midiStreamPause : QWORD
EXTERN p_midiStreamPosition : QWORD
EXTERN p_midiStreamProperty : QWORD
EXTERN p_midiStreamRestart : QWORD
EXTERN p_midiStreamStop : QWORD
EXTERN p_mixerClose : QWORD
EXTERN p_mixerGetControlDetailsA : QWORD
EXTERN p_mixerGetControlDetailsW : QWORD
EXTERN p_mixerGetDevCapsA : QWORD
EXTERN p_mixerGetDevCapsW : QWORD
EXTERN p_mixerGetID : QWORD
EXTERN p_mixerGetLineControlsA : QWORD
EXTERN p_mixerGetLineControlsW : QWORD
EXTERN p_mixerGetLineInfoA : QWORD
EXTERN p_mixerGetLineInfoW : QWORD
EXTERN p_mixerGetNumDevs : QWORD
EXTERN p_mixerMessage : QWORD
EXTERN p_mixerOpen : QWORD
EXTERN p_mixerSetControlDetails : QWORD
EXTERN p_mmDrvInstall : QWORD
EXTERN p_mmGetCurrentTask : QWORD
EXTERN p_mmTaskBlock : QWORD
EXTERN p_mmTaskCreate : QWORD
EXTERN p_mmTaskSignal : QWORD
EXTERN p_mmTaskYield : QWORD
EXTERN p_mmioAdvance : QWORD
EXTERN p_mmioAscend : QWORD
EXTERN p_mmioClose : QWORD
EXTERN p_mmioCreateChunk : QWORD
EXTERN p_mmioDescend : QWORD
EXTERN p_mmioFlush : QWORD
EXTERN p_mmioGetInfo : QWORD
EXTERN p_mmioInstallIOProcA : QWORD
EXTERN p_mmioInstallIOProcW : QWORD
EXTERN p_mmioOpenA : QWORD
EXTERN p_mmioOpenW : QWORD
EXTERN p_mmioRead : QWORD
EXTERN p_mmioRenameA : QWORD
EXTERN p_mmioRenameW : QWORD
EXTERN p_mmioSeek : QWORD
EXTERN p_mmioSendMessage : QWORD
EXTERN p_mmioSetBuffer : QWORD
EXTERN p_mmioSetInfo : QWORD
EXTERN p_mmioStringToFOURCCA : QWORD
EXTERN p_mmioStringToFOURCCW : QWORD
EXTERN p_mmioWrite : QWORD
EXTERN p_mmsystemGetVersion : QWORD
EXTERN p_sndPlaySoundA : QWORD
EXTERN p_sndPlaySoundW : QWORD
EXTERN p_timeGetSystemTime : QWORD
EXTERN p_waveInGetDevCapsA : QWORD
EXTERN p_waveInGetErrorTextA : QWORD
EXTERN p_waveInGetErrorTextW : QWORD
EXTERN p_waveInGetID : QWORD
EXTERN p_waveInGetPosition : QWORD
EXTERN p_waveInMessage : QWORD
EXTERN p_waveInStop : QWORD
EXTERN p_waveOutBreakLoop : QWORD
EXTERN p_waveOutGetDevCapsA : QWORD
EXTERN p_waveOutGetErrorTextA : QWORD
EXTERN p_waveOutGetID : QWORD
EXTERN p_waveOutGetPitch : QWORD
EXTERN p_waveOutGetPlaybackRate : QWORD
EXTERN p_waveOutGetPosition : QWORD
EXTERN p_waveOutGetVolume : QWORD
EXTERN p_waveOutMessage : QWORD
EXTERN p_waveOutPause : QWORD
EXTERN p_waveOutRestart : QWORD
EXTERN p_waveOutSetPitch : QWORD
EXTERN p_waveOutSetPlaybackRate : QWORD
EXTERN p_waveOutSetVolume : QWORD
.code
proxy_CloseDriver PROC
    jmp qword ptr [p_CloseDriver]
proxy_CloseDriver ENDP
proxy_DefDriverProc PROC
    jmp qword ptr [p_DefDriverProc]
proxy_DefDriverProc ENDP
proxy_DriverCallback PROC
    jmp qword ptr [p_DriverCallback]
proxy_DriverCallback ENDP
proxy_DrvGetModuleHandle PROC
    jmp qword ptr [p_DrvGetModuleHandle]
proxy_DrvGetModuleHandle ENDP
proxy_GetDriverModuleHandle PROC
    jmp qword ptr [p_GetDriverModuleHandle]
proxy_GetDriverModuleHandle ENDP
proxy_OpenDriver PROC
    jmp qword ptr [p_OpenDriver]
proxy_OpenDriver ENDP
proxy_PlaySound PROC
    jmp qword ptr [p_PlaySound]
proxy_PlaySound ENDP
proxy_PlaySoundA PROC
    jmp qword ptr [p_PlaySoundA]
proxy_PlaySoundA ENDP
proxy_PlaySoundW PROC
    jmp qword ptr [p_PlaySoundW]
proxy_PlaySoundW ENDP
proxy_SendDriverMessage PROC
    jmp qword ptr [p_SendDriverMessage]
proxy_SendDriverMessage ENDP
proxy_WOWAppExit PROC
    jmp qword ptr [p_WOWAppExit]
proxy_WOWAppExit ENDP
proxy_auxGetDevCapsA PROC
    jmp qword ptr [p_auxGetDevCapsA]
proxy_auxGetDevCapsA ENDP
proxy_auxGetDevCapsW PROC
    jmp qword ptr [p_auxGetDevCapsW]
proxy_auxGetDevCapsW ENDP
proxy_auxGetNumDevs PROC
    jmp qword ptr [p_auxGetNumDevs]
proxy_auxGetNumDevs ENDP
proxy_auxGetVolume PROC
    jmp qword ptr [p_auxGetVolume]
proxy_auxGetVolume ENDP
proxy_auxOutMessage PROC
    jmp qword ptr [p_auxOutMessage]
proxy_auxOutMessage ENDP
proxy_auxSetVolume PROC
    jmp qword ptr [p_auxSetVolume]
proxy_auxSetVolume ENDP
proxy_joyConfigChanged PROC
    jmp qword ptr [p_joyConfigChanged]
proxy_joyConfigChanged ENDP
proxy_joyGetDevCapsA PROC
    jmp qword ptr [p_joyGetDevCapsA]
proxy_joyGetDevCapsA ENDP
proxy_joyGetDevCapsW PROC
    jmp qword ptr [p_joyGetDevCapsW]
proxy_joyGetDevCapsW ENDP
proxy_joyGetPos PROC
    jmp qword ptr [p_joyGetPos]
proxy_joyGetPos ENDP
proxy_joyGetPosEx PROC
    jmp qword ptr [p_joyGetPosEx]
proxy_joyGetPosEx ENDP
proxy_joyGetThreshold PROC
    jmp qword ptr [p_joyGetThreshold]
proxy_joyGetThreshold ENDP
proxy_joyReleaseCapture PROC
    jmp qword ptr [p_joyReleaseCapture]
proxy_joyReleaseCapture ENDP
proxy_joySetCapture PROC
    jmp qword ptr [p_joySetCapture]
proxy_joySetCapture ENDP
proxy_joySetThreshold PROC
    jmp qword ptr [p_joySetThreshold]
proxy_joySetThreshold ENDP
proxy_mciDriverNotify PROC
    jmp qword ptr [p_mciDriverNotify]
proxy_mciDriverNotify ENDP
proxy_mciDriverYield PROC
    jmp qword ptr [p_mciDriverYield]
proxy_mciDriverYield ENDP
proxy_mciExecute PROC
    jmp qword ptr [p_mciExecute]
proxy_mciExecute ENDP
proxy_mciFreeCommandResource PROC
    jmp qword ptr [p_mciFreeCommandResource]
proxy_mciFreeCommandResource ENDP
proxy_mciGetCreatorTask PROC
    jmp qword ptr [p_mciGetCreatorTask]
proxy_mciGetCreatorTask ENDP
proxy_mciGetDeviceIDA PROC
    jmp qword ptr [p_mciGetDeviceIDA]
proxy_mciGetDeviceIDA ENDP
proxy_mciGetDeviceIDFromElementIDA PROC
    jmp qword ptr [p_mciGetDeviceIDFromElementIDA]
proxy_mciGetDeviceIDFromElementIDA ENDP
proxy_mciGetDeviceIDFromElementIDW PROC
    jmp qword ptr [p_mciGetDeviceIDFromElementIDW]
proxy_mciGetDeviceIDFromElementIDW ENDP
proxy_mciGetDeviceIDW PROC
    jmp qword ptr [p_mciGetDeviceIDW]
proxy_mciGetDeviceIDW ENDP
proxy_mciGetDriverData PROC
    jmp qword ptr [p_mciGetDriverData]
proxy_mciGetDriverData ENDP
proxy_mciGetErrorStringA PROC
    jmp qword ptr [p_mciGetErrorStringA]
proxy_mciGetErrorStringA ENDP
proxy_mciGetErrorStringW PROC
    jmp qword ptr [p_mciGetErrorStringW]
proxy_mciGetErrorStringW ENDP
proxy_mciGetYieldProc PROC
    jmp qword ptr [p_mciGetYieldProc]
proxy_mciGetYieldProc ENDP
proxy_mciLoadCommandResource PROC
    jmp qword ptr [p_mciLoadCommandResource]
proxy_mciLoadCommandResource ENDP
proxy_mciSendCommandA PROC
    jmp qword ptr [p_mciSendCommandA]
proxy_mciSendCommandA ENDP
proxy_mciSendCommandW PROC
    jmp qword ptr [p_mciSendCommandW]
proxy_mciSendCommandW ENDP
proxy_mciSendStringA PROC
    jmp qword ptr [p_mciSendStringA]
proxy_mciSendStringA ENDP
proxy_mciSendStringW PROC
    jmp qword ptr [p_mciSendStringW]
proxy_mciSendStringW ENDP
proxy_mciSetDriverData PROC
    jmp qword ptr [p_mciSetDriverData]
proxy_mciSetDriverData ENDP
proxy_mciSetYieldProc PROC
    jmp qword ptr [p_mciSetYieldProc]
proxy_mciSetYieldProc ENDP
proxy_midiConnect PROC
    jmp qword ptr [p_midiConnect]
proxy_midiConnect ENDP
proxy_midiDisconnect PROC
    jmp qword ptr [p_midiDisconnect]
proxy_midiDisconnect ENDP
proxy_midiInAddBuffer PROC
    jmp qword ptr [p_midiInAddBuffer]
proxy_midiInAddBuffer ENDP
proxy_midiInClose PROC
    jmp qword ptr [p_midiInClose]
proxy_midiInClose ENDP
proxy_midiInGetDevCapsA PROC
    jmp qword ptr [p_midiInGetDevCapsA]
proxy_midiInGetDevCapsA ENDP
proxy_midiInGetDevCapsW PROC
    jmp qword ptr [p_midiInGetDevCapsW]
proxy_midiInGetDevCapsW ENDP
proxy_midiInGetErrorTextA PROC
    jmp qword ptr [p_midiInGetErrorTextA]
proxy_midiInGetErrorTextA ENDP
proxy_midiInGetErrorTextW PROC
    jmp qword ptr [p_midiInGetErrorTextW]
proxy_midiInGetErrorTextW ENDP
proxy_midiInGetID PROC
    jmp qword ptr [p_midiInGetID]
proxy_midiInGetID ENDP
proxy_midiInGetNumDevs PROC
    jmp qword ptr [p_midiInGetNumDevs]
proxy_midiInGetNumDevs ENDP
proxy_midiInMessage PROC
    jmp qword ptr [p_midiInMessage]
proxy_midiInMessage ENDP
proxy_midiInOpen PROC
    jmp qword ptr [p_midiInOpen]
proxy_midiInOpen ENDP
proxy_midiInPrepareHeader PROC
    jmp qword ptr [p_midiInPrepareHeader]
proxy_midiInPrepareHeader ENDP
proxy_midiInReset PROC
    jmp qword ptr [p_midiInReset]
proxy_midiInReset ENDP
proxy_midiInStart PROC
    jmp qword ptr [p_midiInStart]
proxy_midiInStart ENDP
proxy_midiInStop PROC
    jmp qword ptr [p_midiInStop]
proxy_midiInStop ENDP
proxy_midiInUnprepareHeader PROC
    jmp qword ptr [p_midiInUnprepareHeader]
proxy_midiInUnprepareHeader ENDP
proxy_midiOutCacheDrumPatches PROC
    jmp qword ptr [p_midiOutCacheDrumPatches]
proxy_midiOutCacheDrumPatches ENDP
proxy_midiOutCachePatches PROC
    jmp qword ptr [p_midiOutCachePatches]
proxy_midiOutCachePatches ENDP
proxy_midiOutClose PROC
    jmp qword ptr [p_midiOutClose]
proxy_midiOutClose ENDP
proxy_midiOutGetDevCapsA PROC
    jmp qword ptr [p_midiOutGetDevCapsA]
proxy_midiOutGetDevCapsA ENDP
proxy_midiOutGetDevCapsW PROC
    jmp qword ptr [p_midiOutGetDevCapsW]
proxy_midiOutGetDevCapsW ENDP
proxy_midiOutGetErrorTextA PROC
    jmp qword ptr [p_midiOutGetErrorTextA]
proxy_midiOutGetErrorTextA ENDP
proxy_midiOutGetErrorTextW PROC
    jmp qword ptr [p_midiOutGetErrorTextW]
proxy_midiOutGetErrorTextW ENDP
proxy_midiOutGetID PROC
    jmp qword ptr [p_midiOutGetID]
proxy_midiOutGetID ENDP
proxy_midiOutGetNumDevs PROC
    jmp qword ptr [p_midiOutGetNumDevs]
proxy_midiOutGetNumDevs ENDP
proxy_midiOutGetVolume PROC
    jmp qword ptr [p_midiOutGetVolume]
proxy_midiOutGetVolume ENDP
proxy_midiOutLongMsg PROC
    jmp qword ptr [p_midiOutLongMsg]
proxy_midiOutLongMsg ENDP
proxy_midiOutMessage PROC
    jmp qword ptr [p_midiOutMessage]
proxy_midiOutMessage ENDP
proxy_midiOutOpen PROC
    jmp qword ptr [p_midiOutOpen]
proxy_midiOutOpen ENDP
proxy_midiOutPrepareHeader PROC
    jmp qword ptr [p_midiOutPrepareHeader]
proxy_midiOutPrepareHeader ENDP
proxy_midiOutReset PROC
    jmp qword ptr [p_midiOutReset]
proxy_midiOutReset ENDP
proxy_midiOutSetVolume PROC
    jmp qword ptr [p_midiOutSetVolume]
proxy_midiOutSetVolume ENDP
proxy_midiOutShortMsg PROC
    jmp qword ptr [p_midiOutShortMsg]
proxy_midiOutShortMsg ENDP
proxy_midiOutUnprepareHeader PROC
    jmp qword ptr [p_midiOutUnprepareHeader]
proxy_midiOutUnprepareHeader ENDP
proxy_midiStreamClose PROC
    jmp qword ptr [p_midiStreamClose]
proxy_midiStreamClose ENDP
proxy_midiStreamOpen PROC
    jmp qword ptr [p_midiStreamOpen]
proxy_midiStreamOpen ENDP
proxy_midiStreamOut PROC
    jmp qword ptr [p_midiStreamOut]
proxy_midiStreamOut ENDP
proxy_midiStreamPause PROC
    jmp qword ptr [p_midiStreamPause]
proxy_midiStreamPause ENDP
proxy_midiStreamPosition PROC
    jmp qword ptr [p_midiStreamPosition]
proxy_midiStreamPosition ENDP
proxy_midiStreamProperty PROC
    jmp qword ptr [p_midiStreamProperty]
proxy_midiStreamProperty ENDP
proxy_midiStreamRestart PROC
    jmp qword ptr [p_midiStreamRestart]
proxy_midiStreamRestart ENDP
proxy_midiStreamStop PROC
    jmp qword ptr [p_midiStreamStop]
proxy_midiStreamStop ENDP
proxy_mixerClose PROC
    jmp qword ptr [p_mixerClose]
proxy_mixerClose ENDP
proxy_mixerGetControlDetailsA PROC
    jmp qword ptr [p_mixerGetControlDetailsA]
proxy_mixerGetControlDetailsA ENDP
proxy_mixerGetControlDetailsW PROC
    jmp qword ptr [p_mixerGetControlDetailsW]
proxy_mixerGetControlDetailsW ENDP
proxy_mixerGetDevCapsA PROC
    jmp qword ptr [p_mixerGetDevCapsA]
proxy_mixerGetDevCapsA ENDP
proxy_mixerGetDevCapsW PROC
    jmp qword ptr [p_mixerGetDevCapsW]
proxy_mixerGetDevCapsW ENDP
proxy_mixerGetID PROC
    jmp qword ptr [p_mixerGetID]
proxy_mixerGetID ENDP
proxy_mixerGetLineControlsA PROC
    jmp qword ptr [p_mixerGetLineControlsA]
proxy_mixerGetLineControlsA ENDP
proxy_mixerGetLineControlsW PROC
    jmp qword ptr [p_mixerGetLineControlsW]
proxy_mixerGetLineControlsW ENDP
proxy_mixerGetLineInfoA PROC
    jmp qword ptr [p_mixerGetLineInfoA]
proxy_mixerGetLineInfoA ENDP
proxy_mixerGetLineInfoW PROC
    jmp qword ptr [p_mixerGetLineInfoW]
proxy_mixerGetLineInfoW ENDP
proxy_mixerGetNumDevs PROC
    jmp qword ptr [p_mixerGetNumDevs]
proxy_mixerGetNumDevs ENDP
proxy_mixerMessage PROC
    jmp qword ptr [p_mixerMessage]
proxy_mixerMessage ENDP
proxy_mixerOpen PROC
    jmp qword ptr [p_mixerOpen]
proxy_mixerOpen ENDP
proxy_mixerSetControlDetails PROC
    jmp qword ptr [p_mixerSetControlDetails]
proxy_mixerSetControlDetails ENDP
proxy_mmDrvInstall PROC
    jmp qword ptr [p_mmDrvInstall]
proxy_mmDrvInstall ENDP
proxy_mmGetCurrentTask PROC
    jmp qword ptr [p_mmGetCurrentTask]
proxy_mmGetCurrentTask ENDP
proxy_mmTaskBlock PROC
    jmp qword ptr [p_mmTaskBlock]
proxy_mmTaskBlock ENDP
proxy_mmTaskCreate PROC
    jmp qword ptr [p_mmTaskCreate]
proxy_mmTaskCreate ENDP
proxy_mmTaskSignal PROC
    jmp qword ptr [p_mmTaskSignal]
proxy_mmTaskSignal ENDP
proxy_mmTaskYield PROC
    jmp qword ptr [p_mmTaskYield]
proxy_mmTaskYield ENDP
proxy_mmioAdvance PROC
    jmp qword ptr [p_mmioAdvance]
proxy_mmioAdvance ENDP
proxy_mmioAscend PROC
    jmp qword ptr [p_mmioAscend]
proxy_mmioAscend ENDP
proxy_mmioClose PROC
    jmp qword ptr [p_mmioClose]
proxy_mmioClose ENDP
proxy_mmioCreateChunk PROC
    jmp qword ptr [p_mmioCreateChunk]
proxy_mmioCreateChunk ENDP
proxy_mmioDescend PROC
    jmp qword ptr [p_mmioDescend]
proxy_mmioDescend ENDP
proxy_mmioFlush PROC
    jmp qword ptr [p_mmioFlush]
proxy_mmioFlush ENDP
proxy_mmioGetInfo PROC
    jmp qword ptr [p_mmioGetInfo]
proxy_mmioGetInfo ENDP
proxy_mmioInstallIOProcA PROC
    jmp qword ptr [p_mmioInstallIOProcA]
proxy_mmioInstallIOProcA ENDP
proxy_mmioInstallIOProcW PROC
    jmp qword ptr [p_mmioInstallIOProcW]
proxy_mmioInstallIOProcW ENDP
proxy_mmioOpenA PROC
    jmp qword ptr [p_mmioOpenA]
proxy_mmioOpenA ENDP
proxy_mmioOpenW PROC
    jmp qword ptr [p_mmioOpenW]
proxy_mmioOpenW ENDP
proxy_mmioRead PROC
    jmp qword ptr [p_mmioRead]
proxy_mmioRead ENDP
proxy_mmioRenameA PROC
    jmp qword ptr [p_mmioRenameA]
proxy_mmioRenameA ENDP
proxy_mmioRenameW PROC
    jmp qword ptr [p_mmioRenameW]
proxy_mmioRenameW ENDP
proxy_mmioSeek PROC
    jmp qword ptr [p_mmioSeek]
proxy_mmioSeek ENDP
proxy_mmioSendMessage PROC
    jmp qword ptr [p_mmioSendMessage]
proxy_mmioSendMessage ENDP
proxy_mmioSetBuffer PROC
    jmp qword ptr [p_mmioSetBuffer]
proxy_mmioSetBuffer ENDP
proxy_mmioSetInfo PROC
    jmp qword ptr [p_mmioSetInfo]
proxy_mmioSetInfo ENDP
proxy_mmioStringToFOURCCA PROC
    jmp qword ptr [p_mmioStringToFOURCCA]
proxy_mmioStringToFOURCCA ENDP
proxy_mmioStringToFOURCCW PROC
    jmp qword ptr [p_mmioStringToFOURCCW]
proxy_mmioStringToFOURCCW ENDP
proxy_mmioWrite PROC
    jmp qword ptr [p_mmioWrite]
proxy_mmioWrite ENDP
proxy_mmsystemGetVersion PROC
    jmp qword ptr [p_mmsystemGetVersion]
proxy_mmsystemGetVersion ENDP
proxy_sndPlaySoundA PROC
    jmp qword ptr [p_sndPlaySoundA]
proxy_sndPlaySoundA ENDP
proxy_sndPlaySoundW PROC
    jmp qword ptr [p_sndPlaySoundW]
proxy_sndPlaySoundW ENDP
proxy_timeGetSystemTime PROC
    jmp qword ptr [p_timeGetSystemTime]
proxy_timeGetSystemTime ENDP
proxy_waveInGetDevCapsA PROC
    jmp qword ptr [p_waveInGetDevCapsA]
proxy_waveInGetDevCapsA ENDP
proxy_waveInGetErrorTextA PROC
    jmp qword ptr [p_waveInGetErrorTextA]
proxy_waveInGetErrorTextA ENDP
proxy_waveInGetErrorTextW PROC
    jmp qword ptr [p_waveInGetErrorTextW]
proxy_waveInGetErrorTextW ENDP
proxy_waveInGetID PROC
    jmp qword ptr [p_waveInGetID]
proxy_waveInGetID ENDP
proxy_waveInGetPosition PROC
    jmp qword ptr [p_waveInGetPosition]
proxy_waveInGetPosition ENDP
proxy_waveInMessage PROC
    jmp qword ptr [p_waveInMessage]
proxy_waveInMessage ENDP
proxy_waveInStop PROC
    jmp qword ptr [p_waveInStop]
proxy_waveInStop ENDP
proxy_waveOutBreakLoop PROC
    jmp qword ptr [p_waveOutBreakLoop]
proxy_waveOutBreakLoop ENDP
proxy_waveOutGetDevCapsA PROC
    jmp qword ptr [p_waveOutGetDevCapsA]
proxy_waveOutGetDevCapsA ENDP
proxy_waveOutGetErrorTextA PROC
    jmp qword ptr [p_waveOutGetErrorTextA]
proxy_waveOutGetErrorTextA ENDP
proxy_waveOutGetID PROC
    jmp qword ptr [p_waveOutGetID]
proxy_waveOutGetID ENDP
proxy_waveOutGetPitch PROC
    jmp qword ptr [p_waveOutGetPitch]
proxy_waveOutGetPitch ENDP
proxy_waveOutGetPlaybackRate PROC
    jmp qword ptr [p_waveOutGetPlaybackRate]
proxy_waveOutGetPlaybackRate ENDP
proxy_waveOutGetPosition PROC
    jmp qword ptr [p_waveOutGetPosition]
proxy_waveOutGetPosition ENDP
proxy_waveOutGetVolume PROC
    jmp qword ptr [p_waveOutGetVolume]
proxy_waveOutGetVolume ENDP
proxy_waveOutMessage PROC
    jmp qword ptr [p_waveOutMessage]
proxy_waveOutMessage ENDP
proxy_waveOutPause PROC
    jmp qword ptr [p_waveOutPause]
proxy_waveOutPause ENDP
proxy_waveOutRestart PROC
    jmp qword ptr [p_waveOutRestart]
proxy_waveOutRestart ENDP
proxy_waveOutSetPitch PROC
    jmp qword ptr [p_waveOutSetPitch]
proxy_waveOutSetPitch ENDP
proxy_waveOutSetPlaybackRate PROC
    jmp qword ptr [p_waveOutSetPlaybackRate]
proxy_waveOutSetPlaybackRate ENDP
proxy_waveOutSetVolume PROC
    jmp qword ptr [p_waveOutSetVolume]
proxy_waveOutSetVolume ENDP
END
