#ifdef GCWINNT
/***************************************************************************
 * FU Globals | v0.99a NT | FUEDIT.C
 * Full-screen command, preference and configuration editors.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#else
/***************************************************************************
 * FU Globals | v0.93 DOS | FUEDIT.C
 * Full-screen command, preference and configuration editors.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#endif

#ifndef GCWINNT
#define FUEDIT_C
#endif
#include "gcomm.h"
#ifndef GCWINNT
#include "dos.h"
#endif
#include "majorbbs.h"
#ifdef GCWINNT
#include "gme.h"
#include "dfaapi.h"
#include "fsdbbs.h"
#endif
#include "filexfer.h"
#ifdef GCWINNT
#include <dos.h>
#include "fuglob.h"
#else
#include "galfilh.h"
#include "fsdbbs.h"
#include "message.h"
#endif
#include "dialglo.h"
#ifndef GCWINNT
#include "fuglob.h"
#endif

#ifdef GCWINNT
char command_template[240] = "CMDNUM PERMDESC(MIN=5) DISABLE(ALT=YES ALT=NO MULTICHOICE) "
                             "CMDNAME1(NOSPACES) CMDNAME2(NOSPACES) KEY SHORTDESC "
                             "MENU(ALT=MENU1 ALT=MENU2 ALT=BOTH ALT=NONE MULTICHOICE) SYNTAX "
                             "HELP1 HELP2 HELP3 HELP4 HELP5 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char command_answer_format[155] = "CMDNUM=%s%cPERMDESC=%s%cDISABLE=%s%cCMDNAME1=%s%cCMDNAME2=%s%c"
                                  "KEY=%s%cSHORTDESC=%s%cMENU=%s%cSYNTAX=%s%cHELP1=%s%cHELP2=%s%c"
                                  "HELP3=%s%cHELP4=%s%cHELP5=%s%c";
char color_template[4224] = "MKEY_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) MKEY_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "MKEY_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) MKEY_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY2_NAME(NOSPACES) KEY2_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK "
                            "ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW "
                            "ALT=+WHITE MULTICHOICE) KEY2_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY2_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) KEY2_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY3_NAME(NOSPACES) KEY3_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK "
                            "ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW "
                            "ALT=+WHITE MULTICHOICE) KEY3_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY3_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) KEY3_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY4_NAME(NOSPACES) KEY4_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK "
                            "ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW "
                            "ALT=+WHITE MULTICHOICE) KEY4_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY4_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) KEY4_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY5_NAME(NOSPACES) KEY5_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK "
                            "ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW "
                            "ALT=+WHITE MULTICHOICE) KEY5_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY5_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) KEY5_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY6_NAME(NOSPACES) KEY6_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK "
                            "ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW "
                            "ALT=+WHITE MULTICHOICE) KEY6_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN "
                            "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "KEY6_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) KEY6_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "DFLT_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) DFLT_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "DFLT_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                            "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                            "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE "
                            "MULTICHOICE) DFLT_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA "
                            "ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                            "DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char color_answer_format[519] = "MKEY_M_FORE=%s%cMKEY_M_BACK=%s%cMKEY_F_FORE=%s%cMKEY_F_BACK=%s%c"
                                "KEY2_NAME=%s%cKEY2_M_FORE=%s%cKEY2_M_BACK=%s%cKEY2_F_FORE=%s%c"
                                "KEY2_F_BACK=%s%cKEY3_NAME=%s%cKEY3_M_FORE=%s%cKEY3_M_BACK=%s%c"
                                "KEY3_F_FORE=%s%cKEY3_F_BACK=%s%cKEY4_NAME=%s%cKEY4_M_FORE=%s%c"
                                "KEY4_M_BACK=%s%cKEY4_F_FORE=%s%cKEY4_F_BACK=%s%cKEY5_NAME=%s%c"
                                "KEY5_M_FORE=%s%cKEY5_M_BACK=%s%cKEY5_F_FORE=%s%cKEY5_F_BACK=%s%c"
                                "KEY6_NAME=%s%cKEY6_M_FORE=%s%cKEY6_M_BACK=%s%cKEY6_F_FORE=%s%c"
                                "KEY6_F_BACK=%s%cDFLT_M_FORE=%s%cDFLT_M_BACK=%s%cDFLT_F_FORE=%s%c"
                                "DFLT_F_BACK=%s%c";
char picture_template[97] = "PICNAME(NOSPACES) DESC(MIN=5) SENDKEY RECVKEY PATH(NOSPACES) "
                            "DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char picture_answer_format[55] = "PICNAME=%s%cDESC=%s%cSENDKEY=%s%cRECVKEY=%s%cPATH=%s%c";
char modules_template[156] = "MOD00 MOD01 MOD02 MOD03 MOD04 MOD05 MOD06 MOD07 MOD08 MOD09 MOD10 "
                             "MOD11 MOD12 MOD13 MOD14 MOD15 MOD16 MOD17 MOD18 MOD19 "
                             "DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char modules_answer_format[201] = "MOD00=%s%cMOD01=%s%cMOD02=%s%cMOD03=%s%cMOD04=%s%cMOD05=%s%c"
                                  "MOD06=%s%cMOD07=%s%cMOD08=%s%cMOD09=%s%cMOD10=%s%cMOD11=%s%c"
                                  "MOD12=%s%cMOD13=%s%cMOD14=%s%cMOD15=%s%cMOD16=%s%cMOD17=%s%c"
                                  "MOD18=%s%cMOD19=%s%c";
char switches_template[482] = "GROUP CMD00(NOSPACES) REF00 CMD01(NOSPACES) REF01 CMD02(NOSPACES) "
                              "REF02 CMD03(NOSPACES) REF03 CMD04(NOSPACES) REF04 CMD05(NOSPACES) "
                              "REF05 CMD06(NOSPACES) REF06 CMD07(NOSPACES) REF07 CMD08(NOSPACES) "
                              "REF08 CMD09(NOSPACES) REF09 CMD10(NOSPACES) REF10 CMD11(NOSPACES) "
                              "REF11 CMD12(NOSPACES) REF12 CMD13(NOSPACES) REF13 CMD14(NOSPACES) "
                              "REF14 CMD15(NOSPACES) REF15 CMD16(NOSPACES) REF16 CMD17(NOSPACES) "
                              "REF17 CMD18(NOSPACES) REF18 CMD19(NOSPACES) REF19 DONE(ALT=SAVE "
                              "ALT=QUIT MULTICHOICE)";
char switches_answer_format[411] = "GROUP=%s%cCMD00=%s%cREF00=%s%cCMD01=%s%cREF01=%s%cCMD02=%s%c"
                                   "REF02=%s%cCMD03=%s%cREF03=%s%cCMD04=%s%cREF04=%s%cCMD05=%s%c"
                                   "REF05=%s%cCMD06=%s%cREF06=%s%cCMD07=%s%cREF07=%s%cCMD08=%s%c"
                                   "REF08=%s%cCMD09=%s%cREF09=%s%cCMD10=%s%cREF10=%s%cCMD11=%s%c"
                                   "REF11=%s%cCMD12=%s%cREF12=%s%cCMD13=%s%cREF13=%s%cCMD14=%s%c"
                                   "REF14=%s%cCMD15=%s%cREF15=%s%cCMD16=%s%cREF16=%s%cCMD17=%s%c"
                                   "REF17=%s%cCMD18=%s%cREF18=%s%cCMD19=%s%cREF19=%s%c";
char comment_template[48] = "LINE1 LINE2 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char preferences_template[365] =
    "UID NICK TAG SEELON(ALT=YES ALT=NO MULTICHOICE) LONPUB(ALT=YES "
    "ALT=NO MULTICHOICE) LONMSG SEELOF(ALT=YES ALT=NO MULTICHOICE) "
    "LOFPUB(ALT=YES ALT=NO MULTICHOICE) LOFMSG FGMODE(ALT=YES ALT=NO "
    "MULTICHOICE) PFWD(ALT=ASK ALT=ALWAYS ALT=OFF MULTICHOICE) "
    "EDITOR(ALT=FSE ALT=LINE MULTICHOICE) OLDPWD(SECRET) "
    "NEWPWD(SECRET) VFYPWD(SECRET) DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char preferences_answer_format[156] =
    "UID=%s%cNICK=%s%cTAG=%s%cSEELON=%s%cLONPUB=%s%cLONMSG=%s%c"
    "SEELOF=%s%cLOFPUB=%s%cLOFMSG=%s%cFGMODE=%s%cPFWD=%s%cEDITOR=%s%c"
    "OLDPWD=%s%cNEWPWD=%s%cVFYPWD=%s%c";
char macros_template[319] = "UID MACGRP SEPCHAR MAC00(NOSPACES) DEF00 MAC01(NOSPACES) DEF01 "
                            "MAC02(NOSPACES) DEF02 MAC03(NOSPACES) DEF03 MAC04(NOSPACES) DEF04 "
                            "MAC05(NOSPACES) DEF05 MAC06(NOSPACES) DEF06 MAC07(NOSPACES) DEF07 "
                            "MAC08(NOSPACES) DEF08 MAC09(NOSPACES) DEF09 MAC10(NOSPACES) DEF10 "
                            "MAC11(NOSPACES) DEF11 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char macros_answer_format[272] = "UID=%s%cMACGRP=%s%cSEPCHAR=%s%cMAC00=%s%cDEF00=%s%cMAC01=%s%c"
                                 "DEF01=%s%cMAC02=%s%cDEF02=%s%cMAC03=%s%cDEF03=%s%cMAC04=%s%c"
                                 "DEF04=%s%cMAC05=%s%cDEF05=%s%cMAC06=%s%cDEF06=%s%cMAC07=%s%c"
                                 "DEF07=%s%cMAC08=%s%cDEF08=%s%cMAC09=%s%cDEF09=%s%cMAC10=%s%c"
                                 "DEF10=%s%cMAC11=%s%cDEF11=%s%c";
char config_1_template[192] = "FLD01 FLD02(ALT=YES ALT=NO MULTICHOICE) FLD03 FLD04(ALT=YES "
                              "ALT=NO MULTICHOICE) FLD05 FLD06(ALT=ON ALT=OFF MULTICHOICE) FLD07 "
                              "FLD08 FLD09 FLD10 FLD11 FLD12 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_1_answer_format[121] = "FLD01=%s%cFLD02=%s%cFLD03=%s%cFLD04=%s%cFLD05=%s%cFLD06=%s%c"
                                   "FLD07=%s%cFLD08=%s%cFLD09=%s%cFLD10=%s%cFLD11=%s%cFLD12=%s%c";
char config_2_template[148] = "FLD13 FLD14 FLD15 FLD16 FLD17 FLD18 FLD19 FLD20(ALT=ON ALT=OFF "
                              "ALT=DISABLE MULTICHOICE) FLD21 FLD22 FLD23 FLD24 DONE(ALT=SAVE "
                              "ALT=QUIT MULTICHOICE)";
char config_2_answer_format[121] = "FLD13=%s%cFLD14=%s%cFLD15=%s%cFLD16=%s%cFLD17=%s%cFLD18=%s%c"
                                   "FLD19=%s%cFLD20=%s%cFLD21=%s%cFLD22=%s%cFLD23=%s%cFLD24=%s%c";
char config_3_template[182] = "FLD25 FLD26 FLD27 FLD28 FLD29(ALT=ON ALT=OFF ALT=DISABLE "
                              "MULTICHOICE) FLD30 FLD31 FLD32(ALT=ON ALT=OFF ALT=DISABLE "
                              "MULTICHOICE) FLD33 FLD34 FLD35 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_3_answer_format[111] = "FLD25=%s%cFLD26=%s%cFLD27=%s%cFLD28=%s%cFLD29=%s%cFLD30=%s%c"
                                   "FLD31=%s%cFLD32=%s%cFLD33=%s%cFLD34=%s%cFLD35=%s%c";
char config_4_template[266] = "FLD36 FLD37 FLD38(ALT=YES ALT=NO MULTICHOICE) FLD39(ALT=YES "
                              "ALT=NO MULTICHOICE) FLD40(ALT=ON ALT=OFF ALT=DISABLE MULTICHOICE) "
                              "FLD41(ALT=ON ALT=OFF ALT=DISABLE MULTICHOICE) FLD42 FLD43(ALT=YES "
                              "ALT=NO MULTICHOICE) FLD44 FLD45 FLD46 DONE(ALT=SAVE ALT=QUIT "
                              "MULTICHOICE)";
char config_4_answer_format[111] = "FLD36=%s%cFLD37=%s%cFLD38=%s%cFLD39=%s%cFLD40=%s%cFLD41=%s%c"
                                   "FLD42=%s%cFLD43=%s%cFLD44=%s%cFLD45=%s%cFLD46=%s%c";
char config_5_template[360] = "FLD47(ALT=YES ALT=NO MULTICHOICE) FLD48(ALT=YES ALT=NO "
                              "MULTICHOICE) FLD49 FLD50(ALT=PAID ALT=FREE MULTICHOICE) FLD51 "
                              "FLD51b(ALT=DAYS ALT=CREDS MULTICHOICE) FLD52 FLD53(ALT=YES ALT=NO "
                              "MULTICHOICE) FLD54 FLD55 FLD55b(ALT=DAYS ALT=CREDS MULTICHOICE) "
                              "FLD56 FLD57(ALT=YES ALT=NO MULTICHOICE) FLD58(ALT=PAID ALT=FREE "
                              "MULTICHOICE) DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_5_answer_format[143] = "FLD47=%s%cFLD48=%s%cFLD49=%s%cFLD50=%s%cFLD51=%s%cFLD51b=%s%c"
                                   "FLD52=%s%cFLD53=%s%cFLD54=%s%cFLD55=%s%cFLD55b=%s%cFLD56=%s%c"
                                   "FLD57=%s%cFLD58=%s%c";
char config_6_template[238] = "FLD59 FLD60 FLD61(ALT=SHORT ALT=LONG MULTICHOICE) "
                              "FLD62(ALT=LIMIT-INPUT ALT=AUTO-UN-AFK ALT=NONE MULTICHOICE) FLD63 "
                              "FLD64 FLD65 FLD66 FLD67(ALT=YES ALT=NO MULTICHOICE) FLD68(ALT=YES "
                              "ALT=NO MULTICHOICE) DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_6_answer_format[101] = "FLD59=%s%cFLD60=%s%cFLD61=%s%cFLD62=%s%cFLD63=%s%cFLD64=%s%c"
                                   "FLD65=%s%cFLD66=%s%cFLD67=%s%cFLD68=%s%c";
#else
char command_template[] = "CMDNUM PERMDESC(MIN=5) DISABLE(ALT=YES ALT=NO MULTICHOICE) "
                          "CMDNAME1(NOSPACES) CMDNAME2(NOSPACES) KEY SHORTDESC MENU(ALT=MENU1 "
                          "ALT=MENU2 ALT=BOTH ALT=NONE MULTICHOICE) SYNTAX HELP1 HELP2 HELP3 HELP4 "
                          "HELP5 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char command_answer_format[] =
    "CMDNUM=%s%cPERMDESC=%s%cDISABLE=%s%cCMDNAME1=%s%cCMDNAME2=%s%cKEY=%s%c"
    "SHORTDESC=%s%cMENU=%s%cSYNTAX=%s%cHELP1=%s%cHELP2=%s%cHELP3=%s%c"
    "HELP4=%s%cHELP5=%s%c";
char color_template[] = "MKEY_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) MKEY_M_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) MKEY_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                        "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                        "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) "
                        "MKEY_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE MULTICHOICE) KEY2_NAME(NOSPACES) "
                        "KEY2_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) KEY2_M_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) KEY2_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                        "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                        "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) "
                        "KEY2_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE MULTICHOICE) KEY3_NAME(NOSPACES) "
                        "KEY3_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) KEY3_M_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) KEY3_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                        "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                        "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) "
                        "KEY3_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE MULTICHOICE) KEY4_NAME(NOSPACES) "
                        "KEY4_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) KEY4_M_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) KEY4_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                        "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                        "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) "
                        "KEY4_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE MULTICHOICE) KEY5_NAME(NOSPACES) "
                        "KEY5_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) KEY5_M_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) KEY5_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                        "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                        "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) "
                        "KEY5_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE MULTICHOICE) KEY6_NAME(NOSPACES) "
                        "KEY6_M_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) KEY6_M_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) KEY6_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED "
                        "ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN "
                        "ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) "
                        "KEY6_F_BACK(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE MULTICHOICE) DFLT_M_FORE(ALT=BLACK ALT=BLUE "
                        "ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE ALT=+BLACK "
                        "ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED ALT=+PURPLE ALT=+YELLOW "
                        "ALT=+WHITE MULTICHOICE) DFLT_M_BACK(ALT=BLACK ALT=BLUE ALT=GREEN "
                        "ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE MULTICHOICE) "
                        "DFLT_F_FORE(ALT=BLACK ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE "
                        "ALT=YELLOW ALT=WHITE ALT=+BLACK ALT=+BLUE ALT=+GREEN ALT=+AQUA ALT=+RED "
                        "ALT=+PURPLE ALT=+YELLOW ALT=+WHITE MULTICHOICE) DFLT_F_BACK(ALT=BLACK "
                        "ALT=BLUE ALT=GREEN ALT=AQUA ALT=RED ALT=PURPLE ALT=YELLOW ALT=WHITE "
                        "MULTICHOICE) DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char color_answer_format[] = "MKEY_M_FORE=%s%cMKEY_M_BACK=%s%cMKEY_F_FORE=%s%cMKEY_F_BACK=%s%c"
                             "KEY2_NAME=%s%cKEY2_M_FORE=%s%cKEY2_M_BACK=%s%cKEY2_F_FORE=%s%c"
                             "KEY2_F_BACK=%s%cKEY3_NAME=%s%cKEY3_M_FORE=%s%cKEY3_M_BACK=%s%c"
                             "KEY3_F_FORE=%s%cKEY3_F_BACK=%s%cKEY4_NAME=%s%cKEY4_M_FORE=%s%c"
                             "KEY4_M_BACK=%s%cKEY4_F_FORE=%s%cKEY4_F_BACK=%s%cKEY5_NAME=%s%c"
                             "KEY5_M_FORE=%s%cKEY5_M_BACK=%s%cKEY5_F_FORE=%s%cKEY5_F_BACK=%s%c"
                             "KEY6_NAME=%s%cKEY6_M_FORE=%s%cKEY6_M_BACK=%s%cKEY6_F_FORE=%s%c"
                             "KEY6_F_BACK=%s%cDFLT_M_FORE=%s%cDFLT_M_BACK=%s%cDFLT_F_FORE=%s%c"
                             "DFLT_F_BACK=%s%c";
char picture_template[] = "PICNAME(NOSPACES) DESC(MIN=5) SENDKEY RECVKEY PATH(NOSPACES) "
                          "DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char picture_answer_format[] = "PICNAME=%s%cDESC=%s%cSENDKEY=%s%cRECVKEY=%s%cPATH=%s%c";
char modules_template[] = "MOD00 MOD01 MOD02 MOD03 MOD04 MOD05 MOD06 MOD07 MOD08 MOD09 MOD10 MOD11 "
                          "MOD12 MOD13 MOD14 MOD15 MOD16 MOD17 MOD18 MOD19 DONE(ALT=SAVE ALT=QUIT "
                          "MULTICHOICE)";
char modules_answer_format[] =
    "MOD00=%s%cMOD01=%s%cMOD02=%s%cMOD03=%s%cMOD04=%s%cMOD05=%s%cMOD06=%s%c"
    "MOD07=%s%cMOD08=%s%cMOD09=%s%cMOD10=%s%cMOD11=%s%cMOD12=%s%cMOD13=%s%c"
    "MOD14=%s%cMOD15=%s%cMOD16=%s%cMOD17=%s%cMOD18=%s%cMOD19=%s%c";
char switches_template[] =
    "GROUP CMD00(NOSPACES) REF00 CMD01(NOSPACES) REF01 CMD02(NOSPACES) REF02 "
    "CMD03(NOSPACES) REF03 CMD04(NOSPACES) REF04 CMD05(NOSPACES) REF05 "
    "CMD06(NOSPACES) REF06 CMD07(NOSPACES) REF07 CMD08(NOSPACES) REF08 "
    "CMD09(NOSPACES) REF09 CMD10(NOSPACES) REF10 CMD11(NOSPACES) REF11 "
    "CMD12(NOSPACES) REF12 CMD13(NOSPACES) REF13 CMD14(NOSPACES) REF14 "
    "CMD15(NOSPACES) REF15 CMD16(NOSPACES) REF16 CMD17(NOSPACES) REF17 "
    "CMD18(NOSPACES) REF18 CMD19(NOSPACES) REF19 DONE(ALT=SAVE ALT=QUIT "
    "MULTICHOICE)";
char switches_answer_format[] =
    "GROUP=%s%cCMD00=%s%cREF00=%s%cCMD01=%s%cREF01=%s%cCMD02=%s%cREF02=%s%c"
    "CMD03=%s%cREF03=%s%cCMD04=%s%cREF04=%s%cCMD05=%s%cREF05=%s%cCMD06=%s%c"
    "REF06=%s%cCMD07=%s%cREF07=%s%cCMD08=%s%cREF08=%s%cCMD09=%s%cREF09=%s%c"
    "CMD10=%s%cREF10=%s%cCMD11=%s%cREF11=%s%cCMD12=%s%cREF12=%s%cCMD13=%s%c"
    "REF13=%s%cCMD14=%s%cREF14=%s%cCMD15=%s%cREF15=%s%cCMD16=%s%cREF16=%s%c"
    "CMD17=%s%cREF17=%s%cCMD18=%s%cREF18=%s%cCMD19=%s%cREF19=%s%c";
char comment_template[] = "LINE1 LINE2 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char preferences_template[] =
    "UID NICK TAG SEELON(ALT=YES ALT=NO MULTICHOICE) LONPUB(ALT=YES ALT=NO "
    "MULTICHOICE) LONMSG SEELOF(ALT=YES ALT=NO MULTICHOICE) LOFPUB(ALT=YES "
    "ALT=NO MULTICHOICE) LOFMSG FGMODE(ALT=YES ALT=NO MULTICHOICE) "
    "PFWD(ALT=ASK ALT=ALWAYS ALT=OFF MULTICHOICE) EDITOR(ALT=FSE ALT=LINE "
    "MULTICHOICE) OLDPWD(SECRET) NEWPWD(SECRET) VFYPWD(SECRET) DONE(ALT=SAVE "
    "ALT=QUIT MULTICHOICE)";
char preferences_answer_format[] =
    "UID=%s%cNICK=%s%cTAG=%s%cSEELON=%s%cLONPUB=%s%cLONMSG=%s%cSEELOF=%s%c"
    "LOFPUB=%s%cLOFMSG=%s%cFGMODE=%s%cPFWD=%s%cEDITOR=%s%cOLDPWD=%s%c"
    "NEWPWD=%s%cVFYPWD=%s%c";
char macros_template[] = "UID MACGRP SEPCHAR MAC00(NOSPACES) DEF00 MAC01(NOSPACES) DEF01 "
                         "MAC02(NOSPACES) DEF02 MAC03(NOSPACES) DEF03 MAC04(NOSPACES) DEF04 "
                         "MAC05(NOSPACES) DEF05 MAC06(NOSPACES) DEF06 MAC07(NOSPACES) DEF07 "
                         "MAC08(NOSPACES) DEF08 MAC09(NOSPACES) DEF09 MAC10(NOSPACES) DEF10 "
                         "MAC11(NOSPACES) DEF11 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char macros_answer_format[] =
    "UID=%s%cMACGRP=%s%cSEPCHAR=%s%cMAC00=%s%cDEF00=%s%cMAC01=%s%cDEF01=%s%c"
    "MAC02=%s%cDEF02=%s%cMAC03=%s%cDEF03=%s%cMAC04=%s%cDEF04=%s%cMAC05=%s%c"
    "DEF05=%s%cMAC06=%s%cDEF06=%s%cMAC07=%s%cDEF07=%s%cMAC08=%s%cDEF08=%s%c"
    "MAC09=%s%cDEF09=%s%cMAC10=%s%cDEF10=%s%cMAC11=%s%cDEF11=%s%c";
char config_1_template[] = "FLD01 FLD02(ALT=YES ALT=NO MULTICHOICE) FLD03 FLD04(ALT=YES ALT=NO "
                           "MULTICHOICE) FLD05 FLD06(ALT=ON ALT=OFF MULTICHOICE) FLD07 FLD08 FLD09 "
                           "FLD10 FLD11 FLD12 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_1_answer_format[] =
    "FLD01=%s%cFLD02=%s%cFLD03=%s%cFLD04=%s%cFLD05=%s%cFLD06=%s%cFLD07=%s%c"
    "FLD08=%s%cFLD09=%s%cFLD10=%s%cFLD11=%s%cFLD12=%s%c";
char config_2_template[] =
    "FLD13 FLD14 FLD15 FLD16 FLD17 FLD18 FLD19 FLD20(ALT=ON ALT=OFF "
    "ALT=DISABLE MULTICHOICE) FLD21 FLD22 FLD23 FLD24 DONE(ALT=SAVE ALT=QUIT "
    "MULTICHOICE)";
char config_2_answer_format[] =
    "FLD13=%s%cFLD14=%s%cFLD15=%s%cFLD16=%s%cFLD17=%s%cFLD18=%s%cFLD19=%s%c"
    "FLD20=%s%cFLD21=%s%cFLD22=%s%cFLD23=%s%cFLD24=%s%c";
char config_3_template[] = "FLD25 FLD26 FLD27 FLD28 FLD29(ALT=ON ALT=OFF ALT=DISABLE MULTICHOICE) "
                           "FLD30 FLD31 FLD32(ALT=ON ALT=OFF ALT=DISABLE MULTICHOICE) FLD33 FLD34 "
                           "FLD35 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_3_answer_format[] =
    "FLD25=%s%cFLD26=%s%cFLD27=%s%cFLD28=%s%cFLD29=%s%cFLD30=%s%cFLD31=%s%c"
    "FLD32=%s%cFLD33=%s%cFLD34=%s%cFLD35=%s%c";
char config_4_template[] =
    "FLD36 FLD37 FLD38(ALT=YES ALT=NO MULTICHOICE) FLD39(ALT=YES ALT=NO "
    "MULTICHOICE) FLD40(ALT=ON ALT=OFF ALT=DISABLE MULTICHOICE) FLD41(ALT=ON "
    "ALT=OFF ALT=DISABLE MULTICHOICE) FLD42 FLD43(ALT=YES ALT=NO "
    "MULTICHOICE) FLD44 FLD45 FLD46 DONE(ALT=SAVE ALT=QUIT MULTICHOICE)";
char config_4_answer_format[] =
    "FLD36=%s%cFLD37=%s%cFLD38=%s%cFLD39=%s%cFLD40=%s%cFLD41=%s%cFLD42=%s%c"
    "FLD43=%s%cFLD44=%s%cFLD45=%s%cFLD46=%s%c";
char config_5_template[] =
    "FLD47(ALT=YES ALT=NO MULTICHOICE) FLD48(ALT=YES ALT=NO MULTICHOICE) "
    "FLD49 FLD50(ALT=PAID ALT=FREE MULTICHOICE) FLD51 FLD51b(ALT=DAYS "
    "ALT=CREDS MULTICHOICE) FLD52 FLD53(ALT=YES ALT=NO MULTICHOICE) FLD54 "
    "FLD55 FLD55b(ALT=DAYS ALT=CREDS MULTICHOICE) FLD56 FLD57(ALT=YES ALT=NO "
    "MULTICHOICE) FLD58(ALT=PAID ALT=FREE MULTICHOICE) DONE(ALT=SAVE "
    "ALT=QUIT MULTICHOICE)";
char config_5_answer_format[] =
    "FLD47=%s%cFLD48=%s%cFLD49=%s%cFLD50=%s%cFLD51=%s%cFLD51b=%s%cFLD52=%s%c"
    "FLD53=%s%cFLD54=%s%cFLD55=%s%cFLD55b=%s%cFLD56=%s%cFLD57=%s%cFLD58=%s%c";
char config_6_template[] =
    "FLD59 FLD60 FLD61(ALT=SHORT ALT=LONG MULTICHOICE) FLD62(ALT=LIMIT-INPUT "
    "ALT=AUTO-UN-AFK ALT=NONE MULTICHOICE) FLD63 FLD64 FLD65 FLD66 "
    "FLD67(ALT=YES ALT=NO MULTICHOICE) FLD68(ALT=YES ALT=NO MULTICHOICE) "
    "FLD69(ALT=YES ALT=NO MULTICHOICE) FLD70 DONE(ALT=SAVE ALT=QUIT "
    "MULTICHOICE)";
char config_6_answer_format[] =
    "FLD59=%s%cFLD60=%s%cFLD61=%s%cFLD62=%s%cFLD63=%s%cFLD64=%s%cFLD65=%s%c"
    "FLD66=%s%cFLD67=%s%cFLD68=%s%cFLD69=%s%cFLD70=%s%c";
#endif
char edited_nickname[50];
char edited_tagline[50];
char edited_page_mode[7];
char edited_password[10];
char edited_logon_message[75];
char edited_logoff_message[75];

#ifdef GCWINNT
/*
 * Range check a numeric FSD answer.
 * Lo sets the lower bound; hi sets the upper bound; answer is the submitted text.
 * Original address: 0x00410624.
 */
