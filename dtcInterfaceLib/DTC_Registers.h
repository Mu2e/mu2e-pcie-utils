#ifndef DTC_REGISTERS_H
#define DTC_REGISTERS_H

#include <bitset>  // std::bitset
// #include <cstdint> // uint8_t, uint16_t
#include <functional>  // std::bind, std::function
#include <mutex>       // std::mutex
#include <vector>      // std::vector

#include "CFOandDTC_Registers.h"
#include "artdaq-core-mu2e/Overlays/DTC_Types/DTC_EVBStatsType.h"

namespace DTCLib
{
enum DTC_Register : uint16_t
{
	DTCLIB_COMMON_REGISTERS,  // Moved here all registers in common with CFO

	DTC_Register_ROCEmulationEnable = 0x9110,

	// 0x913C Reserved
	DTC_Register_SERDES_RXCDRLockStatus = 0x9140,
	DTC_Register_DMATimeoutPreset       = 0x9144,
	DTC_Register_ROCReplyTimeout        = 0x9148,
	DTC_Register_ROCReplyTimeoutError   = 0x914C,
	// 0x9150 Reserved
	DTC_Register_EVBPartitionID                    = 0x9154,
	DTC_Register_EVBConfiguration                  = 0x9158,
	DTC_Register_EVBPacketControl                  = 0x915C,
	DTC_Register_EVBStats                          = 0x9160,
	DTC_Register_SERDESClock_IICBusControl         = 0x9164,
	DTC_Register_EVBIdleBurst                      = 0x9170,
	DTC_Register_EVBResendCount                    = 0x9174,  // [31:16] resends served by TX, [15:0] requested by RX
	DTC_Register_EVBLocalChunkCap                  = 0x9178,  // [15:0] longest self chunk in 8-byte words; reset 0x0400, 0 = whole-record chunks, 1..31 act as 32
	DTC_Register_EVBRemoteChunkControl             = 0x917C,  // build 3 (hw agent 2026-10-07): [31:16] hold clocks, [15:0] minimum remote chunk words; reset 0x0400_0080
	DTC_Register_EVBRxIllegalDestCount             = 0x9180,  // hw agent 2026-10-13: [15:0] 10GbE RX frames whose dest MAC was not ours (non-broadcast); switch flooding; saturates 0xFFFF, SoftReset clear
	DTC_Register_CFOEmulation_LoopbackDelayMeasure = 0x9184,
	// Reserved - formerly... DTC_Register_DataPendingTimer = 0x9188,
	// 0x918C Reserved
	DTC_Register_FIFOFullErrorFlag0                    = 0x9190,
	DTC_Register_FIFOFullErrorFlag1                    = 0x9194,
	DTC_Register_FIFOFullErrorFlag2                    = 0x9198,
	DTC_Register_ReceivePacketError                    = 0x919C,
	DTC_Register_CFOEmulation_TimestampLow             = 0x91A0,
	DTC_Register_CFOEmulation_TimestampHigh            = 0x91A4,
	DTC_Register_CFOEmulation_HeartbeatInterval        = 0x91A8,
	DTC_Register_CFOEmulation_NumHeartbeats            = 0x91AC,
	DTC_Register_ROCEmulation_NumPacketsLinks10        = 0x91B0,
	DTC_Register_ROCEmulation_NumPacketsLinks32        = 0x91B4,
	DTC_Register_ROCEmulation_NumPacketsLinks54        = 0x91B8,
	DTC_Register_CFOEmulation_NumNullHeartbeats        = 0x91BC,
	DTC_Register_CFOEmulation_EventMode1               = 0x91C0,
	DTC_Register_CFOEmulation_EventMode2               = 0x91C4,
	DTC_Register_CFOEventModeRequiredMask              = 0x91C8,
	DTC_Register_RXPacketCountErrorFlags               = 0x91CC,
	DTC_Register_DetEmulation_DMACount                 = 0x91D0,
	DTC_Register_DetEmulation_DelayCount               = 0x91D4,
	DTC_Register_DetEmulation_Control0                 = 0x91D8,
	DTC_Register_DetEmulation_Control1                 = 0x91DC,
	DTC_Register_DetEmulation_DataStartAddress         = 0x91E0,
	DTC_Register_DetEmulation_DataEndAddress           = 0x91E4,
	DTC_Register_EthernetFramePayloadSize              = 0x91EC,
	DTC_Register_CFOEmulation_DataRequestDelay         = 0x91E8,
	DTC_Register_EthernetFrameMaxPayload               = 0x91EC,
	DTC_Register_EVBTxHistoryRead                      = 0x91F0,  // hw agent 2026-10-13: TX packet history readback, one entry per read, auto-advance, 0xFFFFFFFF past the end
	DTC_Register_CFOEmulation_40MHzClockMarkerInterval = 0x91F4,
	DTC_Register_CFOMarkerEnables                      = 0x91F8,
	DTC_Register_ROCFinishThreshold                    = 0x91FC,
	DTC_Register_EVBHighLevelCounters0                 = 0x9200,  // [31:16] Self-transfer words, [15:0] ROC input words
	DTC_Register_EVBHighLevelCounters1                 = 0x9204,  // [31:16] DDR->TX words,      [15:0] DDR FIFO write words
	DTC_Register_EVBHighLevelCounters2                 = 0x9208,  // [31:16] DMA output words,   [15:0] Buffer manager output words
	DTC_Register_EVBHighLevelCounters3                 = 0x920C,  // [15:0] GBE RX words
	// EVB3 stall-time counters (hw agent 2026-10-06, status doc A2): 32-bit counts of user_clk clocks
	// (4 ns) the condition was true since SoftReset, wrap at 2^32 (~17 s); divide by 0x9228 for a duty ratio
	DTC_Register_EVBStallTXCredit                = 0x9210,  // TX idle with words but no RX credit (0x9370 bit 18)
	DTC_Register_EVBStallTXWire                  = 0x9214,  // a frame on the 10GbE wire
	DTC_Register_EVBStallBufferManagerLocal      = 0x9218,  // buffer manager streaming a self chunk to DMA
	DTC_Register_EVBStallBufferManagerRemoteWait = 0x921C,  // a remote source FIFO held words while no remote chunk was served
	DTC_Register_EVBStallDDRRead                 = 0x9220,  // a DDR read burst in flight on the TX side
	DTC_Register_EVBStallROCHeld                 = 0x9224,  // ROC input valid and not ready (0x9370 bit 16)
	DTC_Register_EVBStallTimebase                = 0x9228,  // clocks since SoftReset (denominator)
	// build after 0xe6100696 (hw agent 2026-10-07): ROC-held time split four ways; the four must add up to 0x9224
	DTC_Register_EVBStallROCHeldPart1 = 0x922C,
	DTC_Register_EVBStallROCHeldPart2 = 0x9230,
	DTC_Register_EVBStallROCHeldPart3 = 0x9234,
	DTC_Register_EVBStallROCHeldPart4 = 0x9238,
	DTC_Register_EVBStallShare5       = 0x923C,  // DDR write busy (hw agent 2026-10-08)
	// Reserved - formerly... DTC_Register_ReceivePacketCount_Link3 = 0x922C,
	// Reserved - formerly... DTC_Register_ReceivePacketCount_Link4 = 0x9230,
	// Reserved - formerly... DTC_Register_ReceivePacketCount_Link5 = 0x9234,
	// Reserved - formerly... DTC_Register_ReceivePacketCount_CFOLink = 0x9238,
	// 0x923C Reserved
	// EVB3 output stage (build after 0xd6100794, hw agent 2026-10-07): registered copies of the handshake
	// into the PCIe engine; 0x9240/0x9228 is the exact share behind polled 0x9370 bit 23
	DTC_Register_EVBOutputHoldClocks    = 0x9240,  // clocks the output held a word the PCIe engine would not take
	DTC_Register_EVBOutputLongestHold   = 0x9244,  // longest single hold since SoftReset, 4 ns clocks (>= 65536 = a 262 us hold)
	DTC_Register_EVBOutputWordsAccepted = 0x9248,  // words the engine accepted; rate = delta x 8 B / (delta 0x9228 x 4 ns)
	DTC_Register_EVBRefusedFirst0       = 0x924C,  // 2026-11-10 EVB_REFUSED_FIRST_0: first refusal by the sender's DDR ring since SoftReset, word 0 ([31] resend request, [27:20] peer echo sequence, [19:0] acknowledge position); formerly TransmitByteCount_Link3
	DTC_Register_EVBRefusedFirst1       = 0x9250,  // 2026-11-10 EVB_REFUSED_FIRST_1: first refusal, word 1 ([31] valid, [30] kind 1 = rewind / 0 = acknowledge, [28:24] channel, [19:0] ring read index); formerly TransmitByteCount_Link4
	DTC_Register_EVBRefusedFirst2       = 0x9254,  // 2026-11-10 EVB_REFUSED_FIRST_2: first refusal, word 2 ([31:24] acknowledges refused, [19:0] ring acknowledged index); formerly TransmitByteCount_Link5
	DTC_Register_EVBRefusedLast0        = 0x9258,  // 2026-11-10 EVB_REFUSED_LAST_0: latest refusal, word 0, same layout as DTC_Register_EVBRefusedFirst0; formerly TransmitByteCount_CFOLink
	DTC_Register_EVBTxHistoryStatus     = 0x925C,  // hw agent 2026-10-13: [31] frozen, [30:26] first resend dest, [25:18] peer last ack seq, [9:0] entries written
	DTC_Register_EVBSlotHealth          = 0x9260,  // hw agent 2026-10-26: [31] sticky TX-bookkeeping-empty vs slot-count>64 words for >1 us, [30:16] episodes, [15:0] staging-slot clears; SoftReset clear; two clock domains, a read can tear
	DTC_Register_EVBRxBadEnd            = 0x9264,  // hw agent 2026-10-30: receiver bad-end verdict (sticky / count / frames dropped); SoftReset clear; layout depends on the bitfile, see EVBRxBadEnd
	DTC_Register_EVBTxRewindDiag        = 0x9268,  // hw agent 2026-11-05 layout: [31:16] drift at last TX position mismatch (bit 15 = last-word check; [14:0] two's complement words, + skipped / - repeated), [15:8] mismatch count, [7:0] ring refusals; SoftReset clear
	DTC_Register_EVBPatternWatch        = 0x926C,  // hw agent 2026-11-05: non-consecutive emulator payload words [31:24] at DDR write, [23:16] at ring read, [15:8] on the wire (saturating), [7:3] dest index of last wire hit, [2] write / [1] read / [0] wire sticky; SoftReset clear
	DTC_Register_EVBRxPosGap            = 0x9270,  // hw agent 2026-11-05: [31:16] data frames refused because ahead of the next needed position (resend asked), [15:0] idle frames ahead that asked for a resend; SoftReset clear
	DTC_Register_EVBRxRepeatRefusal     = 0x9274,  // hw agent 2026-11-06 (0xd61105a3): [31:16] data frames refused as repeats (position behind what is stored), [15:8] sequence gaps in order by position, [7:0] sender restarts; SoftReset clear
	// Reserved - formerly... DTC_Register_TransmitPacketCount_Link2 = 0x9268,
	// Reserved - formerly... DTC_Register_TransmitPacketCount_Link3 = 0x926C,
	// Reserved - formerly... DTC_Register_TransmitPacketCount_Link4 = 0x9270,
	// Reserved - formerly... DTC_Register_TransmitPacketCount_Link5 = 0x9274,
	DTC_Register_EVBRefusedLast1        = 0x9278,  // 2026-11-10 EVB_REFUSED_LAST_1: latest refusal, word 1, same layout as DTC_Register_EVBRefusedFirst1; formerly TransmitPacketCount_CFOLink
	DTC_Register_EVBLatestRewindRefusal = 0x927C,  // hw agent 2026-11-19: [31:24] rewinds refused by this sender's DDR ring since SoftReset (must be 0, stops at 0xff), [19:0] ring acknowledged index at the latest refusal
	// 0x9280 Reserved
	// 0x9290 Reserved
	// 0x92A0 Reserved
	DTC_Register_TXPRBSControl               = 0x92B0,
	DTC_Register_RXPRBSControl               = 0x92B4,
	DTC_Register_EVBMarkerDelay              = 0x92B8,  // [8:0] clock marker delay in 5 ns steps, 0 to 300 (larger is stored as 300); moved here from 0x915C [7:0] (hw agent 2026-11-24)
	DTC_Register_EVBMissingClockMarkerCount  = 0x92BC,  // [31:0] read-only: clock markers this DTC found missing since SoftReset (hw agent 2026-11-23, bitfile 0xd6112399)
	DTC_Register_EventModeLookupTableControl = 0x92C0,
	DTC_Register_EVBPlanningGap              = 0x92C4,  // [9:0] gap between clock markers that the EVB sender plans its send window with, in 10GbE transmit clocks (6.206 ns), reset 254; kept through SoftReset, takes effect at the next SoftReset (hw agent 2026-11-24)
	// 0x92C8-0x92EC Reserved
	DTC_Register_DD3TestRegister = 0x92F0,
	// 0x92F4 Reserved
	// 0x92F8 Reserved
	// 0x92FC Reserved
	DTC_Register_SERDESTXRXInvertEnable = 0x9300,
	// 0x9304 Reserved
	DTC_Register_JitterAttenuatorCSR = 0x9308,
	// 0x930C Reserved
	// 0x9310 Reserved
	DTC_Register_SFP_IICBusControl            = 0x9314,
	DTC_Register_SFP_IICBusLow                = 0x9318,
	DTC_Register_SFP_IICBusHigh               = 0x931C,
	DTC_Register_RetransmitRequestCount_Link0 = 0x9320,
	DTC_Register_RetransmitRequestCount_Link1 = 0x9324,
	DTC_Register_RetransmitRequestCount_Link2 = 0x9328,
	DTC_Register_RetransmitRequestCount_Link3 = 0x932C,
	DTC_Register_RetransmitRequestCount_Link4 = 0x9330,
	DTC_Register_RetransmitRequestCount_Link5 = 0x9334,
	// 0x9338 Reserved
	// 0x933C Reserved
	DTC_Register_MissedCFOPacketCount_Link0 = 0x9340,
	DTC_Register_MissedCFOPacketCount_Link1 = 0x9344,
	DTC_Register_MissedCFOPacketCount_Link2 = 0x9348,
	DTC_Register_MissedCFOPacketCount_Link3 = 0x934C,
	DTC_Register_MissedCFOPacketCount_Link4 = 0x9350,
	DTC_Register_MissedCFOPacketCount_Link5 = 0x9354,
	// 0x9358 Reserved
	// 0x935C Reserved
	DTC_Register_LocalFragmentDropCount        = 0x9360,
	DTC_Register_EVBSubEventReceiveTimerPreset = 0x9364,
	DTC_Register_EVBSERDESPRBSControlStatus    = 0x9368,
	// 0x936C Reserved
	DTC_Register_EventBuilderErrorFlags = 0x9370,
	DTC_Register_InputBufferErrorFlags  = 0x9374,
	DTC_Register_OutputBufferErrorFlags = 0x9378,
	DTC_Register_Link0ErrorFlags        = 0x9380,
	DTC_Register_Link1ErrorFlags        = 0x9384,
	DTC_Register_Link2ErrorFlags        = 0x9388,
	DTC_Register_Link3ErrorFlags        = 0x938C,
	DTC_Register_Link4ErrorFlags        = 0x9390,
	DTC_Register_Link5ErrorFlags        = 0x9394,
	DTC_Register_CFOLinkErrorFlags      = 0x9398,
	DTC_Register_LinkMuxErrorFlags      = 0x939C,
	DTC_Register_SFPControlStatus       = 0x93A4,
	// 0x93A8 Reserved
	// 0x93AC Reserved
	DTC_Register_RXCDRUnlockCount_Link0          = 0x93B0,
	DTC_Register_RXCDRUnlockCount_Link1          = 0x93B4,
	DTC_Register_RXCDRUnlockCount_Link2          = 0x93B8,
	DTC_Register_RXCDRUnlockCount_Link3          = 0x93BC,
	DTC_Register_RXCDRUnlockCount_Link4          = 0x93C0,
	DTC_Register_RXCDRUnlockCount_Link5          = 0x93C4,
	DTC_Register_RXCDRUnlockCount_CFOLink        = 0x93C8,
	DTC_Register_JitterAttenuatorLossOfLockCount = 0x93CC,
	DTC_Register_CFOLinkEventStartErrorCount     = 0x93D0,
	DTC_Register_CFOLink40MHzErrorCount          = 0x93D4,
	DTC_Register_InputBufferDropCount            = 0x93D8,
	DTC_Register_OutputBufferDropCount           = 0x93DC,
	DTC_Register_RTFHistIdelay                   = 0x93E0,
	// 0x93E4 - 0x93F4 Reserved
	DTC_Register_DataRequest_Low       = 0x93F8,
	DTC_Register_DataRequest_High      = 0x93FC,
	DTC_Register_FPGAProgramData       = 0x9400,
	DTC_Register_FPGAPROMProgramStatus = 0x9404,
	DTC_Register_FPGACoreAccess        = 0x9408,
	// 0x940C Reserved
	DTC_Register_SlowOpticalLinksDiag  = 0x9410,
	DTC_Register_DiagSERDESErrorEnable = 0x9414,
	DTC_Register_DiagSERDESPacket0     = 0x9418,
	DTC_Register_DiagSERDESPacket1     = 0x941C,
	DTC_Register_DiagSERDESPacket2     = 0x9420,
	DTC_Register_DiagSERDESPacket3     = 0x9424,
	DTC_Register_DiagSERDESPacket4     = 0x9428,
	DTC_Register_DiagSERDESPacket5     = 0x942C,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferEmptyFlags0 = 0x9430,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferEmptyFlags1 = 0x9434,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferEmptyFlags2 = 0x9438,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferEmptyFlags3 = 0x943C,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferHalfFullFlags0 = 0x9440,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferHalfFullFlags1 = 0x9444,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferHalfFullFlags2 = 0x9448,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferHalfFullFlags3 = 0x944C,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferFullFlags0 = 0x9450,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferFullFlags1 = 0x9454,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferFullFlags2 = 0x9458,
	// Reserved - formerly... DTC_Register_DDR3LinkBufferFullFlags3 = 0x945C,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferEmptyFlags0 = 0x9460,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferEmptyFlags1 = 0x9464,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferEmptyFlags2 = 0x9468,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferEmptyFlags3 = 0x946C,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferHalfFullFlags0 = 0x9470,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferHalfFullFlags1 = 0x9474,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferHalfFullFlags2 = 0x9478,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferHalfFullFlags3 = 0x947C,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferFullFlags0 = 0x9480,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferFullFlags1 = 0x9484,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferFullFlags2 = 0x9488,
	// Reserved - formerly... DTC_Register_DDR3EVBBufferFullFlags3 = 0x948C,
	DTC_Register_DataPendingDiagTimer_Link0 = 0x9490,
	DTC_Register_DataPendingDiagTimer_Link1 = 0x9494,
	DTC_Register_DataPendingDiagTimer_Link2 = 0x9498,
	DTC_Register_DataPendingDiagTimer_Link3 = 0x949C,
	DTC_Register_DataPendingDiagTimer_Link4 = 0x94A0,
	DTC_Register_DataPendingDiagTimer_Link5 = 0x94A4,
	// 0x94A8 Reserved
	// 0x94AC Reserved
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceTimeoutError_Link0 = 0x94B0,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceTimeoutError_Link1 = 0x94B4,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceTimeoutError_Link2 = 0x94B8,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceTimeoutError_Link3 = 0x94BC,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceTimeoutError_Link4 = 0x94C0,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceTimeoutError_Link5 = 0x94C4,
	// 0x94C8 Reserved
	// 0x94CC Reserved
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceExtraWordError_Link0 = 0x94D0,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceExtraWordError_Link1 = 0x94D4,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceExtraWordError_Link2 = 0x94D8,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceExtraWordError_Link3 = 0x94DC,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceExtraWordError_Link4 = 0x94E0,
	// Reserved - formerly... DTC_Register_ROCEmulator_InduceExtraWordError_Link5 = 0x94E4,
	// 0x94E8 - 0x94FC Reserved
	DTC_Register_SERDES_CharacterNotInTableErrorCount_Link0   = 0x9500,
	DTC_Register_SERDES_CharacterNotInTableErrorCount_Link1   = 0x9504,
	DTC_Register_SERDES_CharacterNotInTableErrorCount_Link2   = 0x9508,
	DTC_Register_SERDES_CharacterNotInTableErrorCount_Link3   = 0x950C,
	DTC_Register_SERDES_CharacterNotInTableErrorCount_Link4   = 0x9510,
	DTC_Register_SERDES_CharacterNotInTableErrorCount_Link5   = 0x9514,
	DTC_Register_SERDES_CharacterNotInTableErrorCount_CFOLink = 0x9518,
	// 0x951C Reserved
	DTC_Register_SERDES_RXDisparityErrorCount_Link0   = 0x9520,
	DTC_Register_SERDES_RXDisparityErrorCount_Link1   = 0x9524,
	DTC_Register_SERDES_RXDisparityErrorCount_Link2   = 0x9528,
	DTC_Register_SERDES_RXDisparityErrorCount_Link3   = 0x952C,
	DTC_Register_SERDES_RXDisparityErrorCount_Link4   = 0x9530,
	DTC_Register_SERDES_RXDisparityErrorCount_Link5   = 0x9534,
	DTC_Register_SERDES_RXDisparityErrorCount_CFOLink = 0x9538,
	// 0x953C Reserved
	DTC_Register_SERDES_RXPRBSErrorCount_Link0   = 0x9540,
	DTC_Register_SERDES_RXPRBSErrorCount_Link1   = 0x9544,
	DTC_Register_SERDES_RXPRBSErrorCount_Link2   = 0x9548,
	DTC_Register_SERDES_RXPRBSErrorCount_Link3   = 0x954C,
	DTC_Register_SERDES_RXPRBSErrorCount_Link4   = 0x9550,
	DTC_Register_SERDES_RXPRBSErrorCount_Link5   = 0x9554,
	DTC_Register_SERDES_RXPRBSErrorCount_CFOLink = 0x9558,
	// 0x955C Reserved
	DTC_Register_SERDES_RXCRCErrorCount_Link0   = 0x9560,
	DTC_Register_SERDES_RXCRCErrorCount_Link1   = 0x9564,
	DTC_Register_SERDES_RXCRCErrorCount_Link2   = 0x9568,
	DTC_Register_SERDES_RXCRCErrorCount_Link3   = 0x956C,
	DTC_Register_SERDES_RXCRCErrorCount_Link4   = 0x9570,
	DTC_Register_SERDES_RXCRCErrorCount_Link5   = 0x9574,
	DTC_Register_SERDES_RXCRCErrorCount_CFOLink = 0x9578,
	DTC_Register_SERDES_RXCRCErrorControl       = 0x957C,
	// 0x9580 - 0x958C Reserved
	DTC_Register_EBVSERDES_RXPacketErrorCount = 0x9590,
	// 0x9594 - 0x959C Reserved
	DTC_Register_JitterAttenuator_SERDES_RXRecoveredClockLOSCount = 0x95A0,
	DTC_Register_JitterAttenuator_SERDES_RXExternalClockLOSCount  = 0x95A4,
	// 0x9598 - 0x960C Reserved
	DTC_Register_ROCEmulator_InterpacketDelay_Link0 = 0x9610,
	// Reserved - formerly... DTC_Register_ROCEmulator_InterpacketDelay_Link1 = 0x9614,
	// Reserved - formerly... DTC_Register_ROCEmulator_InterpacketDelay_Link2 = 0x9618,
	// Reserved - formerly... DTC_Register_ROCEmulator_InterpacketDelay_Link3 = 0x961C,
	// Reserved - formerly... DTC_Register_ROCEmulator_InterpacketDelay_Link4 = 0x9620,
	// Reserved - formerly... DTC_Register_ROCEmulator_InterpacketDelay_Link5 = 0x9624,
	// 0x9628 Reserved
	// 0x962C Reserved
	DTC_Register_TXDataRequestPacketCount_Link0 = 0x9630,
	DTC_Register_TXDataRequestPacketCount_Link1 = 0x9634,
	DTC_Register_TXDataRequestPacketCount_Link2 = 0x9638,
	DTC_Register_TXDataRequestPacketCount_Link3 = 0x963C,
	DTC_Register_TXDataRequestPacketCount_Link4 = 0x9640,
	DTC_Register_TXDataRequestPacketCount_Link5 = 0x9644,
	DTC_Register_CFOTXClockMarkerCount_Link6    = 0x9648,
	// 0x9648 Reserved
	// 0x964C Reserved
	DTC_Register_TXHeartbeatPacketCount_Link0    = 0x9650,
	DTC_Register_TXHeartbeatPacketCount_Link1    = 0x9654,
	DTC_Register_TXHeartbeatPacketCount_Link2    = 0x9658,
	DTC_Register_TXHeartbeatPacketCount_Link3    = 0x965C,
	DTC_Register_TXHeartbeatPacketCount_Link4    = 0x9660,
	DTC_Register_TXHeartbeatPacketCount_Link5    = 0x9664,
	DTC_Register_CFOTXHeartbeatPacketCount_Link5 = 0x9668,
	DTC_Register_CFOHeartbeatForwardedCount      = 0x966C,  // CFO_HB_FORWARDED_COUNT: CFO heartbeats forwarded to ROCs
	DTC_Register_RXDataHeaderPacketCount_Link0   = 0x9670,
	DTC_Register_RXDataHeaderPacketCount_Link1   = 0x9674,
	DTC_Register_RXDataHeaderPacketCount_Link2   = 0x9678,
	DTC_Register_RXDataHeaderPacketCount_Link3   = 0x967C,
	DTC_Register_RXDataHeaderPacketCount_Link4   = 0x9680,
	DTC_Register_RXDataHeaderPacketCount_Link5   = 0x9684,
	DTC_Register_CFOCDCDiag                      = 0x9688,
	// 0x968C Reserved
	DTC_Register_RXDataPacketCount_Link0          = 0x9690,
	DTC_Register_RXDataPacketCount_Link1          = 0x9694,
	DTC_Register_RXDataPacketCount_Link2          = 0x9698,
	DTC_Register_RXDataPacketCount_Link3          = 0x969C,
	DTC_Register_RXDataPacketCount_Link4          = 0x96A0,
	DTC_Register_RXDataPacketCount_Link5          = 0x96A4,
	DTC_Register_CFOHeartbeatCRCFailCount         = 0x96A8,  // CFO_HB_CRCFAIL_COUNT: CFO heartbeats dropped on CRC mismatch
	DTC_Register_CFOHeartbeatParseIncompleteCount = 0x96AC,  // CFO_HB_PARSEINCOMPLETE_COUNT: CFO heartbeats whose parse never completed
	DTC_Register_EVBDiagnosticRXPacket_Low        = 0x96B0,
	DTC_Register_EVBDiagnosticRXPacket_High       = 0x96B4,
	DTC_Register_EventModeLookupTableStart        = 0xA000,
	DTC_Register_EventModeLookupTableEnd          = 0xA3FC,

