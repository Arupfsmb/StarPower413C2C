#pragma once
/*
//20210316/ZHIMING CHANGED CONTRAST STRETCH
//20210423/ZHIMING ELLIMINATE NOISE OF FIRST TRANSITION
//20220616/HAQUE UPDATE BEVEL WIDTH MEASUREMENT ALGORITHM FOR VERY NARROW BEVEL
//20221110/ZHIMING ADDED CONDITION FOR DOUBLE ENTRANCE TO LATCH FOUP CAUSE LATCHTIMEOUT IN AUTO MODE

//20221108/Sabbir/yukchiu Added code for confocal integration
//11222022/ZHIMING ADDED CODE FOR CONFOCAL MEASUREMENT ROUTINE
//11252022/ZHIMING ADDED CONDITION FOR CONFOCAL WARP MEASUREMENT
//20231227 / TUSHAR ADDED CODE FOR CONFOCAL TOTAL THICKNESS MEASUREMENT
//01312024/yukchiu/add setteling time for confocal measurement
//03202024 / MAHEDI added roughness measurement
//04182024 / TUSHAR / Implemented feature to turn on vacuum by wafer size automatically
//07102024 / MAHEDI added Ra/Rms option for roughness in recipe
//02082024/MORSALIN/Probe Switching
//08092024/ MAHEDI / Added tab for Ring width(Taiko)
//20240820/ Arup /operation for 13 slot
//20240814 / MASUM / Added FFU Galil I/O
//20243008/Masum/Changes for new requirement on foup 13 slot
//08132024/ MAHEDI / added Ring width (Taiko) probe structure
//08142024/MORTUJA/ADD RING WIDTH MEASUREMENT
//21082024/Tushar/Added Logosol Pre-Aligner
//09092024/Tushar/Added door interlock safety for logosol pre-aligner
//10/3/24 /Masum /temporary bypassed auth
//031024/Mortuja/Add Add Offset With Result
//20240726/ ALVI/	VIEW ERROR FIXED
//10202024/ Masum/ Added safety function upon onsite request
//10242024 /Masum/ Added for 13 slots secs-gem onsite
//20241206_1/SCOTT Add Take Carrier Arrived event message in Auto mode
//20241206_2/SCOTT Add CarrierRelease message routine
//20241206_3/SCOTT Add S2F35 Delete All Event-Rpt link list
//20241206_4/SCOTT Edit Set NOAMHSCARR
//20241206_5/SCOTT Edit Latch Fail(Open Fail)
//20241207_1/SCOTT LATCH IN MANUAL MODE
//20241207_2/SCOTT 
//31032026/Arup/Remove memory leak
//04012026/Arup/Solve local memory leak
NOTE:
===================================================
Echo					: IDD_SETUPPROP3
MeSets					: IDD_SETUPPROP7
Echo Setting			: IDD_SETUPPROP72
Bow Warp				: IDD_SETUPPROP91
Stress					: IDD_SETUPPROP71
Trim					: IDD_SETUPPROP81
Trim Setting			: IDD_SETUPPROP83
Thin Film				: IDD_SETUPPROP4
Thin Film Setting		: IDD_SETUPPROP43
Positions				: IDD_SETUPPROP73
Patterns				: IDD_SETUPPROP5
Matching Setting		: IDD_SETUPPROP52
Pattern Matching		: IDD_SETUPPROP51
SPC						: IDD_SETUPPROP2
Motor Setting			: IDD_SETUPPROP61
Screen Setting			: IDD_SETUPPROP8
HSMS					: IDD_ONLINEHSMSDLG
System Setting			: IDD_SETUPPROP9
Check Stage				: IDD_SETUPPROP12
Center Stage			: IDD_SETUPPROP1
Wafer Transfer			: IDD_SETUPPROP10
Stage Setting			: IDD_SETUPPROP11
About					: IDD_SETUPPROP82
Wafer Align				: IDD_SETUPPROP84
Camera Analyzer			: IDD_SETUPPROP41
Thin Film Analyzer		: IDD_SETUPPROP42
Echo Analyzer			: IDD_SETUPPROP31
Edge Analyzer			: IDD_SETUPPROP13
Confocal				: IDD_SETUPPROP14
Roughness				: IDD_SETUPPROP15
Ring Width (Taiko)  	: IDD_SETUPPROP16

Online Status			: IDD_ONLINEDLG
Load Port #%d Status	: IDD_LOADPORT
Equipment Status		: IDD_SYSTEMSTATUSDLG
413 Module Status		: IDD_SYSTEM413DLG
Robot Status			: IDD_SYSTEMROBOTDLG
Light Tower Status		: IDD_SYSTEMLTOWERDLG

Load Port #%d			: IDD_PROCESSJOB

===================================================

*/