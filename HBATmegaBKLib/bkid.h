/*
 * bkid.h
 *
 * Created: 29.05.2017 15:21:36
 *  Author: anton
 */ 


#ifndef BKID_H_
#define BKID_H_

#define ZENTAL_AUS			{101, 1}	// wird von CAN und Enocean Gatway gecatched
#define LICHT_AN_LED		{101, 1}	// wird von CAN und Enocean Gatway gecatched
#define RIEGELSCHALTKONTAKT {102, 1}
#define PRAESENZ			{103, 1}
#define HA_SZENE_1			{104, 1}
#define HA_SZENE_2			{104, 2}
#define HA_SZENE_3			{104, 3}
#define HA_SZENE_4			{104, 4}
#define HA_SZENE_5			{104, 5}
#define HA_SZENE_6			{104, 6}
#define HA_SZENE_7			{104, 7}
#define L01_KG_FLUR			{50, 0}
#define L02_KG_FLUR			{50, 1}
#define L03_KG_FLUR 		{50, 2}
#define L04_KG_HOF			{50, 3}
#define L05_KG_KELLER1		{60, 2}
#define L06_KG_KELLER2		{60, 3}
#define L07_KG_LAGER		{50, 13}
#define L08_KG_WC			{50, 12}
#define L09_KG_TREPPE		{50, 4}
#define L10_KG_WASCHEN		{50, 11}
#define L12_EG_BALKON		{51, 17}
#define L13_EG_ESS_WAND		{51, 8}
#define L14_L16_EG_ESS_DECKE	{51, 9}
#define L15_EG_ESS_DECKE	{51, 10}
#define L17_EG_WOHN1_O		{51, 5}
#define L18_EG_WOHN2_W		{51, 6}
#define L19_EG_FLUR_WOHN	{51, 2}
#define L20_EG_FLUR_G		{51, 3}
#define L21_EG_WC			{51, 21}
#define L22_EG_LAGER		{6, 0}
#define L23_EG_KUECHE		{51, 18}
#define L24_EG_TREPPE		{51, 4}
#define L25A_EG_HOF_TUERE	{51, 1}
#define L25B_EG_HOF_ECKE	{51, 0}
#define L26_EG_KUECHE_SPOTS	{51, 20}
#define L27_OG_KAMMERL		{52, 18}
#define L28_OG_KIND			{52, 15}
#define L29_OG_SCHLAF_LI	{52, 11}	// Leselicht Martina
#define L30_OG_SCHLAF_RE	{52, 10}	// Leselicht Anton
#define L31_OG_SCHLAF_DECKE	{52, 12}
#define L32_OG_ANKLEIDE		{52, 9}
#define	L34_OG_BAD_S		{53, 2}
#define L35_OG_BAD_N		{53, 3}
#define L37_OG_FLUR_KIND	{52, 0}
#define L38_OG_TREPPE		{52, 1}
#define L39_OG_WC			{52, 3}
#define L40_OG_BAD_SPIEGEL	{52, 8}	// nicht benutzt
#define L41_OG_SCHLAF		{52, 14}	// nicht benutzt
#define L42_DG_FLUR_TUERE	{53, 0}
#define L43_DG_WEST			{52, 24}
#define L44_DG_OST			{52, 23}
#define L45_DG_OST_TUERE	{53, 1}
#define L46_DG_SCHEINW_S	{52, 20}
#define L47_DG_SCHEINW_N	{52, 21}
#define L48_DG_SCHEINW_W	{52, 22}
#define L49_EG_GARAGE		{50, 15}

