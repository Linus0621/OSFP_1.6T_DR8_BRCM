/*
 * Temperature_Sensor.c
 *
 *  Created on: Mar 28, 2023
 *      Author: Eric_Lu
 */

#include "All_Include.h"

//static const uint16_t tempVol_Lut[] =
//{
//	//vsource = 2.5v
//	3839			,   //-40   index 0
//	3824			,   //-39   index 1
//	3808			,   //-38   index 2
//	3792			,   //-37   index 3
//	3775			,   //-36   index 4
//	3757			,   //-35   index 5
//	3738			,   //-34   index 6
//	3719			,   //-33   index 7
//	3699			,   //-32   index 8
//	3678			,   //-31   index 9
//	3657			,   //-30   index 10
//	3634			,   //-29   index 11
//	3611			,   //-28   index 12
//	3587			,   //-27   index 13
//	3562			,   //-26   index 14
//	3536			,   //-25   index 15
//	3510			,   //-24   index 16
//	3482			,   //-23   index 17
//	3454			,   //-22   index 18
//	3425			,   //-21   index 19
//	3396			,   //-20	index 20
//	3365			,   //-19   index 21
//	3334			,   //-18   index 22
//	3302			,   //-17   index 23
//	3269			,   //-16   index 24
//	3235			,   //-15   index 25
//	3201			,   //-14   index 26
//	3166			,   //-13   index 27
//	3130			,   //-12   index 28
//	3094			,   //-11   index 29
//	3057			,   //-10   index 30
//	3019			,   //-9    index 31
//	2981			,   //-8    index 32
//	2943			,   //-7    index 33
//	2903			,   //-6    index 34
//	2864			,   //-5    index 35
//	2824			,   //-4    index 36
//	2783			,   //-3    index 37
//	2742			,   //-2    index 38
//	2701			,   //-1    index 39
//	2660			,   //0     index 40
//	2618			,   //1     index 41
//	2576			,   //2     index 42
//	2534			,   //3     index 43
//	2492			,   //4     index 44
//	2449			,   //5     index 45
//	2407			,   //6     index 46
//	2364			,   //7     index 47
//	2322			,   //8     index 48
//	2280			,   //9     index 49
//	2238			,   //10    index 50
//	2196			,   //11    index 51
//	2154			,   //12    index 52
//	2112			,   //13    index 53
//	2070			,   //14    index 54
//	2029			,   //15    index 55
//	1988			,   //16    index 56
//	1948			,   //17    index 57
//	1908			,   //18    index 58
//	1868			,   //19    index 59
//	1828			,   //20    index 60
//	1789			,   //21    index 61
//	1751			,   //22    index 62
//	1713			,   //23    index 63
//	1675			,   //24    index 64
//	1638			,   //25    index 65
//	1601			,   //26    index 66
//	1565			,   //27    index 67
//	1530			,   //28    index 68
//	1495			,   //29    index 69
//	1461			,   //30    index 70
//	1427			,   //31    index 71
//	1394			,   //32    index 72
//	1361			,   //33    index 73
//	1329			,   //34    index 74
//	1298			,   //35    index 75
//	1267			,   //36    index 76
//	1237			,   //37    index 77
//	1207			,   //38    index 78
//	1178			,   //39    index 79
//	1150			,   //40    index 80
//	1122			,   //41    index 81
//	1095			,   //42    index 82
//	1068			,   //43    index 83
//	1042			,   //44    index 84
//	1017			,   //45    index 85
//	992				,   //46    index 86
//	968				,   //47    index 87
//	944				,   //48    index 88
//	921				,   //49    index 89
//	898				,   //50    index 90
//	876				,   //51    index 91
//	855				,   //52    index 92
//	833				,   //53    index 93
//	813				,   //54    index 94
//	793				,   //55    index 95
//	773				,   //56    index 96
//	754				,   //57    index 97
//	736				,   //58    index 98
//	718				,   //59    index 99
//	700				,   //60    index 100
//	683				,   //61    index 101
//	666				,   //62    index 102
//	650				,   //63    index 103
//	634				,   //64    index 104
//	618				,   //65    index 105
//	603				,   //66    index 106
//	589				,   //67    index 107
//	574				,   //68    index 108
//	560				,   //69    index 109
//	547				,   //70    index 110
//	534				,   //71    index 111
//	521				,   //72    index 112
//	508				,   //73    index 113
//	496				,   //74    index 114
//	484				,   //75    index 115
//	472				,   //76    index 116
//	461				,   //77    index 117
//	450				,   //78    index 118
//	440				,   //79    index 119
//	429				,   //80    index 120
//	419				,   //81    index 121
//	409				,   //82    index 122
//	400				,   //83    index 123
//	390				,   //84    index 124
//	381				,   //85    index 125
//	372				,   //86    index 126
//	364				,   //87    index 127
//	355				,   //88    index 128
//	347				,   //89    index 129
//	339				,   //90	index 130
//	331				,	//91    index 131
//	324				,	//92    index 132
//	317				,	//93    index 133
//	309				,	//94    index 134
//	302				,	//95    index 135
//	296				,	//96    index 136
//	289				,	//97    index 137
//	283				,	//98    index 138
//	276				,	//99    index 139
//	270				,	//100   index 140
//	264				,	//101   index 141
//	258				,	//102   index 142
//	253				,	//103   index 143
//	247				,	//104   index 144
//	242				,	//105   index 145
//	237				,	//106   index 146
//	232				,	//107   index 147
//	227				,	//108   index 148
//	222				,	//109   index 149
//	217				,	//110   index 150
//	212				,	//111   index 151
//	208				,	//112   index 152
//	204				,	//113   index 153
//	199				,	//114   index 154
//	195				,	//115   index 155
//	191				,	//116   index 156
//	187				,	//117   index 157
//	183				,	//118   index 158
//	179				,	//119   index 159
//	176				,	//120   index 160
//	172				,	//121   index 161
//	169				,	//122   index 162
//	165				,	//123   index 163
//	162				,	//124   index 164
//	159					//125   index 165
//
//};

