#ifdef GCWINNT
/***************************************************************************
 * FU Globals | v0.99a NT | FUTVAR.C
 * Text-variable callbacks, date/color formatting and string helpers.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#else
/***************************************************************************
 * FU Globals | v0.93 DOS | FUTVAR.C
 * Text-variable callbacks, date/color formatting and string helpers.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#endif

#ifndef GCWINNT
#define FUTVAR_C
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

char *month_names[12] = {"January", "February", "March",     "April",   "May",      "June",
                         "July",    "August",   "September", "October", "November", "December"};
char *day_names[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
#ifdef GCWINNT
char *status_names[4] = {"Sys", "Bsy", "Inv", "Afk"};
#else
char *tsys = "Sys";
char *tbsy = "Bsy";
char *tinv = "Inv";
char *tafk = "Afk";
#endif

#ifdef GCWINNT
/*
 * Register all text variables.
 * No arguments; uses the host module/channel context.
 * Original address: 0x0041B8C0.
 */
#else
/*
 * Register all text variables.
 * No arguments; uses the host module/channel context.
 * Original address: 06:0000.
 */
#endif
void register_text_variables(void)
{
#ifdef GCWINNT

#endif
    register_textvar("FUSI_HDFREE", tvar_fusi_hdfree);
    register_textvar("FUSI_HDFREEB", tvar_fusi_hdfreeb);
    register_textvar("FUSI_UPMEM", tvar_fusi_upmem);
    register_textvar("FUSI_UPMEMB", tvar_fusi_upmemb);
    register_textvar("FUSI_LOWMEM", tvar_fusi_lowmem);
    register_textvar("FUSI_LOWMEMB", tvar_fusi_lowmemb);
    register_textvar("FUSI_TOTMEM", tvar_fusi_totmem);
    register_textvar("FUSI_TOTMEMB", tvar_fusi_totmemb);
    register_textvar("FUSI_SYSLOAD", tvar_fusi_sysload);
    register_textvar("FUSI_NUMCHAN", tvar_fusi_numchan);
    register_textvar("FUSI_USERS", tvar_fusi_users);
    register_textvar("FUSI_INVIS", tvar_fusi_invis);
    register_textvar("FUSI_BUSY", tvar_fusi_busy);
    register_textvar("FUSI_CHNGRPS", tvar_fusi_chngrps);
    register_textvar("FUSI_TCRDEVR", tvar_fusi_tcredevr);
    register_textvar("FUSI_TCRDTDY", tvar_fusi_tcredtdy);
    register_textvar("FUSI_FCRDEVR", tvar_fusi_fcredevr);
    register_textvar("FUSI_FCRDTDY", tvar_fusi_fcredtdy);
    register_textvar("FUSI_PCRDEVR", tvar_fusi_pcredevr);
    register_textvar("FUSI_PCRDTDY", tvar_fusi_pcredtdy);
    register_textvar("FUSI_UCRDTDY", tvar_fusi_ucredtdy);
    register_textvar("FUSI_HRSTDY", tvar_fusi_hourstdy);
    register_textvar("FUSI_CRDPHR", tvar_fusi_crdperhr);
    register_textvar("FUSI_CALLST", tvar_fusi_callstdy);
    register_textvar("FUSI_NEWTDY", tvar_fusi_newtdy);
    register_textvar("FUSI_CALLSM", tvar_fusi_callsmnth);
    register_textvar("FUSI_UPTDY", tvar_fusi_uptdy);
    register_textvar("FUSI_DLTDY", tvar_fusi_dltdy);
    register_textvar("FUSI_X25KPS", tvar_fusi_x25kps);
    register_textvar("FUSI_X25MBS", tvar_fusi_x25mbs);
    register_textvar("FUSI_GLOHND", tvar_fusi_glohndlr);
    register_textvar("FUSI_VNUM", tvar_fusi_vnum);
    register_textvar("FUSI_LASTMCU", tvar_fusi_lastmcu);
    register_textvar("AT_TIME", tvar_at_time);
    register_textvar("AT_DATE", tvar_at_date);
    register_textvar("AT_LOCATION", tvar_at_location);
    register_textvar("AT_LOCSHORT", tvar_at_locshort);
    register_textvar("AT_LINE1", tvar_at_line1);
    register_textvar("AT_LINE2", tvar_at_line2);
    register_textvar("FU_FROMUSER", tvar_fu_fromuser);
    register_textvar("FU_TIME", tvar_fu_time);
    register_textvar("FU_DAYTODAY", tvar_fu_daytoday);
    register_textvar("FU_DATE", tvar_fu_date);
    register_textvar("FU_LASTCMD", tvar_fu_lastcmd);
    register_textvar("X", tvar_fu_killansi);
    register_textvar("FU_AVGAGE", tvar_fu_avgage);
    register_textvar("FU_AVGAGE2", tvar_fu_avgage2);
    register_textvar("FU_LASTLINE", tvar_fu_lastline);
    register_textvar("FU_DMSGWHSP", tvar_fu_dmsgwhsp);
    register_textvar("FU_INVISIBLE", tvar_fu_invisible);
    register_textvar("FU_VISIBLE", tvar_fu_visible);
    register_textvar("FU_INVTOGGLE", tvar_fu_invtoggle);
    register_textvar("FU_CMD", tvar_fu_cmd);
    register_textvar("FU_CMD37_1", tvar_fu_cmd37_1);
    register_textvar("FU_CMD37_2", tvar_fu_cmd37_2);
    register_textvar("FU_CMD38_1", tvar_fu_cmd38_1);
    register_textvar("FU_CMD38_2", tvar_fu_cmd38_2);
    register_textvar("FU_CMD60_1", tvar_fu_cmd60_1);
    register_textvar("FU_CMD60_2", tvar_fu_cmd60_2);
    register_textvar("FU_CMD62_1", tvar_fu_cmd62_1);
    register_textvar("FU_CMD62_2", tvar_fu_cmd62_2);
    register_textvar("FU_CMD99_1", tvar_fu_cmd99_1);
    register_textvar("FU_CMD99_2", tvar_fu_cmd99_2);
    register_textvar("FU_CMD107_1", tvar_fu_cmd107_1);
    register_textvar("FU_CMD107_2", tvar_fu_cmd107_2);
    register_textvar("PAUSE_FU", tvar_pause_fu);
    register_textvar("UNPAUSE_FU", tvar_unpause_fu);
    register_textvar("UNPAUSE_FUO", tvar_unpause_fuo);
    register_textvar("FUU_SEEYA", tvar_fuu_seeya);
    register_textvar("FUO_SEEYA", tvar_fuo_seeya);
    register_textvar("FUO_SETFUO", tvar_fuo_setfuo);
    register_textvar("FUO_UID", tvar_fuo_uid);
    register_textvar("FUO_NICKNAME", tvar_fuo_nickname);
    register_textvar("FUO_DULLNICK", tvar_fuo_dullnick);
    register_textvar("FUO_TAGLINE", tvar_fuo_tagline);
    register_textvar("FUO_DULLTAG", tvar_fuo_dulltag);
    register_textvar("FUO_REALNAME", tvar_fuo_realname);
    register_textvar("FUO_PASSWORD", tvar_fuo_password);
    register_textvar("FUO_PHONE", tvar_fuo_phone);
    register_textvar("FUO_COMPANY", tvar_fuo_company);
    register_textvar("FUO_ADDRESS2", tvar_fuo_address2);
    register_textvar("FUO_ADDRESS3", tvar_fuo_address3);
    register_textvar("FUO_CITYSTATE", tvar_fuo_citystate);
    register_textvar("FUO_ADDRESS4", tvar_fuo_address4);
    register_textvar("FUO_CLASS", tvar_fuo_class);
    register_textvar("FUO_CLASSY", tvar_fuo_classy);
    register_textvar("FUO_DAYSLEFT", tvar_fuo_daysleft);
    register_textvar("FUO_AGE", tvar_fuo_age);
    register_textvar("FUO_DOB", tvar_fuo_dob);
    register_textvar("FUO_SEX", tvar_fuo_sex);
    register_textvar("FUO_LASTTIME", tvar_fuo_lasttime);
    register_textvar("FUO_LASTDATE", tvar_fuo_lastdate);
    register_textvar("FUO_CREDATE", tvar_fuo_credate);
    register_textvar("FUO_SYSTYPE", tvar_fuo_systype);
    register_textvar("FUO_CREDITS", tvar_fuo_credits);
    register_textvar("FUO_LOCATION", tvar_fuo_location);
    register_textvar("FUO_CHANHEX", tvar_fuo_chanhex);
    register_textvar("FUO_CHANDEC", tvar_fuo_chandec);
    register_textvar("FUO_FLAGS", tvar_fuo_flags);
    register_textvar("FUO_LONGFLAGS", tvar_fuo_longflags);
    register_textvar("FUO_BAUD", tvar_fuo_baud);
    register_textvar("FUO_TIME4CALL", tvar_fuo_time4call);
    register_textvar("FUO_TIME2DAY", tvar_fuo_time2day);
    register_textvar("FUO_TLEFT4CALL", tvar_fuo_tleft4call);
    register_textvar("FUO_TLEFT2DAY", tvar_fuo_tleft2day);
    register_textvar("FUO_FUSUSP", tvar_fuo_fususp);
    register_textvar("FUO_HASPMKEY", tvar_fuo_haspmkey);
    register_textvar("FUO_HASOMKEY", tvar_fuo_hasomkey);
    register_textvar("FUO_PROTECTED", tvar_fuo_protected);
    register_textvar("FUO_GCOMMSUSP", tvar_fuo_gcommsusp);
    register_textvar("FUO_TAG4KILL", tvar_fuo_tag4kill);
    register_textvar("FUO_REPAGEID", tvar_fuo_repageid);
    register_textvar("FUO_AFK", tvar_fuo_afk);
    register_textvar("FUU_SETFUU", tvar_fuu_setfuu);
    register_textvar("FUU_NICKNAME", tvar_fuu_nickname);
    register_textvar("FUU_DULLNICK", tvar_fuu_dullnick);
    register_textvar("FUU_TAGLINE", tvar_fuu_tagline);
    register_textvar("FUU_DULLTAG", tvar_fuu_dulltag);
    register_textvar("FUU_PASSWORD", tvar_fuu_password);
    register_textvar("FUU_CITYSTATE", tvar_fuu_citystate);
    register_textvar("FUU_ADDRESS4", tvar_fuu_address4);
    register_textvar("FUU_CLASSY", tvar_fuu_classy);
    register_textvar("FUU_AGE", tvar_fuu_age);
    register_textvar("FUU_DOB", tvar_fuu_dob);
    register_textvar("FUU_LASTTIME", tvar_fuu_lasttime);
    register_textvar("FUU_LOCATION", tvar_fuu_location);
    register_textvar("FUU_CHANHEX", tvar_fuu_chanhex);
    register_textvar("FUU_CHANDEC", tvar_fuu_chandec);
    register_textvar("FUU_FLAGS", tvar_fuu_flags);
    register_textvar("FUU_LONGFLAGS", tvar_fuu_longflags);
    register_textvar("FUU_TLEFT4CALL", tvar_fuu_tleft4call);
    register_textvar("FUU_TLEFT2DAY", tvar_fuu_tleft2day);
    register_textvar("FUU_FUSUSP", tvar_fuu_fususp);
    register_textvar("FUU_HASPMKEY", tvar_fuu_haspmkey);
    register_textvar("FUU_HASOMKEY", tvar_fuu_hasomkey);
    register_textvar("FUU_PROTECTED", tvar_fuu_protected);
    register_textvar("FUU_GCOMMSUSP", tvar_fuu_gcommsusp);
    register_textvar("FUU_TAG4KILL", tvar_fuu_tag4kill);
    register_textvar("FUU_REPAGEID", tvar_fuu_repageid);
    register_textvar("FUU_AFK", tvar_fuu_afk);
    register_textvar("O", tvar_fuo_keycolor);
    register_textvar("C", tvar_fuu_keycolor);
    register_textvar("RC", tvar_fur_usercolor);
    register_textvar("FUR_UID", tvar_fur_uid);
    register_textvar("FUR_CLASS", tvar_fur_class);
    register_textvar("FUR_LON_TIME", tvar_fur_lon_time);
    register_textvar("FUR_LON_DATE", tvar_fur_lon_date);
    register_textvar("FUR_LOF_TIME", tvar_fur_lof_time);
    register_textvar("FUR_LOF_DATE", tvar_fur_lof_date);
    register_textvar("FUR_MINS_ON", tvar_fur_mins_on);
}

#ifdef GCWINNT
/*
 * Format a time of day.
 * Tim points to the time.
 * Original address: 0x0041C480.
 */
#else
/*
 * Format a time of day.
 * Tim points to the time.
 * Original address: 06:0A94.
 */