	DTC_Register_RXDataDiagnosticFIFO_Link0 = 0x96D0,
	DTC_Register_RXDataDiagnosticFIFO_Link1 = 0x96D4,
	DTC_Register_RXDataDiagnosticFIFO_Link2 = 0x96D8,
	DTC_Register_RXDataDiagnosticFIFO_Link3 = 0x96DC,
	DTC_Register_RXDataDiagnosticFIFO_Link4 = 0x96E0,
	DTC_Register_RXDataDiagnosticFIFO_Link5 = 0x96E4,

	DTC_Register_TXDataDiagnosticFIFO_Link0 = 0x96E8,
	DTC_Register_TXDataDiagnosticFIFO_Link1 = 0x96EC,
	DTC_Register_TXDataDiagnosticFIFO_Link2 = 0x96F0,
	DTC_Register_TXDataDiagnosticFIFO_Link3 = 0x96F4,
	DTC_Register_TXDataDiagnosticFIFO_Link4 = 0x96F8,
	DTC_Register_TXDataDiagnosticFIFO_Link5 = 0x96FC,

	DTC_Register_RXDataDiagnosticFIFO_LinkCFO = 0x9700,
	DTC_Register_TXDataDiagnosticFIFO_LinkCFO = 0x9708,

	DTC_Register_TXEventWindowMarkerCount_Link0    = 0xA400,
	DTC_Register_TXEventWindowMarkerCount_Link1    = 0xA404,
	DTC_Register_TXEventWindowMarkerCount_Link2    = 0xA408,
	DTC_Register_TXEventWindowMarkerCount_Link3    = 0xA40C,
	DTC_Register_TXEventWindowMarkerCount_Link4    = 0xA410,
	DTC_Register_TXEventWindowMarkerCount_Link5    = 0xA414,
	DTC_Register_CFOTXEventWindowMarkerCount_Link6 = 0xA418,