#define J01_EG_ESS			{51, 12}
#define J02_EG_ESS			{51, 13}
#define M01_KG_GARTEN		{50, 6}
#define M02_EG_TERRASSE		{51, 11}
#define R01_KG_KELLER1_S	{60, 1}
#define R02_KG_KELLER1_W	{60, 0}
#define R03_KG_KELLER2		{60, 4}
#define R04_EG_ESS_SO		{51, 14}
#define R05_EG_ESS_SW		{51, 15}
#define R06_EG_WOHN			{51, 7}
#define R07_EG_ESS_N		{51, 16}
#define R07b_EG_KUECHE		{51, 19}
#define R08_EG_WC			{51, 22}
#define R09_OG_KIND_W		{52, 17}
#define R10_OG_KIND_S		{52, 16}
#define R11_OG_SCHLAF		{52, 13}
#define R12_OG_BAD_O		{53, 4}
#define R13_OG_BAD_N		{53, 5}
#define R14_OG_WC			{52, 2}
#define R15_OG_KAMMERL		{52, 19}

#define A01_KG_LUEFTUNG		{50, 10}
#define S01_EG_WOHN			{50, 14}
#define S02_KG_WWTEMP		{50, 16}
#define F01					{54, 0}
#define F02					{54, 1}

#define ADDR_BROADCAST		{255, 0}
#define ADDR_NOBODY			{254, 0}
#define ADDR_LISTEND		{0, 0}
#define KLIMA_LOGIK_WIND	{29, 0}
#define KLIMA_LOGIK_SUN		{29, 1}
#define KLIMA_LOGIK_TEMP	{29, 2}

#define LED01_OG_KAMMERL	{14, 6}
#define LED01_GARAGE		{26, 3}

#define FTK_KG_TUER			{33, 16}	// Riegelschaltkontakt Nebeneingangst?re sendet Status von bk 33, modul 16 (=hwnr)
#define FTK_EG_BALKONTUER	{99, 0}	// Handle Balkont?re sendet Status von bk 99, modul 0 (Virtuelles Ger?t vom Gateway)

#define GRP_ALLE_GARTENSCHEINWERFER			L46_DG_SCHEINW_S, \
L47_DG_SCHEINW_N, \
L48_DG_SCHEINW_W, \
ADDR_LISTEND

#define GRP_ALLE_LICHTER_SCHLAFZIMMER		L30_OG_SCHLAF_RE, \
L29_OG_SCHLAF_LI, \
L31_OG_SCHLAF_DECKE, \
ADDR_LISTEND

#define GRP_ALLE_LICHTER_OHNE_ZIMMER		L01_KG_FLUR, \
L04_KG_HOF, \
L09_KG_TREPPE, \
L12_EG_BALKON, \
L19_EG_FLUR_WOHN, \
L20_EG_FLUR_G, \
L24_EG_TREPPE, \
L25A_EG_HOF_TUERE, \
L25B_EG_HOF_ECKE, \
L37_OG_FLUR_KIND, \
L38_OG_TREPPE, \
L42_DG_FLUR_TUERE, \
L46_DG_SCHEINW_S, \
L47_DG_SCHEINW_N, \
L48_DG_SCHEINW_W, \
L49_EG_GARAGE, \
ADDR_LISTEND

#define GRP_ALLE_LICHTER_OHNE_ZIMMER_LED	L04_KG_HOF, \
L09_KG_TREPPE, \
L12_EG_BALKON, \
L20_EG_FLUR_G, \
L24_EG_TREPPE, \
L25A_EG_HOF_TUERE, \
L25B_EG_HOF_ECKE, \
L37_OG_FLUR_KIND, \
L38_OG_TREPPE, \
L46_DG_SCHEINW_S, \
L47_DG_SCHEINW_N, \
L48_DG_SCHEINW_W, \
L49_EG_GARAGE, \
ADDR_LISTEND

#define GRP_ALLE_LICHTER					ZENTAL_AUS