#endif
char *format_time(struct time *tim)
{
    int  hour;
#ifdef GCWINNT
    char am;
#else
    char morn;
#endif

#ifdef GCWINNT
    hour = tim->ti_hour;
    am = hour < 12;
    if (!hour) {
#else
    morn = (hour = tim->ti_hour) < 12;
    if (hour == 0) {
#endif
        hour = 12;
    } else if (hour > 12) {
        hour -= 12;
    }
#ifdef GCWINNT
    return (spr("%02d:%02d:%02d %s", hour, tim->ti_min, tim->ti_sec, am ? "am" : "pm"));
#else
    return (spr("%02d:%02d:%02d %s", hour, tim->ti_min, tim->ti_sec, morn ? "am" : "pm"));
#endif
}

#ifdef GCWINNT
/*
 * Name of a day of the week.
 * Day selects the weekday.
 * Original address: 0x0041C4D2.
 */
#else
/*
 * Name of a day of the week.
 * Day selects the weekday.
 * Original address: 06:0B00.
 */
#endif
char *weekday_name(int day)
{
#ifdef GCWINNT

#endif
    if (day >= 0 && day < 7) {
        return (day_names[day]);
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Format a date.
 * Dat points to the date.
 * Original address: 0x0041C4F1.
 */
#else
/*
 * Format a date.
 * Dat points to the date.
 * Original address: 06:0B2C.
 */
#endif
char *format_long_date(struct date *dat)
{
    if (dat->da_mon > 0 && dat->da_mon < 13) {
        return (spr("%s %d, %d", month_names[dat->da_mon - 1], dat->da_day, dat->da_year));
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Format a date in columns.
 * Dat points to the date.
 * Original address: 0x0041C52C.
 */
#else
/*
 * Format a date in columns.
 * Dat points to the date.
 * Original address: 06:0B85.
 */
#endif
char *format_short_date(struct date *dat)
{
    if (dat->da_mon > 0 && dat->da_mon < 13) {
        return (spr("%-9.9s %2d, %4d", month_names[dat->da_mon - 1], dat->da_day, dat->da_year));
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Compute an age from a birthday.
 * Bday supplies the birthday.
 * Original address: 0x0041C567.
 */
#else
/*
 * Compute an age from a birthday.
 * Bday supplies the birthday.
 * Original address: 06:0BDE.
 */
#endif
int birthday_age(char *bday)
{
#ifndef GCWINNT
    int now;
    int month;
    int day;
    int year;
    int age;
#endif

#ifdef GCWINNT
    return (calcage(bday));
#else
    now = today();
    sscanf(bday, "%d/%d/%d", &month, &day, &year);
    age = (now >> 9 & 0x7F) + 80 - year -
          ((now >> 5 & 0xF) < month || ((today() >> 5 & 0xF) == month && (now & 0x1F) < day));
    return (age > 0 ? age : 0);
#endif
}

#ifdef GCWINNT
/*
 * ANSI code of a color name, negative if not bright.
 * Name names the color.
 * Original address: 0x0041C575.
 */
#else
/*
 * ANSI code of a color name, negative if not bright.
 * Name names the color.
 * Original address: 06:0C5D.
 */
#endif
int color_index(char *name)
{
    char i;

#ifdef GCWINNT
    for (i = 0; i < 16; i++) {
#else
    i = 0;
    do {
#endif
        if (sameas(name, color_names[i])) {
            break;
        }
#ifdef GCWINNT
    }
#else
        i = i + 1;
    } while (i < 16);
#endif
    if (i < 8) {
#ifdef GCWINNT
        return (-1 * i - 30);
#else
        return ((i + 30) * -1);
#endif
    }
    if (i < 16) {
        return (i + 22);
    }
    return (0);
}

#ifdef GCWINNT
/*
 * ANSI escape sequence for a pair of colors.
 * Fore names the foreground; back names the background.
 * Original address: 0x0041C5C4.
 */
#else
/*
 * ANSI escape sequence for a pair of colors.
 * Fore names the foreground; back names the background.
 * Original address: 06:0CCC.
 */
#endif
char *color_escape(char *fore, char *back)
{
#ifdef GCWINNT
    char result[12];
    int  fcolor;
    int  bcolor;
#else
    int  forcod;
    int  bakcod;
    char esc[10];
#endif

#ifdef GCWINNT
    result[0] = 0;
    fcolor = color_index(fore);
    bcolor = color_index(back);
    if (fcolor > 0) {
        strcpy(result, spr("1;%2d", fcolor));
    } else if (fcolor < 0) {
        strcpy(result, spr("0;%2d", -fcolor));
#else
    esc[0] = 0;
    forcod = color_index(fore);
    bakcod = color_index(back);
    if (forcod > 0) {
        strcpy(esc, spr("1;%2d", forcod));
    } else if (forcod < 0) {
        strcpy(esc, spr("0;%2d", forcod * -1));
#endif
    }
#ifdef GCWINNT
    if (bcolor) {
        if (fcolor) {
            strcat(result, ";");
#else
    if (bakcod != 0) {
        if (forcod != 0) {
            strcat(esc, ";");
#endif
        }
#ifdef GCWINNT
        strcat(result, spr("%2d", abs(bcolor) + 10));
#else
        strcat(esc, spr("%2d", abs(bakcod) + 10));
#endif
    }
#ifdef GCWINNT
    if (result[0]) {
        return (spr("\033[%sm", result));
#else
    if (esc[0]) {
        return (spr("\033[%sm", esc));
#endif
    }
    return ("");
}

#ifdef GCWINNT
/*
 * ANSI escape sequence for a user's color by key.
 * User_number selects the host channel.
 * Original address: 0x0041C68C.
 */
#else
/*
 * ANSI escape sequence for a user's color by key.
 * User_number selects the host channel.
 * Original address: 06:0D8C.
 */
#endif
char *user_key_color(int user_number)
{
#ifndef GCWINNT
    char           i;
#endif
    int            savusn;
    struct user   *savusp;
    struct usracc *savuap;
#ifdef GCWINNT
    char           i;
#else
    struct extusr *savexp;
#endif

#ifdef GCWINNT
    if (user_number < 0 || user_number > nterms) {
#else
    if (user_number < 0 || nterms < user_number) {
#endif
        return (color_escape(system_config->default_male_foreground,
                             system_config->default_male_background));
    }
    savusn = othusn;
    savusp = othusp;
    savuap = othuap;
#ifndef GCWINNT
    savexp = othexp;
#endif
    othusn = user_number;
#ifdef GCWINNT
    othusp = usroff(othusn);
#else
    othusp = user + othusn;
#endif
    othuap = uacoff(othusn);
#ifdef GCWINNT
    if (othusp->usrcls < SUPLON && othusp->usrcls != BBSPRV) {
#else
    othexp = extoff(othusn);
    if (othusp->class < SUPLON && othusp->class != BBSPRV) {
#endif
        stzcpy(scratch_buffer,
#ifdef GCWINNT
               othuap && othuap->sex == 'F' ? color_escape(system_config->default_female_foreground,
                                                           system_config->default_female_background)
                                            : color_escape(system_config->default_male_foreground,
                                                           system_config->default_male_background),
#else
               othuap != NULL && othuap->sex == 'F'
                   ? color_escape(system_config->default_female_foreground,
                                  system_config->default_female_background)
                   : color_escape(system_config->default_male_foreground,
                                  system_config->default_male_background),
#endif
               30);
    } else if (othusp->flags & MASTER) {
        stzcpy(scratch_buffer,
               othuap->sex == 'F' ? color_escape(system_config->master_female_foreground,
                                                 system_config->master_female_background)
                                  : color_escape(system_config->master_male_foreground,
                                                 system_config->master_male_background),
               30);
    } else {
#ifdef GCWINNT
        for (i = 0; i < 5; i++) {
#else
        for (i = 0; i < 5; i = i + 1) {
#endif
            if (othkey(system_config->key_names[i])) {
                stzcpy(scratch_buffer,
                       othuap->sex == 'F' ? color_escape(system_config->key_female_foreground[i],
                                                         system_config->key_female_background[i])
                                          : color_escape(system_config->key_male_foreground[i],
                                                         system_config->key_male_background[i]),
                       30);
#ifdef GCWINNT
                i = '\n';
#else
                i = 10;
#endif
            }
        }
#ifdef GCWINNT
        if (i < '\n') {
#else
        if (i < 10) {
#endif
            stzcpy(scratch_buffer,
                   othuap->sex == 'F' ? color_escape(system_config->default_female_foreground,
                                                     system_config->default_female_background)
                                      : color_escape(system_config->default_male_foreground,
                                                     system_config->default_male_background),
                   30);
        }
    }
    othusn = savusn;
    othusp = savusp;
    othuap = savuap;
#ifndef GCWINNT
    othexp = savexp;
#endif
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Put a menu page's options in their numbered slots and clear unused entries.
 * Buf points to the menu page to reorder in place.
 * Original address: 0x0041C91E.
 */
void order_menu_options(struct fu_menu_page *buf)
#else
/*
 * Put a menu page's options in their slots.
 * Mnu points to the menu record.
 * Original address: 06:1170.
 */
void order_menu_options(struct fu_menu_page *mnu)
#endif
{
    int                    i;
#ifdef GCWINNT
    struct fu_menu_option *lin;
#else
    struct fu_menu_option *opt;
    int                    num;
#endif

#ifdef GCWINNT
    i = 25 - buf->option_count;
#else
    i = 25 - mnu->option_count;
#endif
    if (i > 0 && i <= 25) {
#ifdef GCWINNT
        memset(&buf->options[buf->option_count], 0, i * sizeof(struct fu_menu_option));
#else
        setmem(&mnu->options[mnu->option_count], i * sizeof(struct fu_menu_option), 0);
#endif
    }
#ifdef GCWINNT
    for (i = buf->option_count - 1; i >= 0; i--) {
        lin = &buf->options[i];
        if (i != lin->option_number && lin->option_number > 0 && lin->option_number < 25) {
            memmove(&buf->options[lin->option_number], lin, sizeof(struct fu_menu_option));
            memset(lin, 0, sizeof(struct fu_menu_option));
#else
    for (i = mnu->option_count - 1; i >= 0; i--) {
        opt = &mnu->options[i];
        if ((num = opt->option_number) != i && opt->option_number > 0 && opt->option_number < 25) {
            movmem(opt, &mnu->options[num], sizeof(struct fu_menu_option));
            setmem(opt, sizeof(struct fu_menu_option), 0);
#endif
        }
    }
}

#ifdef GCWINNT
/*
 * Describe where a user is.
 * User_number selects the host channel.
 * Original address: 0x0041C9B3.
 */
#else
/*
 * Describe where a user is.
 * User_number selects the host channel.
 * Original address: 06:1238.
 */
#endif
char *user_location(int user_number)
{
#ifdef GCWINNT
    int  pct;
    int  savusn;
    long done;
    int  total;
    char unused[1000];
#else
    struct usrmnu *mnu;
    char           i;
    int            savusn;
    int            pct;
    long           done;
    long           total;
#endif

    pct = 0;
    savusn = usrnum;
#ifdef GCWINNT
    switch (usroff(user_number)->usrcls) {
    case 0:
#else
    switch (user[user_number].class) {
    case VACANT:
#endif
        return ("<<Vacant>>");
#ifdef GCWINNT
    case 1:
#else
    case ONLINE:
#endif
        return ("<<Entrance>>");
#ifdef GCWINNT
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        if (transfer_state > 0 && usroff(user_number)->state == transfer_state) {
            curusr(user_number);
            setftu();
            curusr(savusn);
            if (ftfpsp) {
                if (ftfscb->actbyt > 9999999) {
                    done = ftfscb->actbyt;
                    total = ftfscb->estbyt / 100;
#else
    }
    if (transfer_state > 0 && user[user_number].state == transfer_state) {
        curusr(user_number);
        setftu();
        curusr(savusn);
        if (ftfpsp != NULL) {
            if (ftfscb->actbyt > 9999999L) {
                done = ftfscb->actbyt;
                total = ftfscb->estbyt / 100L;
            } else {
                done = 100L * ftfscb->actbyt;
                total = ftfscb->estbyt;
            }
            if (ftfscb->estbyt > 0L) {
                pct = (int)(done / total);
            }
            if (ftfpsp->flags & FTFXMT) {
                sprintf(scratch_buffer, "Downloading %d%", pct);
            } else if (ftuptr->flags & FUPIPG) {
                if (pct != 0) {
                    sprintf(scratch_buffer, "Uploading %d%", pct);
#endif
                } else {
#ifdef GCWINNT
                    done = ftfscb->actbyt * 100;
                    total = ftfscb->estbyt;
                }
                if (ftfscb->estbyt > 0) {
                    pct = done / total;
                }
                if (ftfpsp->flags & FTFXMT) {
                    sprintf(scratch_buffer, "Downloading %d%", pct);
                } else if (ftuptr->flags & FUPIPG) {
                    if (pct) {
                        sprintf(scratch_buffer, "Uploading %d%", pct);
                    } else {
                        sprintf(scratch_buffer, "Uploading ??%");
                    }
                } else {
                    sprintf(scratch_buffer, module[usroff(user_number)->state]->descrp);
#else
                    sprintf(scratch_buffer, "Uploading ??%");
#endif
                }
            } else {
#ifdef GCWINNT
                sprintf(scratch_buffer, module[usroff(user_number)->state]->descrp);
#else
                sprintf(scratch_buffer, module[transfer_state]->descrp);
#endif
            }
#ifdef GCWINNT
            return (scratch_buffer);
#else
        } else {
            sprintf(scratch_buffer, module[transfer_state]->descrp);
#endif
        }
#ifdef GCWINNT
        sprintf(scratch_buffer, module[usroff(user_number)->state]->descrp);
#else
        return (scratch_buffer);
#endif
    }
#ifdef GCWINNT
    return (scratch_buffer);
#else
    if (user[user_number].class != ACTUSR) {
        return (module[user[user_number].state]->descrp);
    }
    mnu = mnuoff(user_number);
    if (sameas("TOP", mnu->curpag)) {
        return (mnu->mnuttl);
    }
    setbtv(mnubb);
    i = legacy_host == 1                   ? acqbtv(NULL, mnu->parpag, 0)
        : user[user_number].flags & WGSUSR ? acqbtv(NULL, spr("C%s", mnu->parpag), 0)
                                           : acqbtv(NULL, spr("A%s", mnu->parpag), 0);
    rstbtv();
    if (i) {
        if (legacy_host) {
            for (i = 0; i < 25; i = i + 1) {
                if (sameas(mnu->curpag, ((struct menupag *)mnubb->data)->pages[i]) &&
                    ((struct menupag *)mnubb->data)->shortd[i][0] != '\0') {
                    return (((struct menupag *)mnubb->data)->shortd[i]);
                }
            }
        } else {
            order_menu_options((struct fu_menu_page *)mnubb->data);
            for (i = 0; i < 25; i++) {
                if (sameas(mnu->curpag, ((struct fu_menu_page *)mnubb->data)->options[i].page) &&
                    ((struct fu_menu_page *)mnubb->data)->options[i].desc[0] != '\0') {
                    return (((struct fu_menu_page *)mnubb->data)->options[i].desc);
                }
            }
        }
    }
    if (sameas("TOP", mnu->parpag)) {
        return (mnu->mnuttl);
    }
    return (module[user[user_number].state]->descrp);
#endif
}

#ifdef GCWINNT
/*
 * Return free disk space in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CB79.
 */
char *EXPORT tvar_fusi_hdfree(void)
#else
/*
 * Return free disk space in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:16CB.
 */
char *tvar_fusi_hdfree(void)
#endif
{
#ifdef GCWINNT

    return (dbytes(dskfre(NULL)));
#else
    return (dbytes(dskfre(0)));
#endif
}

#ifdef GCWINNT
/*
 * Return free disk bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CB89.
 */
char *EXPORT tvar_fusi_hdfreeb(void)
#else
/*
 * Return free disk bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:16E5.
 */
char *tvar_fusi_hdfreeb(void)
#endif
{
#ifdef GCWINNT

    return (dbytes(dskfre(NULL)));
#else
    return (l2as(dskfre(0)));
#endif
}

#ifdef GCWINNT
/*
 * Return free extended memory in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CB99.
 */
char *EXPORT tvar_fusi_upmem(void)
#else
/*
 * Return free extended memory in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:16FF.
 */
char *tvar_fusi_upmem(void)
#endif
{
#ifndef GCWINNT
    long avail;
#endif

#ifdef GCWINNT
    return (dbytes((unsigned)sizmem() >> 10));
#else
    DosMemAvail(&avail);
    return (dbytes(avail));
#endif
}

#ifdef GCWINNT
/*
 * Return free extended-memory bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CBA9.
 */
char *EXPORT tvar_fusi_upmemb(void)
#else
/*
 * Return free extended-memory bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1724.
 */
char *tvar_fusi_upmemb(void)
#endif
{
#ifndef GCWINNT
    long avail;
#endif

#ifdef GCWINNT
    return (dbytes((unsigned)sizmem() >> 10));
#else
    DosMemAvail(&avail);
    return (l2as(avail));
#endif
}

#ifdef GCWINNT
/*
 * Return free conventional memory in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CBB9.
 */
char *EXPORT tvar_fusi_lowmem(void)
#else
/*
 * Return free conventional memory in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1749.
 */
char *tvar_fusi_lowmem(void)
#endif
{
#ifndef GCWINNT
    long avail;
#endif

#ifdef GCWINNT
    return (dbytes((unsigned)sizmem() >> 10));
#else
    DosRealAvail(&avail);
    return (dbytes(avail));
#endif
}

#ifdef GCWINNT
/*
 * Return free conventional-memory bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CBC9.
 */
char *EXPORT tvar_fusi_lowmemb(void)
#else
/*
 * Return free conventional-memory bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:176E.
 */
char *tvar_fusi_lowmemb(void)
#endif
{
#ifndef GCWINNT
    long avail;
#endif

#ifdef GCWINNT
    return (dbytes((unsigned)sizmem() >> 10));
#else
    DosRealAvail(&avail);
    return (l2as(avail));
#endif
}

#ifdef GCWINNT
/*
 * Return total available memory in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CBD9.
 */
char *EXPORT tvar_fusi_totmem(void)
#else
/*
 * Return total available memory in display units.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1793.
 */
char *tvar_fusi_totmem(void)
#endif
{
#ifndef GCWINNT
    long ext;
    long low;
#endif

#ifdef GCWINNT
    return (dbytes((unsigned)sizmem() >> 10));
#else
    DosMemAvail(&ext);
    DosRealAvail(&low);
    return (dbytes(ext + low));
#endif
}

#ifdef GCWINNT
/*
 * Return total available-memory bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CBE9.
 */
char *EXPORT tvar_fusi_totmemb(void)
#else
/*
 * Return total available-memory bytes.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:17CA.
 */
char *tvar_fusi_totmemb(void)
#endif
{
#ifndef GCWINNT
    long ext;
    long low;
#endif

#ifdef GCWINNT
    return (dbytes((unsigned)sizmem() >> 10));
#else
    DosMemAvail(&ext);
    DosRealAvail(&low);
    return (l2as(ext + low));
#endif
}

#ifdef GCWINNT
/*
 * Return the host system load.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CBF9.
 */
char *EXPORT tvar_fusi_sysload(void)
#else
/*
 * Return the host system load.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1801.
 */
char *tvar_fusi_sysload(void)
#endif
{
#ifdef GCWINNT

#endif
    return (spr("%u%", syslod));
}

#ifdef GCWINNT
/*
 * Return the occupied channel count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CC0E.
 */
char *EXPORT tvar_fusi_numchan(void)
#else
/*
 * Return the occupied channel count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:181F.
 */
char *tvar_fusi_numchan(void)
#endif
{
    int count;
#ifdef GCWINNT
    int user_number;
#else
    int i;
#endif

    count = 0;
#ifdef GCWINNT
    for (user_number = 0; user_number < nterms; user_number++) {
        if (usroff(user_number)->usrcls) {
#else
    for (i = 0; i < nterms; i++) {
        if (user[i].class != VACANT) {
#endif
            count++;
        }
    }
    return (spr("%d", count));
}

#ifdef GCWINNT
/*
 * Return the online user count visible to the caller.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CC3F.
 */
char *EXPORT tvar_fusi_users(void)
#else
/*
 * Return the online user count visible to the caller.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1861.
 */
char *tvar_fusi_users(void)
#endif
{
#ifdef GCWINNT
    int  n;
#else
    int  count;
#endif
    int  i;
    char see_invisible;

#ifdef GCWINNT
    n = 0;
#else
    count = 0;
#endif
    see_invisible = haskey(system_config->see_invisible_key);
    for (i = 0; i < nterms; i++) {
#ifdef GCWINNT
        if (usroff(i)->usrcls > BBSPRV) {
            if ((!(usroff(i)->flags & INVISB) || see_invisible)) {
                n++;
            }
        }
    }
    return (spr("%d", n));
}

/*
 * Return the permitted invisible-user count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CC96.
 */
char *EXPORT tvar_fusi_invis(void)
{
    int count;
    int user_number;

    count = 0;
    if (!haskey(system_config->see_invisible_key)) {
        return ("???");
    }
    for (user_number = 0; user_number < nterms; user_number++) {
        if (usroff(user_number)->usrcls > BBSPRV && usroff(user_number)->flags & INVISB) {
#else
        if (user[i].class > BBSPRV && (!(user[i].flags & INVISB) || see_invisible)) {
#endif
            count++;
        }
    }
    return (spr("%d", count));
}

#ifdef GCWINNT
/*
 * Return the visible busy-user count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CCF1.
 */
char *EXPORT tvar_fusi_busy(void)
{
    int  count;
    char see_invisible;
    int  user_number;

    count = 0;
    see_invisible = haskey(system_config->see_invisible_key);
    for (user_number = 0; user_number < nterms; user_number++) {
        if (usroff(user_number)->usrcls > BBSPRV) {
            if (usroff(user_number)->flags & NOINJO &&
                (!(usroff(user_number)->flags & INVISB) || see_invisible)) {
                count++;
            }
        }
    }
    return (spr("%d", count));
}

/*
 * Return the configured channel-group count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CD54.
 */
char *EXPORT tvar_fusi_chngrps(void)
#else
/*
 * Return the permitted invisible-user count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:18E7.
 */
char *tvar_fusi_invis(void)
#endif
{
    int count;
#ifdef GCWINNT
    int group;
#else
    int i;
#endif

    count = 0;
#ifdef GCWINNT
    for (group = 1; group < 17; group++) {
        if (grtype[group]) {
#else
    if (!haskey(system_config->see_invisible_key)) {
        return ("???");
    }
    for (i = 0; i < nterms; i++) {
        if (user[i].class > BBSPRV && user[i].flags & INVISB) {
#endif
            count++;
        }
    }
    return (spr("%d", count));
}

#ifdef GCWINNT
/*
 * Return all credits ever posted.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CD7D.
 */
char *EXPORT tvar_fusi_tcredevr(void)
#else
/*
 * Return the visible busy-user count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:196F.
 */
char *tvar_fusi_busy(void)
#endif
{
#ifndef GCWINNT
    int  count;
    int  i;
    char see_invisible;
#endif

#ifndef GCWINNT
    count = 0;
    see_invisible = haskey(system_config->see_invisible_key);
    for (i = 0; i < nterms; i++) {
        if (user[i].class > BBSPRV && user[i].flags & NOINJO &&
            (!(user[i].flags & INVISB) || see_invisible)) {
            count++;
        }
    }
    return (spr("%d", count));
}

/*
 * Return the configured channel-group count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1A0D.
 */
char *tvar_fusi_chngrps(void)
{
    int i;
    int count;

    count = 0;
    for (i = 1; i < 17; i++) {
        if (grtype[i]) {
            count++;
        }
    }
    return (spr("%d", count));
}

/*
 * Return all credits ever posted.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1A3F.
 */
char *tvar_fusi_tcredevr(void)
{
#endif
    return (ul2as(sv2.paidpst + sv2.freepst));
}

#ifdef GCWINNT
/*
 * Return all credits posted since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CD9C.
 */
char *EXPORT tvar_fusi_tcredtdy(void)
#else
/*
 * Return all credits posted since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1A6E.
 */
char *tvar_fusi_tcredtdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ul2as(sv2.paidpst + sv2.freepst - (statistics->paidpst + statistics->freepst)));
}

#ifdef GCWINNT
/*
 * Return free credits ever posted.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CDCD.
 */
char *EXPORT tvar_fusi_fcredevr(void)
#else
/*
 * Return free credits ever posted.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1AC8.
 */
char *tvar_fusi_fcredevr(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ul2as(sv2.freepst));
}

#ifdef GCWINNT
/*
 * Return free credits posted since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CDDF.
 */
char *EXPORT tvar_fusi_fcredtdy(void)
#else
/*
 * Return free credits posted since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1AE7.
 */
char *tvar_fusi_fcredtdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ul2as(sv2.freepst - statistics->freepst));
}

#ifdef GCWINNT
/*
 * Return paid credits ever posted.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CDFB.
 */
char *EXPORT tvar_fusi_pcredevr(void)
#else
/*
 * Return paid credits ever posted.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1B1B.
 */
char *tvar_fusi_pcredevr(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ul2as(sv2.paidpst));
}

#ifdef GCWINNT
/*
 * Return paid credits posted since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CE0D.
 */
char *EXPORT tvar_fusi_pcredtdy(void)
#else
/*
 * Return paid credits posted since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1B3A.
 */
char *tvar_fusi_pcredtdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ul2as(sv2.paidpst - statistics->paidpst));
}

#ifdef GCWINNT
/*
 * Return credits used since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CE29.
 */
char *EXPORT tvar_fusi_ucredtdy(void)
#else
/*
 * Return credits used since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1B6E.
 */
char *tvar_fusi_ucredtdy(void)
#endif
{
#ifdef GCWINNT
    int tot;
    int i;
    int j;
#else
    int  i;
    int  hour;
    long total;
#endif

#ifdef GCWINNT
    tot = 0;
#else
    total = 0L;
#endif
    for (i = 0; i < 16; i++) {
#ifdef GCWINNT
        for (j = 0; j < 24; j++) {
            tot += sv3.crdghr[i][j] - statistics->crdghr[i][j];
#else
        for (hour = 0; hour < 24; hour++) {
            total += sv3.crdghr[i][hour] - statistics->crdghr[i][hour];
#endif
        }
    }
#ifdef GCWINNT
    return (ul2as(tot));
#else
    return (ul2as(total));
#endif
}

#ifdef GCWINNT
/*
 * Return rounded connect hours since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CE7B.
 */
char *EXPORT tvar_fusi_hourstdy(void)
#else
/*
 * Return rounded connect hours since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1BE9.
 */
char *tvar_fusi_hourstdy(void)
#endif
{
#ifdef GCWINNT
    int tot;
    int i;
    int j;
#else
    int  i;
    int  hour;
    long total;
#endif

#ifdef GCWINNT
    tot = 0;
#else
    total = 0L;
#endif
    for (i = 0; i < 16; i++) {
#ifdef GCWINNT
        for (j = 0; j < 24; j++) {
            tot += sv3.secghr[i][j] - statistics->secghr[i][j];
#else
        for (hour = 0; hour < 24; hour++) {
            total += sv3.secghr[i][hour] - statistics->secghr[i][hour];
#endif
        }
    }
#ifdef GCWINNT
    return (l2as((tot + 1800) / 3600));
#else
    return (l2as((total + 1800L) / 3600L));
#endif
}

#ifdef GCWINNT
/*
 * Return credits used per rounded connect hour.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CED5.
 */
char *EXPORT tvar_fusi_crdperhr(void)
#else
/*
 * Return credits used per rounded connect hour.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1C77.
 */
char *tvar_fusi_crdperhr(void)
#endif
{
#ifdef GCWINNT
    int hrs;
    int crd;
    int i;
    int j;
#else
    int  i;
    int  hour;
    long creds;
    long hours;
#endif

#ifdef GCWINNT
    crd = 0;
    hrs = 0;
#else
    creds = 0L;
    hours = 0L;
#endif
    for (i = 0; i < 16; i++) {
#ifdef GCWINNT
        for (j = 0; j < 24; j++) {
            crd += sv3.crdghr[i][j] - statistics->crdghr[i][j];
            hrs += sv3.secghr[i][j] - statistics->secghr[i][j];
#else
        for (hour = 0; hour < 24; hour++) {
            creds += sv3.crdghr[i][hour] - statistics->crdghr[i][hour];
            hours += sv3.secghr[i][hour] - statistics->secghr[i][hour];
#endif
        }
    }
#ifdef GCWINNT
    hrs = (hrs + 1800) / 3600;
    return (l2as(hrs > 0 ? crd / hrs : 0));
#else
    hours = (hours + 1800L) / 3600L;
    return (l2as(hours > 0L ? creds / hours : 0L));
#endif
}

#ifdef GCWINNT
/*
 * Return calls since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CF7D.
 */
char *EXPORT tvar_fusi_callstdy(void)
#else
/*
 * Return calls since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1D7D.
 */
char *tvar_fusi_callstdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (l2as(sv2.totcalls - statistics->totcalls));
}

#ifdef GCWINNT
/*
 * Return new accounts since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CF99.
 */
char *EXPORT tvar_fusi_newtdy(void)
#else
/*
 * Return new accounts since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1DB1.
 */
char *tvar_fusi_newtdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (l2as(sv2.numact - statistics->numact));
}

#ifdef GCWINNT
/*
 * Return the saved monthly call count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CFB5.
 */
char *EXPORT tvar_fusi_callsmnth(void)
#else
/*
 * Return the saved monthly call count.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1DDD.
 */
char *tvar_fusi_callsmnth(void)
#endif
{
#ifdef GCWINNT
    long total;
#endif
    int  i;
#ifndef GCWINNT
    long total;
#endif

#ifdef GCWINNT
    total = 0;
#else
    total = 0L;
#endif
    for (i = 0; i < 8; i++) {
        total += statistics->calls[i];
    }
    return (l2as(total));
}

#ifdef GCWINNT
/*
 * Return uploads since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CFD0.
 */
char *EXPORT tvar_fusi_uptdy(void)
#else
/*
 * Return uploads since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1E28.
 */
char *tvar_fusi_uptdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (l2as(sv.uplds - statistics->uplds));
}

#ifdef GCWINNT
/*
 * Return downloads since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041CFEC.
 */
char *EXPORT tvar_fusi_dltdy(void)
#else
/*
 * Return downloads since midnight.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1E5C.
 */
char *tvar_fusi_dltdy(void)
#endif
{
#ifdef GCWINNT

#endif
    return (l2as(sv.dwnlds - statistics->dwnlds));
}

#ifdef GCWINNT
/*
 * Return the host X.25 packet statistic.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D008.
 */
char *EXPORT tvar_fusi_x25kps(void)
#else
/*
 * Return the host X.25 packet statistic.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1E90.
 */
char *tvar_fusi_x25kps(void)
#endif
{
#ifdef GCWINNT

#endif
    return (l2as(sv2.x25kps));
}

#ifdef GCWINNT
/*
 * Return the host X.25 byte statistic.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D01A.
 */
char *EXPORT tvar_fusi_x25mbs(void)
#else
/*
 * Return the host X.25 byte statistic.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1EAF.
 */
char *tvar_fusi_x25mbs(void)
#endif
{
#ifdef GCWINNT

#endif
    return (l2as(sv2.x25mbs));
}

#ifdef GCWINNT
/*
 * Return the FU Globals handler position.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D02C.
 */
char *EXPORT tvar_fusi_glohndlr(void)
#else
/*
 * Return the FU Globals handler position.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1ECE.
 */
char *tvar_fusi_glohndlr(void)
#endif
{
    int i;

    for (i = 0; i < nglobs && i < 50; i++) {
        if (globs[i] == fuglob) {
            break;
        }
    }
#ifdef GCWINNT
    return (i < 50 ? spr("%d", i) : "ERROR!");
#else
    if (i < 50) {
        return (spr("%d", i));
    }
    return ("ERROR!");
#endif
}

#ifdef GCWINNT
/*
 * Return the edition version text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D06D.
 */
char *EXPORT tvar_fusi_vnum(void)
#else
/*
 * Return the edition version text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1F21.
 */
char *tvar_fusi_vnum(void)
#endif
{
#ifdef GCWINNT

    return (short_version);
#else
    return (version_text);
#endif
}

#ifdef GCWINNT
/*
 * Return the last midnight-cleanup date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D073.
 */
char *EXPORT tvar_fusi_lastmcu(void)
#else
/*
 * Return the last midnight-cleanup date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1F37.
 */
char *tvar_fusi_lastmcu(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ncdate(sv2.lastmcu));
}

#ifdef GCWINNT
/*
 * Return the active audit entry time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D087.
 */
char *EXPORT tvar_at_time(void)
#else
/*
 * Return the active audit entry time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1F4F.
 */
char *tvar_at_time(void)
#endif
{
#ifdef GCWINNT

    return (!audit_text ? "" : unpad(spr("%.5s", audit_text)));
}

/*
 * Return the active audit entry date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D0B2.
 */
char *EXPORT tvar_at_date(void)
{

    return (!audit_text ? "" : unpad(spr("%.8s", audit_text + 6)));
}

/*
 * Return the active audit entry location.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D0E1.
 */
char *EXPORT tvar_at_location(void)
{

    return (!audit_text ? "" : unpad(spr("%.20s", audit_text + 47)));
}

/*
 * Return the active audit location with a shortened channel label.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D110.
 */
char *EXPORT tvar_at_locshort(void)
{

    if (!audit_text) {
#else
    if (audit_text == NULL) {
#endif
        return ("");
    }
#ifdef GCWINNT
    if (sameto("Chan ", audit_text + 47)) {
        return (spr("%.2s", audit_text + 52));
    }
    return (unpad(spr("%.20s", audit_text + 47)));
#else
    return (unpad(spr("%.5s", audit_text)));
#endif
}

#ifdef GCWINNT
/*
 * Return the first active audit text line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D171.
 */
char *EXPORT tvar_at_line1(void)
#else
/*
 * Return the active audit entry date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1F93.
 */
char *tvar_at_date(void)
#endif
{
#ifdef GCWINNT

    return (!audit_text ? "" : unpad(spr("%.32s", audit_text + 14)));
#else
    if (audit_text == NULL) {
        return ("");
    }
    return (unpad(spr("%.8s", ((struct fu_audit_record *)audit_text)->date)));
#endif
}

#ifdef GCWINNT
/*
 * Return the second active audit text line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D1A0.
 */
char *EXPORT tvar_at_line2(void)
#else
/*
 * Return the active audit entry location.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:1FDA.
 */
char *tvar_at_location(void)
#endif
{
#ifdef GCWINNT

    return (!audit_text ? "" : unpad(spr("%.65s", audit_text + 67)));
#else
    if (audit_text == NULL) {
        return ("");
    }
    return (unpad(spr("%.20s", ((struct fu_audit_record *)audit_text)->locatn)));
#endif
}

#ifdef GCWINNT
/*
 * Select the current channel record and return the file sender User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D1CF.
 */
char *EXPORT tvar_fu_fromuser(void)
#else
/*
 * Return the active audit location with a shortened channel label.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2021.
 */
char *tvar_at_locshort(void)
#endif
{
#ifndef GCWINNT
    if (audit_text == NULL) {
        return ("");
    }
    if (sameto("Chan ", ((struct fu_audit_record *)audit_text)->locatn)) {
        return (spr("%.2s", &((struct fu_audit_record *)audit_text)->locatn[5]));
    }
    return (unpad(spr("%.20s", ((struct fu_audit_record *)audit_text)->locatn)));
}
#endif

#ifndef GCWINNT
/*
 * Return the first active audit text line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:20AA.
 */
char *tvar_at_line1(void)
{
    if (audit_text == NULL) {
        return ("");
    }
    return (unpad(spr("%.32s", ((struct fu_audit_record *)audit_text)->line1)));
}

/*
 * Return the second active audit text line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:20F1.
 */
char *tvar_at_line2(void)
{
    if (audit_text == NULL) {
        return ("");
    }
    return (unpad(spr("%.65s", ((struct fu_audit_record *)audit_text)->line2)));
}

/*
 * Select the current channel record and return the file sender User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2138.
 */
char *tvar_fu_fromuser(void)
{
#endif
    current_user = channel_user(usrnum);
    return (current_user->sender_id);
}

#ifdef GCWINNT
/*
 * Read and format the current time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D1EC.
 */
char *EXPORT tvar_fu_time(void)
#else
/*
 * Read and format the current time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:216F.
 */
char *tvar_fu_time(void)
#endif
{
#ifdef GCWINNT

#endif
    gettime(&current_time);
    return (format_time(&current_time));
}

#ifdef GCWINNT
/*
 * Return the current weekday name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D203.
 */
char *EXPORT tvar_fu_daytoday(void)
#else
/*
 * Return the current weekday name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2192.
 */
char *tvar_fu_daytoday(void)
#endif
{
#ifdef GCWINNT

#endif
    return (weekday_name(daytoday()));
}

#ifdef GCWINNT
/*
 * Read and format the current date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D213.
 */
char *EXPORT tvar_fu_date(void)
#else
/*
 * Read and format the current date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:21A5.
 */
char *tvar_fu_date(void)
#endif
{
#ifdef GCWINNT

#endif
    getdate(&current_date);
    return (format_long_date(&current_date));
}

#ifdef GCWINNT
/*
 * Copy the last command in lower case.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D22A.
 */
char *EXPORT tvar_fu_lastcmd(void)
#else
/*
 * Copy the last command in lower case.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:21C8.
 */
char *tvar_fu_lastcmd(void)
#endif
{
#ifdef GCWINNT

#endif
    stzcpy(scratch_buffer, strlwr(margv[0]), 256);
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the terminal attribute-reset sequence.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D251.
 */
char *EXPORT tvar_fu_killansi(void)
#else
/*
 * Return the terminal attribute-reset sequence.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2211.
 */
char *tvar_fu_killansi(void)
#endif
{
#ifdef GCWINNT

#endif
    return ("\033[0m ");
}

#ifdef GCWINNT
/*
 * Return the mean age of online users with a recorded age.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D257.
 */
char *EXPORT tvar_fu_avgage(void)
#else
/*
 * Return the mean age of online users with a recorded age.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:221E.
 */
char *tvar_fu_avgage(void)
#endif
{
#ifdef GCWINNT
    int tot;
    int n;
#endif
    int i;
    int age;
#ifndef GCWINNT
    int total;
    int count;
#endif

#ifdef GCWINNT
    tot = 0;
    n = 0;
#else
    total = 0;
    count = 0;
#endif
    for (i = 0; i < nterms; i++) {
#ifdef GCWINNT
        if (usroff(i)->usrcls > ONLINE) {
#else
        if (user[i].class > ONLINE) {
#endif
            age = uacoff(i)->age;
            if (age > 0) {
#ifdef GCWINNT
                tot += age;
                n++;
#else
                total += age;
                count++;
#endif
            }
        }
    }
#ifdef GCWINNT
    if (!tot || !n) {
#else
    if (total == 0 || count == 0) {
#endif
        return ("0");
    }
#ifdef GCWINNT
    return (spr("%d", tot / n));
#else
    return (spr("%d", total / count));
#endif
}

#ifdef GCWINNT
/*
 * Return the mean age accumulated by the current user list.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D2B5.
 */
char *EXPORT tvar_fu_avgage2(void)
#else
/*
 * Return the mean age accumulated by the current user list.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:229F.
 */
char *tvar_fu_avgage2(void)
#endif
{
#ifdef GCWINNT

    debug_log("fuptr->tempint3 is ", current_user->counter3);
    debug_log("fuptr->tempint2 is ", current_user->counter2);
    return (!current_user->counter2 || !current_user->counter3
                ? "0"
                : spr("%d", current_user->counter3 / current_user->counter2));
#else
    if (current_user->counter2 == 0 || current_user->counter3 == 0) {
        return ("0");
    }
    return (spr("%d", current_user->counter3 / current_user->counter2));
#endif
}

#ifdef GCWINNT
/*
 * Return the current channel input/AFK text buffer.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D325.
 */
char *EXPORT tvar_fu_lastline(void)
#else
/*
 * Return the current channel input/AFK text buffer.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:22FE.
 */
char *tvar_fu_lastline(void)
#endif
{
#ifdef GCWINNT

#endif
    return (current_user->last_input);
}

#ifdef GCWINNT
/*
 * Return message text after the recipient in the saved input line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D330.
 */
char *EXPORT tvar_fu_dmsgwhsp(void)
#else
/*
 * Return message text after the recipient in the saved input line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2317.
 */
char *tvar_fu_dmsgwhsp(void)
#endif
{
#ifdef GCWINNT
    char *txt;
    int   offset;
#else
    char *ptr;
    int   pos;
#endif

#ifdef GCWINNT
    txt = current_user->last_input;
    if (!strlen(txt)) {
#else
    ptr = current_user->last_input;
    if (!strlen(ptr)) {
#endif
        return ("");
    }
#ifdef GCWINNT
    txt++;
    while (*txt == ' ') {
        txt++;
    }
    parse_user_id(txt, &offset, module[usrptr->state]->descrp, 0, 1);
    if (!offset) {
#else
    do {
        ptr++;
    } while (*ptr == ' ');
    parse_user_id(ptr, &pos, module[usrptr->state]->descrp, 0, 1);
    if (pos == 0) {
#endif
        do {
#ifdef GCWINNT
            txt++;
            if (!*txt) {
#else
            ptr++;
            if (*ptr == '\0') {
#endif
                return ("");
            }
#ifdef GCWINNT
        } while (*txt != ' ');
        txt++;
        while (*txt == ' ') {
            txt++;
        }
        return (txt);
#else
        } while (*ptr != ' ');
        do {
            ptr++;
        } while (*ptr == ' ');
        return (ptr);
#endif
    }
#ifdef GCWINNT
    return (txt + offset);
#else
    return (ptr + pos);
#endif
}

#ifdef GCWINNT
/*
 * Set the current host channel invisible and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D3B1.
 */
char *EXPORT tvar_fu_invisible(void)
#else
/*
 * Set the current host channel invisible and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:23D5.
 */
char *tvar_fu_invisible(void)
#endif
{
#ifdef GCWINNT

#endif
    usrptr->flags |= INVISB;
    return ("");
}

#ifdef GCWINNT
/*
 * Set the current host channel visible and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D3C4.
 */
char *EXPORT tvar_fu_visible(void)
#else
/*
 * Set the current host channel visible and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:23F7.
 */
char *tvar_fu_visible(void)
#endif
{
#ifdef GCWINNT

#endif
    usrptr->flags &= ~INVISB;
    return ("");
}

#ifdef GCWINNT
/*
 * Toggle current host channel visibility and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D3D7.
 */
char *EXPORT tvar_fu_invtoggle(void)
#else
/*
 * Toggle current host channel visibility and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2419.
 */
char *tvar_fu_invtoggle(void)
#endif
{
#ifdef GCWINNT

#endif
    usrptr->flags ^= INVISB;
    return ("");
}

#ifdef GCWINNT
/*
 * Return the active global command name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D3EA.
 */
char *EXPORT tvar_fu_cmd(void)
#else
/*
 * Return the active global command name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:243B.
 */
char *tvar_fu_cmd(void)
#endif
{
#ifdef GCWINNT

#endif
    return (command_name);
}

#ifdef GCWINNT
/*
 * Return alias 1 of global command 37.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D3F0.
 */
char *EXPORT tvar_fu_cmd37_1(void)
#else
/*
 * Return alias 1 of global command 37.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2449.
 */
char *tvar_fu_cmd37_1(void)
#endif
{
#ifdef GCWINNT

    return (command_table[37].name1);
#else
    return (command_table[FCOFF1].name1);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 2 of global command 37.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D3FB.
 */
char *EXPORT tvar_fu_cmd37_2(void)
#else
/*
 * Return alias 2 of global command 37.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2462.
 */
char *tvar_fu_cmd37_2(void)
#endif
{
#ifdef GCWINNT

    return (command_table[37].name2);
#else
    return (command_table[FCOFF1].name2);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 1 of global command 38.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D406.
 */
char *EXPORT tvar_fu_cmd38_1(void)
#else
/*
 * Return alias 1 of global command 38.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:247B.
 */
char *tvar_fu_cmd38_1(void)
#endif
{
#ifdef GCWINNT

    return (command_table[38].name1);
#else
    return (command_table[FCOFF2].name1);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 2 of global command 38.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D411.
 */
char *EXPORT tvar_fu_cmd38_2(void)
#else
/*
 * Return alias 2 of global command 38.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2494.
 */
char *tvar_fu_cmd38_2(void)
#endif
{
#ifdef GCWINNT

    return (command_table[38].name2);
#else
    return (command_table[FCOFF2].name2);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 1 of global command 60.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D41C.
 */
char *EXPORT tvar_fu_cmd60_1(void)
#else
/*
 * Return alias 1 of global command 60.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:24AD.
 */
char *tvar_fu_cmd60_1(void)
#endif
{
#ifdef GCWINNT

    return (command_table[60].name1);
#else
    return (command_table[FCRDFG].name1);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 2 of global command 60.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D427.
 */
char *EXPORT tvar_fu_cmd60_2(void)
#else
/*
 * Return alias 2 of global command 60.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:24C6.
 */
char *tvar_fu_cmd60_2(void)
#endif
{
#ifdef GCWINNT

    return (command_table[60].name2);
#else
    return (command_table[FCRDFG].name2);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 1 of global command 62.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D432.
 */
char *EXPORT tvar_fu_cmd62_1(void)
#else
/*
 * Return alias 1 of global command 62.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:24DF.
 */
char *tvar_fu_cmd62_1(void)
#endif
{
#ifdef GCWINNT

    return (command_table[62].name1);
#else
    return (command_table[FCACCF].name1);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 2 of global command 62.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D43D.
 */
char *EXPORT tvar_fu_cmd62_2(void)
#else
/*
 * Return alias 2 of global command 62.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:24F8.
 */
char *tvar_fu_cmd62_2(void)
#endif
{
#ifdef GCWINNT

    return (command_table[62].name2);
#else
    return (command_table[FCACCF].name2);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 1 of global command 99.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D448.
 */
char *EXPORT tvar_fu_cmd99_1(void)
#else
/*
 * Return alias 1 of global command 99.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2511.
 */
char *tvar_fu_cmd99_1(void)
#endif
{
#ifdef GCWINNT

    return (command_table[99].name1);
#else
    return (command_table[FCAFK].name1);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 2 of global command 99.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D453.
 */
char *EXPORT tvar_fu_cmd99_2(void)
#else
/*
 * Return alias 2 of global command 99.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:252A.
 */
char *tvar_fu_cmd99_2(void)
#endif
{
#ifdef GCWINNT

    return (command_table[99].name2);
#else
    return (command_table[FCAFK].name2);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 1 of global command 107.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D45E.
 */
char *EXPORT tvar_fu_cmd107_1(void)
#else
/*
 * Return alias 1 of global command 107.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2543.
 */
char *tvar_fu_cmd107_1(void)
#endif
{
#ifdef GCWINNT

    return (command_table[107].name1);
#else
    return (command_table[FCKBLK].name1);
#endif
}

#ifdef GCWINNT
/*
 * Return alias 2 of global command 107.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D469.
 */
char *EXPORT tvar_fu_cmd107_2(void)
#else
/*
 * Return alias 2 of global command 107.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:255C.
 */
char *tvar_fu_cmd107_2(void)
#endif
{
#ifdef GCWINNT

    return (command_table[107].name2);
#else
    return (command_table[FCKBLK].name2);
#endif
}

#ifdef GCWINNT
/*
 * Stop any active display, mark the current user paused and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D474.
 */
char *EXPORT tvar_pause_fu(void)
#else
/*
 * Stop any active display, mark the current user paused and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2575.
 */
char *tvar_pause_fu(void)
#endif
{
#ifdef GCWINNT

#endif
    current_user = channel_user(usrnum);
    if (!(current_user->flags & UF_PAUSED)) {
        if (current_user->saved_state >= 0 && current_user->saved_substate >= 0 &&
            current_user->module_state >= 0 && current_user->module_state != GCOMEDT &&
            current_user->flags & UF_LOADED) {
            if (current_user->module_state == ATYPE || current_user->module_state == BTYPE ||
                current_user->module_state == DODIR || current_user->module_state == RCNTHDR) {
                if (current_user->module_state == ATYPE || current_user->module_state == BTYPE) {
                    fclose(current_user->fp);
                }
                if (current_user->flags & UF_BSYFU) {
                    usrptr->flags &= ~NOINJO;
                    current_user->flags &= ~UF_BSYFU;
                }
            }
            current_user->total = current_user->counter1 = current_user->counter2 =
                current_user->counter3 = 0;
            restore_user_state(current_user, -1);
        }
        current_user->counter1 = 0;
        current_user->flags |= UF_PAUSED;
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Clear the current user pause and its counter; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D5B4.
 */
char *EXPORT tvar_unpause_fu(void)
#else
/*
 * Clear the current user pause and its counter; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2782.
 */
char *tvar_unpause_fu(void)
#endif
{
#ifdef GCWINNT

#endif
    if (usrnum >= 0 && usrnum < nterms) {
        current_user = channel_user(usrnum);
        if (current_user->flags & UF_PAUSED) {
            current_user->flags &= ~UF_PAUSED;
            current_user->counter1 = 0;
        }
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Clear the other user pause while preserving the selected record; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D614.
 */
char *EXPORT tvar_unpause_fuo(void)
#else
/*
 * Clear the other user pause while preserving the selected record; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:280F.
 */
char *tvar_unpause_fuo(void)
#endif
{
#ifdef GCWINNT
    struct fu_user *savfuo;
#else
    struct fu_user *saved_user;
#endif

    if (othusn >= 0 && othusn < nterms) {
#ifdef GCWINNT
        savfuo = other_user;
#else
        saved_user = other_user;
#endif
        other_user = channel_user(othusn);
        if (other_user->flags & UF_PAUSED) {
            other_user->flags &= ~UF_PAUSED;
            other_user->counter1 = 0;
        }
#ifdef GCWINNT
        other_user = savfuo;
#else
        other_user = saved_user;
#endif
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Schedule the current channel hangup and lock its input; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D681.
 */
char *EXPORT tvar_fuu_seeya(void)
#else
/*
 * Schedule the current channel hangup and lock its input; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:28D0.
 */
char *tvar_fuu_seeya(void)
#endif
{
#ifdef GCWINNT

#endif
    current_user = channel_user(usrnum);
    current_user->flags2 |= UF2_HANGUP;
    current_user->counter2 = 0;
    btuxnf(usrnum, 0, 0);
    btulok(usrnum, 1);
    btucli(usrnum);
    usaptr->scnbrk = 2;
    return ("");
}

#ifdef GCWINNT
/*
 * Schedule the other channel hangup and lock its input; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D6F6.
 */
char *EXPORT tvar_fuo_seeya(void)
#else
/*
 * Schedule the other channel hangup and lock its input; return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:296C.
 */
char *tvar_fuo_seeya(void)
#endif
{
#ifdef GCWINNT
    struct fu_user *savfuo;
#else
    struct fu_user *saved_user;
#endif

    if (othusn >= 0 && othusn < nterms) {
#ifdef GCWINNT
        savfuo = other_user;
#else
        saved_user = other_user;
#endif
        other_user = channel_user(othusn);
        other_user->flags2 |= UF2_HANGUP;
        other_user->counter2 = 0;
        btuxnf(othusn, 0, 0);
        btulok(othusn, 1);
        btucli(othusn);
        uacoff(othusn)->scnbrk = 2;
#ifdef GCWINNT
        other_user = savfuo;
#else
        other_user = saved_user;
#endif
    }
    return ("");
}

#ifdef GCWINNT
/*
 * Select the other channel FU record and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D7A2.
 */
char *EXPORT tvar_fuo_setfuo(void)
#else
/*
 * Select the other channel FU record and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2A68.
 */
char *tvar_fuo_setfuo(void)
#endif
{
#ifdef GCWINNT

#endif
    other_user = channel_user(othusn);
    return ("");
}

#ifdef GCWINNT
/*
 * Return the other user User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D7BA.
 */
char *EXPORT tvar_fuo_uid(void)
#else
/*
 * Return the other user User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2A93.
 */
char *tvar_fuo_uid(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->userid);
}

#ifdef GCWINNT
/*
 * Return the other user nickname.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D7C2.
 */
char *EXPORT tvar_fuo_nickname(void)
#else
/*
 * Return the other user nickname.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2AA9.
 */
char *tvar_fuo_nickname(void)
#endif
{
#ifdef GCWINNT

    return (!other_user->nickname[0] ? othuap->userid : other_user->nickname);
#else
    if (other_user->nickname[0] == '\0') {
        return (othuap->userid);
    }
    return (other_user->nickname);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user nickname with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D7E0.
 */
char *EXPORT tvar_fuo_dullnick(void)
#else
/*
 * Return the other user nickname with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2AE3.
 */
char *tvar_fuo_dullnick(void)
#endif
{
#ifdef GCWINNT

#endif
    stzcpy(scratch_buffer, other_user->nickname, 50);
#ifdef GCWINNT
    return (!other_user->nickname[0] ? othuap->userid : stpans(scratch_buffer));
#else
    if (other_user->nickname[0] == '\0') {
        return (othuap->userid);
    }
    return (stpans(scratch_buffer));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user tag line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D81C.
 */
char *EXPORT tvar_fuo_tagline(void)
#else
/*
 * Return the other user tag line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2B4E.
 */
char *tvar_fuo_tagline(void)
#endif
{
#ifdef GCWINNT

    return (!other_user->tagline[0] ? "<NONE SET>" : other_user->tagline);
#else
    if (other_user->tagline[0] == '\0') {
        return ("<NONE SET>");
    }
    return (other_user->tagline);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user tag line with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D837.
 */
char *EXPORT tvar_fuo_dulltag(void)
#else
/*
 * Return the other user tag line with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2B7F.
 */
char *tvar_fuo_dulltag(void)
#endif
{
#ifdef GCWINNT

#endif
    stzcpy(scratch_buffer, other_user->tagline, 50);
#ifdef GCWINNT
    return (!other_user->tagline[0] ? "<NONE SET>" : stpans(scratch_buffer));
#else
    if (other_user->tagline[0] == '\0') {
        return ("<NONE SET>");
    }
    return (stpans(scratch_buffer));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user real name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D870.
 */
char *EXPORT tvar_fuo_realname(void)
#else
/*
 * Return the other user real name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2BE1.
 */
char *tvar_fuo_realname(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->usrnam);
}

#ifdef GCWINNT
/*
 * Return the other user password subject to the configured display restriction.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D87B.
 */
char *EXPORT tvar_fuo_password(void)
#else
/*
 * Return the other user password subject to the configured display restriction.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2BFA.
 */
char *tvar_fuo_password(void)
#endif
{
#ifdef GCWINNT

#endif
    if (system_config->flags & CF_HIDEPSW) {
        return ("<N/A>");
    }
    return (othuap->psword);
}

#ifdef GCWINNT
/*
 * Return the other user phone number.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D89B.
 */
char *EXPORT tvar_fuo_phone(void)
#else
/*
 * Return the other user phone number.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2C32.
 */
char *tvar_fuo_phone(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->usrpho);
}

#ifdef GCWINNT
/*
 * Return the other user company/address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D8A8.
 */
char *EXPORT tvar_fuo_company(void)
#else
/*
 * Return the other user company/address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2C4B.
 */
char *tvar_fuo_company(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->usrad1);
}

#ifdef GCWINNT
/*
 * Return the other user second address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D8B3.
 */
char *EXPORT tvar_fuo_address2(void)
#else
/*
 * Return the other user second address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2C64.
 */
char *tvar_fuo_address2(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->usrad2);
}

#ifdef GCWINNT
/*
 * Return the other user third address line with the configured postal-code restriction.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D8BE.
 */
char *EXPORT tvar_fuo_address3(void)
#else
/*
 * Return the other user third address line with the configured postal-code restriction.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2C7D.
 */
char *tvar_fuo_address3(void)
#endif
{
#ifdef GCWINNT

#endif
    if (haskey(system_config->postal_code_key)) {
        return (othuap->usrad3);
    }
    return (tvar_fuo_citystate());
}

#ifdef GCWINNT
/*
 * Return the other user city/state portion of the address.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D8E7.
 */
char *EXPORT tvar_fuo_citystate(void)
#else
/*
 * Return the other user city/state portion of the address.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2CBB.
 */
char *tvar_fuo_citystate(void)
#endif
{
    char *ptr;

    stzcpy(scratch_buffer, othuap->usrad3, 30);
#ifdef GCWINNT
    for (ptr = scratch_buffer; *ptr && (*ptr < '0' || *ptr > '9'); ptr++) {
#else
    ptr = scratch_buffer;
    while (*ptr && (*ptr < '0' || *ptr > '9')) {
        ptr++;
#endif
    }
    *ptr = 0;
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the other user fourth address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D925.
 */
char *EXPORT tvar_fuo_address4(void)
#else
/*
 * Return the other user fourth address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2D3C.
 */
char *tvar_fuo_address4(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->usrad4);
}

#ifdef GCWINNT
/*
 * Return the other user class name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D932.
 */
char *EXPORT tvar_fuo_class(void)
#else
/*
 * Return the other user class name.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2D55.
 */
char *tvar_fuo_class(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->curcls);
}

#ifdef GCWINNT
/*
 * Return the other user class name in display case.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D93F.
 */
char *EXPORT tvar_fuo_classy(void)
#else
/*
 * Return the other user class name in display case.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2D6E.
 */
char *tvar_fuo_classy(void)
#endif
{
#ifdef GCWINNT

#endif
    stzcpy(scratch_buffer, othuap->curcls, 16);
    strlwr(scratch_buffer + 1);
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the other user remaining subscription days.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D971.
 */
char *EXPORT tvar_fuo_daysleft(void)
#else
/*
 * Return the other user remaining subscription days.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2DC7.
 */
char *tvar_fuo_daysleft(void)
#endif
{
#ifdef GCWINNT
    struct clstab *clsp;
#else
    struct clstab *cls;
#endif

#ifdef GCWINNT
    if (!(clsp = fndcls(othuap->curcls))) {
#else
    if ((cls = fndcls(othuap->curcls)) == NULL) {
#endif
        return ("<N/A>");
    }
#ifdef GCWINNT
    return (clsp->flags & DAYEXP ? spr("%d", othuap->daystt) : text_unlimited);
#else
    if (cls->flags & DAYEXP) {
        return (spr("%d", othuap->daystt));
    }
    return (text_unlimited);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user birthday-derived age.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041D9BF.
 */
char *EXPORT tvar_fuo_age(void)
#else
/*
 * Return the other user birthday-derived age.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2E35.
 */
char *tvar_fuo_age(void)
#endif
{
    int age;

    age = birthday_age(othuap->birthd);
    if (age >= system_config->adult_age) {
        if (!haskey(system_config->adult_age_key)) {
            return (system_config->refused_adult_class);
        }
#ifdef GCWINNT
    } else {
        if (!haskey(system_config->minor_age_key)) {
            return (system_config->refused_minor_class);
        }
#else
    } else if (!haskey(system_config->minor_age_key)) {
        return (system_config->refused_minor_class);
#endif
    }
    return (spr("%d", age));
}

#ifdef GCWINNT
/*
 * Return the other user birthday.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DA39.
 */
char *EXPORT tvar_fuo_dob(void)
#else
/*
 * Return the other user birthday.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2EDA.
 */
char *tvar_fuo_dob(void)
#endif
{
#ifdef GCWINNT

#endif
    return (othuap->birthd);
}

#ifdef GCWINNT
/*
 * Return the other user sex description.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DA46.
 */
char *EXPORT tvar_fuo_sex(void)
#else
/*
 * Return the other user sex description.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2EF3.
 */
char *tvar_fuo_sex(void)
#endif
{
#ifdef GCWINNT

    return (othuap->sex == 'M' ? "Male" : othuap->sex == 'F' ? "Female" : "?????");
#else
    if (othuap->sex == 'M') {
        return ("Male");
    }
    if (othuap->sex == 'F') {
        return ("Female");
    }
    return ("?????");
#endif
}

#ifdef GCWINNT
/*
 * Return the other user last-used time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DA7B.
 */
char *EXPORT tvar_fuo_lasttime(void)
#else
/*
 * Return the other user last-used time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2F32.
 */
char *tvar_fuo_lasttime(void)
#endif
{
#ifdef GCWINNT

#endif
    return (nctime(other_user->last_used));
}

#ifdef GCWINNT
/*
 * Return the other user last-used date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DA8C.
 */
char *EXPORT tvar_fuo_lastdate(void)
#else
/*
 * Return the other user last-used date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2F4E.
 */
char *tvar_fuo_lastdate(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ncdate(othuap->usedat));
}

#ifdef GCWINNT
/*
 * Return the other user account creation date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DAA2.
 */
char *EXPORT tvar_fuo_credate(void)
#else
/*
 * Return the other user account creation date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2F6B.
 */
char *tvar_fuo_credate(void)
#endif
{
#ifdef GCWINNT

#endif
    return (ncdate(othuap->credat));
}

#ifdef GCWINNT
/*
 * Return the other user terminal system type.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DAB8.
 */
char *EXPORT tvar_fuo_systype(void)
#else
/*
 * Return the other user terminal system type.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2F88.
 */
char *tvar_fuo_systype(void)
#endif
{
#ifdef GCWINNT

#endif
    return (sysstg[othuap->systyp]);
}

#ifdef GCWINNT
/*
 * Return the other user credit balance.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DAD0.
 */
char *EXPORT tvar_fuo_credits(void)
#else
/*
 * Return the other user credit balance.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:2FB5.
 */
char *tvar_fuo_credits(void)
#endif
{
#ifdef GCWINNT

    return (othuap->creds > 0 ? spr("+%ld", othuap->creds) : l2as(othuap->creds));
#else
    if (othuap->creds > 0L) {
        return (spr("+%ld", othuap->creds));
    }
    return (l2as(othuap->creds));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user location and AFK description.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DB12.
 */
char *EXPORT tvar_fuo_location(void)
#else
/*
 * Return the other user location and AFK description.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3017.
 */
char *tvar_fuo_location(void)
#endif
{
#ifdef GCWINNT
    char *locatn;
#else
    char *loc;
#endif

#ifdef GCWINNT
    locatn = user_location(othusn);
    if (other_user->flags & UF_AFK) {
        debug_log("In location 4", 0);
        return (system_config->flags & CF_AFKLONG
                    ? system_config->long_away_description
                    : spr("%s%s", system_config->short_away_description, locatn));
    }
    return (locatn);
#else
    loc = user_location(othusn);
    return (other_user->flags & UF_AFK
                ? (system_config->flags & CF_AFKLONG
                       ? system_config->long_away_description
                       : spr("%s%s", system_config->short_away_description, loc))
                : loc);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user channel number in hexadecimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DB7B.
 */
char *EXPORT tvar_fuo_chanhex(void)
#else
/*
 * Return the other user channel number in hexadecimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:30A8.
 */
char *tvar_fuo_chanhex(void)
#endif
{
#ifdef GCWINNT

#endif
    return (strupr(spr("%02x", channel[othusn])));
}

#ifdef GCWINNT
/*
 * Return the other user channel number in decimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DBA2.
 */
char *EXPORT tvar_fuo_chandec(void)
#else
/*
 * Return the other user channel number in decimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:30E0.
 */
char *tvar_fuo_chandec(void)
#endif
{
#ifdef GCWINNT

#endif
    return (strupr(spr("%03d", channel[othusn])));
}

#ifdef GCWINNT
/*
 * Return the other user compact status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DBC9.
 */
char *EXPORT tvar_fuo_flags(void)
#else
/*
 * Return the other user compact status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3118.
 */
char *tvar_fuo_flags(void)
#endif
{
#ifdef GCWINNT
    char flags;
#else
    char attr;
#endif

#ifdef GCWINNT
    flags = 0;
#else
    attr = 0;
#endif
    if (othkey(system_config->sysop_flag_key)) {
#ifdef GCWINNT
        flags |= 1;
#else
        attr |= AT_SYS;
#endif
    }
    if (othusp->flags & NOINJO) {
#ifdef GCWINNT
        flags |= 2;
#else
        attr |= AT_BSY;
#endif
    }
    if (othusp->flags & INVISB) {
#ifdef GCWINNT
        flags |= 4;
#else
        attr |= AT_INV;
#endif
    }
    if (other_user->flags & UF_AFK) {
#ifdef GCWINNT
        flags |= 8;
#else
        attr |= AT_AFK;
#endif
    }
#ifdef GCWINNT
    if (!flags) {
#else
    if (!attr) {
#endif
        return ("----");
    }
#ifdef GCWINNT
    if (flags == 1) {
        return (status_names[0]);
#else
    if (attr == AT_SYS) {
        return (tsys);
#endif
    }
#ifdef GCWINNT
    if (flags == 2) {
        return (status_names[1]);
#else
    if (attr == AT_BSY) {
        return (tbsy);
#endif
    }
#ifdef GCWINNT
    if (flags == 4) {
        return (status_names[2]);
#else
    if (attr == AT_INV) {
        return (tinv);
#endif
    }
#ifdef GCWINNT
    if (flags == 8) {
        return (status_names[3]);
#else
    if (attr == AT_AFK) {
        return (tafk);
#endif
    }
    strcpy(scratch_buffer, "    ");
#ifdef GCWINNT
    if (flags & 1) {
        *scratch_buffer = *status_names[0];
#else
    if (attr & AT_SYS) {
        *scratch_buffer = *tsys;
#endif
    }
#ifdef GCWINNT
    if (flags & 2) {
        scratch_buffer[1] = *status_names[1];
#else
    if (attr & AT_BSY) {
        scratch_buffer[1] = *tbsy;
#endif
    }
#ifdef GCWINNT
    if (flags & 8) {
        scratch_buffer[2] = *status_names[3];
#else
    if (attr & AT_AFK) {
        scratch_buffer[2] = *tafk;
#endif
    }
#ifdef GCWINNT
    if (flags & 4) {
        scratch_buffer[3] = *status_names[2];
#else
    if (attr & AT_INV) {
        scratch_buffer[3] = *tinv;
#endif
    }
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the other user expanded status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DCBE.
 */
char *EXPORT tvar_fuo_longflags(void)
#else
/*
 * Return the other user expanded status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3288.
 */
char *tvar_fuo_longflags(void)
#endif
{
#ifdef GCWINNT

#endif
    *scratch_buffer = 0;
    if (othkey(system_config->sysop_flag_key)) {
#ifdef GCWINNT
        strcat(scratch_buffer, status_names[0]);
#else
        strcat(scratch_buffer, tsys);
#endif
    }
    if (othusp->flags & NOINJO) {
#ifdef GCWINNT
        strcat(scratch_buffer, !*scratch_buffer ? status_names[1] : spr(",%s", status_names[1]));
#else
        strcat(scratch_buffer, *scratch_buffer == '\0' ? tbsy : spr(",%s", tbsy));
#endif
    }
    if (other_user->flags & UF_AFK) {
#ifdef GCWINNT
        strcat(scratch_buffer, !*scratch_buffer ? status_names[3] : spr(",%s", status_names[3]));
#else
        strcat(scratch_buffer, *scratch_buffer == '\0' ? tafk : spr(",%s", tafk));
#endif
    }
    if (othusp->flags & INVISB) {
#ifdef GCWINNT
        strcat(scratch_buffer, !*scratch_buffer ? status_names[2] : spr(",%s", status_names[2]));
#else
        strcat(scratch_buffer, *scratch_buffer == '\0' ? tinv : spr(",%s", tinv));
#endif
    }
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the other user line speed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DDC1.
 */
char *EXPORT tvar_fuo_baud(void)
#else
/*
 * Return the other user line speed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:33FF.
 */
char *tvar_fuo_baud(void)
#endif
{
#ifdef GCWINNT

    return ("38400");
#else
    return (l2as(((struct fu_extended_user *)othexp)->baud));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user minutes used this call.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DDC7.
 */
char *EXPORT tvar_fuo_time4call(void)
#else
/*
 * Return the other user minutes used this call.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3421.
 */
char *tvar_fuo_time4call(void)
#endif
{
#ifdef GCWINNT

    return (spr("%d", (usroff(othusn)->minut4 + 2) / 4));
#else
    return (spr("%d", (user[othusn].minut4 + 2) / 4));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user minutes used today.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DDF3.
 */
char *EXPORT tvar_fuo_time2day(void)
#else
/*
 * Return the other user minutes used today.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:345B.
 */
char *tvar_fuo_time2day(void)
#endif
{
#ifdef GCWINNT

    return (l2as((othuap->timtdy + 30) / 60));
#else
    return (l2as((othuap->timtdy + 30L) / 60L));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user minutes remaining this call.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DE13.
 */
char *EXPORT tvar_fuo_tleft4call(void)
#else
/*
 * Return the other user minutes remaining this call.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3492.
 */
char *tvar_fuo_tleft4call(void)
#endif
{
#ifdef GCWINNT

#endif
    if (othusp->cltptr->limcal == -1 && othusp->cltptr->limday == -1) {
        return (text_unlimited);
    }
#ifdef GCWINNT
    return (othusp->cltptr->limcal == -1
                ? l2as(othusp->cltptr->limday - (othuap->timtdy + 30) / 60)
                : spr("%d", othusp->cltptr->limcal - (othusp->minut4 + 2) / 4));
#else
    if (othusp->cltptr->limcal == -1) {
        return (l2as(othusp->cltptr->limday - (othuap->timtdy + 30L) / 60L));
    }
    return (spr("%d", othusp->cltptr->limcal - (othusp->minut4 + 2) / 4));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user minutes remaining today.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DEAA.
 */
char *EXPORT tvar_fuo_tleft2day(void)
#else
/*
 * Return the other user minutes remaining today.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3570.
 */
char *tvar_fuo_tleft2day(void)
#endif
{
#ifdef GCWINNT

    return (othusp->cltptr->limday == -1
                ? text_unlimited
                : l2as(othusp->cltptr->limday - (othuap->timtdy + 30) / 60));
#else
    if (othusp->cltptr->limday == -1) {
        return (text_unlimited);
    }
    return (l2as(othusp->cltptr->limday - (othuap->timtdy + 30L) / 60L));
#endif
}

#ifdef GCWINNT
/*
 * Return the other user FU Globals suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DEF4.
 */
char *EXPORT tvar_fuo_fususp(void)
#else
/*
 * Return the other user FU Globals suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:35E7.
 */
char *tvar_fuo_fususp(void)
#endif
{
#ifdef GCWINNT

    return (user_is_suspended(other_user, NULL, NULL)
                ? spr("Until %s (%s)", ncdate(other_user->suspension_date),
                      nctime(other_user->suspension_time))
                : "Not Suspended");
#else
    if (user_is_suspended(other_user, NULL, NULL)) {
        return (spr("Until %s (%s)", ncdate(other_user->suspension_date),
                    nctime(other_user->suspension_time)));
    }
    return ("Not Suspended");
#endif
}

#ifdef GCWINNT
/*
 * Return the other user persistent master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DF48.
 */
char *EXPORT tvar_fuo_haspmkey(void)
#else
/*
 * Return the other user persistent master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3653.
 */
char *tvar_fuo_haspmkey(void)
#endif
{
#ifdef GCWINNT

    return (othuap->flags & HASMST ? text_yes : text_no);
#else
    if (othuap->flags & HASMST) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user online master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DF65.
 */
char *EXPORT tvar_fuo_hasomkey(void)
#else
/*
 * Return the other user online master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:368C.
 */
char *tvar_fuo_hasomkey(void)
#endif
{
#ifdef GCWINNT

    return (othusp->flags & MASTER ? text_yes : text_no);
#else
    if (othusp->flags & MASTER) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user account protection status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DF7E.
 */
char *EXPORT tvar_fuo_protected(void)
#else
/*
 * Return the other user account protection status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:36C8.
 */
char *tvar_fuo_protected(void)
#endif
{
#ifdef GCWINNT

    return (othuap->flags & UNDAXS ? text_yes : text_no);
#else
    if (othuap->flags & UNDAXS) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user host global-command suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DF9B.
 */
char *EXPORT tvar_fuo_gcommsusp(void)
#else
/*
 * Return the other user host global-command suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3701.
 */
char *tvar_fuo_gcommsusp(void)
#endif
{
#ifdef GCWINNT

    return (othuap->flags & SUSPEN ? text_yes : text_no);
#else
    if (othuap->flags & SUSPEN) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user account deletion tag.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DFB8.
 */
char *EXPORT tvar_fuo_tag4kill(void)
#else
/*
 * Return the other user account deletion tag.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:373A.
 */
char *tvar_fuo_tag4kill(void)
#endif
{
#ifdef GCWINNT

    return (othuap->flags & DELTAG ? text_yes : text_no);
#else
    if (othuap->flags & DELTAG) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user last-paged User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DFD5.
 */
char *EXPORT tvar_fuo_repageid(void)
#else
/*
 * Return the other user last-paged User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3773.
 */
char *tvar_fuo_repageid(void)
#endif
{
#ifdef GCWINNT

    return (!other_user->last_page_user[0] ? "<N/A>" : other_user->last_page_user);
#else
    if (other_user->last_page_user[0] == '\0') {
        return ("<N/A>");
    }
    return (other_user->last_page_user);
#endif
}

#ifdef GCWINNT
/*
 * Return the other user AFK indicator.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041DFF5.
 */
char *EXPORT tvar_fuo_afk(void)
#else
/*
 * Return the other user AFK indicator.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:37A5.
 */
char *tvar_fuo_afk(void)
#endif
{
#ifdef GCWINNT

    return (other_user->flags & UF_AFK ? "AFK" : "");
#else
    if (other_user->flags & UF_AFK) {
        return ("AFK");
    }
    return ("");
#endif
}

#ifdef GCWINNT
/*
 * Select the current channel FU record and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E010.
 */
char *EXPORT tvar_fuu_setfuu(void)
#else
/*
 * Select the current channel FU record and return empty text.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:37D1.
 */
char *tvar_fuu_setfuu(void)
#endif
{
#ifdef GCWINNT

#endif
    current_user = channel_user(usrnum);
    return ("");
}

#ifdef GCWINNT
/*
 * Return the current user nickname.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E028.
 */
char *EXPORT tvar_fuu_nickname(void)
#else
/*
 * Return the current user nickname.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:37FC.
 */
char *tvar_fuu_nickname(void)
#endif
{
#ifdef GCWINNT

#endif
    return (current_user->nickname);
}

#ifdef GCWINNT
/*
 * Return the current user nickname with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E031.
 */
char *EXPORT tvar_fuu_dullnick(void)
#else
/*
 * Return the current user nickname with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3815.
 */
char *tvar_fuu_dullnick(void)
#endif
{
#ifdef GCWINNT

#endif
    stzcpy(scratch_buffer, current_user->nickname, 50);
    return (stpans(scratch_buffer));
}

#ifdef GCWINNT
/*
 * Return the current user tag line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E057.
 */
char *EXPORT tvar_fuu_tagline(void)
#else
/*
 * Return the current user tag line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:385F.
 */
char *tvar_fuu_tagline(void)
#endif
{
#ifdef GCWINNT

#endif
    return (current_user->tagline);
}

#ifdef GCWINNT
/*
 * Return the current user tag line with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E060.
 */
char *EXPORT tvar_fuu_dulltag(void)
#else
/*
 * Return the current user tag line with terminal escapes removed.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3878.
 */
char *tvar_fuu_dulltag(void)
#endif
{
#ifdef GCWINNT

#endif
    stzcpy(scratch_buffer, current_user->tagline, 50);
    return (stpans(scratch_buffer));
}

#ifdef GCWINNT
/*
 * Return the current user password subject to the configured display restriction.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E086.
 */
char *EXPORT tvar_fuu_password(void)
#else
/*
 * Return the current user password subject to the configured display restriction.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:38C2.
 */
char *tvar_fuu_password(void)
#endif
{
#ifdef GCWINNT

#endif
    if (system_config->flags & CF_HIDEPSW) {
        return ("<N/A>");
    }
    return (usaptr->psword);
}

#ifdef GCWINNT
/*
 * Return the current user city/state portion of the address.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E0A6.
 */
char *EXPORT tvar_fuu_citystate(void)
#else
/*
 * Return the current user city/state portion of the address.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:38FA.
 */
char *tvar_fuu_citystate(void)
#endif
{
    char *ptr;

    stzcpy(scratch_buffer, usaptr->usrad3, 30);
#ifdef GCWINNT
    for (ptr = scratch_buffer; *ptr && (*ptr < '0' || *ptr > '9'); ptr++) {
#else
    ptr = scratch_buffer;
    while (*ptr && (*ptr < '0' || *ptr > '9')) {
        ptr++;
#endif
    }
    *ptr = 0;
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the current user fourth address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E0E4.
 */
char *EXPORT tvar_fuu_address4(void)
#else
/*
 * Return the current user fourth address line.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:397B.
 */
char *tvar_fuu_address4(void)
#endif
{
#ifdef GCWINNT

#endif
    return (usaptr->usrad4);
}

#ifdef GCWINNT
/*
 * Return the current user class name in display case.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E0F1.
 */
char *EXPORT tvar_fuu_classy(void)
#else
/*
 * Return the current user class name in display case.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3994.
 */
char *tvar_fuu_classy(void)
#endif
{
#ifdef GCWINNT

#endif
    othuap = usaptr;
    return (tvar_fuo_classy());
}

#ifdef GCWINNT
/*
 * Return the current user birthday-derived age.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E106.
 */
char *EXPORT tvar_fuu_age(void)
#else
/*
 * Return the current user birthday-derived age.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:39BC.
 */
char *tvar_fuu_age(void)
#endif
{
#ifdef GCWINNT

#endif
    return (spr("%d", birthday_age(usaptr->birthd)));
}

#ifdef GCWINNT
/*
 * Return the current user birthday.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E129.
 */
char *EXPORT tvar_fuu_dob(void)
#else
/*
 * Return the current user birthday.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:39EA.
 */
char *tvar_fuu_dob(void)
#endif
{
#ifdef GCWINNT

#endif
    return (usaptr->birthd);
}

#ifdef GCWINNT
/*
 * Return the current user last-used time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E136.
 */
char *EXPORT tvar_fuu_lasttime(void)
#else
/*
 * Return the current user last-used time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3A03.
 */
char *tvar_fuu_lasttime(void)
#endif
{
#ifdef GCWINNT

#endif
    return (nctime(current_user->last_used));
}

#ifdef GCWINNT
/*
 * Return the current user location and AFK description.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E147.
 */
char *EXPORT tvar_fuu_location(void)
#else
/*
 * Return the current user location and AFK description.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3A1F.
 */
char *tvar_fuu_location(void)
#endif
{
#ifdef GCWINNT
    char *locatn;
#else
    char *loc;
#endif

#ifdef GCWINNT
    locatn = user_location(usrnum);
    if (current_user->flags & UF_AFK) {
        return (system_config->flags & CF_AFKLONG
                    ? system_config->long_away_description
                    : spr("%s %s", system_config->short_away_description, locatn));
    }
    return (locatn);
#else
    loc = user_location(usrnum);
    return (current_user->flags & UF_AFK
                ? (system_config->flags & CF_AFKLONG
                       ? system_config->long_away_description
                       : spr("%s %s", system_config->short_away_description, loc))
                : loc);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user channel number in hexadecimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E1A1.
 */
char *EXPORT tvar_fuu_chanhex(void)
#else
/*
 * Return the current user channel number in hexadecimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3AB0.
 */
char *tvar_fuu_chanhex(void)
#endif
{
#ifdef GCWINNT

#endif
    return (strupr(spr("%02x", channel[usrnum])));
}

#ifdef GCWINNT
/*
 * Return the current user channel number in decimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E1C8.
 */
char *EXPORT tvar_fuu_chandec(void)
#else
/*
 * Return the current user channel number in decimal.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3AE8.
 */
char *tvar_fuu_chandec(void)
#endif
{
#ifdef GCWINNT

#endif
    return (strupr(spr("%02d", channel[usrnum])));
}

#ifdef GCWINNT
/*
 * Return the current user compact status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E1EF.
 */
char *EXPORT tvar_fuu_flags(void)
#else
/*
 * Return the current user compact status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3B20.
 */
char *tvar_fuu_flags(void)
#endif
{
#ifdef GCWINNT
    char flags;
#else
    char attr;
#endif

#ifdef GCWINNT
    flags = 0;
#else
    attr = 0;
#endif
    if (haskey(system_config->sysop_flag_key)) {
#ifdef GCWINNT
        flags |= 1;
#else
        attr |= AT_SYS;
#endif
    }
    if (usrptr->flags & NOINJO) {
#ifdef GCWINNT
        flags |= 2;
#else
        attr |= AT_BSY;
#endif
    }
    if (usrptr->flags & INVISB) {
#ifdef GCWINNT
        flags |= 4;
#else
        attr |= AT_INV;
#endif
    }
    if (current_user->flags & UF_AFK) {
#ifdef GCWINNT
        flags |= 8;
#else
        attr |= AT_AFK;
#endif
    }
#ifdef GCWINNT
    if (!flags) {
#else
    if (!attr) {
#endif
        return ("----");
    }
#ifdef GCWINNT
    if (flags == 1) {
        return (status_names[0]);
#else
    if (attr == AT_SYS) {
        return (tsys);
#endif
    }
#ifdef GCWINNT
    if (flags == 2) {
        return (status_names[1]);
#else
    if (attr == AT_BSY) {
        return (tbsy);
#endif
    }
#ifdef GCWINNT
    if (flags == 4) {
        return (status_names[2]);
#else
    if (attr == AT_INV) {
        return (tinv);
#endif
    }
#ifdef GCWINNT
    if (flags == 8) {
        return (status_names[3]);
#else
    if (attr == AT_AFK) {
        return (tafk);
#endif
    }
    strcpy(scratch_buffer, "    ");
#ifdef GCWINNT
    if (flags & 1) {
        *scratch_buffer = *status_names[0];
#else
    if (attr & AT_SYS) {
        *scratch_buffer = *tsys;
#endif
    }
#ifdef GCWINNT
    if (flags & 2) {
        scratch_buffer[1] = *status_names[1];
#else
    if (attr & AT_BSY) {
        scratch_buffer[1] = *tbsy;
#endif
    }
#ifdef GCWINNT
    if (flags & 8) {
        scratch_buffer[2] = *status_names[3];
#else
    if (attr & AT_AFK) {
        scratch_buffer[2] = *tafk;
#endif
    }
#ifdef GCWINNT
    if (flags & 4) {
        scratch_buffer[3] = *status_names[2];
#else
    if (attr & AT_INV) {
        scratch_buffer[3] = *tinv;
#endif
    }
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the current user expanded status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E2E4.
 */
char *EXPORT tvar_fuu_longflags(void)
#else
/*
 * Return the current user expanded status flags.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3C90.
 */
char *tvar_fuu_longflags(void)
#endif
{
#ifdef GCWINNT

#endif
    *scratch_buffer = 0;
    if (haskey(system_config->sysop_flag_key)) {
#ifdef GCWINNT
        strcat(scratch_buffer, status_names[0]);
#else
        strcat(scratch_buffer, tsys);
#endif
    }
    if (usrptr->flags & NOINJO) {
#ifdef GCWINNT
        strcat(scratch_buffer, !*scratch_buffer ? status_names[1] : spr(",%s", status_names[1]));
#else
        strcat(scratch_buffer, *scratch_buffer == '\0' ? tbsy : spr(",%s", tbsy));
#endif
    }
    if (current_user->flags & UF_AFK) {
#ifdef GCWINNT
        strcat(scratch_buffer, !*scratch_buffer ? status_names[3] : spr(",%s", status_names[3]));
#else
        strcat(scratch_buffer, *scratch_buffer == '\0' ? tafk : spr(",%s", tafk));
#endif
    }
    if (usrptr->flags & INVISB) {
#ifdef GCWINNT
        strcat(scratch_buffer, !*scratch_buffer ? status_names[2] : spr(",%s", status_names[2]));
#else
        strcat(scratch_buffer, *scratch_buffer == '\0' ? tinv : spr(",%s", tinv));
#endif
    }
    return (scratch_buffer);
}

#ifdef GCWINNT
/*
 * Return the current user minutes remaining this call.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E3E7.
 */
char *EXPORT tvar_fuu_tleft4call(void)
#else
/*
 * Return the current user minutes remaining this call.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3E07.
 */
char *tvar_fuu_tleft4call(void)
#endif
{
#ifdef GCWINNT

#endif
    if (usrptr->cltptr->limcal == -1 && usrptr->cltptr->limday == -1) {
        return (text_unlimited);
    }
#ifdef GCWINNT
    return (usrptr->cltptr->limcal == -1
                ? l2as(usrptr->cltptr->limday - (usaptr->timtdy + 30) / 60)
                : spr("%d", usrptr->cltptr->limcal - (usrptr->minut4 + 2) / 4));
#else
    if (usrptr->cltptr->limcal == -1) {
        return (l2as(usrptr->cltptr->limday - (usaptr->timtdy + 30L) / 60L));
    }
    return (spr("%d", usrptr->cltptr->limcal - (usrptr->minut4 + 2) / 4));
#endif
}

#ifdef GCWINNT
/*
 * Return the current user minutes remaining today.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E47E.
 */
char *EXPORT tvar_fuu_tleft2day(void)
#else
/*
 * Return the current user minutes remaining today.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3EE5.
 */
char *tvar_fuu_tleft2day(void)
#endif
{
#ifdef GCWINNT

    return (usrptr->cltptr->limday == -1
                ? text_unlimited
                : l2as(usrptr->cltptr->limday - (usaptr->timtdy + 30) / 60));
#else
    if (usrptr->cltptr->limday == -1) {
        return (text_unlimited);
    }
    return (l2as(usrptr->cltptr->limday - (usaptr->timtdy + 30L) / 60L));
#endif
}

#ifdef GCWINNT
/*
 * Return the current user FU Globals suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E4C8.
 */
char *EXPORT tvar_fuu_fususp(void)
#else
/*
 * Return the current user FU Globals suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3F5C.
 */
char *tvar_fuu_fususp(void)
#endif
{
#ifdef GCWINNT

    return (user_is_suspended(current_user, NULL, NULL)
                ? spr("Until %s (%s)", ncdate(current_user->suspension_date),
                      nctime(current_user->suspension_time))
                : "Not Suspended");
#else
    if (user_is_suspended(current_user, NULL, NULL)) {
        return (spr("Until %s (%s)", ncdate(current_user->suspension_date),
                    nctime(current_user->suspension_time)));
    }
    return ("Not Suspended");
#endif
}

#ifdef GCWINNT
/*
 * Return the current user persistent master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E51C.
 */
char *EXPORT tvar_fuu_haspmkey(void)
#else
/*
 * Return the current user persistent master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:3FC8.
 */
char *tvar_fuu_haspmkey(void)
#endif
{
#ifdef GCWINNT

    return (usaptr->flags & HASMST ? text_yes : text_no);
#else
    if (usaptr->flags & HASMST) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user online master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E539.
 */
char *EXPORT tvar_fuu_hasomkey(void)
#else
/*
 * Return the current user online master-key status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4001.
 */
char *tvar_fuu_hasomkey(void)
#endif
{
#ifdef GCWINNT

    return (usrptr->flags & MASTER ? text_yes : text_no);
#else
    if (usrptr->flags & MASTER) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user account protection status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E552.
 */
char *EXPORT tvar_fuu_protected(void)
#else
/*
 * Return the current user account protection status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:403D.
 */
char *tvar_fuu_protected(void)
#endif
{
#ifdef GCWINNT

    return (usaptr->flags & UNDAXS ? text_yes : text_no);
#else
    if (usaptr->flags & UNDAXS) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user host global-command suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E56F.
 */
char *EXPORT tvar_fuu_gcommsusp(void)
#else
/*
 * Return the current user host global-command suspension status.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4076.
 */
char *tvar_fuu_gcommsusp(void)
#endif
{
#ifdef GCWINNT

    return (usaptr->flags & SUSPEN ? text_yes : text_no);
#else
    if (usaptr->flags & SUSPEN) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user account deletion tag.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E58C.
 */
char *EXPORT tvar_fuu_tag4kill(void)
#else
/*
 * Return the current user account deletion tag.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:40AF.
 */
char *tvar_fuu_tag4kill(void)
#endif
{
#ifdef GCWINNT

    return (usaptr->flags & DELTAG ? text_yes : text_no);
#else
    if (usaptr->flags & DELTAG) {
        return (text_yes);
    }
    return (text_no);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user last-paged User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E5A9.
 */
char *EXPORT tvar_fuu_repageid(void)
#else
/*
 * Return the current user last-paged User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:40E8.
 */
char *tvar_fuu_repageid(void)
#endif
{
#ifdef GCWINNT

    return (!current_user->last_page_user[0] ? "<N/A>" : current_user->last_page_user);
#else
    if (current_user->last_page_user[0] == '\0') {
        return ("<N/A>");
    }
    return (current_user->last_page_user);
#endif
}

#ifdef GCWINNT
/*
 * Return the current user AFK indicator.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E5C9.
 */
char *EXPORT tvar_fuu_afk(void)
#else
/*
 * Return the current user AFK indicator.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:411A.
 */
char *tvar_fuu_afk(void)
#endif
{
#ifdef GCWINNT

    return (current_user->flags & UF_AFK ? "AFK" : "");
#else
    if (current_user->flags & UF_AFK) {
        return ("AFK");
    }
    return ("");
#endif
}

#ifdef GCWINNT
/*
 * Return the other user key-selected color escape.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E5E4.
 */
char *EXPORT tvar_fuo_keycolor(void)
#else
/*
 * Return the other user key-selected color escape.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4146.
 */
char *tvar_fuo_keycolor(void)
#endif
{
#ifdef GCWINNT

#endif
    return (user_key_color(othusn));
}

#ifdef GCWINNT
/*
 * Return the current user key-selected color escape.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E5F2.
 */
char *EXPORT tvar_fuu_keycolor(void)
#else
/*
 * Return the current user key-selected color escape.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:415D.
 */
char *tvar_fuu_keycolor(void)
#endif
{
#ifdef GCWINNT

#endif
    return (user_key_color(usrnum));
}

#ifdef GCWINNT
/*
 * Return the recent caller color escape.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E600.
 */
char *EXPORT tvar_fur_usercolor(void)
#else
/*
 * Return the recent caller color escape.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4174.
 */
char *tvar_fur_usercolor(void)
#endif
{
#ifdef GCWINNT

    return (rctrec->color);
#else
    return (RCTREC->color);
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E60F.
 */
char *EXPORT tvar_fur_uid(void)
#else
/*
 * Return the recent caller User-ID.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4193.
 */
char *tvar_fur_uid(void)
#endif
{
#ifdef GCWINNT

    return (rctrec->userid);
#else
    return (RCTREC->userid);
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller class.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E61E.
 */
char *EXPORT tvar_fur_class(void)
#else
/*
 * Return the recent caller class.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:41B2.
 */
char *tvar_fur_class(void)
#endif
{
#ifdef GCWINNT

    return (rctrec->cls);
#else
    return (RCTREC->class);
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller logon time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E62D.
 */
char *EXPORT tvar_fur_lon_time(void)
#else
/*
 * Return the recent caller logon time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:41D1.
 */
char *tvar_fur_lon_time(void)
#endif
{
#ifdef GCWINNT

    return (nctime(rctrec->logon_time));
#else
    return (nctime(RCTREC->logon_time));
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller logon date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E644.
 */
char *EXPORT tvar_fur_lon_date(void)
#else
/*
 * Return the recent caller logon date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:41F2.
 */
char *tvar_fur_lon_date(void)
#endif
{
#ifdef GCWINNT

    return (ncdate(rctrec->logon_date));
#else
    return (ncdate(RCTREC->logon_date));
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller logoff time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E65B.
 */
char *EXPORT tvar_fur_lof_time(void)
#else
/*
 * Return the recent caller logoff time.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4213.
 */
char *tvar_fur_lof_time(void)
#endif
{
#ifdef GCWINNT

    return (nctime(rctrec->loftim));
#else
    return (nctime(RCTREC->loftim));
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller logoff date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E672.
 */
char *EXPORT tvar_fur_lof_date(void)
#else
/*
 * Return the recent caller logoff date.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4234.
 */
char *tvar_fur_lof_date(void)
#endif
{
#ifdef GCWINNT

    return (ncdate(rctrec->lofdat));
#else
    return (ncdate(RCTREC->lofdat));
#endif
}

#ifdef GCWINNT
/*
 * Return the recent caller elapsed call minutes, including the midnight wrap.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 0x0041E689.
 */
char *EXPORT tvar_fur_mins_on(void)
#else
/*
 * Return the recent caller elapsed call minutes, including the midnight wrap.
 * No arguments; uses the text-variable channel context. Returned storage may be shared.
 * Original address: 06:4255.
 */
char *tvar_fur_mins_on(void)
#endif
{
#ifdef GCWINNT
    int len;
    int hrs;
    int mins;
#else
    int  hours;
    int  mins;
    long diff;
#endif

#ifdef GCWINNT
    if (rctrec->lofdat != rctrec->logon_date) {
        len = 49050 - rctrec->logon_time + rctrec->loftim;
#else
    if (RCTREC->lofdat != RCTREC->logon_date) {
        diff = 49050L - RCTREC->logon_time + RCTREC->loftim;
#endif
    } else {
#ifdef GCWINNT
        len = rctrec->loftim - rctrec->logon_time;
#else
        diff = RCTREC->loftim - RCTREC->logon_time;
#endif
    }
#ifdef GCWINNT
    hrs = len / 2048;
    mins = (len - hrs * 2048) / 32 + hrs * 60;
    return (mins ? spr("%d", mins) : "<1");
}

/*
 * Keep the original disabled debug-log entry point.
 * Msg supplies the log text; val supplies the logged value.
 * Original address: 0x0041E72F.
 */
void debug_log(char *msg, int val)
{
    FILE *fp;

    /* (sic) The shipped routine returns before any logging. */
    return;
    fp = fopen("dialglo.log", "a+");
    if (fp == NULL) {
#else
    hours = (int)(diff / 0x800L);
    mins = hours * 60 + (int)((diff - ((long)hours << 11)) / 0x20L);
    if (mins != 0) {
        return (spr("%d", mins));
#endif
    }
#ifdef GCWINNT
    fprintf(fp, "%s %ld\n", msg, val);
    if (fp != NULL) {
        fclose(fp);
    }
#else
    return ("<1");
#endif
}
#ifdef GCWINNT

/*
 * Retain this vendor helper unchanged.
 * Original address: 0x0041E76D.
 */
short chkexp(void)
{

    if (cofdat(today()) - 7099 > 15) {
        return (1);
    }
    return (0);
}

/*
 * Retain this vendor helper unchanged.
 * Original address: 0x0041E78E.
 */
int volser(char *drive)
{

    if (!drive) {
        return (0);
    }
    if (drive[1] != ':') {
        return (getdisk() + 1);
    }
    switch (tolower(*drive)) {
    case 97:
        return (1);
    case 98:
        return (2);
    case 99:
        return (3);
    case 100:
        return (4);
    case 101:
        return (5);
    case 102:
        return (6);
    case 103:
        return (7);
    case 104:
        return (8);
    case 105:
        return (9);
    case 106:
        return (10);
    case 107:
        return (11);
    case 108:
        return (12);
    case 109:
        return (13);
    case 110:
        return (14);
    case 111:
        return (15);
    case 112:
        return (16);
    case 113:
        return (17);
    case 114:
        return (18);
    case 115:
        return (19);
    case 116:
        return (20);
    case 117:
        return (21);
    case 118:
        return (22);
    case 119:
        return (23);
    case 120:
        return (24);
    case 121:
        return (25);
    case 122:
        return (26);
    }
    return (0);
}

/*
 * Append the supplied message to the configured audit text file.
 * Line1 supplies the first audit line; line2 supplies the second audit line.
 * Original address: 0x0041E8EA.
 */
void append_audit_log(char *line1, char *line2)
{
    FILE *fp;
    char *timstg;
    char *datstg;

    if (system_config->flags2 & CF2_FUATREC && audit_file && line1 && line2) {
        fp = fopen(audit_file, "at+");
        if (fp) {
            timstg = nctime(now());
            datstg = ncdate(today());
            fprintf(fp, "%s  %s %s    Chan %d\n          %s\n\n", timstg, datstg, line1,
                    channel[usrnum], line2);
            fclose(fp);
        }
    }
}
#endif