	DTC_Register_ReceiveDHTimeoutCount_Link0 = 0xA420,
	DTC_Register_ReceiveDHTimeoutCount_Link1 = 0xA424,
	DTC_Register_ReceiveDHTimeoutCount_Link2 = 0xA428,
	DTC_Register_ReceiveDHTimeoutCount_Link3 = 0xA42C,
	DTC_Register_ReceiveDHTimeoutCount_Link4 = 0xA430,
	DTC_Register_ReceiveDHTimeoutCount_Link5 = 0xA434,

	DTC_Register_TXNullHeartbeatCount_Link0 = 0xA440,
	DTC_Register_TXNullHeartbeatCount_Link1 = 0xA444,
	DTC_Register_TXNullHeartbeatCount_Link2 = 0xA448,
	DTC_Register_TXNullHeartbeatCount_Link3 = 0xA44C,
	DTC_Register_TXNullHeartbeatCount_Link4 = 0xA450,
	DTC_Register_TXNullHeartbeatCount_Link5 = 0xA454,

	DTC_Register_TXBlockedHeartbeatCount_Link0 = 0xA460,
	DTC_Register_TXBlockedHeartbeatCount_Link1 = 0xA464,
	DTC_Register_TXBlockedHeartbeatCount_Link2 = 0xA468,
	DTC_Register_TXBlockedHeartbeatCount_Link3 = 0xA46C,
	DTC_Register_TXBlockedHeartbeatCount_Link4 = 0xA470,
	DTC_Register_TXBlockedHeartbeatCount_Link5 = 0xA474,

	DTC_Register_TXNonnullHeartbeatCount_Link0 = 0xA480,
	DTC_Register_TXNonnullHeartbeatCount_Link1 = 0xA484,
	DTC_Register_TXNonnullHeartbeatCount_Link2 = 0xA488,
	DTC_Register_TXNonnullHeartbeatCount_Link3 = 0xA48C,
	DTC_Register_TXNonnullHeartbeatCount_Link4 = 0xA490,
	DTC_Register_TXNonnullHeartbeatCount_Link5 = 0xA494,

	// 2026-11-04: Data Headers dropped for a wrong Event Window Tag (RECEIVE_DROPPED_DH_COUNTn), 16-bit, SoftReset clear
	DTC_Register_ReceiveDroppedDHCount_Link0 = 0xA4A0,
	DTC_Register_ReceiveDroppedDHCount_Link1 = 0xA4A4,
	DTC_Register_ReceiveDroppedDHCount_Link2 = 0xA4A8,
	DTC_Register_ReceiveDroppedDHCount_Link3 = 0xA4AC,
	DTC_Register_ReceiveDroppedDHCount_Link4 = 0xA4B0,
	DTC_Register_ReceiveDroppedDHCount_Link5 = 0xA4B4,
	// 2026-11-04: Data Payload packets dropped, wrong-tag header or no accepted header (RECEIVE_DROPPED_DP_COUNTn)
	DTC_Register_ReceiveDroppedDPCount_Link0 = 0xA4C0,
	DTC_Register_ReceiveDroppedDPCount_Link1 = 0xA4C4,
	DTC_Register_ReceiveDroppedDPCount_Link2 = 0xA4C8,
	DTC_Register_ReceiveDroppedDPCount_Link3 = 0xA4CC,
	DTC_Register_ReceiveDroppedDPCount_Link4 = 0xA4D0,
	DTC_Register_ReceiveDroppedDPCount_Link5 = 0xA4D4,

	DTC_Register_Invalid,
	// };
};  // end DTC_Register enum

/// <summary>
/// The DTC_Registers class represents the DTC Register space, and all the methods necessary to read and write those
/// registers. Each register has, at the very least, a read method, a write method, and a RegisterFormatter method
/// which formats the register value in a human-readable way.
/// </summary>
class DTC_Registers : public CFOandDTC_Registers
{
  public:
	explicit DTC_Registers(DTC_SimMode mode, int dtc, std::string simFileName, unsigned linkMask = 0x1, std::string expectedDesignVersion = "", bool skipInit = false, const std::string& uid = "");

	virtual ~DTC_Registers();

	//
	// DTC Sim Mode Virtual Register
	//
	/// <summary>
	/// Get the current DTC_SimMode of this DTC_Registers object
	/// </summary>
	/// <returns></returns>
	DTC_SimMode GetSimMode() const { return simMode_; }

	DTC_SimMode SetSimMode(std::string expectedDesignVersion, DTC_SimMode mode, int dtc, std::string simMemoryFile, unsigned linkMask, bool skipInit = false, const std::string& uid = "");

	//
	// Register IO Functions
	//

