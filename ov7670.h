#ifndef __OV7670_H
#define __OV7670_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* OV7670 Register Addresses */
#define OV7670_ADDR           0x42
#define OV7670_PID            0x0A
#define OV7670_VER            0x0B

/* OV7670 Configuration Registers */
#define OV7670_COM7           0x12
#define OV7670_COM3           0x0C
#define OV7670_COM14          0x3E
#define OV7670_COM15          0x40
#define OV7670_COM17          0x42
#define OV7670_COM18          0x43
#define OV7670_COM19          0x44
#define OV7670_COM20          0x45
#define OV7670_COM21          0x46
#define OV7670_COM22          0x47
#define OV7670_COM23          0x48
#define OV7670_COM24          0x49
#define OV7670_COM25          0x4A
#define OV7670_COM26          0x4B
#define OV7670_COM27          0x4C
#define OV7670_COM28          0x4D
#define OV7670_COM29          0x4E
#define OV7670_COM30          0x4F
#define OV7670_COM31          0x50
#define OV7670_COM32          0x51
#define OV7670_COM33          0x52
#define OV7670_COM34          0x53
#define OV7670_COM35          0x54
#define OV7670_COM36          0x55
#define OV7670_COM37          0x56
#define OV7670_COM38          0x57
#define OV7670_COM39          0x58
#define OV7670_COM40          0x59
#define OV7670_COM41          0x5A
#define OV7670_COM42          0x5B
#define OV7670_COM43          0x5C
#define OV7670_COM44          0x5D
#define OV7670_COM45          0x5E
#define OV7670_COM46          0x5F
#define OV7670_COM47          0x60
#define OV7670_COM48          0x61
#define OV7670_COM49          0x62
#define OV7670_COM50          0x63
#define OV7670_COM51          0x64
#define OV7670_COM52          0x65
#define OV7670_COM53          0x66
#define OV7670_COM54          0x67
#define OV7670_COM55          0x68
#define OV7670_COM56          0x69
#define OV7670_COM57          0x6A
#define OV7670_COM58          0x6B
#define OV7670_COM59          0x6C
#define OV7670_COM60          0x6D
#define OV7670_COM61          0x6E
#define OV7670_COM62          0x6F
#define OV7670_COM63          0x70
#define OV7670_COM64          0x71
#define OV7670_COM65          0x72
#define OV7670_COM66          0x73
#define OV7670_COM67          0x74
#define OV7670_COM68          0x75
#define OV7670_COM69          0x76
#define OV7670_COM70          0x77
#define OV7670_COM71          0x78
#define OV7670_COM72          0x79
#define OV7670_COM73          0x7A
#define OV7670_COM74          0x7B
#define OV7670_COM75          0x7C
#define OV7670_COM76          0x7D
#define OV7670_COM77          0x7E
#define OV7670_COM78          0x7F
#define OV7670_COM79          0x80
#define OV7670_COM80          0x81
#define OV7670_COM81          0x82
#define OV7670_COM82          0x83
#define OV7670_COM83          0x84
#define OV7670_COM84          0x85
#define OV7670_COM85          0x86
#define OV7670_COM86          0x87
#define OV7670_COM87          0x88
#define OV7670_COM88          0x89
#define OV7670_COM89          0x8A
#define OV7670_COM90          0x8B
#define OV7670_COM91          0x8C
#define OV7670_COM92          0x8D
#define OV7670_COM93          0x8E
#define OV7670_COM94          0x8F
#define OV7670_COM95          0x90
#define OV7670_COM96          0x91
#define OV7670_COM97          0x92
#define OV7670_COM98          0x93
#define OV7670_COM99          0x94
#define OV7670_COM100         0x95
#define OV7670_COM101         0x96
#define OV7670_COM102         0x97
#define OV7670_COM103         0x98
#define OV7670_COM104         0x99
#define OV7670_COM105         0x9A
#define OV7670_COM106         0x9B
#define OV7670_COM107         0x9C
#define OV7670_COM108         0x9D
#define OV7670_COM109         0x9E
#define OV7670_COM110         0x9F
#define OV7670_COM111         0xA0
#define OV7670_COM112         0xA1
#define OV7670_COM113         0xA2
#define OV7670_COM114         0xA3
#define OV7670_COM115         0xA4
#define OV7670_COM116         0xA5
#define OV7670_COM117         0xA6
#define OV7670_COM118         0xA7
#define OV7670_COM119         0xA8
#define OV7670_COM120         0xA9
#define OV7670_COM121         0xAA
#define OV7670_COM122         0xAB
#define OV7670_COM123         0xAC
#define OV7670_COM124         0xAD
#define OV7670_COM125         0xAE
#define OV7670_COM126         0xAF
#define OV7670_COM127         0xB0
#define OV7670_COM128         0xB1
#define OV7670_COM129         0xB2
#define OV7670_COM130         0xB3
#define OV7670_COM131         0xB4
#define OV7670_COM132         0xB5
#define OV7670_COM133         0xB6
#define OV7670_COM134         0xB7
#define OV7670_COM135         0xB8
#define OV7670_COM136         0xB9
#define OV7670_COM137         0xBA
#define OV7670_COM138         0xBB
#define OV7670_COM139         0xBC
#define OV7670_COM140         0xBD
#define OV7670_COM141         0xBE
#define OV7670_COM142         0xBF
#define OV7670_COM143         0xC0
#define OV7670_COM144         0xC1
#define OV7670_COM145         0xC2
#define OV7670_COM146         0xC3
#define OV7670_COM147         0xC4
#define OV7670_COM148         0xC5
#define OV7670_COM149         0xC6
#define OV7670_COM150         0xC7
#define OV7670_COM151         0xC8
#define OV7670_COM152         0xC9
#define OV7670_COM153         0xCA
#define OV7670_COM154         0xCB
#define OV7670_COM155         0xCC
#define OV7670_COM156         0xCD
#define OV7670_COM157         0xCE
#define OV7670_COM158         0xCF
#define OV7670_COM159         0xD0
#define OV7670_COM160         0xD1
#define OV7670_COM161         0xD2
#define OV7670_COM162         0xD3
#define OV7670_COM163         0xD4
#define OV7670_COM164         0xD5
#define OV7670_COM165         0xD6
#define OV7670_COM166         0xD7
#define OV7670_COM167         0xD8
#define OV7670_COM168         0xD9
#define OV7670_COM169         0xDA
#define OV7670_COM170         0xDB
#define OV7670_COM171         0xDC
#define OV7670_COM172         0xDD
#define OV7670_COM173         0xDE
#define OV7670_COM174         0xDF
#define OV7670_COM175         0xE0
#define OV7670_COM176         0xE1
#define OV7670_COM177         0xE2
#define OV7670_COM178         0xE3
#define OV7670_COM179         0xE4
#define OV7670_COM180         0xE5
#define OV7670_COM181         0xE6
#define OV7670_COM182         0xE7
#define OV7670_COM183         0xE8
#define OV7670_COM184         0xE9
#define OV7670_COM185         0xEA
#define OV7670_COM186         0xEB
#define OV7670_COM187         0xEC
#define OV7670_COM188         0xED
#define OV7670_COM189         0xEE
#define OV7670_COM190         0xEF
#define OV7670_COM191         0xF0
#define OV7670_COM192         0xF1
#define OV7670_COM193         0xF2
#define OV7670_COM194         0xF3
#define OV7670_COM195         0xF4
#define OV7670_COM196         0xF5
#define OV7670_COM197         0xF6
#define OV7670_COM198         0xF7
#define OV7670_COM199         0xF8
#define OV7670_COM200         0xF9
#define OV7670_COM201         0xFA
#define OV7670_COM202         0xFB
#define OV7670_COM203         0xFC
#define OV7670_COM204         0xFD
#define OV7670_COM205         0xFE
#define OV7670_COM206         0xFF

/* Function Prototypes */
uint8_t OV7670_ReadReg(uint8_t reg);
void OV7670_WriteReg(uint8_t reg, uint8_t data);
void OV7670_Init(void);
void OV7670_Config(void);
void OV7670_StartCapture(void);
void OV7670_StopCapture(void);

#ifdef __cplusplus
}
#endif

#endif /* __OV7670_H */