static int16_t PrevTindex = 0;


//int16_t CalcTemp(uint16_t index, uint16_t adcValue)
//{
//	uint32_t Temperature;
//	uint16_t tempVol_L, tempVol_M;
//	int8_t temp;
//
//	tempVol_L = tempVol_Lut[index];
//	tempVol_M = tempVol_Lut[index + 1];
//
//
//	Temperature = (tempVol_L - adcValue);
//
//	Temperature = (Temperature << 8) / (tempVol_L - tempVol_M);
//
//	temp = index - 40;
//
//	Temperature += (temp << 8);
//
//	return (uint16_t)Temperature;
//}


//int16_t ReadTemperature(uint16_t adcValue)
//{
//	int16_t Temperature;
//	uint16_t tempVol_Index;
//
//	tempVol_Index = IndexCalc(adcValue); //Index Calculation
//
//	Temperature = CalcTemp(tempVol_Index, adcValue);  //Temperature
//
//	return Temperature;
//}


//uint16_t IndexCalc(uint16_t adcValue)
//{
//	uint16_t Index;
//	uint16_t iMin = 0, iMax = 165;
//	uint16_t tempVol;
//
//    while(1){
//		Index = (iMin + iMax) >> 1;
//		tempVol = tempVol_Lut[Index];
//
//		if(adcValue <= tempVol)
//			iMin = Index;
//		else
//			iMax = Index;
//
//		if((adcValue == tempVol) || ((iMin + 1) == iMax))
//			return iMin;
//    }
//}

uint8_t CalcTindex(int16_t IntTemperature)
{
	int16_t iTempIndex, CurrTindex;
	uint8_t ClampedTindex;


	iTempIndex = IntTemperature >> 8;

	// Include Hysteresis
	CurrTindex = ((iTempIndex) + 40) >> 1;

	#if LUT_separate_for_1DAC
		if(CurrTindex < PrevTindex)
		{
			CurrTindex = ((iTempIndex) + 40 + 1) >> 1;
			DEBUG_MEMORY.TINTEX_odd = 1;	//如果是降溫
		}
		else if(CurrTindex > PrevTindex)
			DEBUG_MEMORY.TINTEX_odd = 0;	//升溫
	#else
		if(CurrTindex < PrevTindex)
			CurrTindex = ((iTempIndex) + 40 + 1) >> 1;
	#endif	//LUT_separate_for_1DAC


	PrevTindex = CurrTindex;

	ClampedTindex = (CurrTindex < 0) ? 0x80 : (uint8_t) (CurrTindex | 0x0080);    // Lower Clamp at 80h
	ClampedTindex = (ClampedTindex > 0xC7) ? 0xC7 : ClampedTindex;  // Upper Clamp at C7h

	return ClampedTindex;
}