	// Design Status Register
	bool              ReadDDRInterfaceReset(std::optional<uint32_t> val = std::nullopt);
	void              SetDDRInterfaceReset(bool reset);
	void              ResetDDRInterface();
	bool              ReadDDRAutoCalibrationDone(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDesignStatus();

	// DTC Control Register
	void EnableCFOEmulation();                                                 // B30
	void DisableCFOEmulation();                                                // B30
	bool ReadCFOEmulationEnabled(std::optional<uint32_t> val = std::nullopt);  // B30
	// Bit 29 Reserved
	void         EnableCFOLoopback();                                                   // B28
	void         DisableCFOLoopback();                                                  // B28
	bool         ReadCFOLoopback(std::optional<uint32_t> val = std::nullopt);           // B28
	void         ResetDDRWriteAddress();                                                // B27
	bool         ReadResetDDRWriteAddress(std::optional<uint32_t> val = std::nullopt);  // B27
	void         ResetDDRReadAddress();                                                 // B26
	bool         ReadResetDDRReadAddress(std::optional<uint32_t> val = std::nullopt);   // B26
	void         ResetDDR();                                                            // B25
	bool         ReadResetDDR(std::optional<uint32_t> val = std::nullopt);              // B25
	void         EnableCFOEmulatorDRP();                                                // B24
	void         DisableCFOEmulatorDRP();                                               // B24
	bool         ReadCFOEmulatorDRP(std::optional<uint32_t> val = std::nullopt);        // B24
	void         EnableAutogenDRP();                                                    // B23
	void         DisableAutogenDRP();                                                   // B23
	bool         ReadAutogenDRP(std::optional<uint32_t> val = std::nullopt);            // B23
	void         EnableSoftwareDRP();                                                   // alias to  DisableAutogenDRP()
	void         DisableSoftwareDRP();                                                  // B23
	bool         ReadSoftwareDRP(std::optional<uint32_t> val = std::nullopt);           // alias to  EnableAutogenDRP()
	void         EnableKillTimeoutROCs();                                               // B22
	void         DisableKillTimeoutROCs();                                              // B22
	bool         ReadKillTimeoutROCs(std::optional<uint32_t> val = std::nullopt);       // B22
	virtual void ResetPCIe() override;                                                  // B21
	bool         ReadResetPCIe(std::optional<uint32_t> val = std::nullopt);             // B21
	// Bit 20 Reserved
	void         EnableDownLED0();                                               // B19
	void         DisableDownLED0();                                              // B19
	bool         ReadDownLED0State(std::optional<uint32_t> val = std::nullopt);  // B19
	void         EnableUpLED1();                                                 // B18
	void         DisableUpLED1();                                                // B18
	bool         ReadUpLED1State(std::optional<uint32_t> val = std::nullopt);    // B18
	void         EnableUpLED0();                                                 // B17
	void         DisableUpLED0();                                                // B17
	bool         ReadUpLED0State(std::optional<uint32_t> val = std::nullopt);    // B17
	void         EnableLED6();                                                   // B16
	void         DisableLED6();                                                  // B16
	bool         ReadLED6State(std::optional<uint32_t> val = std::nullopt);      // B16
	void         EnableLEDs();
	void         DisableLEDs();
	virtual void FlashLEDs() override;

	void SetCFOEmulationMode();                                             // B15
	void ClearCFOEmulationMode();                                           // B15
	bool ReadCFOEmulationMode(std::optional<uint32_t> val = std::nullopt);  // B15
	// Bit 14 Reserved
	void SetDataFilterEnable();                                                           // B13
	void ClearDataFilterEnable();                                                         // B13
	bool ReadDataFilterEnable(std::optional<uint32_t> val = std::nullopt);                // B13
	void SetDRPPrefetchEnable();                                                          // B12
	void ClearDRPPrefetchEnable();                                                        // B12
	bool ReadDRPPrefetchEnable(std::optional<uint32_t> val = std::nullopt);               // B12
	void ROCInterfaceSoftReset();                                                         // B11
	bool ReadROCInterfaceSoftReset(std::optional<uint32_t> val = std::nullopt);           // B11
	void EnableDropDataToEmulateEventBuilding();                                          // B10
	void DisableDropDataToEmulateEventBuilding();                                         // B10
	bool ReadDropDataToEmulateEventBuilding(std::optional<uint32_t> val = std::nullopt);  // B10
	// void SetPunchEnable();                                                                // B9 implemented for CFO and DTC
	// void ClearPunchEnable();                                                              // B9 implemented for CFO and DTC
	// bool ReadPunchEnable(std::optional<uint32_t> val = std::nullopt);                     // B9 implemented for CFO and DTC
	// void ResetSERDES();                       // B8 implemented for CFO and DTC
	// bool ReadResetSERDES(std::optional<uint32_t> val = std::nullopt);                   // B8 implemented for CFO and DTC
	void SetExternalCFOSampleEdgeMode(int forceCFOedge);                       // B6:5
	int  ReadExternalCFOSampleEdgeMode(std::optional<uint32_t> val);           // B6:5
	int  ToggleExternalCFOSampleEdge();                                        // B5 only
	void SetRTFPunchedClockEdge(bool posedge);                                 // B7
	bool ReadRTFPunchedClockEdge(std::optional<uint32_t> val = std::nullopt);  // B7
	int  ToggleRTFPunchedClockEdge();                                          // B7
	void SetExternalFanoutClockInput();                                        // B4
	void SetInternalFanoutClockInput();                                        // B4
	bool ReadFanoutClockInput(std::optional<uint32_t> val = std::nullopt);     // B4
	// void RunCFOEmulatorLoopbackTest();   // B3 implemented for CFO and DTC
	void EnableDCSReception();                                          // B2
	void DisableDCSReception();                                         // B2
	bool ReadDCSReception(std::optional<uint32_t> val = std::nullopt);  // B2
	// Bit 1 Reserved
	// Bit 0 Reserved
	RegisterFormatter FormatDTCControl();

	void SetCFOSamplePermanentOffset(int permanentOffset);
	int  ReadCFOSamplePermanentOffset(std::optional<uint32_t> val = std::nullopt);

	// DMA Transfer Length Register
	void              SetTriggerDMATransferLength(uint16_t length);
	uint16_t          ReadTriggerDMATransferLength(std::optional<uint32_t> val = std::nullopt);
	void              SetMinDMATransferLength(uint16_t length);
	uint16_t          ReadMinDMATransferLength(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDMATransferLength();

	// SERDES Loopback Enable Register
	void                   SetSERDESLoopbackMode(DTC_Link_ID const& link, const DTC_SERDESLoopbackMode& mode);
	DTC_SERDESLoopbackMode ReadSERDESLoopback(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter      FormatSERDESLoopbackEnable();

	// Clock Status Register
	bool              ReadSERDESOscillatorIICError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadDDROscillatorIICError(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatClockOscillatorStatus();

	// ROC Emulation Enable Register
	void              EnableROCEmulator(DTC_Link_ID const& link, DTC_ROC_Emulation_Type const& type = DTC_ROC_Emulation_Type::ROC_Internal_Emulation);
	void              DisableROCEmulator(DTC_Link_ID const& link, DTC_ROC_Emulation_Type const& type = DTC_ROC_Emulation_Type::ROC_Internal_Emulation);
	bool              ReadROCEmulator(DTC_Link_ID const& link, DTC_ROC_Emulation_Type const& type = DTC_ROC_Emulation_Type::ROC_Internal_Emulation, std::optional<uint32_t> val = std::nullopt);
	void              SetROCEmulatorMask(uint32_t rocEnableMask);
	uint32_t          ReadROCEmulatorMask(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatROCEmulationEnable();

	// Link Enable Register
	void               EnableReceiveCFOLink();
	void               DisableReceiveCFOLink();
	void               EnableTransmitCFOLink();
	void               DisableTransmitCFOLink();
	void               EnableLink(DTC_Link_ID const& link, const DTC_LinkEnableMode& mode = DTC_LinkEnableMode());
	void               DisableLink(DTC_Link_ID const& link, const DTC_LinkEnableMode& mode = DTC_LinkEnableMode());
	DTC_LinkEnableMode ReadLinkEnabled(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	uint32_t           ReadLinkEnabledData();
	bool               ReadBlockNullHeartbeatsToROC(std::optional<uint32_t> val = std::nullopt);
	void               SetBlockNullHeartbeatsToROC(bool enable);
	bool               ReadResequenceNonNullEvents(std::optional<uint32_t> val = std::nullopt);
	void               SetResequenceNonNullEvents(bool enable);
	bool               ReadAutoGenDRPPerLink(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void               SetAutoGenDRPPerLink(DTC_Link_ID const& link, bool enable);
	bool               ReadDCSOnlyLink(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void               SetDCSOnlyLink(DTC_Link_ID const& link, bool enable);
	RegisterFormatter  FormatLinkEnable();

	// SERDES Reset Register
	void              ResetSERDESTX(DTC_Link_ID const& link, int interval = 100000);
	bool              ReadResetSERDESTX(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ResetSERDESRX(DTC_Link_ID const& link, int interval = 100000);
	bool              ReadResetSERDESRX(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ResetSERDESPLL(const DTC_PLL_ID& pll, int interval = 100000);
	bool              ReadResetSERDESPLL(const DTC_PLL_ID& pll, std::optional<uint32_t> val = std::nullopt);
	void              ResetSERDES(DTC_Link_ID const& link, int interval = 100000);
	bool              ReadResetSERDES(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESReset();

	// Link Diagnostic FIFOs
	DTCLib::RegisterFormatter FormatRXDiagFifo(DTC_Link_ID const& link);
	DTCLib::RegisterFormatter FormatTXDiagFifo(DTC_Link_ID const& link);

	// SERDES RX Disparity Error Register
	DTC_SERDESRXDisparityError ReadSERDESRXDisparityError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter          FormatSERDESRXDisparityError();

	// SERDES Character Not In Table Error Register
	DTC_CharacterNotInTableError ReadSERDESRXCharacterNotInTableError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter            FormatSERDESRXCharacterNotInTableError();

	// SERDES Unlock Error Register
	bool              ReadSERDESCDRUnlockError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadSERDESPLLUnlockError(const DTC_PLL_ID& pll, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESUnlockError();

	// SERDES PLL Locked Register
	bool              ReadSERDESPLLLocked(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESPLLLocked();

	// SERDES PLL Power Down
	void              EnableSERDESPLL(DTC_Link_ID const& link);
	void              DisableSERDESPLL(DTC_Link_ID const& link);
	bool              ReadSERDESPLLPowerDown(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESPLLPowerDown();

	// SERDES RX Status Register
	DTC_RXStatus      ReadSERDESRXStatus(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESRXStatus();

	// SERDES Reset Done Register
	bool              ReadResetRXFSMSERDESDone(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadResetRXSERDESDone(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadResetTXFSMSERDESDone(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadResetTXSERDESDone(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESResetDone();

	// SERDES CDR Lock Register
	bool              ReadSERDESRXCDRLock(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatRXCDRLockStatus();

	// DMA Timeout Preset Regsiter
	void              SetDMATimeoutPreset(uint32_t preset);
	uint32_t          ReadDMATimeoutPreset(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDMATimeoutPreset();

	// ROC Timeout (Header Packet to All Packets Received) Preset Register
	void              SetROCTimeoutPreset(uint32_t preset);
	uint32_t          ReadROCTimeoutPreset(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatROCReplyTimeout();

	// ROC Timeout Error Register — DEPRECATED: 0x914C no longer implemented in hardware
	void              ClearROCTimeoutError(DTC_Link_ID const& link);
	bool              ReadROCTimeoutError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	uint32_t          ReadROCReplyTimeoutErrorRegister();  // DEPRECATED
	RegisterFormatter FormatROCReplyTimeoutError();

	//----------------- Hardware Event Building configuration -----------------------

	// EVB Network Partition ID / EVB Network Local MAC Index Register
	void              SetEVBInfo(uint8_t dtcid, uint8_t mode, uint8_t partitionId, uint8_t macByte);
	void              SetDTCID(uint8_t dtcid);
	uint8_t           ReadDTCID(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBMode(uint8_t mode);
	uint8_t           ReadEVBMode(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBLocalParitionID(uint8_t id);
	uint8_t           ReadEVBLocalParitionID(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBLocalMACAddress(uint8_t macByte);
	uint8_t           ReadEVBLocalMACAddress(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatEVBLocalParitionIDMACIndex();

	// EVB Cluster Config
	void              SetEVBClusterInfo(uint16_t deadTime, uint8_t baseDTCAddress, uint8_t numOfDTCs);
	void              SetEVBDeadTime(uint16_t deadTime);
	uint16_t          ReadEVBDeadTime(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBStartNode(uint8_t node);
	uint8_t           ReadEVBStartNode(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBNumberOfDestinationNodes(uint8_t number);
	uint8_t           ReadEVBNumberOfDestinationNodes(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatEVBClusterInfo();

	// EVB Packet Control
	void              SetEVBPacketControlInfo(uint16_t idlePacketWordCount, uint8_t interpacketGap, uint8_t loopbackCalibratedOffset);
	uint16_t          ReadEVBIdlePacketWordCount(std::optional<uint32_t> val = std::nullopt);
	uint8_t           ReadEVBInterpacketGap(std::optional<uint32_t> val = std::nullopt);
	uint8_t           ReadEVBLoopbackCalibratedOffset(std::optional<uint32_t> val = std::nullopt);
	uint32_t          SetEVBLoopbackCalibratedOffset(uint8_t loopbackCalibratedOffset);
	uint32_t          ReadEVBPacketControlRaw();
	RegisterFormatter FormatEVBPacketControlInfo();

	// EVB Idle Burst (0x9170)
	void              SetEVBIdleBurst(uint16_t count);
	uint16_t          ReadEVBIdleBurst(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatEVBIdleBurst();

	// EVB Resend Count (0x9174, read-only, SoftReset clear, 16-bit wrap)
	uint16_t          ReadEVBResendsServed(std::optional<uint32_t> val = std::nullopt);
	uint16_t          ReadEVBResendsRequested(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatEVBResendCount();

	// EVB Stats
	uint32_t                                           ReadEVBStats(DTC_EVBStatsType type, uint8_t dtc_mac, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter                                  FormatEVBStats(DTC_EVBStatsType type = DTC_EVBStatsType::DTC_EVBStatsType_All);
	std::vector<int32_t>                               ReadEVBStatsRow(DTC_EVBStatsType type);
	std::mutex                                         evbStatsReadMutex_;  ///< 0x9160 takes an address write and then the reads; keeps two threads from mixing their addresses
	std::chrono::time_point<std::chrono::steady_clock> EVB_startDataTime, EVB_endDataTime;

	//----------------- end Hardware Event Building configuration -----------------------

	// SERDES Oscillator Registers
	bool ReadSERDESOscillatorIICInterfaceReset(std::optional<uint32_t> val = std::nullopt);
	void ResetSERDESOscillatorIICInterface();

	DTC_SerdesClockSpeed ReadSERDESOscillatorClock(std::optional<uint32_t> val = std::nullopt);
	void                 SetSERDESOscillatorClock(DTC_SerdesClockSpeed speed);
	void                 SetTimingOscillatorClock(uint32_t freq);
	RegisterFormatter    FormatSERDESOscillatorControl();

	// FIFO Full Error Flags Registers
	void                   ClearFIFOFullErrorFlags(DTC_Link_ID const& link);
	DTC_FIFOFullErrorFlags ReadFIFOFullErrorFlags(DTC_Link_ID const& link, std::optional<uint32_t> val0 = std::nullopt, std::optional<uint32_t> val1 = std::nullopt, std::optional<uint32_t> val2 = std::nullopt);
	RegisterFormatter      FormatFIFOFullErrorFlag0();
	RegisterFormatter      FormatFIFOFullErrorFlag1();
	RegisterFormatter      FormatFIFOFullErrorFlag2();

	// Receive Packet Error Register
	void              ClearPacketError(DTC_Link_ID const& link);
	bool              ReadPacketError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearPacketCRCError(DTC_Link_ID const& link);
	bool              ReadPacketCRCError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatReceivePacketError();

	// CFO Emulation Timestamp Registers
	void               SetCFOEmulationTimestamp(const DTC_EventWindowTag& ts);
	DTC_EventWindowTag ReadCFOEmulationTimestamp(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter  FormatCFOEmulationTimestampLow();
	RegisterFormatter  FormatCFOEmulationTimestampHigh();

	// CFO Emulation Heartbeat Interval Regsister
	void              SetCFOEmulationEventWindowInterval(uint32_t interval);
	uint32_t          ReadCFOEmulationEventWindowInterval(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEmulationEventWindowInterval();

	// CFO Emulation Number of Heartbeats Register
	void              SetCFOEmulationNumHeartbeats(uint32_t numHeartbeats);
	uint32_t          ReadCFOEmulationNumHeartbeats(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEmulationNumHeartbeats();

	// CFO Emulation Number of Packets Registers
	void              SetROCEmulationNumPackets(DTC_Link_ID const& link, uint16_t numPackets);
	uint16_t          ReadROCEmulationNumPackets(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatROCEmulationNumPacketsLink01();
	RegisterFormatter FormatROCEmulationNumPacketsLink23();
	RegisterFormatter FormatROCEmulationNumPacketsLink45();

	// CFO Emulation Loopback Delay Measure
	uint32_t          ReadCFOEmulationLoopbackDelayMeasure(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEmulationLoopbackDelayMeasure();

	// CFO Emulation Number of Null Heartbeats Register
	void              SetCFOEmulationNumNullHeartbeats(const uint32_t& count);
	uint32_t          ReadCFOEmulationNumNullHeartbeats(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEmulationNumNullHeartbeats();

	// CFO Event Mode Required Mask (required bits in event mode for CFO emulation to send a heartbeat. 1 uses them)
	// The bits that are required. If a mask-bit is 0, it's accepted anyway.
	// If a mask-bit is 1, then the eventMode-bit also needs to be 1 to be accepted.
	void              SetCFOEventModeRequiredMask(const uint32_t& mask);
	uint32_t          ReadCFOEventModeRequiredMask(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEventModeRequiredMask();

	// CFO Emulation Event Mode Bytes Registers
	void              SetCFOEmulationEventMode(const uint64_t& eventMode);
	uint64_t          ReadCFOEmulationEventMode();
	void              SetCFOEmulationModeByte(const uint8_t& byteNum, uint8_t data);
	uint8_t           ReadCFOEmulationModeByte(const uint8_t& byteNum, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEmulationModeBytes03();
	RegisterFormatter FormatCFOEmulationModeBytes45();

	// CFO Emulation Debug Packet Type Register
	// void EnableDebugPacketMode();
	// void DisableDebugPacketMode();
	// bool ReadDebugPacketMode(std::optional<uint32_t> val = std::nullopt);
	// void SetCFOEmulationDebugType(DTC_DebugType type);
	// DTC_DebugType ReadCFOEmulationDebugType(std::optional<uint32_t> val = std::nullopt);
	// RegisterFormatter FormatCFOEmulationDebugPacketType();

	// RX Packet Count Error Flags Register
	bool              ReadRXPacketCountErrorFlags(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearRXPacketCountErrorFlags(DTC_Link_ID const& link);
	void              ClearRXPacketCountErrorFlags();
	RegisterFormatter FormatRXPacketCountErrorFlags();

	// Detector Emulation DMA Count Register
	void              SetDetectorEmulationDMACount(uint32_t count);
	uint32_t          ReadDetectorEmulationDMACount(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDetectorEmulationDMACount();

	// Detector Emulation DMA Delay Count Register
	void              SetDetectorEmulationDMADelayCount(uint32_t count);
	uint32_t          ReadDetectorEmulationDMADelayCount(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDetectorEmulationDMADelayCount();

	// Detector Emulation Control Registers
	void EnableDetectorEmulatorMode();
	void DisableDetectorEmulatorMode();
	bool ReadDetectorEmulatorMode(std::optional<uint32_t> val = std::nullopt);
	void EnableDetectorEmulator();
	void DisableDetectorEmulator();
	bool ReadDetectorEmulatorEnable(std::optional<uint32_t> val = std::nullopt);
	bool ReadDetectorEmulatorEnableClear(std::optional<uint32_t> val = std::nullopt);
	/// <summary>
	/// Return the current value of the "Detector Emulator In Use" virtual register
	/// </summary>
	/// <returns>Whether the DTC Detector Emulator has been set up</returns>
	bool IsDetectorEmulatorInUse() const { return usingDetectorEmulator_; }
	/// <summary>
	/// Set the "Detector Emulator In Use" virtual register to true
	/// </summary>
	void SetDetectorEmulatorInUse()
	{
#ifndef __CLING__
		TLOG(TLVL_WARNING) << "DTC_Registers::SetDetectorEmulatorInUse: Enabling Detector Emulator!";
#endif
		usingDetectorEmulator_ = true;
	}
	void              ClearDetectorEmulatorInUse();
	RegisterFormatter FormatDetectorEmulationControl0();
	RegisterFormatter FormatDetectorEmulationControl1();

	// DDR Event Data Local Start Address Register
	void              SetDDRDataLocalStartAddress(uint32_t address);
	uint32_t          ReadDDRDataLocalStartAddress(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDDRDataLocalStartAddress();

	// DDR Event Data Local End Address Register
	void              SetDDRDataLocalEndAddress(uint32_t address);
	uint32_t          ReadDDRDataLocalEndAddress(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatDDRDataLocalEndAddress();

	// CFO Emulator Data Request Interpacket Delay
	uint32_t          ReadCFOEmulatorInterpacketDelay(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOEmulatorInterpacketDelay();

	// Ethernet Frame Payload Max Size
	uint32_t          ReadEthernetPayloadSize(std::optional<uint32_t> val = std::nullopt);
	void              SetEthernetPayloadSize(uint32_t size);
	RegisterFormatter FormatEthernetPayloadSize();

	// CFO Emulation 40 MHz Clock Marker Interval
	uint32_t          ReadCFOEmulation40MHzMarkerInterval(std::optional<uint32_t> val = std::nullopt);
	void              SetCFOEmulation40MHzMarkerInterval(uint32_t interval);
	RegisterFormatter FormatCFOEmulation40MHzMarkerInterval();

	// CFO Emulation Marker Enables
	// bool ReadCFOEmulationEventStartMarkerEnable(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	// void SetCFOEmulationEventStartMarkerEnable(DTC_Link_ID const& link, bool enable);
	bool              ReadCFO40MHzClockMarkerEnable(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetCFO40MHzClockMarkerEnable(DTC_Link_ID const& link, bool enable);
	RegisterFormatter FormatCFO40MHzClockMarkerEnables();

	// ROC Finish Threshold Register
	uint8_t           ReadROCCommaLimit(std::optional<uint32_t> val = std::nullopt);
	void              SetROCCommaLimit(uint8_t limit);
	RegisterFormatter FormatROCFinishThreshold();

	// SERDES TX PRBS Control
	bool              ReadTXPRBSForceError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetTXPRBSForceError(DTC_Link_ID const& link);
	void              ClearTXPRBSForceError(DTC_Link_ID const& link);
	DTC_PRBSMode      ReadTXPRBSMode(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetTXPRBSMode(DTC_Link_ID const& link, DTC_PRBSMode mode);
	RegisterFormatter FormatSERDESTXPRBSControl();

	// SERDES RX PRBS Control
	bool              ReadRXPRBSError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	DTC_PRBSMode      ReadRXPRBSMode(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetRXPRBSMode(DTC_Link_ID const& link, DTC_PRBSMode mode);
	RegisterFormatter FormatSERDESRXPRBSControl();

	// DTC Mode Lookup
	bool              ReadEventModeTableEnable(std::optional<uint32_t> val = std::nullopt);
	void              SetEventModeTableEnable();
	void              ClearEventModeTableEnable();
	uint8_t           ReadEventModeLookupByteSelect(std::optional<uint32_t> val = std::nullopt);
	void              SetEventModeLookupByteSelect(uint8_t byte);
	RegisterFormatter FormatEventModeLookupTableControl();

	// DDR Memory Test Register
	bool              ReadDDRMemoryTestComplete(std::optional<uint32_t> val = std::nullopt);
	bool              ReadDDRMemoryTestError(std::optional<uint32_t> val = std::nullopt);
	void              ClearDDRMemoryTestError();
	RegisterFormatter FormatDDRMemoryTestRegister();

	// SERDES Serial Inversion Enable Register
	bool              ReadInvertSERDESRXInput(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetInvertSERDESRXInput(DTC_Link_ID const& link, bool invert);
	bool              ReadInvertSERDESTXOutput(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetInvertSERDESTXOutput(DTC_Link_ID const& link, bool invert);
	RegisterFormatter FormatSERDESSerialInversionEnable();

	// Jitter Attenuator CSR Register
	virtual std::bitset<2>    ReadJitterAttenuatorSelect(std::optional<uint32_t> val = std::nullopt) override;
	virtual void              SetJitterAttenuatorSelect(std::bitset<2> data, bool alsoResetJA = false) override;
	virtual bool              ReadJitterAttenuatorReset(std::optional<uint32_t> val = std::nullopt) override;
	virtual bool              ReadJitterAttenuatorLocked(std::optional<uint32_t> val = std::nullopt) override;
	virtual void              ResetJitterAttenuator() override;
	virtual RegisterFormatter FormatJitterAttenuatorCSR() override;

	// void ConfigureJitterAttenuator();

	// SFP IIC Registers
	bool              ReadSFPIICInterfaceReset(std::optional<uint32_t> val = std::nullopt);
	void              ResetSFPIICInterface();
	void              WriteSFPIICInterface(uint8_t device, uint8_t address, uint8_t data);
	uint8_t           ReadSFPIICInterface(uint8_t device, uint8_t address);
	RegisterFormatter FormatSFPIICControl();
	RegisterFormatter FormatSFPIICParameterLow();
	RegisterFormatter FormatSFPIICParameterHigh();

	// Retransmit Request Count Registers
	uint32_t          ReadRetransmitRequestCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearRetransmitRequestCount(DTC_Link_ID const& link);
	RegisterFormatter FormatRetransmitRequestCountLink0();
	RegisterFormatter FormatRetransmitRequestCountLink1();
	RegisterFormatter FormatRetransmitRequestCountLink2();
	RegisterFormatter FormatRetransmitRequestCountLink3();
	RegisterFormatter FormatRetransmitRequestCountLink4();
	RegisterFormatter FormatRetransmitRequestCountLink5();

	// Missed CFO Packet Count Registers
	uint32_t          ReadMissedCFOPacketCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearMissedCFOPacketCount(DTC_Link_ID const& link);
	RegisterFormatter FormatMissedCFOPacketCountLink0();
	RegisterFormatter FormatMissedCFOPacketCountLink1();
	RegisterFormatter FormatMissedCFOPacketCountLink2();
	RegisterFormatter FormatMissedCFOPacketCountLink3();
	RegisterFormatter FormatMissedCFOPacketCountLink4();
	RegisterFormatter FormatMissedCFOPacketCountLink5();

	// Local Fragment Drop Count Register
	uint32_t          ReadLocalFragmentDropCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearLocalFragmentDropCount();
	RegisterFormatter FormatLocalFragmentDropCount();

	// EVB SubEvent Receive Timer Preset
	uint32_t          ReadEVBSubEventReceiveTimer(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBSubEventReceiveTimer(uint32_t timer);
	RegisterFormatter FormatEVBSubEventReceiveTimer();

	// EVB SERDES PRBS Control / Status Register
	bool              ReadEVBSERDESPRBSErrorFlag(std::optional<uint32_t> val = std::nullopt);
	uint8_t           ReadEVBSERDESTXPRBSSEL(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBSERDESTXPRBSSEL(uint8_t byte);
	uint8_t           ReadEVBSERDESRXPRBSSEL(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBSERDESRXPRBSSEL(uint8_t byte);
	bool              ReadEVBSERDESPRBSForceError(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBSERDESPRBSForceError(bool flag);
	void              ToggleEVBSERDESPRBSForceError();
	bool              ReadEVBSERDESPRBSReset(std::optional<uint32_t> val = std::nullopt);
	void              SetEVBSERDESPRBSReset(bool flag);
	void              ToggleEVBSERDESPRBSReset();
	RegisterFormatter FormatEVBSERDESPRBSControl();

	// Event Builder Error Register
	bool              ReadEventBuilder_SubEventReceiverFlagsBufferError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadEventBuilder_EthernetInputFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadEventBuilder_LinkError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadEventBuilder_TXPacketError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadEventBuilder_LocalDataPointerFIFOQueueError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadEventBuilder_TransmitDMAByteCountFIFOFull(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatEventBuilderErrorRegister();

	// SERDES VFIFO Error Register
	bool              ReadSERDESVFIFO_EgressFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSERDESVFIFO_IngressFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSERDESVFIFO_EventByteCountTotalError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSERDESVFIFO_LastWordWrittenTimeoutError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSERDESVFIFO_FragmentCountError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSERDESVFIFO_DDRFullError(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSERDESVFIFOError();

	// PCI VFIFO Error Register
	bool              ReadPCIVFIFO_DDRFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_MemoryMappedWriteCompleteFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_PCIWriteEventFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_LocalDataPointerFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_EgressFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_RXBufferSelectFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_IngressFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadPCIVFIFO_EventByteCountTotalError(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatPCIVFIFOError();

	// ROC Link Error Registers
	bool              ReadROCLink_ROCDataRequestSyncError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadROCLink_RXPacketCountError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadROCLink_RXPacketError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadROCLink_RXPacketCRCError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadROCLink_DataPendingTimeoutError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	bool              ReadROCLink_ReceiveDataPacketCountError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatRocLink0Error();
	RegisterFormatter FormatRocLink1Error();
	RegisterFormatter FormatRocLink2Error();
	RegisterFormatter FormatRocLink3Error();
	RegisterFormatter FormatRocLink4Error();
	RegisterFormatter FormatRocLink5Error();

	// CFO Link Error Register
	uint32_t          ReadCFOLinkErrorRegister();
	int               ReadCFOMeasuredMarkerPosition(std::optional<uint32_t> val = std::nullopt);     // B18:16
	int               ReadCFOImpliedMarkerOffset(std::optional<uint32_t> val = std::nullopt);        // 2 - measured
	bool              ReadCFOEventStartMarkerTxError(std::optional<uint32_t> val = std::nullopt);    // B9
	bool              ReadCFOClockMarkerTxError(std::optional<uint32_t> val = std::nullopt);         // B10
	bool              ReadCFORTF40MHzPhaseShiftError(std::optional<uint32_t> val = std::nullopt);    // B11
	bool              ReadCFOIllegalMarkerTimingError(std::optional<uint32_t> val = std::nullopt);   // B12
	bool              ReadCFORxToTxDataCorruptionError(std::optional<uint32_t> val = std::nullopt);  // B13
	RegisterFormatter FormatCFOLinkError();

	// Link Mux Error Register
	bool              ReadDCSMuxDecodeError(std::optional<uint32_t> val = std::nullopt);
	bool              ReadDataMuxDecodeError(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatLinkMuxError();

	// SFP Control Status Register
	bool              ReadSFPPresent(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSFPLOS(std::optional<uint32_t> val = std::nullopt);
	bool              ReadSFPTXFault(std::optional<uint32_t> val = std::nullopt);
	void              EnableSFPRateSelect();
	void              DisableSFPRateSelect();
	bool              ReadSFPRateSelect(std::optional<uint32_t> val = std::nullopt);
	void              DisableSFPTX();
	void              EnableSFPTX();
	bool              ReadSFPTXDisable(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatSFPControlStatus();

	// RX CDR Unlock Count Registers
	uint32_t          ReadRXCDRUnlockCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearRXCDRUnlockCount(DTC_Link_ID const& link);
	RegisterFormatter FormatRXCDRUnlockCountLink0();
	RegisterFormatter FormatRXCDRUnlockCountLink1();
	RegisterFormatter FormatRXCDRUnlockCountLink2();
	RegisterFormatter FormatRXCDRUnlockCountLink3();
	RegisterFormatter FormatRXCDRUnlockCountLink4();
	RegisterFormatter FormatRXCDRUnlockCountLink5();
	RegisterFormatter FormatRXCDRUnlockCountCFOLink();

	// RX Jitter Attenuator Unlock Count Register
	uint32_t          ReadJitterAttenuatorUnlockCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearJitterAttenuatorUnlockCount();
	RegisterFormatter FormatJitterAttenuatorUnlockCount();

	// RX CFO Link Event Start Character Error Count Register
	uint32_t          ReadRXCFOLinkEventStartCharacterErrorCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearRXCFOLinkEventStartCharacterErrorCount();
	RegisterFormatter FormatRXCFOLinkEventStartCharacterErrorCount();

	// RX CFO Link 40MHz Clock Character Error Count Register
	uint32_t          ReadRXCFOLink40MHzCharacterErrorCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearRXCFOLink40MHzCharacterErrorCount();
	RegisterFormatter FormatRXCFOLink40MHzCharacterErrorCount();

	// Input Buffer Fragment Dump Count
	uint32_t          ReadInputBufferFragmentDumpCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearInputBufferFragmentDumpCount();
	RegisterFormatter FormatInputBufferFragmentDumpCount();

	// Output Buffer Fragment Dump Count
	uint32_t          ReadOutputBufferFragmentDumpCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearOutputBufferFragmentDumpCount();
	RegisterFormatter FormatOutputBufferFragmentDumpCount();

	// RTF Histogram and IDELAY Status Register (Read-Only)
	uint32_t          ReadRTFHistIdelay(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatRTFHistIdelay();

	// Software DataRequests
	void               SetSoftwareDataRequest(const DTC_EventWindowTag& ts);
	DTC_EventWindowTag ReadSoftwareDataRequest(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter  FormatSoftwareDataRequestLow();
	RegisterFormatter  FormatSoftwareDataRequestHigh();

	// FPGA PROM Program Data Register

	// FPGA PROM Program Status Register
	bool              ReadFPGAPROMProgramFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadFPGAPROMReady(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatFPGAPROMProgramStatus();

	// FPGA Core Access Register
	void              ReloadFPGAFirmware();
	bool              ReadFPGACoreAccessFIFOFull(std::optional<uint32_t> val = std::nullopt);
	bool              ReadFPGACoreAccessFIFOEmpty(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatFPGACoreAccess();

	// Slow Optical Links Control/Status Register
	bool              ReadRXOKErrorSlowOpticalLink3(std::optional<uint32_t> val = std::nullopt);
	bool              ReadRXOKErrorSlowOpticalLink2(std::optional<uint32_t> val = std::nullopt);
	bool              ReadRXOKErrorSlowOpticalLink1(std::optional<uint32_t> val = std::nullopt);
	bool              ReadRXOKErrorSlowOpticalLink0(std::optional<uint32_t> val = std::nullopt);
	bool              ReadLatchedSpareSMAInputOKError(std::optional<uint32_t> val = std::nullopt);
	void              ClearLatchedSpareSMAInputOKError();
	bool              ReadLatchedEventMarkerSMAInputOKError(std::optional<uint32_t> val = std::nullopt);
	void              ClearLatchedEventMarkerSMASMAInputOKError();
	bool              ReadLatchedRXOKErrorSlowOpticalLink3(std::optional<uint32_t> val = std::nullopt);
	void              ClearLatchedRXOKErrorSlowOpticalLink3();
	bool              ReadLatchedRXOKErrorSlowOpticalLink2(std::optional<uint32_t> val = std::nullopt);
	void              ClearLatchedRXOKErrorSlowOpticalLink2();
	bool              ReadLatchedRXOKErrorSlowOpticalLink1(std::optional<uint32_t> val = std::nullopt);
	void              ClearLatchedRXOKErrorSlowOpticalLink1();
	bool              ReadLatchedRXOKErrorSlowOpticalLink0(std::optional<uint32_t> val = std::nullopt);
	void              ClearLatchedRXOKErrorSlowOpticalLink0();
	RegisterFormatter FormatSlowOpticalLinkControlStatus();

	// Diagnostic SERDES Induce Error Enable Register
	bool              ReadSERDESInduceErrorEnable(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              EnableSERDESInduceError(DTC_Link_ID const& link);
	void              DisableSERDESInduceError(DTC_Link_ID const& link);
	RegisterFormatter FormatSERDESInduceErrorEnable();

	// Diagnostic SERDES Incude Error Link Registers
	uint32_t          ReadSERDESInduceErrorSequenceNumber(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetSERDESInduceErrorSequenceNumber(DTC_Link_ID const& link, uint32_t sequence);
	RegisterFormatter FormatSERDESInduceErrorSequenceNumberLink0();
	RegisterFormatter FormatSERDESInduceErrorSequenceNumberLink1();
	RegisterFormatter FormatSERDESInduceErrorSequenceNumberLink2();
	RegisterFormatter FormatSERDESInduceErrorSequenceNumberLink3();
	RegisterFormatter FormatSERDESInduceErrorSequenceNumberLink4();
	RegisterFormatter FormatSERDESInduceErrorSequenceNumberLink5();

	// // DDR Memory Flags Registers
	// DTC_DDRFlags ReadDDRFlags(uint8_t buffer_id);
	// std::bitset<128> ReadDDRLinkBufferFullFlags();
	// std::bitset<128> ReadDDRLinkBufferEmptyFlags();
	// std::bitset<128> ReadDDRLinkBufferHalfFullFlags();
	// std::bitset<128> ReadDDREventBuilderBufferFullFlags();
	// std::bitset<128> ReadDDREventBuilderBufferEmptyFlags();
	// std::bitset<128> ReadDDREventBuilderBufferHalfFullFlags();
	// RegisterFormatter FormatDDRLinkBufferEmptyFlags0();
	// RegisterFormatter FormatDDRLinkBufferEmptyFlags1();
	// RegisterFormatter FormatDDRLinkBufferEmptyFlags2();
	// RegisterFormatter FormatDDRLinkBufferEmptyFlags3();
	// RegisterFormatter FormatDDRLinkBufferHalfFullFlags0();
	// RegisterFormatter FormatDDRLinkBufferHalfFullFlags1();
	// RegisterFormatter FormatDDRLinkBufferHalfFullFlags2();
	// RegisterFormatter FormatDDRLinkBufferHalfFullFlags3();
	// RegisterFormatter FormatDDRLinkBufferFullFlags0();
	// RegisterFormatter FormatDDRLinkBufferFullFlags1();
	// RegisterFormatter FormatDDRLinkBufferFullFlags2();
	// RegisterFormatter FormatDDRLinkBufferFullFlags3();
	// RegisterFormatter FormatDDREventBuilderBufferEmptyFlags0();
	// RegisterFormatter FormatDDREventBuilderBufferEmptyFlags1();
	// RegisterFormatter FormatDDREventBuilderBufferEmptyFlags2();
	// RegisterFormatter FormatDDREventBuilderBufferEmptyFlags3();
	// RegisterFormatter FormatDDREventBuilderBufferHalfFullFlags0();
	// RegisterFormatter FormatDDREventBuilderBufferHalfFullFlags1();
	// RegisterFormatter FormatDDREventBuilderBufferHalfFullFlags2();
	// RegisterFormatter FormatDDREventBuilderBufferHalfFullFlags3();
	// RegisterFormatter FormatDDREventBuilderBufferFullFlags0();
	// RegisterFormatter FormatDDREventBuilderBufferFullFlags1();
	// RegisterFormatter FormatDDREventBuilderBufferFullFlags2();
	// RegisterFormatter FormatDDREventBuilderBufferFullFlags3();

	// Data Pending Diagnostic Timer Registers
	uint32_t          ReadDataPendingDiagnosticTimer(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ResetDataPendingDiagnosticTimerFIFO(DTC_Link_ID const& link);
	RegisterFormatter FormatDataPendingDiagnosticTimerLink0();
	RegisterFormatter FormatDataPendingDiagnosticTimerLink1();
	RegisterFormatter FormatDataPendingDiagnosticTimerLink2();
	RegisterFormatter FormatDataPendingDiagnosticTimerLink3();
	RegisterFormatter FormatDataPendingDiagnosticTimerLink4();
	RegisterFormatter FormatDataPendingDiagnosticTimerLink5();

	// SERDES CNIT Error Count
	uint32_t          ReadSERDESCharacterNotInTableErrorCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearSERDESCharacterNotInTableErrorCount(DTC_Link_ID const& link);
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountLink0();
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountLink1();
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountLink2();
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountLink3();
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountLink4();
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountLink5();
	RegisterFormatter FormatSERDESCharacterNotInTableErrorCountCFOLink();

	// SERDES RX Disparity Error Count
	uint32_t          ReadSERDESRXDisparityErrorCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearSERDESRXDisparityErrorCount(DTC_Link_ID const& link);
	RegisterFormatter FormatSERDESRXDisparityErrorCountLink0();
	RegisterFormatter FormatSERDESRXDisparityErrorCountLink1();
	RegisterFormatter FormatSERDESRXDisparityErrorCountLink2();
	RegisterFormatter FormatSERDESRXDisparityErrorCountLink3();
	RegisterFormatter FormatSERDESRXDisparityErrorCountLink4();
	RegisterFormatter FormatSERDESRXDisparityErrorCountLink5();
	RegisterFormatter FormatSERDESRXDisparityErrorCountCFOLink();

	// SERDES RX PRBS Error Count
	uint32_t          ReadSERDESRXPRBSErrorCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearSERDESRXPRBSErrorCount(DTC_Link_ID const& link);
	RegisterFormatter FormatSERDESRXPRBSErrorCountLink0();
	RegisterFormatter FormatSERDESRXPRBSErrorCountLink1();
	RegisterFormatter FormatSERDESRXPRBSErrorCountLink2();
	RegisterFormatter FormatSERDESRXPRBSErrorCountLink3();
	RegisterFormatter FormatSERDESRXPRBSErrorCountLink4();
	RegisterFormatter FormatSERDESRXPRBSErrorCountLink5();
	RegisterFormatter FormatSERDESRXPRBSErrorCountCFOLink();

	// SERDES RX CRC Error Count
	uint32_t          ReadSERDESRXCRCErrorCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              ClearSERDESRXCRCErrorCount(DTC_Link_ID const& link);
	RegisterFormatter FormatSERDESRXCRCErrorCountLink0();
	RegisterFormatter FormatSERDESRXCRCErrorCountLink1();
	RegisterFormatter FormatSERDESRXCRCErrorCountLink2();
	RegisterFormatter FormatSERDESRXCRCErrorCountLink3();
	RegisterFormatter FormatSERDESRXCRCErrorCountLink4();
	RegisterFormatter FormatSERDESRXCRCErrorCountLink5();
	RegisterFormatter FormatSERDESRXCRCErrorCountCFOLink();

	// SERDES RX CRC Error Control
	bool              ReadEnableInduceSERDESRXCRCError(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              EnableInduceSERDESRXCRCError(DTC_Link_ID const& link);
	void              DisableInduceSERDESRXCRCError(DTC_Link_ID const& link);
	RegisterFormatter FormatSERDESRXCRCErrorControl();

	uint32_t          ReadEVBSERDESRXPacketErrorCounter(std::optional<uint32_t> val = std::nullopt);
	void              ClearEVBSERDESRXPacketErrorCounter();
	RegisterFormatter FormatEVBSERDESRXPacketErrorCounter();

	// Jitter Attenuator SERDES RX Recovered Clock LOS Counter
	uint32_t          ReadJitterAttenuatorRecoveredClockLOSCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearJitterAttenuatorRecoveredClockLOSCount();
	RegisterFormatter FormatJitterAttenuatorRecoveredClockLOSCount();

	// Jitter Attenuator SERDES RX External Clock LOS Counter
	uint32_t          ReadJitterAttenuatorExternalClockLOSCount(std::optional<uint32_t> val = std::nullopt);
	void              ClearJitterAttenuatorExternalClockLOSCount();
	RegisterFormatter FormatJitterAttenuatorExternalClockLOSCount();

	// ROC Emulator Interpacket Delay
	uint32_t          ReadROCEmulatorInterpacketDelay(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	void              SetROCEmulatorInterpacketDelay(DTC_Link_ID const& link, uint32_t delay);
	RegisterFormatter FormatROCEmulatorInterpacketDelayLink0();

	// TX Data Request Packet Count
	uint32_t          ReadTXDataRequestPacketCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatTXDataRequestPacketCountLink(DTC_Link_ID const& link);
	DTC_Register      GetTXDataRequestPacketCountLinkRegister(DTC_Link_ID const& link);

	RegisterFormatter FormatCFOTXClockMarkerCountLink6();
	uint32_t          ReadCFOTXClockMarkerCountLink6(std::optional<uint32_t> val = std::nullopt);

	// Receive DH Timeout Count
	uint32_t     ReadReceiveDHTimeoutCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	DTC_Register GetReceiveDHTimeoutCountLinkRegister(DTC_Link_ID const& link);

	// Receive Dropped Data Header Count (wrong Event Window Tag), 0xA4A0.. (2026-11-04)
	uint32_t          ReadReceiveDroppedDHCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatReceiveDroppedDHCountLink(DTC_Link_ID const& link);
	DTC_Register      GetReceiveDroppedDHCountLinkRegister(DTC_Link_ID const& link);

	// Receive Dropped Data Payload Count (wrong-tag header or no accepted header), 0xA4C0.. (2026-11-04)
	uint32_t          ReadReceiveDroppedDPCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatReceiveDroppedDPCountLink(DTC_Link_ID const& link);
	DTC_Register      GetReceiveDroppedDPCountLinkRegister(DTC_Link_ID const& link);

	// TX Heartbeat Packet Count
	uint32_t          ReadTXHeartbeatPacketCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatTXHeartbeatPacketCountLink(DTC_Link_ID const& link);
	DTC_Register      GetTXHeartbeatPacketCountLinkRegister(DTC_Link_ID const& link);

	// TX Data Request Packet Count
	uint32_t          ReadTXEventWindowMarkerCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatTXEventWindowMarkerCountLink(DTC_Link_ID const& link);
	DTC_Register      GetTXEventWindowMarkerCountLinkRegister(DTC_Link_ID const& link);

	// TX Null Heartbeat Packet Count
	uint32_t          ReadTXNullHeartbeatCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatTXNullHeartbeatCountLink(DTC_Link_ID const& link);
	DTC_Register      GetTXNullHeartbeatCountLinkRegister(DTC_Link_ID const& link);

	// TX Blocked (Suppressed) Heartbeat Count
	uint32_t          ReadTXBlockedHeartbeatCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatTXBlockedHeartbeatCountLink(DTC_Link_ID const& link);
	DTC_Register      GetTXBlockedHeartbeatCountLinkRegister(DTC_Link_ID const& link);

	// TX Non-null Heartbeat Count
	uint32_t          ReadTXNonnullHeartbeatCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatTXNonnullHeartbeatCountLink(DTC_Link_ID const& link);
	DTC_Register      GetTXNonnullHeartbeatCountLinkRegister(DTC_Link_ID const& link);

	// RX Data Header Packet Count
	uint32_t          ReadRXDataHeaderPacketCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatRXDataHeaderPacketCountLink(DTC_Link_ID const& link);
	DTC_Register      GetRXDataHeaderPacketCountLinkRegister(DTC_Link_ID const& link);

	// CFO CDC Diagnostic (Parity Mismatch & Batch Slip Counts)
	uint32_t          ReadCFOCDCDiag(std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatCFOCDCDiag();

	// Time Alive Register (override to append EVB firmware version)
	RegisterFormatter FormatDeviceTimeAlive() override;

	// EVB Firmware Version and High Level Counters (0x9200/0x9204/0x9208/0x920C)
	std::string ReadEVBFirmwareVersion(std::optional<uint32_t> val = std::nullopt);     // 0x9200 [15:0] as "Bx.yy"
	uint32_t    ReadEVBHighLevelCounters0(std::optional<uint32_t> val = std::nullopt);  // 0x9200 raw
	uint32_t    ReadEVBHighLevelCounters1(std::optional<uint32_t> val = std::nullopt);  // 0x9204 raw
	uint32_t    ReadEVBHighLevelCounters2(std::optional<uint32_t> val = std::nullopt);  // 0x9208 raw
	uint32_t    ReadEVBHighLevelCounters3(std::optional<uint32_t> val = std::nullopt);  // 0x920C raw
	// EVB3 self-chunk cap (0x9178) and stall-time counters (0x9210-0x9228)
	uint16_t ReadEVBLocalChunkCap(std::optional<uint32_t> val = std::nullopt);
	void     SetEVBLocalChunkCap(uint16_t words);                                             // [15:0]; upper half kept
	bool     ReadEVBSecondCreditRead(std::optional<uint32_t> val = std::nullopt);             // 0x9178 bit 16 (hw agent 2026-11-19): sender reads its send credit again inside its window when it has run out
	void     SetEVBSecondCreditRead(bool enable);                                             // 0x9178 bit 16; all other bits kept
	uint32_t ReadEVBLocalChunkCapRegister();                                                  // 0x9178 raw
	bool     ReadEVBShortLastFrame(std::optional<uint32_t> val = std::nullopt);               // 0x9178 bit 17 (hw agent 2026-11-20, bitfile 0xd6112095): a data frame that no longer fits the end of the sender's window is cut to what fits and sent
	bool     ReadEVBMeasuredWindow(std::optional<uint32_t> val = std::nullopt);               // 0x9178 bit 18 (hw agent 2026-11-20, bitfile 0xd6112095): sender times its window from the measured clock marker spacing, not a fixed 254 clocks
	bool     ReadEVBAlignedStart(std::optional<uint32_t> val = std::nullopt);                 // 0x9178 bit 19 (hw agent 2026-11-21, bitfile 0xd6112193): sender starts its send rotation aligned to the clock marker
	bool     ReadEVBMarkerFill(std::optional<uint32_t> val = std::nullopt);                   // 0x9178 bit 20 (hw agent 2026-11-22, bitfile 0xd6112289): if a clock marker does not arrive, the DTC supplies it to its send-window count
	uint8_t  ReadEVBMissingClockMarkerCount(std::optional<uint32_t> val = std::nullopt);      // 0x9178 [31:24], read-only (hw agent 2026-11-22, bitfile 0xd6112289): clock markers found missing since SoftReset, saturates at 255
	bool     ReadEVBDeepPrefetch(std::optional<uint32_t> val = std::nullopt);                 // 0x9178 bit 21 (hw agent 2026-11-23, bitfile 0xd6112399): sender stages the next window's words ahead (up to 832 instead of 352)
	uint32_t ReadEVBMissingClockMarkerCountFull(std::optional<uint32_t> val = std::nullopt);  // 0x92BC [31:0], read-only (hw agent 2026-11-23, bitfile 0xd6112399): clock markers found missing since SoftReset, does not saturate in a run
	uint16_t ReadEVBMarkerDelay(std::optional<uint32_t> val = std::nullopt);                  // 0x92B8 [8:0] (hw agent 2026-11-24): clock marker delay in 5 ns steps, 0 to 300; replaces 0x915C [7:0], which now reads 0
	uint16_t ReadEVBPlanningGap(std::optional<uint32_t> val = std::nullopt);                  // 0x92C4 [9:0] (hw agent 2026-11-24): clock marker gap the EVB sender plans with, in 10GbE transmit clocks, reset 254
	uint16_t SetEVBPlanningGap(uint16_t planningGap);                                         // 0x92C4 [9:0]; returns the gap read back; takes effect at the next SoftReset
	uint16_t SetEVBMarkerDelay(uint16_t markerDelay);                                         // 0x92B8 [8:0]; returns the delay read back (a value above 300 is stored as 300)
	uint8_t  ReadEVBMarkersPerSendWindow(std::optional<uint32_t> val = std::nullopt);         // 0x9178 [23:22] (hw agent 2026-11-24): returns the number of clock markers per send window: field 0 = 4, 1 = 3, 2 = 2, 3 = 1
	uint32_t SetEVBLocalChunkCapRegister(uint32_t value);                                     // 0x9178 whole word; returns the value read back
	uint32_t ReadEVBRemoteChunkControl(std::optional<uint32_t> val = std::nullopt);           // 0x917C raw

	// Whole-register values for the DTC FE Interface EVB status lines, link-7 reset checks and
	// bitfile-dependent decoding (the FE Interface decodes the bits it reports)
	uint32_t ReadDesignDateRaw(std::optional<uint32_t> val = std::nullopt);  // bitfile build date code
	uint32_t ReadControlRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadSERDESLoopbackEnableRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadSERDESResetRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadSERDESPLLLockedRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadSERDESResetDoneRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadSERDESRXCDRLockStatusRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBConfigurationRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBResendCountRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRefusedFirst0Raw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRefusedFirst1Raw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRefusedFirst2Raw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRefusedLast0Raw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRxBadEndRaw(std::optional<uint32_t> val = std::nullopt);  // decode with DecodeEVBRxBadEnd and ReadDesignDateRaw
	uint32_t ReadEVBTxRewindDiagRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBPatternWatchRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRxPosGapRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRxRepeatRefusalRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEVBRefusedLast1Raw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadJitterAttenuatorCSRRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadEventBuilderErrorFlagsRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadFireflyCSRRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadCFOLinkHeartbeatCountRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadCFOHeartbeatForwardedCountRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadCFOHeartbeatCRCFailCountRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadCFOHeartbeatParseIncompleteCountRaw(std::optional<uint32_t> val = std::nullopt);
	uint32_t ReadCFOLinkEventWindowMarkerCountRaw(std::optional<uint32_t> val = std::nullopt);
	void     SetEVBLinkSERDESReset(bool assertReset);       // bit 7 = EVB 10GbE link 7 reset level; read-modify-write, bits 6:0 are live ROC-link resets
	void     SetDoForceExternalCFOSampleEdge(bool enable);  // Control bit 6 (register map: Do Force External CFO Sample Edge); read-modify-write
	void     SetCFOLinkIDelayTap(uint8_t tapValue);         // CFO link register: write the IDELAY tap [7:3] (bits [11:3] cleared first), then pulse the load bit 8 for 1 ms
	// EVB3 TX packet history (0x925C status, 0x91F0 readback; hw agent 2026-10-13).  The log records every
	// 10GbE TX packet until a peer requests a retransmission, then freezes: the entries around the peer's
	// last-acknowledged sequence number show what was on the wire when the drop happened.
	struct EVBTxHistoryEntry
	{
		bool     firstOfSubevent{false};  ///< [28]
		bool     lastOfSubevent{false};   ///< [27]
		bool     hasData{false};          ///< [26] 1 = data, 0 = null
		uint8_t  destinationOffset{0};    ///< [25:21] node offset 0..31
		uint8_t  sequence{0};             ///< [20:13]
		uint16_t sizeWords{0};            ///< [12:0] packet size in 64-bit words
		uint32_t raw{0};
	};
	struct EVBTxHistory
	{
		uint32_t                       statusRaw{0};
		bool                           frozen{false};              ///< [31]
		uint8_t                        firstResendDestination{0};  ///< [30:26]
		uint8_t                        peerLastAckSequence{0};     ///< [25:18]
		uint16_t                       entriesWritten{0};          ///< [9:0]
		std::vector<EVBTxHistoryEntry> entries;                    ///< entries 0..entriesWritten-1 (only read when frozen or asked)
		bool                           endMarkerSeen{false};       ///< a read past the end returned 0xFFFFFFFF
		bool                           alreadyWalked{false};       ///< the very first 0x91F0 read returned 0xFFFFFFFF: the log was walked earlier this run
		bool                           ringWrapped{false};         ///< entries written == 1023: ring full, entries start at the oldest survivor; the last entry is the one just before the freeze
	};
	static EVBTxHistoryEntry DecodeEVBTxHistoryEntry(uint32_t raw);
	uint32_t                 ReadEVBTxHistoryStatus(std::optional<uint32_t> val = std::nullopt);     // 0x925C raw
	uint16_t                 ReadEVBRxIllegalDestCount(std::optional<uint32_t> val = std::nullopt);  // 0x9180 [15:0]: frames the switch forwarded here that were for another DTC
	/// 0x9260 EVB slot health (hw agent 2026-10-26): the DDR->TX staging slot state seen on 8-node hardware
	/// just before 0x9370 bit 9.  Verdict: bit 31 with clears > 0 = the slot clear is the cause; bit 31 with
	/// clears == 0 = gray-sync / hand-over; nothing set = the fix held.
	struct EVBSlotHealth
	{
		uint32_t raw{0};
		bool     staleEmptySeen{false};  ///< [31] sticky
		uint16_t episodes{0};            ///< [30:16]
		uint16_t slotClears{0};          ///< [15:0]
	};
	uint32_t ReadEVBSlotHealthRaw(std::optional<uint32_t> val = std::nullopt);
	/// 0x927C (read-only, SoftReset clear): [31:24] rewinds refused by this sender's DDR ring (must be 0,
	/// stops at 0xff), [19:0] ring acknowledged index at the latest refusal
	uint32_t       ReadEVBLatestRewindRefusalRaw();
	static uint8_t EVBRewindsRefusedCount(uint32_t raw) { return static_cast<uint8_t>(raw >> 24); }
	EVBSlotHealth  ReadEVBSlotHealth();
	std::string    FormatEVBSlotHealthText(const EVBSlotHealth& health, const std::string& indent);
	/// 0x9264 EVB_RX_BAD_END (read-only, SoftReset clear): received frames that ended badly.  The layout depends
	/// on the bitfile (hw agent 2026-11-09): after 0xd6110995 the old bad-end count [30:16] is split into the
	/// bad end word count [30:24] and the count of whole, correct frames refused because they were not the next
	/// words needed from that sender [23:16].  A non-zero refused count is normal recovery, not an error.
	struct EVBRxBadEnd
	{
		uint32_t raw{0};
		bool     hasRefusedWholeFrames{false};  ///< layout of bitfiles after 0xd6110995
		bool     sticky{false};                 ///< [31] a frame closed on a wrong end-of-frame word
		uint16_t badEndWord{0};                 ///< [30:24] (stops at 0x7f); [30:16] on bitfiles up to 0xd6110995
		uint8_t  refusedWholeFrames{0};         ///< [23:16] (stops at 0xff); not in bitfiles up to 0xd6110995
		uint16_t droppedAtEnd{0};               ///< [15:0] frames dropped at their end
	};
	/// designDate is the raw 0x9004 value of the same DTC
	static bool        EVBRxBadEndHasRefusedWholeFrames(uint32_t designDate);
	static EVBRxBadEnd DecodeEVBRxBadEnd(uint32_t raw, uint32_t designDate);
	/// The counts on one line, e.g. "sticky 1, bad_end_word 2, refused_whole_frames 3, dropped_at_end 11"
	static std::string FormatEVBRxBadEndText(const EVBRxBadEnd& rxBadEnd);
	EVBRxBadEnd        ReadEVBRxBadEnd();
	/// Read 0x925C and, when readEntries is set, drain 0x91F0 (count+1 reads: the first loads the output).
	/// The read pointer only rewinds on SoftReset, so the log can be walked ONCE per run; a second walk
	/// returns 0xFFFFFFFF immediately (alreadyWalked).  The log is a 1024-entry ring (hw agent 2026-10-14).
	EVBTxHistory ReadEVBTxHistory(bool readEntries);
	/// Status line plus, when frozen, the entries in a window around the peer's last-acknowledged sequence.
	std::string           FormatEVBTxHistoryText(const EVBTxHistory& history, const std::string& indent, size_t windowEntries = 12);
	void                  SetEVBRemoteChunkControl(uint32_t value);  // 0x917C whole word
	std::vector<uint32_t> ReadEVBStallCounters();                    // 0x9210..0x923C then 0x9240..0x9248 (15 values), read back to back
	std::string           FormatEVBStallCountersText(const std::string& indent);
	std::string           FormatEVBStallCountersDeltaText(const std::vector<uint32_t>& startValues, const std::vector<uint32_t>& endValues, const std::string& indent);
	std::string           FormatEVBStallCountersTotalsText(const std::vector<uint64_t>& totals, const std::string& indent);  // summed deltas (runs longer than the 17 s wrap)
	uint16_t              ReadEVBROCInputWords(std::optional<uint32_t> val = std::nullopt);                                  // 0x9200 [15:0]
	uint16_t              ReadEVBSelfTransferWords(std::optional<uint32_t> val = std::nullopt);                              // 0x9200 [31:16]
	uint16_t              ReadEVBDDRFIFOWriteWords(std::optional<uint32_t> val = std::nullopt);                              // 0x9204 [15:0]
	uint16_t              ReadEVBDDRToTXWords(std::optional<uint32_t> val = std::nullopt);                                   // 0x9204 [31:16]
	uint16_t              ReadEVBBufferManagerOutputWords(std::optional<uint32_t> val = std::nullopt);                       // 0x9208 [15:0]
	uint16_t              ReadEVBDMAOutputWords(std::optional<uint32_t> val = std::nullopt);                                 // 0x9208 [31:16]
	uint16_t              ReadEVBGBERXWords(std::optional<uint32_t> val = std::nullopt);                                     // 0x920C [15:0]

	// RX Data Packet Count
	uint32_t          ReadRXDataPacketCount(DTC_Link_ID const& link, std::optional<uint32_t> val = std::nullopt);
	RegisterFormatter FormatRXDataPacketCountLink(DTC_Link_ID const& link);
	DTC_Register      GetRXDataPacketCountLinkRegister(DTC_Link_ID const& link);

	// EVB Diagnostic RX Packet FIFO
	uint64_t ReadEVBDiagnosticFIFO(std::optional<uint32_t> val = std::nullopt);
	void     ClearEVBDiagnosticFIFO();
	// No formatters for FIFO!

	// Event Mode Lookup Table
	void     SetAllEventModeWords(uint32_t data);
	void     SetEventModeWord(uint8_t which, uint32_t data);
	uint32_t ReadEventModeWord(uint8_t which);

	// Oscillator Programming (DDR and SERDES)
	bool     SetNewOscillatorFrequency(DTC_OscillatorType oscillator, double targetFrequency);
	uint64_t ReadCurrentProgram(DTC_OscillatorType oscillator);
	void     WriteCurrentProgram(uint64_t program, DTC_OscillatorType oscillator);

  private:
	bool NeedToVerifyRegisterWrite_(const CFOandDTC_Register& /*address*/) override { return true; }
	void VerifyRegisterWrite_(const CFOandDTC_Register& address, uint32_t readbackValue, uint32_t dataToWrite) override;

	int      DecodeHighSpeedDivider_(int input);
	int      DecodeOutputDivider_(int input) { return input + 1; }
	double   DecodeRFREQ_(uint64_t input) { return input / 268435456.0; }
	int      EncodeHighSpeedDivider_(int input);
	int      EncodeOutputDivider_(int input);
	uint64_t EncodeRFREQ_(double input) { return static_cast<uint64_t>(input * 268435456) & 0x3FFFFFFFFF; }
	uint64_t CalculateFrequencyForProgramming_(double targetFrequency, double currentFrequency, uint64_t currentProgram);
	uint64_t ReadSERDESOscillatorParameters_();
	uint64_t ReadTimingOscillatorParameters_();
	// uint64_t ReadDDROscillatorParameters_();
	void SetSERDESOscillatorParameters_(uint64_t program);
	void SetTimingOscillatorParameters_(uint64_t program);
	// void SetDDROscillatorParameters_(uint64_t program);

	bool WaitForLinkReady_(DTC_Link_ID const& link, size_t interval, double timeout = 2.0 /*seconds*/);

	std::unordered_map<uint8_t, std::pair<uint32_t, std::chrono::steady_clock::time_point>> lastPacketCount;
	std::unordered_map<uint8_t, double>                                                     lastPacketRate;

  protected:
	DTC_SimMode simMode_;                       ///< Simulation mode
	bool        usingDetectorEmulator_{false};  ///< Whether Detector Emulation mode is enabled
	uint16_t    dmaSize_;                       ///< Size of DMAs, in bytes (default 32k)

  public:
	std::pair<uint32_t, std::chrono::steady_clock::time_point> getPacketCountInfo(uint8_t dtc) const;
	void                                                       updatePacketCount(uint8_t dtc, uint32_t currentCount);
	double                                                     getLastPacketRate(uint8_t dtc) const;

	bool                                                           WaitForLinkReady(DTC_Link_ID const& link, size_t interval, double timeout = 2.0) { return WaitForLinkReady_(link, interval, timeout); }
	virtual const std::vector<std::function<RegisterFormatter()>>& getFormattedDumpFunctions() override { return formattedDumpFunctions_; };              // pure virtual
	virtual const std::vector<std::function<RegisterFormatter()>>& getFormattedSimpleDumpFunctions() override { return formattedSimpleDumpFunctions_; };  // pure virtual

	const std::vector<std::function<RegisterFormatter()>> formattedSimpleDumpFunctions_{
	    [this] { return this->FormatDeviceHash(); },  // mu2e_host_hash
	    [this] { return this->FormatDeviceTimeAlive(); },
	    [this] { return this->FormatDTCControl(); },
	    [this] { return this->FormatJitterAttenuatorCSR(); },
	    [this] { return this->FormatSERDESPLLLocked(); },
	    [this] { return this->FormatROCEmulationEnable(); },
	    [this] { return this->FormatLinkEnable(); },
	    [this] { return this->FormatCFOLinkError(); },
	    [this] { return this->FormatCFO40MHzClockMarkerEnables(); },
	    [this] { return this->FormatRXCDRLockStatus(); },
	    [this] { return this->FormatSERDESResetDone(); },
	    [this] { return this->FormatSERDESReset(); },
	};
	const std::vector<std::function<RegisterFormatter()>> formattedROCEmulationFunctions_{
	    [this] { return this->FormatROCEmulationEnable(); },
	    [this] { return this->FormatLinkEnable(); },
	    [this] { return this->FormatRXCDRLockStatus(); },
	    [this] { return this->FormatROCEmulationNumPacketsLink01(); },
	    [this] { return this->FormatROCEmulationNumPacketsLink23(); },
	    [this] { return this->FormatROCEmulationNumPacketsLink45(); },
	};

	const std::vector<std::function<RegisterFormatter()>> formattedDumpFunctions_{
	    [this] { return this->FormatDesignVersion(); },
	    [this] { return this->FormatDesignDate(); },
	    [this] { return this->FormatDesignStatus(); },
	    [this] { return this->FormatVivadoVersion(); },
	    [this] { return this->FormatFPGATemperature(); },
	    [this] { return this->FormatFPGAVCCINT(); },
	    [this] { return this->FormatFPGAVCCAUX(); },
	    [this] { return this->FormatFPGAVCCBRAM(); },
	    [this] { return this->FormatFPGAAlarms(); },
	    [this] { return this->FormatDTCControl(); },
	    [this] { return this->FormatSERDESPLLLocked(); },
	    [this] { return this->FormatDMATransferLength(); },
	    [this] { return this->FormatSERDESLoopbackEnable(); },
	    [this] { return this->FormatClockOscillatorStatus(); },
	    [this] { return this->FormatROCEmulationEnable(); },
	    [this] { return this->FormatLinkEnable(); },
	    [this] { return this->FormatSERDESReset(); },
	    [this] { return this->FormatSERDESRXDisparityError(); },
	    [this] { return this->FormatSERDESRXCharacterNotInTableError(); },
	    [this] { return this->FormatSERDESUnlockError(); },
	    [this] { return this->FormatSERDESPLLPowerDown(); },
	    [this] { return this->FormatSERDESRXStatus(); },
	    [this] { return this->FormatSERDESResetDone(); },
	    [this] { return this->FormatRXCDRLockStatus(); },
	    [this] { return this->FormatDMATimeoutPreset(); },
	    [this] { return this->FormatROCReplyTimeout(); },
	    [this] { return this->FormatROCReplyTimeoutError(); },
	    [this] { return this->FormatEVBLocalParitionIDMACIndex(); },
	    [this] { return this->FormatEVBClusterInfo(); },
	    [this] { return this->FormatSERDESOscillatorControl(); },
	    [this] { return this->FormatSERDESOscillatorParameterLow(); },
	    [this] { return this->FormatSERDESOscillatorParameterHigh(); },
	    // [this] { return this->FormatDDROscillatorFrequency(); },
	    // [this] { return this->FormatDDROscillatorControl(); },
	    // [this] { return this->FormatDDROscillatorParameterLow(); },
	    // [this] { return this->FormatDDROscillatorParameterHigh(); },
	    [this] { return this->FormatFIFOFullErrorFlag0(); },
	    [this] { return this->FormatFIFOFullErrorFlag1(); },
	    [this] { return this->FormatFIFOFullErrorFlag2(); },
	    [this] { return this->FormatReceivePacketError(); },
	    [this] { return this->FormatCFOEmulationTimestampLow(); },
	    [this] { return this->FormatCFOEmulationTimestampHigh(); },
	    [this] { return this->FormatCFOEmulationEventWindowInterval(); },
	    [this] { return this->FormatCFOEmulationNumHeartbeats(); },
	    [this] { return this->FormatROCEmulationNumPacketsLink01(); },
	    [this] { return this->FormatROCEmulationNumPacketsLink23(); },
	    [this] { return this->FormatROCEmulationNumPacketsLink45(); },
	    [this] { return this->FormatCFOEmulationNumNullHeartbeats(); },
	    [this] { return this->FormatCFOEmulationModeBytes03(); },
	    [this] { return this->FormatCFOEmulationModeBytes45(); },
	    //[this] { return this->FormatCFOEmulationDebugPacketType(); },
	    [this] { return this->FormatRXPacketCountErrorFlags(); },
	    [this] { return this->FormatDetectorEmulationDMACount(); },
	    [this] { return this->FormatDetectorEmulationDMADelayCount(); },
	    [this] { return this->FormatDetectorEmulationControl0(); },
	    [this] { return this->FormatDetectorEmulationControl1(); },
	    [this] { return this->FormatDDRDataLocalStartAddress(); },
	    [this] { return this->FormatDDRDataLocalEndAddress(); },
	    [this] { return this->FormatCFOEmulatorInterpacketDelay(); },
	    [this] { return this->FormatEthernetPayloadSize(); },
	    [this] { return this->FormatCFOEmulation40MHzMarkerInterval(); },
	    [this] { return this->FormatCFO40MHzClockMarkerEnables(); },
	    [this] { return this->FormatROCFinishThreshold(); },
	    [this] { return this->FormatFireflyTXIICControl(); },
	    [this] { return this->FormatFireflyTXIICParameterLow(); },
	    [this] { return this->FormatFireflyTXIICParameterHigh(); },
	    [this] { return this->FormatFireflyRXIICControl(); },
	    [this] { return this->FormatFireflyRXIICParameterLow(); },
	    [this] { return this->FormatFireflyRXIICParameterHigh(); },
	    [this] { return this->FormatFireflyTXRXIICControl(); },
	    [this] { return this->FormatFireflyTXRXIICParameterLow(); },
	    [this] { return this->FormatFireflyTXRXIICParameterHigh(); },
	    [this] { return this->FormatSERDESTXPRBSControl(); },
	    [this] { return this->FormatSERDESRXPRBSControl(); },
	    [this] { return this->FormatEventModeLookupTableControl(); },
	    [this] { return this->FormatDDRMemoryTestRegister(); },
	    [this] { return this->FormatSERDESSerialInversionEnable(); },
	    [this] { return this->FormatJitterAttenuatorCSR(); },
	    [this] { return this->FormatSFPIICControl(); },
	    [this] { return this->FormatSFPIICParameterLow(); },
	    [this] { return this->FormatSFPIICParameterHigh(); },
	    [this] { return this->FormatEVBSubEventReceiveTimer(); },
	    [this] { return this->FormatEVBSERDESPRBSControl(); },
	    [this] { return this->FormatEventBuilderErrorRegister(); },
	    [this] { return this->FormatSERDESVFIFOError(); },
	    [this] { return this->FormatPCIVFIFOError(); },
	    [this] { return this->FormatRocLink0Error(); },
	    [this] { return this->FormatRocLink1Error(); },
	    [this] { return this->FormatRocLink2Error(); },
	    [this] { return this->FormatRocLink3Error(); },
	    [this] { return this->FormatRocLink4Error(); },
	    [this] { return this->FormatRocLink5Error(); },
	    [this] { return this->FormatCFOLinkError(); },
	    [this] { return this->FormatLinkMuxError(); },
	    [this] { return this->FormatFireflyCSR(); },
	    [this] { return this->FormatSFPControlStatus(); },
	    [this] { return this->FormatRTFHistIdelay(); },
	    [this] { return this->FormatSoftwareDataRequestLow(); },
	    [this] { return this->FormatSoftwareDataRequestHigh(); },
	    [this] { return this->FormatFPGAPROMProgramStatus(); },
	    [this] { return this->FormatFPGACoreAccess(); },
	    [this] { return this->FormatSlowOpticalLinkControlStatus(); },
	    [this] { return this->FormatSERDESRXCRCErrorControl(); },
	};

	const std::vector<std::function<RegisterFormatter()>> formattedPerformanceCounterFunctions_{
	    // [this] { return this->FormatDDRLinkBufferEmptyFlags0(); },
	    // [this] { return this->FormatDDRLinkBufferEmptyFlags1(); },
	    // [this] { return this->FormatDDRLinkBufferEmptyFlags2(); },
	    // [this] { return this->FormatDDRLinkBufferEmptyFlags3(); },
	    // [this] { return this->FormatDDRLinkBufferHalfFullFlags0(); },
	    // [this] { return this->FormatDDRLinkBufferHalfFullFlags1(); },
	    // [this] { return this->FormatDDRLinkBufferHalfFullFlags2(); },
	    // [this] { return this->FormatDDRLinkBufferHalfFullFlags3(); },
	    // [this] { return this->FormatDDRLinkBufferFullFlags0(); },
	    // [this] { return this->FormatDDRLinkBufferFullFlags1(); },
	    // [this] { return this->FormatDDRLinkBufferFullFlags2(); },
	    // [this] { return this->FormatDDRLinkBufferFullFlags3(); },
	    // [this] { return this->FormatDDREventBuilderBufferEmptyFlags0(); },
	    // [this] { return this->FormatDDREventBuilderBufferEmptyFlags1(); },
	    // [this] { return this->FormatDDREventBuilderBufferEmptyFlags2(); },
	    // [this] { return this->FormatDDREventBuilderBufferEmptyFlags3(); },
	    // [this] { return this->FormatDDREventBuilderBufferHalfFullFlags0(); },
	    // [this] { return this->FormatDDREventBuilderBufferHalfFullFlags1(); },
	    // [this] { return this->FormatDDREventBuilderBufferHalfFullFlags2(); },
	    // [this] { return this->FormatDDREventBuilderBufferHalfFullFlags3(); },
	    // [this] { return this->FormatDDREventBuilderBufferFullFlags0(); },
	    // [this] { return this->FormatDDREventBuilderBufferFullFlags1(); },
	    // [this] { return this->FormatDDREventBuilderBufferFullFlags2(); },
	    // [this] { return this->FormatDDREventBuilderBufferFullFlags3(); },
	    [this] { return this->FormatRetransmitRequestCountLink0(); },
	    [this] { return this->FormatRetransmitRequestCountLink1(); },
	    [this] { return this->FormatRetransmitRequestCountLink2(); },
	    [this] { return this->FormatRetransmitRequestCountLink3(); },
	    [this] { return this->FormatRetransmitRequestCountLink4(); },
	    [this] { return this->FormatRetransmitRequestCountLink5(); },
	    [this] { return this->FormatDataPendingDiagnosticTimerLink0(); },
	    [this] { return this->FormatDataPendingDiagnosticTimerLink1(); },
	    [this] { return this->FormatDataPendingDiagnosticTimerLink2(); },
	    [this] { return this->FormatDataPendingDiagnosticTimerLink3(); },
	    [this] { return this->FormatDataPendingDiagnosticTimerLink4(); },
	    [this] { return this->FormatDataPendingDiagnosticTimerLink5(); }

	};

	const std::vector<std::function<RegisterFormatter()>> formattedSERDESErrorFunctions_{
	    [this] { return this->FormatCFOLinkError(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountLink0(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountLink1(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountLink2(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountLink3(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountLink4(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountLink5(); },
	    [this] { return this->FormatSERDESCharacterNotInTableErrorCountCFOLink(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountLink0(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountLink1(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountLink2(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountLink3(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountLink4(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountLink5(); },
	    [this] { return this->FormatSERDESRXDisparityErrorCountCFOLink(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountLink0(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountLink1(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountLink2(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountLink3(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountLink4(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountLink5(); },
	    [this] { return this->FormatSERDESRXPRBSErrorCountCFOLink(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountLink0(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountLink1(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountLink2(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountLink3(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountLink4(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountLink5(); },
	    [this] { return this->FormatSERDESRXCRCErrorCountCFOLink(); },
	    [this] { return this->FormatEVBSERDESRXPacketErrorCounter(); },
	    [this] { return this->FormatJitterAttenuatorRecoveredClockLOSCount(); },
	    [this] { return this->FormatJitterAttenuatorExternalClockLOSCount(); }

	};

	const std::vector<std::function<RegisterFormatter()>> formattedPacketCounterFunctions_{
	    // [this] { return this->FormatMissedCFOPacketCountLink0(); },
	    // [this] { return this->FormatMissedCFOPacketCountLink1(); },
	    // [this] { return this->FormatMissedCFOPacketCountLink2(); },
	    // [this] { return this->FormatMissedCFOPacketCountLink3(); },
	    // [this] { return this->FormatMissedCFOPacketCountLink4(); },
	    // [this] { return this->FormatMissedCFOPacketCountLink5(); },
	    // [this] { return this->FormatLocalFragmentDropCount(); },
	    // [this] { return this->FormatOutputBufferFragmentDumpCount(); },

	    [this] { return this->FormatCFOTXClockMarkerCountLink6(); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_CFO); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_CFO); },
	    [this] { return this->FormatCFOLinkError(); },

	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_0); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_1); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_2); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_3); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_4); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_5); },

	    [this] { return this->FormatTXDataRequestPacketCountLink(DTC_Link_0); },
	    [this] { return this->FormatTXDataRequestPacketCountLink(DTC_Link_1); },
	    [this] { return this->FormatTXDataRequestPacketCountLink(DTC_Link_2); },
	    [this] { return this->FormatTXDataRequestPacketCountLink(DTC_Link_3); },
	    [this] { return this->FormatTXDataRequestPacketCountLink(DTC_Link_4); },
	    [this] { return this->FormatTXDataRequestPacketCountLink(DTC_Link_5); },

	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_0); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_1); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_2); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_3); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_4); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_5); },

	    [this] { return this->FormatTXNullHeartbeatCountLink(DTC_Link_0); },
	    [this] { return this->FormatTXNullHeartbeatCountLink(DTC_Link_1); },
	    [this] { return this->FormatTXNullHeartbeatCountLink(DTC_Link_2); },
	    [this] { return this->FormatTXNullHeartbeatCountLink(DTC_Link_3); },
	    [this] { return this->FormatTXNullHeartbeatCountLink(DTC_Link_4); },
	    [this] { return this->FormatTXNullHeartbeatCountLink(DTC_Link_5); },

	    [this] { return this->FormatTXBlockedHeartbeatCountLink(DTC_Link_0); },
	    [this] { return this->FormatTXBlockedHeartbeatCountLink(DTC_Link_1); },
	    [this] { return this->FormatTXBlockedHeartbeatCountLink(DTC_Link_2); },
	    [this] { return this->FormatTXBlockedHeartbeatCountLink(DTC_Link_3); },
	    [this] { return this->FormatTXBlockedHeartbeatCountLink(DTC_Link_4); },
	    [this] { return this->FormatTXBlockedHeartbeatCountLink(DTC_Link_5); },

	    [this] { return this->FormatTXNonnullHeartbeatCountLink(DTC_Link_0); },
	    [this] { return this->FormatTXNonnullHeartbeatCountLink(DTC_Link_1); },
	    [this] { return this->FormatTXNonnullHeartbeatCountLink(DTC_Link_2); },
	    [this] { return this->FormatTXNonnullHeartbeatCountLink(DTC_Link_3); },
	    [this] { return this->FormatTXNonnullHeartbeatCountLink(DTC_Link_4); },
	    [this] { return this->FormatTXNonnullHeartbeatCountLink(DTC_Link_5); },

	    [this] { return this->FormatRXDataHeaderPacketCountLink(DTC_Link_0); },
	    [this] { return this->FormatRXDataHeaderPacketCountLink(DTC_Link_1); },
	    [this] { return this->FormatRXDataHeaderPacketCountLink(DTC_Link_2); },
	    [this] { return this->FormatRXDataHeaderPacketCountLink(DTC_Link_3); },
	    [this] { return this->FormatRXDataHeaderPacketCountLink(DTC_Link_4); },
	    [this] { return this->FormatRXDataHeaderPacketCountLink(DTC_Link_5); },

	    [this] { return this->FormatCFOCDCDiag(); },

	    [this] { return this->FormatRXDataPacketCountLink(DTC_Link_0); },
	    [this] { return this->FormatRXDataPacketCountLink(DTC_Link_1); },
	    [this] { return this->FormatRXDataPacketCountLink(DTC_Link_2); },
	    [this] { return this->FormatRXDataPacketCountLink(DTC_Link_3); },
	    [this] { return this->FormatRXDataPacketCountLink(DTC_Link_4); },
	    [this] { return this->FormatRXDataPacketCountLink(DTC_Link_5); }

	};

	const std::vector<std::function<RegisterFormatter()>> formattedHWEventBuildingFunctions_{

	    [this] { return this->FormatEVBLocalParitionIDMACIndex(); },
	    [this] { return this->FormatEVBClusterInfo(); },
	    [this] { return this->FormatCFOTXClockMarkerCountLink6(); },
	    [this] { return this->FormatTXEventWindowMarkerCountLink(DTC_Link_CFO); },
	    [this] { return this->FormatTXHeartbeatPacketCountLink(DTC_Link_CFO); },
	    [this] { return this->FormatCFOLinkError(); },
	    [this] { return this->FormatEVBPacketControlInfo(); },
	    [this] { return this->FormatEVBStats(); },

	};
};
}  // namespace DTCLib

#endif  // DTC_REGISTERS_H