char validate_number_range(int lo, int hi, char *answer)
#else
/*
 * Range check a numeric FSD answer.
 * Lo sets the lower bound; hi sets the upper bound; answer is the submitted text.
 * Original address: 03:0000.
 */
char validate_number_range(long lo, long hi, char *answer)
#endif
{
#ifdef GCWINNT
    long num;
#else
    long val;
#endif

#ifdef GCWINNT
    num = atol(answer);
    if (!alldgs(answer) || num < lo || num > hi) {
#else
    val = atol(answer);
    if (!alldgs(answer) || val < lo || val > hi) {
#endif
        sprintf(fsdemg, "Invalid! Please select a value between: %ld and %ld", lo, hi);
        return (0);
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Edit a command.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00410670.
 */
#else
/*
 * Edit a command.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:007B.
 */
#endif
void edit_command(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, command_template, answer_mode);
#ifdef GCWINNT
    sprintf(vdatmp, command_answer_format, vdaptr, 0, vdaptr + 5, 0, vdaptr + 35, 0, vdaptr + 39, 0,
            vdaptr + 48, 0, vdaptr + 57, 0, vdaptr + 73, 0, vdaptr + 103, 0, vdaptr + 109, 0,
            vdaptr + 184, 0, vdaptr + 259, 0, vdaptr + 334, 0, vdaptr + 409, 0, vdaptr + 484, 0);
#else
    sprintf(vdatmp, command_answer_format, vdaptr, 0,
            ((struct fu_command_answers *)vdaptr)->permanent_description, 0,
            ((struct fu_command_answers *)vdaptr)->disabled, 0,
            ((struct fu_command_answers *)vdaptr)->name1, 0,
            ((struct fu_command_answers *)vdaptr)->name2, 0,
            ((struct fu_command_answers *)vdaptr)->key, 0,
            ((struct fu_command_answers *)vdaptr)->desc, 0,
            ((struct fu_command_answers *)vdaptr)->menus, 0,
            ((struct fu_command_answers *)vdaptr)->syntax, 0,
            ((struct fu_command_answers *)vdaptr)->help[0], 0,
            ((struct fu_command_answers *)vdaptr)->help[1], 0,
            ((struct fu_command_answers *)vdaptr)->help[2], 0,
            ((struct fu_command_answers *)vdaptr)->help[3], 0,
            ((struct fu_command_answers *)vdaptr)->help[4], 0);
#endif
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdscb->flddat->flags |= FFFAVD;
    fsdscb->flddat[1].flags |= FFFAVD;
    fsdego(validate_command, finish_command);
}

#ifdef GCWINNT
/*
 * Validate one answer in the command editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x0041079D.
 */
#else
/*
 * Validate one answer in the command editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:0252.
 */
#endif
int validate_command(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the command editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x004107B0.
 */
void finish_command(short save)
#else
/*
 * Finish the command editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:026F.
 */
void finish_command(int save)
#endif
{
    int i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
#ifdef GCWINNT
        memset(command_record, 0, sizeof(struct fu_command));
#else
        setmem(command_record, sizeof(struct fu_command), 0);
#endif
        fsdfxt(0, command_record->num, 5);
        fsdfxt(1, command_record->permanent_description, 30);
        fsdfxt(3, command_record->name1, 9);
        fsdfxt(4, command_record->name2, 9);
        fsdfxt(5, command_record->key, 16);
        fsdfxt(6, command_record->desc, 30);
        fsdfxt(8, command_record->syntax, 75);
        for (i = 0; i < 6; i++) {
            fsdfxt(i + 9, command_record->help[i], 75);
        }
        fsdfxt(2, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_no)) {
            command_record->flags &= ~CM_DISABL;
        } else {
            command_record->flags |= CM_DISABL;
        }
        fsdfxt(7, scratch_buffer, 6);
        if (sameas(scratch_buffer, "MENU1")) {
            command_record->flags |= CM_MENU1;
            command_record->flags &= ~CM_MENU2;
        } else if (sameas(scratch_buffer, "MENU2")) {
            command_record->flags |= CM_MENU2;
            command_record->flags &= ~CM_MENU1;
        } else if (sameas(scratch_buffer, "BOTH")) {
            command_record->flags |= CM_MENU1;
            command_record->flags |= CM_MENU2;
        } else {
            command_record->flags &= ~CM_MENU1;
            command_record->flags &= ~CM_MENU2;
        }
#ifdef GCWINNT
        dfaSetBlk(commands_db);
        if (dfaAcqEQ(NULL, command_record->num, 0)) {
            dfaUpdate(command_record);
#else
        setbtv(commands_db);
        if (acqbtv(NULL, command_record, 0)) {
            updbtv(command_record);
#endif
            prfmsg(UPDATED);
        } else {
#ifdef GCWINNT
            dfaInsert(command_record);
#else
            insbtv(command_record);
#endif
            prfmsg(SAVED);
        }
#ifdef GCWINNT
        dfaRstBlk();
#else
        rstbtv();
#endif
        i = atol(command_record->num);
#ifdef GCWINNT
        current_command = &command_table[i];
#else
        current_command = command_table + i;
#endif
        stzcpy(current_command->name1, command_record->name1, 9);
        stzcpy(current_command->name2, command_record->name2, 9);
        stzcpy(current_command->key, command_record->key, 16);
        stzcpy(current_command->desc, command_record->desc, 30);
        current_command->flags = command_record->flags;
    }
    usrptr->substt = MPROM1e;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit colors by key.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00410A64.
 */
#else
/*
 * Edit colors by key.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:06F1.
 */
#endif
void edit_key_colors(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, color_template, answer_mode);
    sprintf(vdatmp, color_answer_format, system_config->master_male_foreground, 0,
            system_config->master_male_background, 0, system_config->master_female_foreground, 0,
            system_config->master_female_background, 0, system_config->key_names, 0,
            system_config->key_male_foreground, 0, system_config->key_male_background, 0,
            system_config->key_female_foreground, 0, system_config->key_female_background, 0,
            system_config->key_names[1], 0, system_config->key_male_foreground[1], 0,
            system_config->key_male_background[1], 0, system_config->key_female_foreground[1], 0,
            system_config->key_female_background[1], 0, system_config->key_names[2], 0,
            system_config->key_male_foreground[2], 0, system_config->key_male_background[2], 0,
            system_config->key_female_foreground[2], 0, system_config->key_female_background[2], 0,
            system_config->key_names[3], 0, system_config->key_male_foreground[3], 0,
            system_config->key_male_background[3], 0, system_config->key_female_foreground[3], 0,
            system_config->key_female_background[3], 0, system_config->key_names[4], 0,
            system_config->key_male_foreground[4], 0, system_config->key_male_background[4], 0,
            system_config->key_female_foreground[4], 0, system_config->key_female_background[4], 0,
            system_config->default_male_foreground, 0, system_config->default_male_background, 0,
            system_config->default_female_foreground, 0, system_config->default_female_background,
            0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_key_colors, finish_key_colors);
}

#ifdef GCWINNT
/*
 * Validate one answer in the key colors editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00410C46.
 */
#else
/*
 * Validate one answer in the key colors editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:0A22.
 */
#endif
int validate_key_colors(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the key colors editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00410C59.
 */
void finish_key_colors(short save)
#else
/*
 * Finish the key colors editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:0A3F.
 */
void finish_key_colors(int save)
#endif
{
#ifdef GCWINNT
    int field_number;
#else
    int fld;
#endif
    int i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, system_config->master_male_foreground, 8);
        fsdfxt(1, system_config->master_male_background, 8);
        fsdfxt(2, system_config->master_female_foreground, 8);
        fsdfxt(3, system_config->master_female_background, 8);
#ifdef GCWINNT
        field_number = 4;
        i = 0;
        do {
            fsdfxt(field_number, system_config->key_names[i], 16);
            field_number++;
            fsdfxt(field_number, system_config->key_male_foreground[i], 8);
            field_number++;
            fsdfxt(field_number, system_config->key_male_background[i], 8);
            field_number++;
            fsdfxt(field_number, system_config->key_female_foreground[i], 8);
            field_number++;
            fsdfxt(field_number, system_config->key_female_background[i], 8);
            field_number++;
            i++;
        } while (field_number < 29);
#else
        fld = 4;
        for (i = 0; fld < 29; i++) {
            fsdfxt(fld, system_config->key_names[i], 16);
            fld++;
            fsdfxt(fld, system_config->key_male_foreground[i], 8);
            fld++;
            fsdfxt(fld, system_config->key_male_background[i], 8);
            fld++;
            fsdfxt(fld, system_config->key_female_foreground[i], 8);
            fld++;
            fsdfxt(fld, system_config->key_female_background[i], 8);
            fld++;
        }
#endif
        fsdfxt(29, system_config->default_male_foreground, 8);
        fsdfxt(30, system_config->default_male_background, 8);
        fsdfxt(31, system_config->default_female_foreground, 8);
        fsdfxt(32, system_config->default_female_background, 8);
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM0g;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit a picture.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00410E0D.
 */
#else
/*
 * Edit a picture.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:0C91.
 */
#endif
void edit_picture(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, picture_template, answer_mode);
    sprintf(vdatmp, picture_answer_format, picture_record->name, 0, picture_record->desc, 0,
            picture_record->send_key, 0, picture_record->receive_key, 0, picture_record->path, 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdscb->flddat->flags |= FFFAVD;
    fsdego(validate_picture, finish_picture);
}

#ifdef GCWINNT
/*
 * Validate one answer in the picture editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00410ECE.
 */
#else
/*
 * Validate one answer in the picture editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:0DA4.
 */
#endif
int validate_picture(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the picture editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00410EE1.
 */
void finish_picture(short save)
#else
/*
 * Finish the picture editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:0DC1.
 */
void finish_picture(int save)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
#ifdef GCWINNT
        memset(picture_record, 0, sizeof(struct fu_picture));
#else
        setmem(picture_record, sizeof(struct fu_picture), 0);
#endif
        fsdfxt(0, scratch_buffer, 9);
#ifdef GCWINNT
        stzcpy(picture_record->prefix, spr("%s%s", "\001\002\001", scratch_buffer), 12);
#else
        stzcpy(picture_record->num, spr("%s%s", PICPFX, scratch_buffer), 12);
#endif
        fsdfxt(1, picture_record->desc, 30);
        fsdfxt(2, picture_record->send_key, 16);
        fsdfxt(3, picture_record->receive_key, 16);
        fsdfxt(4, picture_record->path, 61);
#ifdef GCWINNT
        dfaSetBlk(pictures_db);
        if (dfaAcqEQ(NULL, picture_record, 0)) {
            dfaUpdate(picture_record);
#else
        setbtv(pictures_db);
        if (acqbtv(NULL, picture_record, 0)) {
            updbtv(picture_record);
#endif
            prfmsg(UPDATED);
        } else {
#ifdef GCWINNT
            dfaInsert(picture_record);
#else
            insbtv(picture_record);
#endif
            prfmsg(SAVED);
        }
#ifdef GCWINNT
        dfaRstBlk();
#else
        rstbtv();
#endif
    }
    usrptr->substt = MPROM3e;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit the modules users can't be pulled from.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00411027.
 */
#else
/*
 * Edit the modules users can't be pulled from.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:0FA6.
 */
#endif
void edit_no_pull_modules(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, modules_template, answer_mode);
    sprintf(vdatmp, modules_answer_format, system_config->no_pull_modules, 0,
            system_config->no_pull_modules[1], 0, system_config->no_pull_modules[2], 0,
            system_config->no_pull_modules[3], 0, system_config->no_pull_modules[4], 0,
            system_config->no_pull_modules[5], 0, system_config->no_pull_modules[6], 0,
            system_config->no_pull_modules[7], 0, system_config->no_pull_modules[8], 0,
            system_config->no_pull_modules[9], 0, system_config->no_pull_modules[10], 0,
            system_config->no_pull_modules[11], 0, system_config->no_pull_modules[12], 0,
            system_config->no_pull_modules[13], 0, system_config->no_pull_modules[14], 0,
            system_config->no_pull_modules[15], 0, system_config->no_pull_modules[16], 0,
            system_config->no_pull_modules[17], 0, system_config->no_pull_modules[18], 0,
            system_config->no_pull_modules[19], 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_no_pull_modules, finish_no_pull_modules);
}

#ifdef GCWINNT
/*
 * Validate one answer in the no pull modules editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x0041117E.
 */
#else
/*
 * Validate one answer in the no pull modules editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:11D3.
 */
#endif
int validate_no_pull_modules(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the no pull modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00411191.
 */
void finish_no_pull_modules(short save)
#else
/*
 * Finish the no pull modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:11F0.
 */
void finish_no_pull_modules(int save)
#endif
{
    int i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        for (i = 0; i < 20; i++) {
            fsdfxt(i, system_config->no_pull_modules[i], 25);
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM5e;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit the auto-busy modules.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00411227.
 */
#else
/*
 * Edit the auto-busy modules.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:12A9.
 */
#endif
void edit_auto_busy_modules(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, modules_template, answer_mode);
    sprintf(vdatmp, modules_answer_format, system_config->auto_busy_modules, 0,
            system_config->auto_busy_modules[1], 0, system_config->auto_busy_modules[2], 0,
            system_config->auto_busy_modules[3], 0, system_config->auto_busy_modules[4], 0,
            system_config->auto_busy_modules[5], 0, system_config->auto_busy_modules[6], 0,
            system_config->auto_busy_modules[7], 0, system_config->auto_busy_modules[8], 0,
            system_config->auto_busy_modules[9], 0, system_config->auto_busy_modules[10], 0,
            system_config->auto_busy_modules[11], 0, system_config->auto_busy_modules[12], 0,
            system_config->auto_busy_modules[13], 0, system_config->auto_busy_modules[14], 0,
            system_config->auto_busy_modules[15], 0, system_config->auto_busy_modules[16], 0,
            system_config->auto_busy_modules[17], 0, system_config->auto_busy_modules[18], 0,
            system_config->auto_busy_modules[19], 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_auto_busy_modules, finish_auto_busy_modules);
}

#ifdef GCWINNT
/*
 * Validate one answer in the auto busy modules editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x0041137E.
 */
#else
/*
 * Validate one answer in the auto busy modules editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:14D6.
 */
#endif
int validate_auto_busy_modules(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the auto busy modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00411391.
 */
void finish_auto_busy_modules(short save)
#else
/*
 * Finish the auto busy modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:14F3.
 */
void finish_auto_busy_modules(int save)
#endif
{
    int i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        for (i = 0; i < 20; i++) {
            fsdfxt(i, system_config->auto_busy_modules[i], 25);
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM5e;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit the auto-invisible modules.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00411427.
 */
#else
/*
 * Edit the auto-invisible modules.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:15AC.
 */
#endif
void edit_auto_invisible_modules(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, modules_template, answer_mode);
    sprintf(
        vdatmp, modules_answer_format, system_config->auto_invisible_modules, 0,
        system_config->auto_invisible_modules[1], 0, system_config->auto_invisible_modules[2], 0,
        system_config->auto_invisible_modules[3], 0, system_config->auto_invisible_modules[4], 0,
        system_config->auto_invisible_modules[5], 0, system_config->auto_invisible_modules[6], 0,
        system_config->auto_invisible_modules[7], 0, system_config->auto_invisible_modules[8], 0,
        system_config->auto_invisible_modules[9], 0, system_config->auto_invisible_modules[10], 0,
        system_config->auto_invisible_modules[11], 0, system_config->auto_invisible_modules[12], 0,
        system_config->auto_invisible_modules[13], 0, system_config->auto_invisible_modules[14], 0,
        system_config->auto_invisible_modules[15], 0, system_config->auto_invisible_modules[16], 0,
        system_config->auto_invisible_modules[17], 0, system_config->auto_invisible_modules[18], 0,
        system_config->auto_invisible_modules[19], 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_auto_invisible_modules, finish_auto_invisible_modules);
}

#ifdef GCWINNT
/*
 * Validate one answer in the auto invisible modules editor; report an invalid field through the
 * host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x0041157E.
 */
#else
/*
 * Validate one answer in the auto invisible modules editor; report an invalid field through the
 * host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:17D9.
 */
#endif
int validate_auto_invisible_modules(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the auto invisible modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00411591.
 */
void finish_auto_invisible_modules(short save)
#else
/*
 * Finish the auto invisible modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:17F6.
 */
void finish_auto_invisible_modules(int save)
#endif
{
    int i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        for (i = 0; i < 20; i++) {
            fsdfxt(i, system_config->auto_invisible_modules[i], 25);
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM5e;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit the modules where /GO is off limits.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00411627.
 */
#else
/*
 * Edit the modules where /GO is off limits.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:18AF.
 */
#endif
void edit_no_go_modules(int message_number, int answer_mode)
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, modules_template, answer_mode);
    sprintf(vdatmp, modules_answer_format, system_config->no_go_modules, 0,
            system_config->no_go_modules[1], 0, system_config->no_go_modules[2], 0,
            system_config->no_go_modules[3], 0, system_config->no_go_modules[4], 0,
            system_config->no_go_modules[5], 0, system_config->no_go_modules[6], 0,
            system_config->no_go_modules[7], 0, system_config->no_go_modules[8], 0,
            system_config->no_go_modules[9], 0, system_config->no_go_modules[10], 0,
            system_config->no_go_modules[11], 0, system_config->no_go_modules[12], 0,
            system_config->no_go_modules[13], 0, system_config->no_go_modules[14], 0,
            system_config->no_go_modules[15], 0, system_config->no_go_modules[16], 0,
            system_config->no_go_modules[17], 0, system_config->no_go_modules[18], 0,
            system_config->no_go_modules[19], 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_no_go_modules, finish_no_go_modules);
}

#ifdef GCWINNT
/*
 * Validate one answer in the no go modules editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x0041177E.
 */
#else
/*
 * Validate one answer in the no go modules editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:1ADC.
 */
#endif
int validate_no_go_modules(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the no go modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00411791.
 */
void finish_no_go_modules(short save)
#else
/*
 * Finish the no go modules editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:1AF9.
 */
void finish_no_go_modules(int save)
#endif
{
    int i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        for (i = 0; i < 20; i++) {
            fsdfxt(i, system_config->no_go_modules[i], 25);
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM5e;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit the switch-module macros.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00411827.
 */
#else
/*
 * Edit the switch-module macros.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:1BB2.
 */
#endif
void edit_module_switches(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *cmds[20];
    char *refs[20];
#endif
    int   i;
#ifndef GCWINNT
    char *cmd[20];
    char *ref[20];
#endif

    for (i = 0; i < 20; i++) {
        if (message_number == EDTSWMC1) {
#ifdef GCWINNT
            cmds[i] = system_config->swm[0].cmd[i];
            refs[i] = system_config->swm[0].ref[i];
#else
            cmd[i] = system_config->swmc[i];
            ref[i] = system_config->swmd[i];
#endif
        } else {
#ifdef GCWINNT
            cmds[i] = system_config->swm[1].cmd[i];
            refs[i] = system_config->swm[1].ref[i];
#else
            cmd[i] = system_config->swmc21[i];
            ref[i] = system_config->swmd21[i];
#endif
        }
    }
    fsdroom(message_number, switches_template, answer_mode);
#ifdef GCWINNT
    sprintf(vdatmp, switches_answer_format, message_number == EDTSWMC1 ? "1st" : "2nd", 0, cmds[0],
            0, refs[0], 0, cmds[1], 0, refs[1], 0, cmds[2], 0, refs[2], 0, cmds[3], 0, refs[3], 0,
            cmds[4], 0, refs[4], 0, cmds[5], 0, refs[5], 0, cmds[6], 0, refs[6], 0, cmds[7], 0,
            refs[7], 0, cmds[8], 0, refs[8], 0, cmds[9], 0, refs[9], 0, cmds[10], 0, refs[10], 0,
            cmds[11], 0, refs[11], 0, cmds[12], 0, refs[12], 0, cmds[13], 0, refs[13], 0, cmds[14],
            0, refs[14], 0, cmds[15], 0, refs[15], 0, cmds[16], 0, refs[16], 0, cmds[17], 0,
            refs[17], 0, cmds[18], 0, refs[18], 0, cmds[19], 0, refs[19], 0);
#else
    sprintf(vdatmp, switches_answer_format, message_number == EDTSWMC1 ? "1st" : "2nd", 0, cmd[0],
            0, ref[0], 0, cmd[1], 0, ref[1], 0, cmd[2], 0, ref[2], 0, cmd[3], 0, ref[3], 0, cmd[4],
            0, ref[4], 0, cmd[5], 0, ref[5], 0, cmd[6], 0, ref[6], 0, cmd[7], 0, ref[7], 0, cmd[8],
            0, ref[8], 0, cmd[9], 0, ref[9], 0, cmd[10], 0, ref[10], 0, cmd[11], 0, ref[11], 0,
            cmd[12], 0, ref[12], 0, cmd[13], 0, ref[13], 0, cmd[14], 0, ref[14], 0, cmd[15], 0,
            ref[15], 0, cmd[16], 0, ref[16], 0, cmd[17], 0, ref[17], 0, cmd[18], 0, ref[18], 0,
            cmd[19], 0, ref[19], 0);
#endif
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
#ifdef GCWINNT
    fsdscb->flddat->flags |= FFFAVD;
#else
    fsdscb->flddat[0].flags |= FFFAVD;
#endif
    fsdego(validate_module_switches, finish_module_switches);
}

#ifdef GCWINNT
/*
 * Validate one answer in the module switches editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00411A13.
 */
#else
/*
 * Validate one answer in the module switches editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:1E88.
 */
#endif
int validate_module_switches(int field_number, char *answer)
{
    char *ptr;

#ifdef GCWINNT
    if (!(field_number % 2)) {
#else
    if (field_number % 2 == 0) {
#endif
        ptr = strstr(answer, "%s");
#ifdef GCWINNT
        if (ptr && strstr(ptr + 2, "%s")) {
            stzcpy(fsdemg, "Only one '%s' allowed per Macro Definition!", 80);
            return (-3);
#else
        if (ptr != NULL) {
            ptr = strstr(ptr + 2, "%s");
            if (ptr != NULL) {
                stzcpy(fsdemg, "Only one '%s' allowed per Macro Definition!", 80);
                return (-3);
            }
#endif
        }
    }
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the module switches editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00411A81.
 */
void finish_module_switches(short save)
#else
/*
 * Finish the module switches editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:1F12.
 */
void finish_module_switches(int save)
#endif
{
#ifdef GCWINNT
    char field_number;
#else
    char fld;
#endif
    char i;

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, scratch_buffer, 4);
#ifdef GCWINNT
        for (field_number = 1, i = 0; field_number < 41; field_number++) {
#else
        fld = 1;
        i = 0;
        while (fld < 41) {
#endif
            if (sameas(scratch_buffer, "1st")) {
#ifdef GCWINNT
                fsdfxt(field_number++, system_config->swm[0].cmd[i], 10);
                fsdfxt(field_number, system_config->swm[0].ref[i++], 20);
#else
                fsdfxt(fld++, system_config->swmc[i], 10);
                fsdfxt(fld, system_config->swmd[i++], 20);
#endif
            } else {
#ifdef GCWINNT
                fsdfxt(field_number++, system_config->swm[1].cmd[i], 10);
                fsdfxt(field_number, system_config->swm[1].ref[i++], 20);
#else
                fsdfxt(fld++, system_config->swmc21[i], 10);
                fsdfxt(fld, system_config->swmd21[i++], 20);
#endif
            }
#ifndef GCWINNT
            fld = fld + 1;
#endif
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM6f;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit an audit trail comment.
 * Message_number selects the message/screen; answer_mode selects the answer mode; txt supplies
 * the message text.
 * Original address: 0x00411BDA.
 */
void edit_audit_comment(int message_number, int answer_mode, char *txt)
#else
/*
 * Edit an audit trail comment.
 * Message_number selects the message/screen; answer_mode selects the answer mode; ansbuf
 * supplies the editor answers.
 * Original address: 03:20A5.
 */
void edit_audit_comment(int message_number, int answer_mode, char *ansbuf)
#endif
{
#ifdef GCWINNT

#endif
    fsdroom(message_number, comment_template, answer_mode);
#ifdef GCWINNT
    memset(vdatmp, 0, vdasiz);
    fsdapr(txt, max_announcement_size, vdatmp);
#else
    setmem(vdatmp, vdasiz, 0);
    fsdapr(ansbuf, max_announcement_size, vdatmp);
#endif
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_audit_comment, finish_audit_comment);
}

#ifdef GCWINNT
/*
 * Validate one answer in the audit comment editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00411C50.
 */
#else
/*
 * Validate one answer in the audit comment editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:2140.
 */
#endif
int validate_audit_comment(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the audit comment editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00411C63.
 */
void finish_audit_comment(short save)
#else
/*
 * Finish the audit comment editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:215D.
 */
void finish_audit_comment(int save)
#endif
{
#ifdef GCWINNT
    char *block;
#else
    char *blk;
#endif

    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
    setmbk(message_block);
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOADD);
    } else {
#ifdef GCWINNT
        memset(vdatmp, 0, vdasiz);
#else
        setmem(vdatmp, vdasiz, 0);
#endif
        fsdfxt(0, vdatmp, 33);
        fsdfxt(1, vdatmp + 100, 63);
        write_audit_comment(vdatmp, vdatmp + 100);
    }
    rstmbk();
#ifdef GCWINNT
    block = shared_editor_buffer(current_user->userid);
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    blk = shared_editor_buffer(current_user);
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Write a comment to the audit trail.
 * Line1 supplies the first audit line; line2 supplies the second audit line.
 * Original address: 0x00411D53.
 */
#else
/*
 * Write a comment to the audit trail.
 * Line1 supplies the first audit line; line2 supplies the second audit line.
 * Original address: 03:22BB.
 */
#endif
void write_audit_comment(char *line1, char *line2)
{
#ifdef GCWINNT

    if (!*line2) {
        shocst(line1, "FU: Comment made by: %s", usaptr);
        sprintf("FU: Comment made by: %s", usaptr->userid);
        append_audit_log(line1, message_scratch);
#else
    if (*line2 == '\0') {
        fulog(line1, "FU: Comment made by: %s", usaptr->userid);
#endif
    } else {
#ifdef GCWINNT
        shocst(line1, line2);
        shocst("FU: Above comment made by:", usaptr->userid);
        append_audit_log("FU: Above comment made by:", usaptr->userid);
#else
        fulog(line1, line2);
        fulog("FU: Above comment made by:", usaptr->userid);
#endif
    }
    prfmsg(AUDADD);
}

#ifdef GCWINNT
/*
 * Edit a user's preferences.
 * Message_number selects the message/screen; uid identifies the user; answer_mode selects the
 * answer mode; psw supplies the password.
 * Original address: 0x00411DDD.
 */
char edit_preferences(int message_number, char *uid, char answer_mode, char *psw)
#else
/*
 * Edit a user's preferences.
 * Message_number selects the message/screen; userid identifies the user; set_password permits a
 * password change; ansbuf supplies the editor answers.
 * Original address: 03:232B.
 */
char edit_preferences(int message_number, char *userid, char set_password, char *ansbuf)
#endif
{
#ifdef GCWINNT
    char result;
#else
    char ok;
#endif
    long flags;

#ifdef GCWINNT
    result = 0;
    if (select_user(uid, 0) >= 0) {
        dfaSetBlk(settings_db);
        dfaAcqEQ(settings_record, uid, 0);
        dfaRstBlk();
#else
    ok = 0;
    if (select_user(userid, 0) >= 0) {
        setbtv(settings_db);
        acqbtv(settings_record, userid, 0);
        rstbtv();
#endif
        stzcpy(edited_nickname, other_user->nickname, 50);
        stzcpy(edited_tagline, other_user->tagline, 50);
        stzcpy(edited_logon_message, settings_record->logon_message, 75);
        stzcpy(edited_logoff_message, settings_record->logoff_message, 75);
#ifdef GCWINNT
        stzcpy(edited_password, answer_mode ? othuap->psword : "", 10);
#else
        stzcpy(edited_password, set_password ? othuap->psword : "", 10);
#endif
        if (!other_user->page_forward_mode) {
            strcpy(edited_page_mode, "ASK");
        } else {
            strcpy(edited_page_mode, other_user->page_forward_mode == 1 ? "ALWAYS" : text_off);
        }
        flags = other_user->flags;
        stpans(edited_nickname);
        stpans(edited_tagline);
        stpans(edited_logon_message);
        stpans(edited_logoff_message);
        fsdroom(message_number, preferences_template, 1);
#ifdef GCWINNT
        memset(vdatmp, 0, vdasiz);
        sprintf(vdatmp, preferences_answer_format, uid, 0, edited_nickname, 0, edited_tagline, 0,
#else
        setmem(vdatmp, vdasiz, 0);
        sprintf(vdatmp, preferences_answer_format, userid, 0, edited_nickname, 0, edited_tagline, 0,
#endif
                flags & UF_LONON ? text_yes : text_no, 0, flags & UF_LONPRV ? text_no : text_yes, 0,
                settings_record->logon_message, 0, flags & UF_LOFON ? text_yes : text_no, 0,
                flags & UF_LOFPRV ? text_no : text_yes, 0, settings_record->logoff_message, 0,
                flags & UF_NOFUGS ? text_no : text_yes, 0, edited_page_mode, 0,
                othuap->usrprf & PRFLIN ? "LINE" : "FSE", 0, edited_password, 0, "", 0, "", 0);
#ifdef GCWINNT
        fsdapr(psw, max_announcement_size, vdatmp);
#else
        fsdapr(ansbuf, max_announcement_size, vdatmp);
#endif
        fsdbkg(getasc(fsdusr->tmpmsg));
        fsdscb->flddat->flags |= FFFAVD;
        if (edited_password[0]) {
            fsdscb->flddat[12].flags |= FFFAVD;
        }
        fsdego(validate_preferences, finish_preferences);
#ifdef GCWINNT
        result = 1;
#else
        ok = 1;
#endif
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Validate one answer in the preferences editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x004120C6.
 */
#else
/*
 * Validate one answer in the preferences editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:270D.
 */
#endif
int validate_preferences(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the preferences editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x004120D9.
 */
void finish_preferences(short save)
#else
/*
 * Finish the preferences editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:272A.
 */
void finish_preferences(int save)
#endif
{
#ifndef GCWINNT
    int   online;
    char *blk;
    char  newpsw[10];
    char  vfypsw[10];
#endif
    char  ok;
#ifdef GCWINNT
    int   status;
    char  psw1[12];
    char  psw2[12];
    char *block;
#endif

    ok = 1;
    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
    setmbk(message_block);
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, scratch_buffer, 30);
#ifdef GCWINNT
        status = select_user(scratch_buffer, 0);
        if (status >= 0) {
#else
        online = select_user(scratch_buffer, 0);
        if (online >= 0) {
#endif
            memcpy(&acctmp, othuap, sizeof(struct usracc));
#ifdef GCWINNT
            status = onsysn(scratch_buffer, 1);
#else
            online = onsysn(scratch_buffer, 1);
#endif
            fsdfxt(1, other_user->nickname, 50);
            fsdfxt(2, other_user->tagline, 50);
            fsdfxt(3, scratch_buffer, 4);
            if (sameas(scratch_buffer, text_no)) {
                other_user->flags &= ~UF_LONON;
            } else {
                other_user->flags |= UF_LONON;
            }
            fsdfxt(4, scratch_buffer, 4);
            if (sameas(scratch_buffer, text_no)) {
                other_user->flags |= UF_LONPRV;
            } else {
                other_user->flags &= ~UF_LONPRV;
            }
            fsdfxt(5, edited_logon_message, 75);
            fsdfxt(6, scratch_buffer, 4);
            if (sameas(scratch_buffer, text_no)) {
                other_user->flags &= ~UF_LOFON;
            } else {
                other_user->flags |= UF_LOFON;
            }
            fsdfxt(7, scratch_buffer, 4);
            if (sameas(scratch_buffer, text_no)) {
                other_user->flags |= UF_LOFPRV;
            } else {
                other_user->flags &= ~UF_LOFPRV;
            }
            fsdfxt(8, edited_logoff_message, 75);
            fsdfxt(9, scratch_buffer, 4);
            if (sameas(scratch_buffer, text_no)) {
                other_user->flags |= UF_NOFUGS;
            } else {
                other_user->flags &= ~UF_NOFUGS;
            }
            fsdfxt(10, scratch_buffer, 7);
            if (sameas(scratch_buffer, "ASK")) {
                other_user->page_forward_mode = 0;
            } else if (sameas(scratch_buffer, text_off)) {
                other_user->page_forward_mode = 2;
            } else {
                other_user->page_forward_mode = 1;
            }
            fsdfxt(11, scratch_buffer, 5);
            if (sameas(scratch_buffer, "FSE")) {
                acctmp.usrprf &= ~PRFLIN;
            } else {
                acctmp.usrprf |= PRFLIN;
            }
            fsdfxt(12, edited_password, 10);
#ifdef GCWINNT
            fsdfxt(13, psw1, 10);
            fsdfxt(14, psw2, 10);
            if (edited_password[0] || psw1[0] || psw2[0]) {
#else
            fsdfxt(13, newpsw, 10);
            fsdfxt(14, vfypsw, 10);
            if (edited_password[0] || newpsw[0] || vfypsw[0]) {
#endif
                if (sameas(edited_password, acctmp.psword)) {
#ifdef GCWINNT
                    if (sameas(psw1, psw2)) {
                        if (psw1[0]) {
                            stzcpy(acctmp.psword, psw1, 10);
#else
                    if (sameas(newpsw, vfypsw)) {
                        if (newpsw[0]) {
                            stzcpy(acctmp.psword, newpsw, 10);
#endif
                        }
                    } else {
                        prfmsg(PREFOK2);
                        ok = 0;
                    }
                } else {
                    prfmsg(PREFOK3);
                    ok = 0;
                }
            }
            save_user_settings(other_user, edited_logon_message, edited_logoff_message, NULL, 0);
#ifdef GCWINNT
            if (!status) {
                dfaSetBlk(accbb);
                dfaUpdate(&acctmp);
                dfaRstBlk();
#else
            if (online == 0) {
                setbtv(accbb);
                updbtv(&acctmp);
                rstbtv();
#endif
            } else {
                memcpy(othuap, &acctmp, sizeof(struct usracc));
            }
            if (ok) {
                prfmsg(PREFOK1);
            }
        }
    }
    rstmbk();
#ifdef GCWINNT
    block = shared_editor_buffer(current_user->userid);
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    blk = shared_editor_buffer(current_user);
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit a user's macros.
 * Message_number selects the message/screen; answer_mode selects the answer mode; grp selects
 * the macro group.
 * Original address: 0x00412510.
 */
void edit_macros(int message_number, int answer_mode, char *grp)
#else
/*
 * Edit a user's macros.
 * Message_number selects the message/screen; answer_mode selects the answer mode; ansbuf
 * supplies the editor answers.
 * Original address: 03:2D26.
 */
void edit_macros(int message_number, int answer_mode, char *ansbuf)
#endif
{
#ifdef GCWINNT
    int first;
#else
    int i;
#endif

#ifdef GCWINNT
    first = 0;
    if (message_number != EDTMAC1) {
        first += 12;
    }
#else
    i = message_number == EDTMAC1 ? 0 : 12;
#endif
    fsdroom(message_number, macros_template, answer_mode);
#ifdef GCWINNT
    sprintf(vdatmp, macros_answer_format, usaptr, 0, !first ? "1st" : "2nd", 0, " ~", 0,
            macro_record->name[first], 0, macro_record->def[first], 0,
            (macro_record->name + 1)[first], 0, (macro_record->def + 1)[first], 0,
            (macro_record->name + 2)[first], 0, (macro_record->def + 2)[first], 0,
            (macro_record->name + 3)[first], 0, (macro_record->def + 3)[first], 0,
            (macro_record->name + 4)[first], 0, (macro_record->def + 4)[first], 0,
            (macro_record->name + 5)[first], 0, (macro_record->def + 5)[first], 0,
            (macro_record->name + 6)[first], 0, (macro_record->def + 6)[first], 0,
            (macro_record->name + 7)[first], 0, (macro_record->def + 7)[first], 0,
            (macro_record->name + 8)[first], 0, (macro_record->def + 8)[first], 0,
            (macro_record->name + 9)[first], 0, (macro_record->def + 9)[first], 0,
            (macro_record->name + 10)[first], 0, (macro_record->def + 10)[first], 0,
            (macro_record->name + 11)[first], 0, (macro_record->def + 11)[first], 0);
    fsdapr(grp, max_announcement_size, vdatmp);
#else
    sprintf(vdatmp, macros_answer_format, usaptr->userid, 0, i == 0 ? "1st" : "2nd", 0, " ~", 0,
            macro_record->name[i], 0, macro_record->text[i], 0, macro_record->name[i + 1], 0,
            macro_record->text[i + 1], 0, macro_record->name[i + 2], 0, macro_record->text[i + 2],
            0, macro_record->name[i + 3], 0, macro_record->text[i + 3], 0,
            macro_record->name[i + 4], 0, macro_record->text[i + 4], 0, macro_record->name[i + 5],
            0, macro_record->text[i + 5], 0, macro_record->name[i + 6], 0,
            macro_record->text[i + 6], 0, macro_record->name[i + 7], 0, macro_record->text[i + 7],
            0, macro_record->name[i + 8], 0, macro_record->text[i + 8], 0,
            macro_record->name[i + 9], 0, macro_record->text[i + 9], 0, macro_record->name[i + 10],
            0, macro_record->text[i + 10], 0, macro_record->name[i + 11], 0,
            macro_record->text[i + 11], 0);
    fsdapr(ansbuf, max_announcement_size, vdatmp);
#endif
    fsdbkg(getasc(fsdusr->tmpmsg));
#ifdef GCWINNT
    fsdscb->flddat->flags |= FFFAVD;
#else
    fsdscb->flddat[0].flags |= FFFAVD;
#endif
    fsdscb->flddat[1].flags |= FFFAVD;
    fsdscb->flddat[2].flags |= FFFAVD;
    fsdego(validate_macros, finish_macros);
}

#ifdef GCWINNT
/*
 * Validate one answer in the macros editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00412711.
 */
#else
/*
 * Validate one answer in the macros editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:3128.
 */
#endif
int validate_macros(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the macros editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00412724.
 */
void finish_macros(short save)
#else
/*
 * Finish the macros editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:3145.
 */
void finish_macros(int save)
#endif
{
#ifdef GCWINNT
    char  owner[32];
    int   exists;
    int   slot;
    int   field_number;
    char *block;
#else
    int   i;
    int   j;
    char *blk;
    int   found;
    char  userid[30];
#endif

    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
    setmbk(message_block);
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
#ifdef GCWINNT
        fsdfxt(0, owner, 30);
#else
        fsdfxt(0, userid, 30);
#endif
        fsdfxt(1, scratch_buffer, 5);
#ifdef GCWINNT
        dfaSetBlk(macros_db);
        memset(macro_record, 0, sizeof(struct fu_macro));
        stzcpy(macro_record->userid, owner, 30);
        exists = dfaAcqEQ(macro_record, owner, 0);
        slot = 0;
        if (!sameas(scratch_buffer, "1st")) {
            slot += 12;
#else
        setbtv(macros_db);
        setmem(macro_record, sizeof(struct fu_macro), 0);
        stzcpy(macro_record->userid, userid, 30);
        found = acqbtv(macro_record, userid, 0);
        j = sameas(scratch_buffer, "1st") ? 0 : 12;
        for (i = 3; i < 27; i++) {
            fsdfxt(i++, macro_record->name[j], 5);
            fsdfxt(i, macro_record->text[j++], 66);
#endif
        }
#ifdef GCWINNT
        for (field_number = 3; field_number < 27; field_number++) {
            fsdfxt(field_number++, macro_record->name[slot], 5);
            fsdfxt(field_number, macro_record->def[slot++], 66);
#else
        for (i = 0; i < 24; i++) {
            stzcpy(current_user->macro_names[i], macro_record->name[i], 5);
#endif
        }
#ifdef GCWINNT
        for (field_number = 0; field_number < 24; field_number++) {
            stzcpy(current_user->macro_names[field_number], macro_record->name[field_number], 5);
        }
        if (exists) {
            dfaUpdate(macro_record);
#else
        if (found != 0) {
            updbtv(macro_record);
#endif
            prf("\rMacros updated!\r");
        } else {
#ifdef GCWINNT
            dfaInsert(macro_record);
#else
            insbtv(macro_record);
#endif
            prf("\rMacros added!\r");
        }
#ifdef GCWINNT
        dfaRstBlk();
#else
        rstbtv();
#endif
    }
    rstmbk();
#ifdef GCWINNT
    block = shared_editor_buffer(current_user->userid);
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    blk = shared_editor_buffer(current_user);
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit system configuration, screen 1.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x004128E6.
 */
#else
/*
 * Edit system configuration, screen 1.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:33D3.
 */
#endif
void edit_config_page_1(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *ynadult;
    char *ynminor;
    char *lulstt;
#else
    char *pwdonl;
    char *mkeinv;
    char *audmod;
#endif

#ifdef GCWINNT
    if (system_config->flags & CF_HIDEPSW) {
        ynadult = text_no;
    } else {
        ynadult = text_yes;
    }
    if (system_config->flags & CF_MKEYINV) {
        ynminor = text_yes;
    } else {
        ynminor = text_no;
    }
    lulstt = system_config->flags & CF_AUDON ? text_on : text_off;
#else
    pwdonl = system_config->flags & CF_HIDEPSW ? text_no : text_yes;
    mkeinv = system_config->flags & CF_MKEYINV ? text_yes : text_no;
    audmod = system_config->flags & CF_AUDON ? text_on : text_off;
#endif
    fsdroom(message_number, config_1_template, answer_mode);
#ifdef GCWINNT
    sprintf(vdatmp, config_1_answer_format, system_config->master_key, 0, ynadult, 0,
            system_config->logon_invisible_key, 0, ynminor, 0, system_config->see_invisible_key, 0,
            lulstt, 0, system_config->audit_key, 0, spr("%d", system_config->adult_age), 0,
#else
    sprintf(vdatmp, config_1_answer_format, system_config->master_key, 0, pwdonl, 0,
            system_config->logon_invisible_key, 0, mkeinv, 0, system_config->see_invisible_key, 0,
            audmod, 0, system_config->audit_key, 0, spr("%d", system_config->adult_age), 0,
#endif
            system_config->adult_age_key, 0, system_config->refused_adult_class, 0,
            system_config->minor_age_key, 0, system_config->refused_minor_class, 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_config_page_1, finish_config_page_1);
}

#ifdef GCWINNT
/*
 * Validate one answer in the config page 1 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00412A2C.
 */
#else
/*
 * Validate one answer in the config page 1 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:35F9.
 */
#endif
int validate_config_page_1(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the config page 1 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00412A3F.
 */
void finish_config_page_1(short save)
#else
/*
 * Finish the config page 1 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:3616.
 */
void finish_config_page_1(int save)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, system_config->master_key, 16);
        fsdfxt(1, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags &= ~CF_HIDEPSW;
        } else {
            system_config->flags |= CF_HIDEPSW;
        }
        fsdfxt(2, system_config->logon_invisible_key, 16);
        fsdfxt(3, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_MKEYINV;
        } else {
            system_config->flags &= ~CF_MKEYINV;
        }
        fsdfxt(4, system_config->see_invisible_key, 16);
        fsdfxt(5, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_on)) {
            system_config->flags |= CF_AUDON;
        } else {
            system_config->flags &= ~CF_AUDON;
        }
        fsdfxt(6, system_config->audit_key, 16);
        fsdfxt(7, scratch_buffer, 4);
        system_config->adult_age = atol(scratch_buffer);
        fsdfxt(8, system_config->adult_age_key, 16);
        fsdfxt(9, system_config->refused_adult_class, 9);
        fsdfxt(10, system_config->minor_age_key, 16);
        fsdfxt(11, system_config->refused_minor_class, 9);
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM7b;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit system configuration, screen 2.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00412C29.
 */
#else
/*
 * Edit system configuration, screen 2.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:392A.
 */
#endif
void edit_config_page_2(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *onofst;
#else
    char *lulmod;
#endif

#ifdef GCWINNT
    if (system_config->flags & CF_LULDIS) {
        onofst = text_disabled;
    } else if (system_config->flags & CF_LULON) {
        onofst = text_on;
    } else {
        onofst = text_off;
    }
#else
    lulmod = system_config->flags & CF_LULDIS  ? text_disabled
             : system_config->flags & CF_LULON ? text_on
                                               : text_off;
#endif
    fsdroom(message_number, config_2_template, answer_mode);
    sprintf(vdatmp, config_2_answer_format, system_config->postal_code_key, 0,
            system_config->sysop_flag_key, 0, system_config->go_ask_key, 0,
            system_config->copy_password_key, 0, system_config->page_override_key, 0,
#ifdef GCWINNT
            system_config->sysop_info_key, 0, system_config->staff_info_key, 0, onofst, 0,
#else
            system_config->sysop_info_key, 0, system_config->staff_info_key, 0, lulmod, 0,
#endif
            system_config->logon_user_list_key, 0, system_config->no_suspension_key, 0,
            system_config->no_broadcast_key, 0, system_config->no_input_lock_key, 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_config_page_2, finish_config_page_2);
}

#ifdef GCWINNT
/*
 * Validate one answer in the config page 2 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00412D4E.
 */
#else
/*
 * Validate one answer in the config page 2 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:3B0D.
 */
#endif
int validate_config_page_2(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the config page 2 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00412D61.
 */
void finish_config_page_2(short save)
#else
/*
 * Finish the config page 2 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:3B2A.
 */
void finish_config_page_2(int save)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, system_config->postal_code_key, 16);
        fsdfxt(1, system_config->sysop_flag_key, 16);
        fsdfxt(2, system_config->go_ask_key, 16);
        fsdfxt(3, system_config->copy_password_key, 16);
        fsdfxt(4, system_config->page_override_key, 16);
        fsdfxt(5, system_config->sysop_info_key, 16);
        fsdfxt(6, system_config->staff_info_key, 16);
        fsdfxt(7, scratch_buffer, 9);
        if (sameas(scratch_buffer, text_disabled)) {
            system_config->flags |= CF_LULDIS;
        } else {
            system_config->flags &= ~CF_LULDIS;
            if (sameas(scratch_buffer, text_on)) {
                system_config->flags |= CF_LULON;
            } else {
                system_config->flags &= ~CF_LULON;
            }
        }
        fsdfxt(8, system_config->logon_user_list_key, 16);
        fsdfxt(9, system_config->no_suspension_key, 16);
        fsdfxt(10, system_config->no_broadcast_key, 16);
        fsdfxt(11, system_config->no_input_lock_key, 16);
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM7b;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit system configuration, screen 3.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00412F2B.
 */
#else
/*
 * Edit system configuration, screen 3.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:3DC3.
 */
#endif
void edit_config_page_3(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *lonstt;
    char *lofstt;
    char *yn1;
#else
    char *lonmod;
    char *lofmod;
    char *nocsll;
#endif

#ifdef GCWINNT
    if (system_config->flags & CF_LONDIS) {
        lonstt = text_disabled;
    } else if (system_config->flags & CF_LONON) {
        lonstt = text_on;
    } else {
        lonstt = text_off;
    }
    if (system_config->flags & CF_LOFDIS) {
        lofstt = text_disabled;
    } else if (system_config->flags & CF_LOFON) {
        lofstt = text_on;
    } else {
        lofstt = text_off;
    }
    yn1 = system_config->flags & CF_NOCSLL ? text_yes : text_no;
#else
    lonmod = system_config->flags & CF_LONDIS  ? text_disabled
             : system_config->flags & CF_LONON ? text_on
                                               : text_off;
    lofmod = system_config->flags & CF_LOFDIS  ? text_disabled
             : system_config->flags & CF_LOFON ? text_on
                                               : text_off;
    nocsll = system_config->flags & CF_NOCSLL ? text_yes : text_no;
#endif
    fsdroom(message_number, config_3_template, answer_mode);
    sprintf(vdatmp, config_3_answer_format, spr("%d", system_config->max_waiting_fugrams), 0,
            spr("%d", system_config->fugram_expiry_days), 0, system_config->force_message_key, 0,
#ifdef GCWINNT
            system_config->toggle_globals_key, 0, lonstt, 0, system_config->private_logon_key, 0,
            system_config->default_logon_message, 0, lofstt, 0, system_config->private_logoff_key,
            0, system_config->default_logoff_message, 0, yn1, 0);
#else
            system_config->toggle_globals_key, 0, lonmod, 0, system_config->private_logon_key, 0,
            system_config->default_logon_message, 0, lofmod, 0, system_config->private_logoff_key,
            0, system_config->default_logoff_message, 0, nocsll, 0);
#endif
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_config_page_3, finish_config_page_3);
}

#ifdef GCWINNT
/*
 * Validate one answer in the config page 3 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x004130A2.
 */
#else
/*
 * Validate one answer in the config page 3 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:4030.
 */
#endif
int validate_config_page_3(int field_number, char *answer)
{
#ifdef GCWINNT

#endif
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the config page 3 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x004130B5.
 */
void finish_config_page_3(short save)
#else
/*
 * Finish the config page 3 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:404D.
 */
void finish_config_page_3(int save)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, scratch_buffer, 3);
        system_config->max_waiting_fugrams = atol(scratch_buffer);
        fsdfxt(1, scratch_buffer, 4);
        system_config->fugram_expiry_days = atol(scratch_buffer);
        fsdfxt(2, system_config->force_message_key, 16);
        fsdfxt(3, system_config->toggle_globals_key, 16);
        fsdfxt(4, scratch_buffer, 9);
        if (sameas(scratch_buffer, text_disabled)) {
            system_config->flags |= CF_LONDIS;
        } else {
            system_config->flags &= ~CF_LONDIS;
            if (sameas(scratch_buffer, text_on)) {
                system_config->flags |= CF_LONON;
            } else {
                system_config->flags &= ~CF_LONON;
            }
        }
        fsdfxt(5, system_config->private_logon_key, 16);
        fsdfxt(6, system_config->default_logon_message, 75);
        fsdfxt(7, scratch_buffer, 9);
        if (sameas(scratch_buffer, text_disabled)) {
            system_config->flags |= CF_LOFDIS;
        } else {
            system_config->flags &= ~CF_LOFDIS;
            if (sameas(scratch_buffer, text_on)) {
                system_config->flags |= CF_LOFON;
            } else {
                system_config->flags &= ~CF_LOFON;
            }
        }
        fsdfxt(8, system_config->private_logoff_key, 16);
        fsdfxt(9, system_config->default_logoff_message, 75);
        fsdfxt(10, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_NOCSLL;
        } else {
            system_config->flags &= ~CF_NOCSLL;
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM7b;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit system configuration, screen 4.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x004132F2.
 */
#else
/*
 * Edit system configuration, screen 4.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:440E.
 */
#endif
void edit_config_page_4(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *yn1;
    char *yn2;
    char *stt1;
    char *stt2;
    char *yn3;
#else
    char *mhsmai;
    char *isidpa;
    char *bsymod;
    char *invmod;
    char *rctmas;
#endif

#ifdef GCWINNT
    if (system_config->flags & CF_MHSMAIL) {
        yn1 = text_yes;
    } else {
        yn1 = text_no;
    }
    if (system_config->flags & CF_ISIDPAG) {
        yn2 = text_yes;
    } else {
        yn2 = text_no;
    }
    stt1 = system_config->flags & CF_BSYDIS  ? text_disabled
           : system_config->flags & CF_BSYON ? text_on
                                             : text_off;
    stt2 = system_config->flags & CF_INVDIS  ? text_disabled
           : system_config->flags & CF_INVON ? text_on
                                             : text_off;
    yn3 = system_config->flags & CF_RCTMAST ? text_yes : text_no;
#else
    mhsmai = system_config->flags & CF_MHSMAIL ? text_yes : text_no;
    isidpa = system_config->flags & CF_ISIDPAG ? text_yes : text_no;
    bsymod = system_config->flags & CF_BSYDIS  ? text_disabled
             : system_config->flags & CF_BSYON ? text_on
                                               : text_off;
    invmod = system_config->flags & CF_INVDIS  ? text_disabled
             : system_config->flags & CF_INVON ? text_on
                                               : text_off;
    rctmas = system_config->flags & CF_RCTMAST ? text_yes : text_no;
#endif
    fsdroom(message_number, config_4_template, answer_mode);
    sprintf(vdatmp, config_4_answer_format, system_config->registry_description, 0,
#ifdef GCWINNT
            system_config->email_subject, 0, yn1, 0, yn2, 0, stt1, 0, stt2, 0,
            spr("%d", system_config->max_recent_callers), 0, yn3, 0,
#else
            system_config->email_subject, 0, mhsmai, 0, isidpa, 0, bsymod, 0, invmod, 0,
            spr("%d", system_config->max_recent_callers), 0, rctmas, 0,
#endif
            spr("%d", system_config->max_file_edit_size), 0,
            spr("%d", system_config->shared_editor_count), 0,
            spr("%d", system_config->shared_editor_size), 0);
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_config_page_4, finish_config_page_4);
}

#ifdef GCWINNT
/*
 * Validate one answer in the config page 4 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x004134B1.
 */
#else
/*
 * Validate one answer in the config page 4 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:46EC.
 */
#endif
int validate_config_page_4(int field_number, char *answer)
{
    char ok;

    ok = 1;
    switch (field_number) {
    case 6:
#ifdef GCWINNT
        ok = validate_number_range(10, 5000, answer);
#else
        ok = validate_number_range(10L, 5000L, answer);
#endif
        break;
    case 8:
#ifdef GCWINNT
        ok = validate_number_range(560, 32720, answer);
#else
        ok = validate_number_range(560L, 32720L, answer);
#endif
        break;
    case 9:
#ifdef GCWINNT
        ok = validate_number_range(0, 256, answer);
#else
        ok = validate_number_range(0L, 256L, answer);
#endif
        break;
    case 10:
#ifdef GCWINNT
        ok = validate_number_range(1800, 4000, answer);
#else
        ok = validate_number_range(1800L, 4000L, answer);
#endif
        break;
    }
    if (!ok) {
        return (-3);
    }
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the config page 4 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00413537.
 */
void finish_config_page_4(short save)
#else
/*
 * Finish the config page 4 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:4783.
 */
void finish_config_page_4(int save)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, system_config->registry_description, 25);
        fsdfxt(1, system_config->email_subject, 51);
        fsdfxt(2, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_MHSMAIL;
        } else {
            system_config->flags &= ~CF_MHSMAIL;
        }
        fsdfxt(3, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_ISIDPAG;
        } else {
            system_config->flags &= ~CF_ISIDPAG;
        }
        fsdfxt(4, scratch_buffer, 9);
        if (sameas(scratch_buffer, text_disabled)) {
            system_config->flags |= CF_BSYDIS;
        } else {
            system_config->flags &= ~CF_BSYDIS;
            if (sameas(scratch_buffer, text_on)) {
                system_config->flags |= CF_BSYON;
            } else {
                system_config->flags &= ~CF_BSYON;
            }
        }
        fsdfxt(5, scratch_buffer, 9);
        if (sameas(scratch_buffer, text_disabled)) {
            system_config->flags |= CF_INVDIS;
        } else {
            system_config->flags &= ~CF_INVDIS;
            if (sameas(scratch_buffer, text_on)) {
                system_config->flags |= CF_INVON;
            } else {
                system_config->flags &= ~CF_INVON;
            }
        }
        fsdfxt(6, scratch_buffer, 5);
        system_config->max_recent_callers = atol(scratch_buffer);
        fsdfxt(7, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_RCTMAST;
        } else {
            system_config->flags &= ~CF_RCTMAST;
        }
        fsdfxt(8, scratch_buffer, 6);
        system_config->max_file_edit_size = atol(scratch_buffer);
        if (system_config->max_file_edit_size != max_file_edit_size) {
            prfmsg(CNFWARN, 43);
        }
        fsdfxt(9, scratch_buffer, 4);
        system_config->shared_editor_count = atol(scratch_buffer);
        if (system_config->shared_editor_count != editor_count) {
            prfmsg(CNFWARN, 44);
        }
        fsdfxt(10, scratch_buffer, 5);
        system_config->shared_editor_size = atol(scratch_buffer);
        if (system_config->shared_editor_size != editor_size) {
            prfmsg(CNFWARN, 45);
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM7b;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit system configuration, screen 5.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00413844.
 */
#else
/*
 * Edit system configuration, screen 5.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:4CB6.
 */
#endif
void edit_config_page_5(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *yn1;
    char *yn2;
    char *paytyp1;
    char *unit1;
    char *unit2;
    char *paytyp2;
    char *yn3;
    char *yn4;
#else
    char *extfnp;
    char *extfns;
    char *ctxfty;
    char *ctscty;
    char *dtscty;
    char *csctyp;
    char *ctsame;
    char *dtsame;
#endif

#ifdef GCWINNT
    if (system_config->flags & CF_EXTFUNP) {
        yn1 = text_yes;
    } else {
        yn1 = text_no;
    }
    if (system_config->flags & CF_EXTFUNS) {
        yn2 = text_yes;
    } else {
        yn2 = text_no;
    }
    paytyp1 = system_config->flags & CF_CTPAID ? text_paid : text_free;
    unit1 = system_config->flags & CF_CTCRD ? text_creds : text_days;
    unit2 = system_config->flags & CF_DTDAYS ? text_days : text_creds;
    paytyp2 = system_config->flags & CF_AFKLONG ? text_paid : text_free;
    yn3 = system_config->flags & CF_CTSAMEC ? text_yes : text_no;
    yn4 = system_config->flags & CF_DTSAMEC ? text_yes : text_no;
#else
    extfnp = system_config->flags & CF_EXTFUNP ? text_yes : text_no;
    extfns = system_config->flags & CF_EXTFUNS ? text_yes : text_no;
    ctxfty = system_config->flags & CF_CTPAID ? text_paid : text_free;
    ctscty = system_config->flags & CF_CTCRD ? text_creds : text_days;
    dtscty = system_config->flags & CF_DTDAYS ? text_days : text_creds;
    csctyp = system_config->flags & CF_AFKLONG ? text_paid : text_free;
    ctsame = system_config->flags & CF_CTSAMEC ? text_yes : text_no;
    dtsame = system_config->flags & CF_DTSAMEC ? text_yes : text_no;
#endif
    fsdroom(message_number, config_5_template, answer_mode);
#ifdef GCWINNT
    sprintf(vdatmp, config_5_answer_format, yn1, 0, yn2, 0,
            spr("%ld", system_config->min_credit_transfer), 0, paytyp1, 0,
            spr("%ld", system_config->credit_surcharge), 0, unit1, 0,
            system_config->credit_surcharge_exempt_key, 0, yn3, 0,
#else
    sprintf(vdatmp, config_5_answer_format, extfnp, 0, extfns, 0,
            spr("%ld", system_config->min_credit_transfer), 0, ctxfty, 0,
            spr("%ld", system_config->credit_surcharge), 0, ctscty, 0,
            system_config->credit_surcharge_exempt_key, 0, ctsame, 0,
#endif
            spr("%ld", system_config->min_day_transfer), 0,
#ifdef GCWINNT
            spr("%ld", system_config->day_surcharge), 0, unit2, 0,
            system_config->day_surcharge_exempt_key, 0, yn4, 0, paytyp2, 0);
#else
            spr("%ld", system_config->day_surcharge), 0, dtscty, 0,
            system_config->day_surcharge_exempt_key, 0, dtsame, 0, csctyp, 0);
#endif
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_config_page_5, finish_config_page_5);
}

#ifdef GCWINNT
/*
 * Validate one answer in the config page 5 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00413A40.
 */
#else
/*
 * Validate one answer in the config page 5 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:502B.
 */
#endif
int validate_config_page_5(int field_number, char *answer)
{
#ifdef GCWINNT

    if ((field_number == 2 || field_number == 8) && !validate_number_range(1, 9999999, answer)) {
#else
    if ((field_number == 2 || field_number == 8) && !validate_number_range(1L, 9999999L, answer)) {
#endif
        return (-3);
    }
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the config page 5 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00413A7E.
 */
void finish_config_page_5(short save)
#else
/*
 * Finish the config page 5 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:5077.
 */
void finish_config_page_5(int save)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_EXTFUNP;
        } else {
            system_config->flags &= ~CF_EXTFUNP;
        }
        fsdfxt(1, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_EXTFUNS;
        } else {
            system_config->flags &= ~CF_EXTFUNS;
        }
        fsdfxt(2, scratch_buffer, 8);
        system_config->min_credit_transfer = atol(scratch_buffer);
        fsdfxt(3, scratch_buffer, 5);
        if (sameas(scratch_buffer, text_paid)) {
            system_config->flags |= CF_CTPAID;
        } else {
            system_config->flags &= ~CF_CTPAID;
        }
        fsdfxt(4, scratch_buffer, 8);
        system_config->credit_surcharge = atol(scratch_buffer);
        fsdfxt(5, scratch_buffer, 6);
        if (sameas(scratch_buffer, text_creds)) {
            system_config->flags |= CF_CTCRD;
        } else {
            system_config->flags &= ~CF_CTCRD;
        }
        fsdfxt(6, system_config->credit_surcharge_exempt_key, 16);
        fsdfxt(7, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_CTSAMEC;
        } else {
            system_config->flags &= ~CF_CTSAMEC;
        }
        fsdfxt(8, scratch_buffer, 8);
        system_config->min_day_transfer = atol(scratch_buffer);
        fsdfxt(9, scratch_buffer, 8);
        system_config->day_surcharge = atol(scratch_buffer);
        fsdfxt(10, scratch_buffer, 6);
        if (sameas(scratch_buffer, text_days)) {
            system_config->flags |= CF_DTDAYS;
        } else {
            system_config->flags &= ~CF_DTDAYS;
        }
        fsdfxt(11, system_config->day_surcharge_exempt_key, 16);
        fsdfxt(12, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags |= CF_DTSAMEC;
        } else {
            system_config->flags &= ~CF_DTSAMEC;
        }
        fsdfxt(13, scratch_buffer, 5);
        if (sameas(scratch_buffer, text_paid)) {
            system_config->flags |= CF_AFKLONG;
        } else {
            system_config->flags &= ~CF_AFKLONG;
        }
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM7b;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Edit system configuration, screen 6.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 0x00413D87.
 */
#else
/*
 * Edit system configuration, screen 6.
 * Message_number selects the message/screen; answer_mode selects the answer mode.
 * Original address: 03:55F1.
 */
#endif
void edit_config_page_6(int message_number, int answer_mode)
{
#ifdef GCWINNT
    char *loctyp;
    char *afkact;
    char *yn1;
    char *yn2;
#else
    char *afkdsc;
    char *afktyp;
    char *atrec;
    char *prvinv;
    char *rlgsan;
#endif

#ifdef GCWINNT
    loctyp = system_config->flags & CF_AFKLONG ? "LONG" : "SHORT";
#else
    afkdsc =
        system_config->flags & CF_AFKLONG
            ? (char near *)"LONG" /* (sic) The near cast fixes the original argument encoding. */
            : (char near *)"SHORT";
#endif
    if (system_config->flags & CF_AFKLIM) {
#ifdef GCWINNT
        afkact = "LIMIT-INPUT";
    } else if (system_config->flags & CF_AFKUNDO) {
        afkact = "AUTO-UN-AFK";
#else
        afktyp = "LIMIT-INPUT";
#endif
    } else {
#ifdef GCWINNT
        afkact = "NONE";
#else
        afktyp =
            system_config->flags & CF_AFKUNDO ? (char near *)"AUTO-UN-AFK" : (char near *)"NONE";
#endif
    }
#ifdef GCWINNT
    yn1 = system_config->flags2 & CF2_FUATREC ? text_yes : text_no;
    yn2 = system_config->flags2 & CF2_INVPRV ? text_yes : text_no;
#else
    atrec = system_config->flags2 & CF2_FUATREC ? text_yes : text_no;
    prvinv = system_config->flags2 & CF2_INVPRV ? text_yes : text_no;
    rlgsan = system_config->flags2 & C2RLSAN ? text_yes : text_no;
#endif
    fsdroom(message_number, config_6_template, answer_mode);
    sprintf(vdatmp, config_6_answer_format, system_config->long_away_description, 0,
#ifdef GCWINNT
            system_config->short_away_description, 0, loctyp, 0, afkact, 0,
#else
            system_config->short_away_description, 0, afkdsc, 0, afktyp, 0,
#endif
            system_config->afk_limit_exempt_key, 0, spr("%d", system_config->afk_minutes), 0,
#ifdef GCWINNT
            spr("%d", system_config->pause_seconds), 0, spr("%d", system_config->spare2[0]), 0, yn1,
            0, yn2, 0);
#else
            spr("%d", system_config->pause_seconds), 0, spr("%d", system_config->byetim), 0, atrec,
            0, prvinv, 0, rlgsan, 0, system_config->no_injection_key, 0);
#endif
    fsdapr(vdaptr, vdasiz, vdatmp);
    fsdbkg(getasc(fsdusr->tmpmsg));
    fsdego(validate_config_page_6, finish_config_page_6);
}

#ifdef GCWINNT
/*
 * Validate one answer in the config page 6 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 0x00413F05.
 */
#else
/*
 * Validate one answer in the config page 6 editor; report an invalid field through the host.
 * Field_number selects the field; answer is the submitted text.
 * Original address: 03:5888.
 */
#endif
int validate_config_page_6(int field_number, char *answer)
{
#ifdef GCWINNT
    int low;
#else
    int min;
#endif

    if (field_number == 5 || field_number == 6) {
#ifdef GCWINNT
        low = 0;
        if (field_number != 5) {
            low++;
        }
        if (!validate_number_range(low, 30, answer)) {
#else
        min = field_number == 5 ? 0 : 1;
        if (!validate_number_range((long)min, 30L, answer)) {
#endif
            return (-3);
        }
    }
    return (vfyadn(field_number, answer));
}

#ifdef GCWINNT
/*
 * Finish the config page 6 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00413F49.
 */
void finish_config_page_6(short save)
#else
/*
 * Finish the config page 6 editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:58E4.
 */
void finish_config_page_6(int save)
#endif
{
#ifdef GCWINNT
    char *atsign;
#else
    char *ptr;
#endif

    setmbk(message_block);
    usrptr->state = module_state;
#ifdef GCWINNT
    if (!fsdscb->chgcnt || !save) {
#else
    if (fsdscb->chgcnt == '\0' || save == 0) {
#endif
        prfmsg(NOCHG);
    } else {
        fsdfxt(0, system_config->long_away_description, 25);
        fsdfxt(1, system_config->short_away_description, 16);
#ifdef GCWINNT
        while (atsign = strchr(system_config->short_away_description, 64)) {
            *atsign = ' ';
#else
        while ((ptr = strchr(system_config->short_away_description, '@')) != NULL) {
            *ptr = ' ';
#endif
        }
        fsdfxt(2, scratch_buffer, 5);
        if (sameas(scratch_buffer, "LONG")) {
            system_config->flags |= CF_AFKLONG;
        } else {
            system_config->flags &= ~CF_AFKLONG;
        }
        fsdfxt(3, scratch_buffer, 12);
        if (sameto("LIMIT", scratch_buffer)) {
            system_config->flags |= CF_AFKLIM;
            system_config->flags &= ~CF_AFKUNDO;
        } else if (sameto("AUTO", scratch_buffer)) {
            system_config->flags &= ~CF_AFKLIM;
            system_config->flags |= CF_AFKUNDO;
        } else {
            system_config->flags &= ~CF_AFKLIM;
            system_config->flags &= ~CF_AFKUNDO;
        }
        fsdfxt(4, system_config->afk_limit_exempt_key, 16);
        system_config->credit_surcharge = atol(scratch_buffer);
        fsdfxt(5, scratch_buffer, 3);
        system_config->afk_minutes = atol(scratch_buffer);
        fsdfxt(6, scratch_buffer, 3);
        system_config->pause_seconds = atol(scratch_buffer);
        fsdfxt(7, scratch_buffer, 3);
#ifdef GCWINNT
        system_config->spare2[0] = atol(scratch_buffer);
#else
        system_config->byetim = atol(scratch_buffer);
#endif
        fsdfxt(8, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags2 |= CF2_FUATREC;
        } else {
            system_config->flags2 &= ~CF2_FUATREC;
        }
        set_audit_filename();
        fsdfxt(9, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags2 |= CF2_INVPRV;
        } else {
            system_config->flags2 &= ~CF2_INVPRV;
        }
#ifndef GCWINNT
        fsdfxt(10, scratch_buffer, 4);
        if (sameas(scratch_buffer, text_yes)) {
            system_config->flags2 |= C2RLSAN;
        } else {
            system_config->flags2 &= ~C2RLSAN;
        }
        fsdfxt(11, system_config->no_injection_key, 16);
#endif
        save_config();
        prfmsg(UPDATED);
    }
    usrptr->substt = MPROM7b;
#ifdef GCWINNT
    btuinj(usrnum, 3);
#else
    btuinj(usrnum, CRSTG);
#endif
}

#ifdef GCWINNT
/*
 * Finish the file edit editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x004141C1.
 */
short finish_file_edit(short save)
#else
/*
 * Finish the file edit editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 03:5D9A.
 */
int finish_file_edit(int save)
#endif
{
#ifdef GCWINNT
    char *ptr;
#endif
    int   len;
#ifndef GCWINNT
    char *ptr;
    int   nwrit;
#endif

    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
    setmbk(message_block);
#ifdef GCWINNT
    if (!save) {
        ptr = file_editor_buffer + 30;
#else
    if (save == 0) {
        ptr = file_editor_buffer->text;
#endif
        len = 0;
        while (*ptr) {
            if (*ptr == '\r') {
                *ptr = '\n';
            }
            if (*ptr) {
                len++;
            }
            ptr++;
        }
#ifdef GCWINNT
        if (current_user->fp = fopen(current_user->work, "wt")) {
            if (len > (int)fwrite(file_editor_buffer + 30, 1, len + 1, current_user->fp)) {
#else
        if ((current_user->fp = fopen(current_user->work, "wt")) != NULL) {
            nwrit = fwrite(file_editor_buffer->text, 1, len + 1, current_user->fp);
            if (nwrit < len) {
#endif
                prfmsg(FEDNOS1);
            } else {
                prfmsg(FEDSAVD, current_user->work);
            }
        } else {
            prfmsg(FEDNOS2);
        }
        fclose(current_user->fp);
    } else {
        prfmsg(NOCHG);
    }
    outprf(usrnum);
    rstmbk();
#ifdef GCWINNT
    memset(file_editor_buffer, 0, max_file_edit_size + 31);
#else
    setmem(file_editor_buffer, max_file_edit_size + 31, 0);
#endif
    injacr();
    return (1);
}