#define GRP_ALLE_LICHTER_NICHT_VERWENDET 	L01_KG_FLUR, \
L04_KG_HOF, \
L05_KG_KELLER1, \
L06_KG_KELLER2, \
L07_KG_LAGER, \
L08_KG_WC, \
L09_KG_TREPPE, \
L10_KG_WASCHEN, \
L12_EG_BALKON, \
L13_EG_ESS_WAND, \
L14_L16_EG_ESS_DECKE, \
L15_EG_ESS_DECKE, \
L17_EG_WOHN1_O, \
L19_EG_FLUR_WOHN, \
L20_EG_FLUR_G, \
L21_EG_WC, \
L22_EG_LAGER, \
L23_EG_KUECHE, \
L26_EG_KUECHE_SPOTS, \
L24_EG_TREPPE, \
L25A_EG_HOF_TUERE, \
L27_OG_KAMMERL, \
L28_OG_KIND, \
L29_OG_SCHLAF_LI, \
L30_OG_SCHLAF_RE, \
L31_OG_SCHLAF_DECKE, \
L32_OG_ANKLEIDE, \
L34_OG_BAD_S, \
L35_OG_BAD_N, \
L37_OG_FLUR_KIND, \
L38_OG_TREPPE, \
L39_OG_WC, \
L41_OG_SCHLAF, \
L42_DG_FLUR_TUERE, \
L43_DG_WEST, \
L44_DG_OST, \
L45_DG_OST_TUERE, \
L46_DG_SCHEINW_S, \
L47_DG_SCHEINW_N, \
L48_DG_SCHEINW_W, \
L49_EG_GARAGE, \
S01_EG_WOHN, \
ADDR_LISTEND

#define GRP_ALLE_LICHTER_LED_EG				L04_KG_HOF, \
L05_KG_KELLER1, \
L06_KG_KELLER2, \
L07_KG_LAGER, \
L08_KG_WC, \
L09_KG_TREPPE, \
L10_KG_WASCHEN, \
L12_EG_BALKON, \
L13_EG_ESS_WAND, \
L14_L16_EG_ESS_DECKE, \
L15_EG_ESS_DECKE, \
L17_EG_WOHN1_O, \
L20_EG_FLUR_G, \
L21_EG_WC, \
L22_EG_LAGER, \
L23_EG_KUECHE, \
L26_EG_KUECHE_SPOTS, \
L24_EG_TREPPE, \
L25A_EG_HOF_TUERE, \
L27_OG_KAMMERL, \
L28_OG_KIND, \
L29_OG_SCHLAF_LI, \
L30_OG_SCHLAF_RE, \
L31_OG_SCHLAF_DECKE, \
L32_OG_ANKLEIDE, \
L34_OG_BAD_S, \
L35_OG_BAD_N, \
L37_OG_FLUR_KIND, \
L38_OG_TREPPE, \
L39_OG_WC, \
L41_OG_SCHLAF, \
L43_DG_WEST, \
L44_DG_OST, \
L45_DG_OST_TUERE, \
L46_DG_SCHEINW_S, \
L47_DG_SCHEINW_N, \
L48_DG_SCHEINW_W, \
L49_EG_GARAGE, \
S01_EG_WOHN, \
ADDR_LISTEND

#define GRP_ALLE_ROLLO						R01_KG_KELLER1_S, \
R02_KG_KELLER1_W, \
R03_KG_KELLER2, \
R04_EG_ESS_SO, \
R05_EG_ESS_SW, \
R06_EG_WOHN, \
R07_EG_ESS_N, \
R07b_EG_KUECHE, \
R08_EG_WC, \
R09_OG_KIND_W, \
R10_OG_KIND_S, \
R11_OG_SCHLAF, \
R15_OG_KAMMERL, \
R12_OG_BAD_O, \
R13_OG_BAD_N, \
R14_OG_WC, \
ADDR_LISTEND

#define GRP_ALLE_ROLLO_SUED					R01_KG_KELLER1_S, \
R03_KG_KELLER2, \
R04_EG_ESS_SO, \
R05_EG_ESS_SW, \
R06_EG_WOHN, \
ADDR_LISTEND

#define GRP_ALLE_ROLLO_ESSEN_KUECHE			R04_EG_ESS_SO, \
R05_EG_ESS_SW, \
J02_EG_ESS, \
J01_EG_ESS, \
R07_EG_ESS_N, \
R07b_EG_KUECHE, \
ADDR_LISTEND




#endif /* BKID_H_ */