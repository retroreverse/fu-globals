#ifdef GCWINNT
/***************************************************************************
 * FU Globals | v0.99a NT | FURTKS.C
 * Kicked and cyclic host tasks, transfers and channel utilities.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#else
/***************************************************************************
 * FU Globals | v0.93 DOS | FURTKS.C
 * Kicked and cyclic host tasks, transfers and channel utilities.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#endif

#ifndef GCWINNT
#define FURTKS_C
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
char *saved_editor_screen = NULL;
/* (sic) The original 13-byte buffer is smaller than the formatted audit path. */
char audit_filename[13];
/* (sic) The original buffer is smaller than the formatted audit path. */ /*
 * Pass the input on to all global command handlers.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00418520.
 */
#else
#define SEED(n)   (seed[n] - 17)
#define DIGIT(n)  (digits[SEED(n)])
#define LETTER(n) ((n) % 26 + 'A')

char *seed = "\024\031\027\027\026\031\024\033\021\024\027\031\025\033\022\026\033\025"
             "\031\023\027\027\030\030\033\027\022\026\031\025\024\023\025\024\031\024"
             "\026\022\024\026\027\024\022\033\031\021\031\030\033\027";
char  audit_filename[20];
char *saved_editor_screen;

/*
 * Pass the input on to all global command handlers.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0000.
 */
#endif
void pass_global_input(void)
{
    int i;
#ifdef GCWINNT
    int result;
#else
    int rc;
#endif

    for (i = 0; i < nglobs; i++) {
#ifdef GCWINNT
        if (result = globs[i]()) {
            if (result != -2) {
                break;
#else
        if ((rc = (*globs[i])()) != 0) {
            if (rc == -2) {
                outprf(usrnum);
                clrprf();
#endif
            }
#ifdef GCWINNT
            outprf(usrnum);
            clrprf();
            return;
#else
            break;
#endif
        }
    }
}

#ifdef GCWINNT
/*
 * Is a user in one of these modules?.
 * User_number selects the host channel; list supplies the module names.
 * Original address: 0x0041855F.
 */
#else
/*
 * Is a user in one of these modules?.
 * User_number selects the host channel; list supplies the module names.
 * Original address: 05:0053.
 */
#endif
char user_in_modules(int user_number, char (*list)[25])
{
    char i;

#ifdef GCWINNT
    if (usroff(user_number)->usrcls > SUPIPG) {
        for (i = 0; i < 20; i++) {
            if (!sameas(list[i], "") &&
                sameas(module[usroff(user_number)->state]->descrp, list[i])) {
#else
    if (user[user_number].class > SUPIPG) {
        i = 0;
        do {
            if (!sameas(list + i, "") &&
                sameas(module[user[user_number].state]->descrp, list + i)) {
#endif
                return (1);
            }
#ifdef GCWINNT
        }
#else
            i = i + 1;
        } while (i < 20);
#endif
    }
    return (0);
}

#ifdef GCWINNT
/*
 * Load users who got on without our logon handler.
 * No arguments; uses the host module/channel context.
 * Original address: 0x004185D9.
 */
void EXPORT FUrtkick_LoadUsers(void)
#else
/*
 * Load users who got on without our logon handler.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0100.
 */
void EXPORT furtkick_loadusers(void)
#endif
{
#ifdef GCWINNT
    int savusn;
    int user_number;
#else
    int i;
    int savchn;
#endif

#ifdef GCWINNT
    savusn = usrnum;
    for (user_number = 0; user_number < nterms; user_number++) {
        other_user = channel_user(user_number);
        if ((usroff(user_number)->usrcls == ACTUSR || usroff(user_number)->usrcls == SUPLON) &&
#else
    savchn = usrnum;
    for (i = 0; i < nterms; i++) {
        other_user = channel_user(i);
        if ((user[i].class == ACTUSR || user[i].class == SUPLON) &&
#endif
            !(other_user->flags & UF_LOADED)) {
#ifdef GCWINNT
            curusr(user_number);
#else
            curusr(i);
#endif
            if (usaptr->curcls[0]) {
                load_user_settings(usaptr->userid, other_user, 1);
                other_user->logon_time = now();
                other_user->logon_date = today();
#ifdef GCWINNT
                if (usrptr->flags & MASTER && system_config->flags & CF_MKEYINV ||
                    !(usrptr->flags & MASTER) && haskey(system_config->logon_invisible_key)) {
#else
                if ((usrptr->flags & MASTER && system_config->flags & CF_MKEYINV) ||
                    (!(usrptr->flags & MASTER) && haskey(system_config->logon_invisible_key))) {
#endif
                    usrptr->flags |= INVISB;
                }
#ifdef GCWINNT
                if (usrptr->flags & ISGCSU) {
#else
                if (usrptr->flags & WGSUSR) {
#endif
                    stzcpy(other_user->work, usaptr->curcls, 16);
                    stzcpy(other_user->sender_id, tvar_fuu_keycolor(), 14);
                    if (usrptr->flags & INVISB) {
                        other_user->flags |= UF_WASINV;
                    } else {
                        other_user->flags &= ~UF_WASINV;
                    }
                    if (usrptr->flags & MASTER) {
                        other_user->flags |= UF_MASTER;
                    } else {
                        other_user->flags &= ~UF_MASTER;
                    }
                }
                if (user_is_suspended(other_user, NULL, NULL)) {
                    setmbk(message_block);
                    if (settings_record->suspension_reason[0]) {
#ifdef GCWINNT
                        prfmsg(usrptr->flags & ISGCSU ? SRMSGCS : SRMSGAA,
#else
                        prfmsg(usrptr->flags & WGSUSR ? SRMSGCS : SRMSGAA,
#endif
                               ncdate(other_user->suspension_date),
                               nctime(other_user->suspension_time),
                               settings_record->suspension_reason);
                    } else {
#ifdef GCWINNT
                        prfmsg(usrptr->flags & ISGCSU ? SSMSGCS : SSMSGAA,
#else
                        prfmsg(usrptr->flags & WGSUSR ? SSMSGCS : SSMSGAA,
#endif
                               ncdate(other_user->suspension_date),
                               nctime(other_user->suspension_time));
                    }
#ifdef GCWINNT
                    othusn = user_number;
                    othusp = usroff(othusn);
#else
                    othusn = i;
                    othusp = user + i;
                    othuap = uacoff(othusn);
                    othexp = extoff(othusn);
#endif
                    othusp->flags &= ~NOINJO;
                    othusp->flags &= ~INJOIP;
                    tvar_fuo_seeya();
                    injoth();
                    clrprf();
                    rstmbk();
                } else {
                    notify_logon_logoff(other_user, LONMSG, usrptr->flags & INVISB ? 1 : 0);
                }
            }
        }
    }
#ifdef GCWINNT
    curusr(savusn);
    rtkick(15, FUrtkick_LoadUsers);
#else
    curusr(savchn);
    rtkick(15, furtkick_loadusers);
#endif
}

#ifdef GCWINNT
/*
 * Save users who left without our hang-up handler.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00418898.
 */
void EXPORT FUrtkick_SaveUsers(void)
#else
/*
 * Save users who left without our hang-up handler.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0570.
 */
void EXPORT furtkick_saveusers(void)
#endif
{
#ifdef GCWINNT
    char cnt;
#endif
    int  i;
#ifndef GCWINNT
    char count;
#endif

#ifdef GCWINNT
    cnt = 0;
#else
    count = 0;
#endif
    for (i = 0; i < nterms; i++) {
        other_user = channel_user(i);
#ifdef GCWINNT
        if (usroff(i)->usrcls < SUPIPG && other_user->flags & UF_LOADED) {
#else
        if (user[i].class < SUPIPG && other_user->flags & UF_LOADED) {
#endif
            save_user_settings(other_user, NULL, NULL, NULL, 1);
#ifdef GCWINNT
            if (cnt++ == 4) {
#else
            if (count++ == 4) {
#endif
                break;
            }
        }
    }
#ifdef GCWINNT
    rtkick(7, FUrtkick_SaveUsers);
#else
    rtkick(7, furtkick_saveusers);
#endif
}

#ifdef GCWINNT
/*
 * Keep our global command handler second in line.
 * No arguments; uses the host module/channel context.
 * Original address: 0x004188FF.
 */
void EXPORT FUrtkick_globalcmd()
#else
/*
 * Keep our global command handler second in line.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0616.
 */
void EXPORT furtkick_globalcmd(void)
#endif
{
    int i;
#ifndef GCWINNT
    int n;
#endif

#ifdef GCWINNT
    for (i = 0; i < nglobs; i++) {
        if (globs[i] == fuglob) {
            break;
#else
    i = 0;
    while ((n = nglobs) > i) {
        if (globs[i] != fuglob) {
            i++;
            continue;
#endif
        }
#ifndef GCWINNT
        break;
#endif
    }
#ifdef GCWINNT
    if (i >= nglobs) {
#else
    if (n <= i) {
#endif
        if (nglobs >= 50) {
            catastro("TOO MANY GLOBAL COMMAND HANDLERS");
        }
        if (nglobs > 0) {
            for (i = nglobs; i > 1; i--) {
                globs[i] = globs[i - 1];
            }
            globs[1] = fuglob;
        } else {
            globs[0] = fuglob;
        }
        nglobs++;
    } else if (i > 1) {
        globs[i] = globs[1];
        globs[1] = fuglob;
    }
#ifdef GCWINNT
    rtkick(5, FUrtkick_globalcmd);
#else
    rtkick(5, furtkick_globalcmd);
#endif
}

#ifdef GCWINNT
/*
 * Tell users about FUgrams they could not be told of.
 * No arguments; uses the host module/channel context.
 * Original address: 0x0041899F.
 */
void EXPORT FUrtkick_FUnotify(void)
#else
/*
 * Tell users about FUgrams they could not be told of.
 * No arguments; uses the host module/channel context.
 * Original address: 05:073D.
 */
void EXPORT furtkick_funotify(void)
#endif
{
    int             savusn;
    struct user    *savusp;
    struct usracc  *savuap;
#ifdef GCWINNT
    struct fu_user *savfuo;
#else
    struct fu_user *saved_user;
#endif

    savusn = othusn;
    savusp = othusp;
    savuap = othuap;
#ifdef GCWINNT
    savfuo = other_user;
#else
    saved_user = other_user;
#endif
    setmbk(message_block);
    othusn = 0;
#ifdef GCWINNT
    othusp = usroff(0);
#else
    othusp = user;
#endif
    while (othusn < nterms) {
#ifdef GCWINNT
        if (othusp->usrcls > SUPIPG) {
#else
        if (othusp->class > SUPIPG) {
#endif
            other_user = channel_user(othusn);
            othuap = uacoff(othusn);
#ifdef GCWINNT
            if (othusp->flags & ISGCSU) {
#else
            if (othusp->flags & WGSUSR) {
#endif
                if (othuap->curcls[0]) {
                    stzcpy(other_user->work, othuap->curcls, 16);
                }
                stzcpy(other_user->sender_id, tvar_fuo_keycolor(), 14);
                if (othusp->flags & INVISB) {
                    other_user->flags |= UF_WASINV;
                } else {
                    other_user->flags &= ~UF_WASINV;
                }
                if (othusp->flags & MASTER) {
                    other_user->flags |= UF_MASTER;
                } else {
                    other_user->flags &= ~UF_MASTER;
                }
            }
            if (!(othusp->flags & NOINJO) && !(other_user->flags & UF_AFK) &&
                !(othusp->flags & INJOIP) && other_user->flags & UF_FUGWAI) {
#ifdef GCWINNT
                prfmsg(othusp->flags & ISGCSU ? BSYGMCL : BSYGMAA);
#else
                prfmsg(othusp->flags & WGSUSR ? BSYGMCL : BSYGMAA);
#endif
                if (injoth()) {
                    other_user->flags &= ~UF_FUGWAI;
                }
                clrprf();
            }
        }
        othusn++;
        othusp++;
    }
    rstmbk();
    othusn = savusn;
    othusp = savusp;
    othuap = savuap;
#ifdef GCWINNT
    other_user = savfuo;
    rtkick(5, FUrtkick_FUnotify);
#else
    other_user = saved_user;
    rtkick(5, furtkick_funotify);
#endif
}

#ifdef GCWINNT
/*
 * Make users busy in auto-busy modules.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00418B70.
 */
void EXPORT FUrtkick_AutoBusy(void)
#else
/*
 * Make users busy in auto-busy modules.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0A63.
 */
void EXPORT furtkick_autobusy(void)
#endif
{
#ifdef GCWINNT
    int user_number;
#else
    int i;
#endif

#ifdef GCWINNT
    if (regmode > 1 && !(system_config->flags & CF_BSYDIS)) {
        for (user_number = 0; user_number < nterms; user_number++) {
            if (usroff(user_number)->usrcls > SUPIPG) {
                other_user = channel_user(user_number);
#else
    if (regstt > 1 && !(system_config->flags & CF_BSYDIS)) {
        for (i = 0; i < nterms; i++) {
            if (user[i].class > SUPIPG) {
                other_user = channel_user(i);
#endif
                if (other_user->flags & UF_LOADED && other_user->flags & UF_AUTBSY) {
                    if (other_user->flags & UF_BSYSET) {
#ifdef GCWINNT
                        if (!user_in_modules(user_number, system_config->auto_busy_modules)) {
                            usroff(user_number)->flags &= ~NOINJO;
#else
                        if (!user_in_modules(i, system_config->auto_busy_modules)) {
                            user[i].flags &= ~NOINJO;
#endif
                            other_user->flags &= ~UF_BSYSET;
                        } else {
#ifdef GCWINNT
                            usroff(user_number)->flags |= NOINJO;
#else
                            user[i].flags |= NOINJO;
#endif
                        }
#ifdef GCWINNT
                    } else if (user_in_modules(user_number, system_config->auto_busy_modules) &&
                               !(usroff(user_number)->flags & NOINJO)) {
                        usroff(user_number)->flags |= NOINJO;
                        other_user->flags |= UF_BSYSET;
#else
                    } else if (user_in_modules(i, system_config->auto_busy_modules)) {
                        if (!(user[i].flags & NOINJO)) {
                            user[i].flags |= NOINJO;
                            other_user->flags |= UF_BSYSET;
                        }
#endif
                    }
                }
            }
        }
    }
#ifdef GCWINNT
    rtkick(1, FUrtkick_AutoBusy);
#else
    rtkick(1, furtkick_autobusy);
#endif
}

#ifdef GCWINNT
/*
 * Make users invisible in auto-invisible modules.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00418C79.
 */
void EXPORT FUrtkick_AutoInvis(void)
#else
/*
 * Make users invisible in auto-invisible modules.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0C19.
 */
void EXPORT furtkick_autoinvis(void)
#endif
{
#ifdef GCWINNT
    int user_number;
#else
    int i;
#endif

#ifdef GCWINNT
    if (regmode > 1 && !(system_config->flags & CF_INVDIS)) {
        for (user_number = 0; user_number < nterms; user_number++) {
            if (usroff(user_number)->usrcls > SUPIPG) {
                other_user = channel_user(user_number);
#else
    if (regstt > 1 && !(system_config->flags & CF_INVDIS)) {
        for (i = 0; i < nterms; i++) {
            if (user[i].class > SUPIPG) {
                other_user = channel_user(i);
#endif
                if (other_user->flags & UF_LOADED && other_user->flags & UF_AUTINV) {
                    if (other_user->flags & UF_INVSET) {
#ifdef GCWINNT
                        if (!user_in_modules(user_number, system_config->auto_invisible_modules)) {
                            usroff(user_number)->flags &= ~INVISB;
#else
                        if (!user_in_modules(i, system_config->auto_invisible_modules)) {
                            user[i].flags &= ~INVISB;
#endif
                            other_user->flags &= ~UF_INVSET;
                        } else {
#ifdef GCWINNT
                            usroff(user_number)->flags |= INVISB;
#else
                            user[i].flags |= INVISB;
#endif
                        }
#ifdef GCWINNT
                    } else if (user_in_modules(user_number,
                                               system_config->auto_invisible_modules) &&
                               !(usroff(user_number)->flags & INVISB)) {
                        usroff(user_number)->flags |= INVISB;
#else
                    } else if (user_in_modules(i, system_config->auto_invisible_modules) &&
                               !(user[i].flags & INVISB)) {
                        user[i].flags |= INVISB;
#endif
                        other_user->flags |= UF_INVSET;
                    }
                }
#ifdef GCWINNT
            } else if (usroff(user_number)->usrcls == BBSPRV &&
                       system_config->flags2 & CF2_INVPRV) {
                usroff(user_number)->flags |= INVISB;
#else
            } else if (user[i].class == BBSPRV && system_config->flags2 & CF2_INVPRV) {
                user[i].flags |= INVISB;
#endif
            }
        }
    }
#ifdef GCWINNT
    rtkick(1, FUrtkick_AutoInvis);
#else
    rtkick(1, furtkick_autoinvis);
#endif
}

#ifdef GCWINNT
/*
 * Make idle users AFK.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00418DC5.
 */
void EXPORT FUrtkick_AutoAFK(void)
#else
/*
 * Make idle users AFK.
 * No arguments; uses the host module/channel context.
 * Original address: 05:0E0A.
 */
void EXPORT furtkick_autoafk(void)
#endif
{
    int             savusn;
    struct user    *savusp;
    struct usracc  *savuap;
#ifdef GCWINNT
    struct fu_user *savfuo;
#else
    struct fu_user *saved_user;
#endif

#ifdef GCWINNT
    if (regmode > 1 && system_config->afk_minutes > 0) {
#else
    if (regstt > 1 && system_config->afk_minutes > 0) {
#endif
        savusn = othusn;
        savusp = othusp;
        savuap = othuap;
#ifdef GCWINNT
        savfuo = other_user;
#else
        saved_user = other_user;
#endif
        setmbk(message_block);
#ifdef GCWINNT
        stzcpy(large_buffer, getMsgBlk(AFKAUTO), 8072);
#else
        stzcpy(large_buffer, getmsg(AFKAUTO), 3072);
#endif
        rstmbk();
        othusn = 0;
#ifdef GCWINNT
        othusp = usroff(0);
#else
        othusp = user;
#endif
        while (othusn < nterms) {
#ifdef GCWINNT
            if (othusp->usrcls > SUPIPG && !(othusp->flags & ISGCSU)) {
#else
            if (othusp->class > SUPIPG && !(othusp->flags & WGSUSR)) {
#endif
                other_user = channel_user(othusn);
                othuap = uacoff(othusn);
                if (other_user->flags & UF_LOADED && other_user->afk_minutes > 0) {
                    if (btuibw(othusn) > 0 ||
#ifdef GCWINNT
                        !(othusp->flags & INJOIP) && other_user->flags2 & UF2_ACTIVE) {
#else
                        (!(othusp->flags & INJOIP) && other_user->flags2 & UF2_ACTIVE)) {
#endif
                        other_user->idle = 0;
                    } else {
                        other_user->idle += 2;
                        if (!(other_user->flags & UF_AFK) &&
                            other_user->idle > other_user->afk_minutes * 60 &&
                            !(othusp->flags & NOINJO) && !(othusp->flags & INJOIP)) {
                            other_user->flags |= UF_AFK;
                            prf(large_buffer);
                            injoth();
                            clrprf();
                        }
                    }
                    other_user->flags2 &= ~UF2_ACTIVE;
                }
            }
            othusn++;
            othusp++;
        }
        othusn = savusn;
        othusp = savusp;
        othuap = savuap;
#ifdef GCWINNT
        other_user = savfuo;
#else
        other_user = saved_user;
#endif
    }
#ifdef GCWINNT
    rtkick(2, FUrtkick_AutoAFK);
#else
    rtkick(2, furtkick_autoafk);
#endif
}

#ifdef GCWINNT
/*
 * Count down pauses and hang-ups, tell who is unbusy.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00418F9B.
 */
void EXPORT FUrtkick_UnbsyNtfy(void)
#else
/*
 * Count down pauses and hang-ups, tell who is unbusy.
 * No arguments; uses the host module/channel context.
 * Original address: 05:1132.
 */
void EXPORT furtkick_unbsyntfy(void)
#endif
{
#ifndef GCWINNT
    int             i;
    int             j;
    int             chan;
#endif
    int             savusn;
    struct user    *savusp;
#ifdef GCWINNT
    struct fu_user *savfuo;
    int             word;
    int             bit;
    int             user_number;
#else
    struct fu_user *saved_user;
#endif

#ifdef GCWINNT
    if (regmode > 1) {
#else
    if (regstt > 1) {
#endif
        savusn = othusn;
        savusp = othusp;
#ifdef GCWINNT
        savfuo = other_user;
#else
        saved_user = other_user;
#endif
        setmbk(message_block);
        othusn = 0;
#ifdef GCWINNT
        othusp = usroff(0);
#else
        othusp = user;
#endif
        while (othusn < nterms) {
#ifdef GCWINNT
            if (othusp->usrcls > SUPIPG) {
#else
            if (othusp->class > SUPIPG) {
#endif
                other_user = channel_user(othusn);
                if (other_user->flags & UF_PAUSED) {
                    other_user->counter1++;
#ifdef GCWINNT
                    if (other_user->counter1 >= system_config->pause_seconds) {
#else
                    if (system_config->pause_seconds <= other_user->counter1) {
#endif
                        tvar_unpause_fuo();
                    }
                }
                if (other_user->flags2 & UF2_HANGUP) {
                    other_user->counter2++;
#ifdef GCWINNT
                    if (other_user->counter2 >= system_config->spare2[0]) {
#else
                    if (system_config->byetim <= other_user->counter2) {
#endif
                        btucli(othusn);
                        btuclo(othusn);
                        btuoes(othusn, 1);
                        btuinj(othusn, 5);
                        othusp->flags |= BYEBYE;
                        other_user->flags2 &= ~UF2_HANGUP;
                    }
                }
#ifdef GCWINNT
                for (word = 0; word < 16; word++) {
                    if (other_user->ignore[word]) {
                        for (bit = 0; bit < 16; bit++) {
                            if (1 << bit & other_user->ignore[word]) {
                                user_number = word * 16 + bit;
                                if (usroff(user_number)->usrcls < SUPLON) {
                                    other_user->ignore[word] &= ~(1 << bit);
#else
                if (other_user->flags2 & UF2_PRUNE) {
                    if (other_user->counter3 > 0) {
                        other_user->counter3--;
                    }
                    if (other_user->counter3 <= 0) {
                        other_user->counter3 = 0;
                        other_user->flags2 &= ~UF2_PRUNE;
                    }
                }
                for (i = 0; i < 16; i++) {
                    if (other_user->ignore[i] != 0) {
                        for (j = 0; j < 16; j++) {
                            if (other_user->ignore[i] & (1 << j)) {
                                chan = (i << 4) + j;
                                if (user[chan].class < SUPLON) {
                                    other_user->ignore[i] &= ~(1 << j);
#endif
                                    prfmsg(UNBSYER);
                                    injoth();
                                    clrprf();
#ifdef GCWINNT
                                } else if (!(usroff(user_number)->flags & NOINJO)) {
                                    prfmsg(UNBSYOK, uacoff(user_number));
#else
                                } else if (!(user[chan].flags & NOINJO)) {
                                    prfmsg(UNBSYOK, uacoff(chan));
#endif
                                    if (injoth()) {
#ifdef GCWINNT
                                        other_user->ignore[word] &= ~(1 << bit);
#else
                                        other_user->ignore[i] &= ~(1 << j);
#endif
                                    }
                                    clrprf();
                                }
                            }
                        }
                    }
                }
            }
            othusn++;
            othusp++;
        }
        rstmbk();
        othusn = savusn;
        othusp = savusp;
#ifdef GCWINNT
        other_user = savfuo;
#else
        other_user = saved_user;
#endif
    }
#ifdef GCWINNT
    rtkick(1, FUrtkick_UnbsyNtfy);
#else
    rtkick(1, furtkick_unbsyntfy);
#endif
}

#ifdef GCWINNT
/*
 * Beep the console as a sign of life.
 * No arguments; uses the host module/channel context.
 * Original address: 0x00419218.
 */
void EXPORT FUrtkick_HeartMon(void)
#else
/*
 * Beep the console as a sign of life.
 * No arguments; uses the host module/channel context.
 * Original address: 05:14F1.
 */
void EXPORT furtkick_heartmon(void)
#endif
{

    if (system_flags & FF_HMSTOP) {
        system_flags &= ~FF_HMSTOP;
        system_flags &= ~FF_HMRUN;
#ifdef GCWINNT
        return;
    }
    if (system_flags & FF_HMRUN) {
#else
    } else if (system_flags & FF_HMRUN) {
#endif
        belper(500);
#ifdef GCWINNT
        gprintf("\a");
        rtkick(system_config->heartbeat_seconds, FUrtkick_HeartMon);
#else
        printf("\007");
        rtkick(system_config->heartbeat_seconds, furtkick_heartmon);
#endif
    }
}

#ifdef GCWINNT
/*
 * Task: who's-on lists and recent callers.
 * Taskid identifies the cyclic task.
 * Original address: 0x00419268.
 */
#else
/*
 * Task: who's-on lists and recent callers.
 * Taskid identifies the cyclic task.
 * Original address: 05:157A.
 */
#endif
void cycle_user_lists(int taskid)
{
#ifdef GCWINNT
    int      nread;
    int      savusn;
    int      user_number;
    char     more;
    unsigned len;
#else
    int  i;
    int  count;
    char room;
    int  savchn;
    int  othsub;
    int  cursub;
#endif

#ifdef GCWINNT
    nread = 0;
    savusn = usrnum;
#else
    count = 0;
    savchn = usrnum;
#endif
    if (system_flags & FF_SHUTDN) {
#ifdef GCWINNT
        for (user_number = 0; user_number < nterms; user_number++) {
            if (usroff(user_number)->usrcls > SUPIPG) {
                other_user = channel_user(user_number);
                switch (other_user->module_state) {
#else
        for (i = 0; i < nterms; i++) {
            if (user[i].class > SUPIPG) {
                other_user = channel_user(i);
                othsub = other_user->module_state;
                switch (othsub) {
#endif
                case LONLH:
                    other_user->flags |= UF_LULDUN;
#ifndef GCWINNT
                    curusr(i);
                    other_user->counter1 = other_user->counter2 = other_user->counter3 = 0;
                    restore_user_state(other_user, -1);
                    break;
#endif
                case FUL1H:
                case FUL2H:
                case FUL3H:
                case FUL4H:
                case FUL5H:
                case FUL6H:
                case RCNTHDR:
                case ULENDL:
                case ULENDR:
#ifdef GCWINNT
                    curusr(user_number);
#else
                    curusr(i);
#endif
                    other_user->counter1 = other_user->counter2 = other_user->counter3 = 0;
                    restore_user_state(other_user, -1);
                    break;
                }
            }
        }
#ifdef GCWINNT
        curusr(savusn);
#else
        curusr(savchn);
#endif
        mfytask(taskid, NULL);
#ifdef GCWINNT
        return;
    }
    for (user_number = 0; user_number < nterms; user_number++) {
        if (usroff(user_number)->usrcls > SUPIPG && btuoba(user_number) > 1024) {
            more = 1;
            current_user = channel_user(user_number);
            switch (current_user->module_state) {
            case LONLH:
            case FUL1H:
            case FUL2H:
            case FUL3H:
            case FUL4H:
            case FUL5H:
            case FUL6H:
                setmbk(message_block);
                curusr(user_number);
                while (current_user->counter1 < nterms && more) {
                    memset(large_buffer, 0, 8072);
                    othusn = current_user->counter1;
                    othusp = usroff(othusn);
                    othuap = uacoff(othusn);
                    other_user = channel_user(othusn);
                    switch (othusp->usrcls) {
                    case 1:
                        stzcpy(large_buffer, getMsgBlk(PRUDONE + current_user->module_state), 8072);
                        break;
                    case 2:
                    case 4:
                    case 5:
                    case 6:
                        if (othusp->flags & INVISB) {
                            if (!haskey(system_config->see_invisible_key)) {
                                break;
#else
    } else {
        for (i = 0; i < nterms; i++) {
            if (user[i].class > SUPIPG && btuoba(i) > 1024) {
                room = 1;
                current_user = channel_user(i);
                cursub = current_user->module_state;
                switch (cursub) {
                case LONLH:
                case FUL1H:
                case FUL2H:
                case FUL3H:
                case FUL4H:
                case FUL5H:
                case FUL6H:
                    setmbk(message_block);
                    curusr(i);
                    while (current_user->counter1 < nterms && room) {
                        setmem(large_buffer, 3072, 0);
                        othusn = current_user->counter1;
                        othusp = user + othusn;
                        othuap = uacoff(othusn);
                        othexp = extoff(othusn);
                        other_user = channel_user(othusn);
                        switch (othusp->class) {
                        case ONLINE:
                            stzcpy(large_buffer, getmsg(current_user->module_state + 1), 3072);
                            break;
                        case BBSPRV:
                        case SUPLON:
                        case SUPLOF:
                        case ACTUSR:
                            if (othusp->flags & INVISB) {
                                if (haskey(system_config->see_invisible_key)) {
                                    stzcpy(large_buffer, getmsg(current_user->module_state + 4),
                                           3072);
                                }
                            } else {
                                stzcpy(large_buffer, getmsg(current_user->module_state + 3), 3072);
#endif
                            }
#ifdef GCWINNT
                            stzcpy(large_buffer, getMsgBlk(NOACCT + current_user->module_state),
                                   8072);
#else
                            break;
                        case SUPIPG:
                            stzcpy(large_buffer, getmsg(current_user->module_state + 2), 3072);
#endif
                            break;
                        }
#ifdef GCWINNT
                        stzcpy(large_buffer, getMsgBlk(NOPRUTL + current_user->module_state), 8072);
                        break;
                    case 3:
                        stzcpy(large_buffer, getMsgBlk(NOPRUOL + current_user->module_state), 8072);
                        break;
                    }
                    if (strlen(large_buffer) < btuoba(usrnum)) {
                        if (*large_buffer && samein(current_user->work, large_buffer)) {
                            prf(large_buffer);
                            outprf(usrnum);
                            clrprf();
                            if (othuap->age > 0) {
                                current_user->counter2++;
                                current_user->counter3 += othuap->age;
#else
                        if (strlen(large_buffer) < btuoba(usrnum)) {
                            if (*large_buffer && samein(current_user->work, large_buffer)) {
                                prf(large_buffer);
                                outprf(usrnum);
                                clrprf();
                                if (othuap->age > 0) {
                                    current_user->counter2++;
                                    current_user->counter3 += othuap->age;
                                }
#endif
                            }
#ifndef GCWINNT
                            current_user->counter1++;
                        } else {
                            room = 0;
#endif
                        }
#ifdef GCWINNT
                        current_user->counter1++;
                    } else {
                        more = 0;
#endif
                    }
#ifdef GCWINNT
                }
                if (more && current_user->counter1 >= nterms) {
                    len = strlen(getMsgBlk(VFYPRU + current_user->module_state));
                    if (len < btuoba(usrnum)) {
                        prfmsg(VFYPRU + current_user->module_state);
#else
                    if (room && current_user->counter1 >= nterms &&
                        strlen(getmsg(current_user->module_state + 5)) < btuoba(usrnum)) {
                        prfmsg(current_user->module_state + 5);
#endif
                        outprf(usrnum);
                        clrprf();
                        current_user->counter2 = current_user->counter3 = 0;
                        current_user->module_state =
#ifdef GCWINNT
                            current_user->module_state == LONLH ? 809 : 810;
#else
                            current_user->module_state == LONLH ? ULENDL : ULENDR;
#endif
                        current_user->counter1 = now();
                    }
#ifdef GCWINNT
                }
                rstmbk();
                break;
            case ULENDL:
            case ULENDR:
                if (btuoba(user_number) <= 8072 && now() <= current_user->counter1 + 1) {
#else
                    rstmbk();
#endif
                    break;
#ifdef GCWINNT
                }
                current_user->total = current_user->counter1 = current_user->counter2 = 0;
                if (current_user->module_state == ULENDL) {
                    current_user->flags |= UF_LULDUN;
                }
                curusr(user_number);
                if (current_user->flags & UF_BSYFU) {
                    usrptr->flags &= ~NOINJO;
                    current_user->flags &= ~UF_BSYFU;
                }
                restore_user_state(current_user, -1);
                injacr();
                break;
            case RCNTHDR:
                curusr(user_number);
                setmbk(message_block);
                dfaSetBlk(recent_callers_db);
                if (btuoba(user_number) == outbsz - 1 || now() > current_user->counter2 + 2) {
                    stzcpy(large_buffer, rawmsg(RCNTLIN), 8072);
                    while (dfaAcqLT(NULL, &current_user->total, 0) && nread < 20 &&
                           current_user->counter1 < system_config->max_recent_callers) {
                        nread++;
                        memmove(vdatmp, large_buffer, 8072);
                        xlttxv(vdatmp, 8072);
                        len = strlen(vdatmp);
                        if (len >= btuoba(usrnum)) {
                            break;
#else
                case ULENDL:
                case ULENDR:
                    if (btuoba(i) > 3072 || now() > current_user->counter1 + 1) {
                        current_user->total = current_user->counter1 = current_user->counter2 = 0;
                        if (current_user->module_state == ULENDL) {
                            current_user->flags |= UF_LULDUN;
#endif
                        }
#ifdef GCWINNT
                        if (*vdatmp && samein(current_user->work, vdatmp)) {
                            btuxmt(usrnum, vdatmp);
#else
                        curusr(i);
                        if (current_user->flags & UF_BSYFU) {
                            usrptr->flags &= ~NOINJO;
                            current_user->flags &= ~UF_BSYFU;
#endif
                        }
#ifdef GCWINNT
                        current_user->total = rctrec->num;
                        current_user->counter1++;
                        current_user->counter2 = now();
#else
                        restore_user_state(current_user, -1);
                        injacr();
#endif
                    }
#ifdef GCWINNT
                }
                if (btuibw(usrnum)) {
                    btucli(usrnum);
                    btuclo(usrnum);
                    current_user->module_state = ULENDR;
                    current_user->counter1 = now();
                } else if (current_user->total < 0 ||
                           current_user->counter1 >= system_config->max_recent_callers ||
                           !dfaAcqLT(NULL, &current_user->total, 0)) {
                    stzcpy(large_buffer, getMsgBlk(RCNTFTR), 8072);
                    len = strlen(large_buffer);
                    if (len < btuoba(usrnum)) {
                        prf(large_buffer);
                        outprf(usrnum);
                        clrprf();
                        current_user->total = 0;
#else
                    break;
                case RCNTHDR:
                    curusr(i);
                    setmbk(message_block);
                    setbtv(recent_callers_db);
                    if (btuoba(i) == outbsz - 1 || now() > current_user->counter2 + 2) {
                        stzcpy(large_buffer, rawmsg(RCNTLIN), 3072);
                        while (altbtv(NULL, &current_user->total, 0) && count < 20 &&
                               current_user->counter1 < system_config->max_recent_callers) {
                            count++;
                            movmem(large_buffer, vdatmp, 3072);
                            xlttxv(vdatmp, 3072);
                            if (strlen(vdatmp) >= btuoba(usrnum)) {
                                break;
                            }
                            if (*vdatmp && samein(current_user->work, vdatmp)) {
                                btuxmt(usrnum, vdatmp);
                            }
                            current_user->total = RCTREC->num;
                            current_user->counter1++;
                            current_user->counter2 = now();
                        }
                    }
                    if (btuibw(usrnum)) {
                        btucli(usrnum);
                        btuclo(usrnum);
#endif
                        current_user->module_state = ULENDR;
                        current_user->counter1 = now();
#ifndef GCWINNT
                    } else if (current_user->total < 0L ||
                               current_user->counter1 >= system_config->max_recent_callers ||
                               !altbtv(NULL, &current_user->total, 0)) {
                        stzcpy(large_buffer, getmsg(RCNTFTR), 3072);
                        if (strlen(large_buffer) < btuoba(usrnum)) {
                            prf(large_buffer);
                            outprf(usrnum);
                            clrprf();
                            current_user->total = 0L;
                            current_user->module_state = ULENDR;
                            current_user->counter1 = now();
                        }
#endif
                    }
#ifndef GCWINNT
                    rstbtv();
                    rstmbk();
                    break;
#endif
                }
#ifdef GCWINNT
                dfaRstBlk();
                rstmbk();
                break;
#endif
            }
        }
#ifndef GCWINNT
        curusr(savchn);
        current_user = channel_user(usrnum);
#endif
    }
#ifdef GCWINNT
    curusr(savusn);
    current_user = channel_user(usrnum);
#endif
}

#ifdef GCWINNT
/*
 * Task: file, picture and directory displays.
 * Taskid identifies the cyclic task.
 * Original address: 0x00419A26.
 */
#else
/*
 * Task: file, picture and directory displays.
 * Taskid identifies the cyclic task.
 * Original address: 05:1F9F.
 */
#endif
void cycle_file_displays(int taskid)
{
#ifdef GCWINNT
    int  savusn;
#endif
    int  i;
#ifndef GCWINNT
    int  count;
    int  savchn;
#endif
    char more;
#ifdef GCWINNT
    int  cnt;
#endif

#ifdef GCWINNT
    savusn = usrnum;
#else
    savchn = usrnum;
#endif
    if (system_flags & FF_SHUTDN) {
        for (i = 0; i < nterms; i++) {
#ifdef GCWINNT
            if (usroff(i)->usrcls > SUPIPG) {
#else
            if (user[i].class > SUPIPG) {
#endif
                other_user = channel_user(i);
                switch (other_user->module_state) {
                case ATYPE:
                case BTYPE:
                    fclose(other_user->fp);
#ifndef GCWINNT
                    curusr(i);
                    restore_user_state(other_user, -1);
                    break;
#endif
                case AVIEW:
                case BVIEW:
                case DODIR:
                    curusr(i);
                    restore_user_state(other_user, -1);
                    break;
                }
            }
        }
#ifdef GCWINNT
        curusr(savusn);
#else
        curusr(savchn);
#endif
        mfytask(taskid, NULL);
#ifdef GCWINNT
        return;
    }
    for (i = 0; i < nterms; i++) {
        if (usroff(i)->usrcls > SUPIPG && btuoba(i) > 1024) {
            more = 1;
            cnt = 0;
            current_user = channel_user(i);
            memset(large_buffer, 0, 8072);
            curusr(i);
            switch (current_user->module_state) {
            case AVIEW:
            case BVIEW:
                if (btuibw(i)) {
                    break;
                }
                current_user->module_state = current_user->module_state == AVIEW ? 813 : 814;
                if (!(usrptr->flags & NOINJO)) {
                    usrptr->flags |= NOINJO;
                    current_user->flags |= UF_BSYFU;
                } else {
                    current_user->flags &= ~UF_BSYFU;
                }
                break;
            case ATYPE:
            case BTYPE:
                if (btuibw(i)) {
                    btucli(i);
                    btuclo(i);
                    more = 0;
                } else {
                    for (;;) {
                        if (btuoba(i) <= 1024) {
                            break;
                        }
                        if (mdfgets(large_buffer, 1024, current_user->fp)) {
                            if (current_user->flags & UF_XLTTXV) {
                                xlttxv(large_buffer, 1024);
                            }
                            if (current_user->module_state == BTYPE) {
                                btuxmt(i, large_buffer);
                                btuxct(i, 1, "\n");
                            } else {
                                btuxmt(i, large_buffer);
                            }
#else
    } else {
        for (i = 0; i < nterms; i++) {
            if (user[i].class > SUPIPG && btuoba(i) > 1024) {
                more = 1;
                count = 0;
                current_user = channel_user(i);
                setmem(large_buffer, 3072, 0);
                curusr(i);
                switch (current_user->module_state) {
                case AVIEW:
                case BVIEW:
                    if (!btuibw(i)) {
                        current_user->module_state =
                            current_user->module_state == AVIEW ? ATYPE : BTYPE;
                        if (!(usrptr->flags & NOINJO)) {
                            usrptr->flags |= NOINJO;
                            current_user->flags |= UF_BSYFU;
#endif
                        } else {
#ifdef GCWINNT
                            more = 0;
                            break;
#else
                            current_user->flags &= ~UF_BSYFU;
#endif
                        }
                    }
#ifdef GCWINNT
                }
                if (!more) {
                    fclose(current_user->fp);
                    current_user->module_state = current_user->module_state == ATYPE ? 815 : 816;
                    current_user->counter1 = now();
                }
                break;
            case ATYEND:
            case BTYEND:
                if (btuoba(i) == outbsz - 1 || now() > current_user->counter1 + 2) {
                    current_user->counter1 = 0;
                    btuxmt(i, "\r");
                    if (current_user->flags & UF_BSYFU) {
                        usrptr->flags &= ~NOINJO;
                        current_user->flags &= ~UF_BSYFU;
                    }
                    restore_user_state(current_user, -1);
                    injacr();
                }
                break;
            case DODIR:
                while (btuoba(usrnum) > 1024 && cnt < 16) {
                    if (!btuibw(i) && fndnxt(current_user->fb)) {
                        btuxmt(i, format_directory_entry(current_user));
                        cnt++;
                    } else {
#else
                    break;
                case ATYPE:
                case BTYPE:
                    if (btuibw(i)) {
#endif
                        btucli(i);
#ifdef GCWINNT
                        if (current_user->flags & UF_DIRWID &&
                            (current_user->counter1 + current_user->counter2) % 5) {
                            btuxmt(i, "\r");
#else
                        btuclo(i);
                        more = 0;
                    } else {
                        for (;;) {
                            if (btuoba(i) <= 1024) {
                                break;
                            }
                            if (mdfgets(large_buffer, 1024, current_user->fp) != NULL) {
                                if (current_user->flags & UF_XLTTXV) {
                                    xlttxv(large_buffer, 1024);
                                }
                                if (current_user->module_state == BTYPE) {
                                    btuxmt(i, large_buffer);
                                    btuxct(i, 1, "\n");
                                } else {
                                    btuxmt(i, large_buffer);
                                }
                            } else {
                                more = 0;
                                break;
                            }
#endif
                        }
#ifdef GCWINNT
                        setmbk(message_block);
                        sprintf(large_buffer, rawmsg(DIRFTR), current_user->counter1,
                                format_byte_count(current_user->total), current_user->counter2,
                                format_byte_count(free_disk_bytes(current_user->counter3)));
                        rstmbk();
                        btuxmt(i, large_buffer);
#else
                    }
                    if (!more) {
                        fclose(current_user->fp);
                        current_user->module_state =
                            current_user->module_state == ATYPE ? ATYEND : BTYEND;
                        current_user->counter1 = now();
                    }
                    break;
                case ATYEND:
                case BTYEND:
                    if (btuoba(i) == outbsz - 1 || now() > current_user->counter1 + 2) {
                        current_user->counter1 = 0;
                        btuxmt(i, "\r");
#endif
                        if (current_user->flags & UF_BSYFU) {
                            usrptr->flags &= ~NOINJO;
                            current_user->flags &= ~UF_BSYFU;
                        }
                        restore_user_state(current_user, -1);
#ifdef GCWINNT
                        current_user->counter1 = current_user->counter2 = current_user->counter3 =
                            0;
                        current_user->total = 0;
#endif
                        injacr();
#ifdef GCWINNT
                        break;
#endif
                    }
#ifndef GCWINNT
                    break;
                case DODIR:
                    while (btuoba(usrnum) > 1024 && count < 16) {
                        if (!btuibw(i) && fndnxt(current_user->fb)) {
                            btuxmt(i, format_directory_entry(current_user));
                            count++;
                        } else {
                            btucli(i);
                            if (current_user->flags & UF_DIRWID &&
                                (current_user->counter1 + current_user->counter2) % 5 != 0) {
                                btuxmt(i, "\r");
                            }
                            setmbk(message_block);
                            sprintf(large_buffer, rawmsg(DIRFTR), current_user->counter1,
                                    format_byte_count(current_user->total), current_user->counter2,
                                    format_byte_count(dskfre(current_user->counter3)));
                            rstmbk();
                            btuxmt(i, large_buffer);
                            if (current_user->flags & UF_BSYFU) {
                                usrptr->flags &= ~NOINJO;
                                current_user->flags &= ~UF_BSYFU;
                            }
                            restore_user_state(current_user, -1);
                            current_user->counter1 = current_user->counter2 =
                                current_user->counter3 = 0;
                            current_user->total = 0L;
                            injacr();
                            break;
                        }
                    }
                    break;
#endif
                }
#ifdef GCWINNT
                break;
#endif
            }
        }
#ifndef GCWINNT
        curusr(savchn);
        current_user = channel_user(usrnum);
#endif
    }
#ifdef GCWINNT
    curusr(savusn);
    current_user = channel_user(usrnum);
#endif
}

#ifdef GCWINNT
/*
 * Task: background file copies.
 * Taskid identifies the cyclic task.
 * Original address: 0x00419EC4.
 */
#else
/*
 * Task: background file copies.
 * Taskid identifies the cyclic task.
 * Original address: 05:2621.
 */
#endif
void cycle_file_copies(int taskid)
{
    int            i;
#ifdef GCWINNT
    char           cnt;
    int            nwr;
    int            siz;
    char           told;
    int            nrd;
    int            message_number;
#else
    int            n;
    char           ncopys;
    int            nwrit;
    int            bufsiz;
    char           notifd;
#endif
    int            savusn;
    struct user   *savusp;
    struct usracc *savuap;
#ifdef GCWINNT
    long           gmt;
#else
    struct extusr *savexp;
    long           filtnd;
#endif

    if (system_flags & FF_SHUTDN) {
        for (i = 0; i < 10; i++) {
#ifdef GCWINNT
            current_file_copy = &file_copy_table[i];
#else
            current_file_copy = file_copy_table + i;
#endif
            if (current_file_copy->userid[0]) {
#ifdef GCWINNT
                fclose(current_file_copy->in);
                fclose(current_file_copy->out);
                unlink(current_file_copy->dst);
#else
                fclose(current_file_copy->fin);
                fclose(current_file_copy->fout);
                unlink(current_file_copy->to);
#endif
            }
#ifdef GCWINNT
            memset(current_file_copy, 0, sizeof(struct fu_file_copy));
#else
            setmem(current_file_copy, sizeof(struct fu_file_copy), 0);
#endif
        }
        mfytask(taskid, NULL);
#ifdef GCWINNT
        return;
    }
    for (i = 0, cnt = 0; i < 10; i++) {
        if (file_copy_table[i].userid[0]) {
            cnt++;
        }
    }
    if (cnt < 3) {
        siz = vdasiz;
    } else if (cnt < 5) {
        siz = 2048;
#endif
    } else {
#ifdef GCWINNT
        siz = 1024;
    }
    for (i = 0; i < 10; i++) {
        nwr = told = 0;
        current_file_copy = &file_copy_table[i];
        if (current_file_copy->userid[0]) {
            nrd = fread(vdatmp, 1, siz, current_file_copy->in);
            if (nrd) {
                nwr = fwrite(vdatmp, 1, nrd, current_file_copy->out);
                current_file_copy->done += nwr;
#else
        i = 0;
        ncopys = 0;
        while (i < 10) {
            if (file_copy_table[i].userid[0]) {
                ncopys = ncopys + 1;
#endif
            }
#ifdef GCWINNT
            if (nrd < siz || nrd > nwr) {
                gmt = file_timestamp(current_file_copy->in->fd);
                fclose(current_file_copy->in);
                fclose(current_file_copy->out);
                if (nrd > nwr) {
                    message_number = CPABTED;
                    unlink(current_file_copy->dst);
                } else {
                    message_number = CPDONE;
                    setFileGMT(current_file_copy->dst, gmt);
#else
            i++;
        }
        if (ncopys < 3) {
            bufsiz = vdasiz;
        } else if (ncopys < 5) {
            bufsiz = 2048;
        } else {
            bufsiz = 1024;
        }
        for (i = 0; i < 10; i++) {
            nwrit = notifd = 0;
            current_file_copy = file_copy_table + i;
            if (current_file_copy->userid[0]) {
                n = fread(vdatmp, 1, bufsiz, current_file_copy->fin);
                if (n != 0) {
                    nwrit = fwrite(vdatmp, 1, n, current_file_copy->fout);
                    current_file_copy->done += nwrit;
#endif
                }
#ifdef GCWINNT
                savusn = othusn;
                savusp = othusp;
                savuap = othuap;
                setmbk(message_block);
                sprintf(large_buffer, rawmsg(message_number), i, current_file_copy->src,
                        current_file_copy->dst);
                if (onsysn(current_file_copy->userid, 1) && !(othusp->flags & NOINJO)) {
                    prf(large_buffer);
                    told = injoth();
                    clrprf();
                }
                if (!told) {
                    if (!send_fugram(current_file_copy->userid, current_file_copy->userid,
                                     large_buffer, "FU Globals Auto-generated", 16) &&
                        !send_email(current_file_copy->userid, current_file_copy->userid,
                                    large_buffer, 0)) {
                        shocst(spr("FU: File Copy [Task %d]", i), "[%s] to [%s]",
                               current_file_copy->src, current_file_copy->dst);
                        sprintf(message_scratch, "[%s] to [%s]", current_file_copy->src,
                                current_file_copy->dst);
                        append_audit_log(spr("FU: File Copy [Task %d]", i), message_scratch);
                        if (message_number == CPABTED) {
                            shocst("FU: File Copy <cont>", "File copy ABORTED! Disk may be full!");
                            append_audit_log("FU: File Copy <cont>",
                                             "File copy ABORTED! Disk may be full!");
                        }
                        shocst("FU: File Copy <cont>", "Performed by: %s", current_file_copy);
                        sprintf(message_scratch, "Performed by: %s", current_file_copy);
                        append_audit_log("FU: File Copy <cont>", message_scratch);
#else
                if (n < bufsiz || nwrit < n) {
                    filtnd = gettnd(current_file_copy->fin->fd);
                    fclose(current_file_copy->fin);
                    fclose(current_file_copy->fout);
                    if (nwrit < n) {
                        n = CPABTED;
                        unlink(current_file_copy->to);
                    } else {
                        n = CPDONE;
                        settnd(current_file_copy->to, filtnd);
#endif
                    }
#ifdef GCWINNT
                    clrprf();
#else
                    savusn = othusn;
                    savusp = othusp;
                    savuap = othuap;
                    savexp = othexp;
                    setmbk(message_block);
                    sprintf(large_buffer, rawmsg(n), i, current_file_copy->from,
                            current_file_copy->to);
                    if (onsysn(current_file_copy->userid, 1) && !(othusp->flags & NOINJO)) {
                        prf(large_buffer);
                        notifd = injoth();
                        clrprf();
                    }
                    if (!notifd) {
                        if (!send_fugram(current_file_copy, current_file_copy, large_buffer,
                                         "FU Globals Auto-generated", PG_NFUB) &&
                            !send_email(current_file_copy, current_file_copy, large_buffer,
                                        "FU Globals Auto-generated", 0)) {
                            fulog(spr("FU: File Copy [Task %d]", i), "[%s] to [%s]",
                                  current_file_copy->from, current_file_copy->to);
                            if (n == CPABTED) {
                                fulog("FU: File Copy <cont>",
                                      "File copy ABORTED! Disk may be full!");
                            }
                            fulog("FU: File Copy <cont>", "Performed by: %s",
                                  current_file_copy->userid);
                        }
                        clrprf();
                    }
                    rstmbk();
                    othusn = savusn;
                    othusp = savusp;
                    othuap = savuap;
                    othexp = savexp;
                    setmem(current_file_copy, sizeof(struct fu_file_copy), 0);
#endif
                }
#ifdef GCWINNT
                rstmbk();
                othusn = savusn;
                othusp = savusp;
                othuap = savuap;
                memset(current_file_copy, 0, sizeof(struct fu_file_copy));
#endif
            }
        }
    }
}

#ifdef GCWINNT
/*
 * Logon and logoff message command.
 * Txt supplies the message text; is_logoff selects logon or logoff text.
 * Original address: 0x0041A242.
 */
#else
/*
 * Logon and logoff message command.
 * Txt supplies the message text; is_logoff selects logon or logoff text.
 * Original address: 05:2B3E.
 */
#endif
void set_logon_message(char *txt, char is_logoff)
{
#ifdef GCWINNT
    char mode;
#else
    char save;
#endif

#ifdef GCWINNT
    mode = 255;
#else
    save = 255;
#endif
    if (sameas(txt, text_on)) {
#ifdef GCWINNT
        current_user->flags |= is_logoff ? 2 : 4;
#else
        current_user->flags |= is_logoff ? UF_LONON : UF_LOFON;
#endif
        prfmsg(is_logoff ? LONON : LOFON);
    } else if (sameas(txt, text_off)) {
#ifdef GCWINNT
        current_user->flags &= is_logoff ? -3 : -5;
#else
        current_user->flags &= is_logoff ? ~UF_LONON : ~UF_LOFON;
#endif
        prfmsg(is_logoff ? LONOFF : LOFOFF);
    } else if (sameto(txt, text_public)) {
#ifdef GCWINNT
        current_user->flags &= is_logoff ? -9 : -17;
#else
        current_user->flags &= is_logoff ? ~UF_LONPRV : ~UF_LOFPRV;
#endif
        prfmsg(is_logoff ? LONPUB : LOFPUB);
    } else if (sameto(txt, text_private)) {
#ifdef GCWINNT
        current_user->flags |= is_logoff ? 8 : 16;
#else
        current_user->flags |= is_logoff ? UF_LONPRV : UF_LOFPRV;
#endif
        prfmsg(is_logoff ? LONPRV : LOFPRV);
    } else {
#ifdef GCWINNT
        mode = 0;
#else
        save = 0;
#endif
        if (strlen(txt) >= 75) {
            prfmsg(LOGLONG, 74);
        } else if (select_user(usaptr->userid, 0) >= 0) {
#ifdef GCWINNT
            dfaSetBlk(settings_db);
            dfaAcqEQ(settings_record, usaptr, 0);
            dfaRstBlk();
#else
            setbtv(settings_db);
            acqbtv(settings_record, usaptr, 0);
            rstbtv();
#endif
            if (sameto(txt, text_view)) {
                if (is_logoff) {
                    prfmsg(CURLON, settings_record->logon_message,
                           current_user->flags & UF_LONON ? text_on : text_off,
                           current_user->flags & UF_LONPRV ? text_private : text_public);
                } else {
                    prfmsg(CURLOF, settings_record->logoff_message,
                           current_user->flags & UF_LOFON ? text_on : text_off,
                           current_user->flags & UF_LOFPRV ? text_private : text_public);
                }
            } else {
                if (is_logoff) {
                    save_user_settings(other_user, txt, NULL, NULL, 0);
                } else {
                    save_user_settings(other_user, NULL, txt, NULL, 0);
                }
                prfmsg(is_logoff ? LONSET : LOFSET);
            }
        }
    }
#ifdef GCWINNT
    if (mode == 255) {
#else
    if (save == 255) {
#endif
        save_user_settings(current_user, NULL, NULL, NULL, 0);
    }
}

#ifdef GCWINNT
/*
 * Tell others that a user logs on or off.
 * Ptr points to the user record; message_number selects the message/screen; online restricts
 * matches to online users.
 * Original address: 0x0041A4ED.
 */
void notify_logon_logoff(struct fu_user *ptr, int message_number, char online)
#else
/*
 * Tell others that a user logs on or off.
 * Ptr points to the user record; message_number selects the message/screen; invis controls
 * invisible-user notices.
 * Original address: 05:2F04.
 */
void notify_logon_logoff(struct fu_user *ptr, int message_number, char invis)
#endif
{
#ifdef GCWINNT
    int             msk;
    char            sysonl;
    char            keyno;
    char           *msg;
#else
    long            seeflg;
    char            prvate;
    char            keyidx;
    char           *msgtxt;
#endif
    int             savusn;
    struct user    *savusp;
    struct usracc  *savuap;
#ifdef GCWINNT
    struct fu_user *save_user_state;
    struct fu_user *savfuo;
#else
    struct extusr  *savexp;
    struct fu_user *savptr;
    struct fu_user *saved_user;
#endif

    if (message_number == LONMSG) {
        if (system_config->flags & CF_LONDIS) {
            return;
        }
#ifdef GCWINNT
    } else if (system_config->flags & CF_LOFDIS) {
        return;
#else
    } else {
        if (system_config->flags & CF_LOFDIS) {
            return;
        }
#endif
    }
#ifdef GCWINNT
    save_user_state = current_user;
#else
    savptr = current_user;
#endif
    current_user = ptr;
#ifdef GCWINNT
    savfuo = other_user;
#else
    saved_user = other_user;
#endif
    savusn = othusn;
    savusp = othusp;
    savuap = othuap;
#ifndef GCWINNT
    savexp = othexp;
#endif
    if (message_number == LONMSG) {
#ifdef GCWINNT
        msk = 2;
        sysonl = current_user->flags & UF_LONPRV ? 1 : 0;
        keyno = 15;
        msg = settings_record->logon_message;
#else
        seeflg = UF_LONON;
        prvate = current_user->flags & UF_LONPRV ? 1 : 0;
        keyidx = 15; /* PVLNKEY, counted from FMODKEY */
        msgtxt = settings_record->logon_message;
#endif
    } else {
#ifdef GCWINNT
        msk = 4;
        sysonl = current_user->flags & UF_LOFPRV ? 1 : 0;
        keyno = 16;
        msg = settings_record->logoff_message;
#else
        seeflg = UF_LOFON;
        prvate = current_user->flags & UF_LOFPRV ? 1 : 0;
        keyidx = 16; /* PVLFKEY */
        msgtxt = settings_record->logoff_message;
#endif
    }
    setmbk(message_block);
#ifdef GCWINNT
    for (othusn = 0, othusp = usroff(0); othusn < nterms; othusn++, othusp++) {
        if (usrnum != othusn && othusp->usrcls == ACTUSR) {
#else
    othusn = 0;
    othusp = user;
    while (othusn < nterms) {
        if (usrnum != othusn && othusp->class == ACTUSR) {
#endif
            other_user = channel_user(othusn);
            othuap = uacoff(othusn);
#ifndef GCWINNT
            othexp = extoff(othusn);
#endif
            if (!(othusp->flags & NOINJO) && !(othusp->flags & INJOIP) &&
#ifdef GCWINNT
                (!online || othkey(system_config->see_invisible_key)) && other_user->flags & msk &&
                (!sysonl || othkey(&system_config->master_key[keyno * 16])) &&
                (!(othusp->flags & ISGCSU) || !(system_config->flags & CF_NOCSLL))) {
                prfmsg(message_number, current_user, msg);
                if (module[othusp->state]->injrou) {
#else
                (!invis || othkey(system_config->see_invisible_key)) &&
                other_user->flags & seeflg &&
                (!prvate || othkey(&system_config->master_key[keyidx * 16])) &&
                (!(othusp->flags & WGSUSR) || !(system_config->flags & CF_NOCSLL))) {
                prfmsg(message_number, current_user, msgtxt);
                if (module[othusp->state]->injrou != NULL) {
#endif
                    injoth();
                } else {
                    outprf(othusn);
                }
                clrprf();
            }
        }
#ifndef GCWINNT
        othusn++;
        othusp++;
#endif
    }
    rstmbk();
    othusn = savusn;
    othusp = savusp;
    othuap = savuap;
#ifdef GCWINNT
    current_user = save_user_state;
    other_user = savfuo;
#else
    othexp = savexp;
    current_user = savptr;
    other_user = saved_user;
#endif
}

#ifdef GCWINNT
/*
 * Post days to a user: 1=ok, 2=none left, 3=unlimited class.
 * Uid identifies the user; days supplies the day count or transfer mode.
 * Original address: 0x0041A743.
 */
char post_account_days(char *uid, int days)
#else
/*
 * Post days to a user: 1=ok, 2=none left, 3=unlimited class.
 * Userid identifies the user; days supplies the day count or transfer mode.
 * Original address: 05:3316.
 */
char post_account_days(char *userid, int days)
#endif
{
#ifdef GCWINNT
    char           result;
#endif
    int            online;
#ifdef GCWINNT
    struct clstab *clsp;

    result = 0;
    online = onsysn(uid, 1);
    if ((online || select_user(uid, 0) >= 0) && (clsp = fndcls(othuap->curcls))) {
        if (clsp->flags & DAYEXP) {
            if (othuap->daystt + days <= 0) {
                othuap->daystt = 1;
                result = 2;
            } else {
                othuap->daystt += days;
                result = 1;
            }
            if (!online) {
                dfaSetBlk(accbb);
                dfaUpdate(othuap);
                dfaRstBlk();
            }
        } else {
            result = 3;
        }
    }
    return (result);
}

/*
 * Check a transfer and its surcharge: 4=pay, 3=exempt, 2=free.
 * Acc points to the account; amt supplies the amount; days supplies the day count or transfer
 * mode.
 * Original address: 0x0041A800.
 */
char check_transfer(struct usracc *acc, int amt, int days)
{
    char           ded;
    long           sur;
    char           crd;
    char          *key;
    char           res;
    char           hask;
#else
    char           rc;
#endif
    struct clstab *cls;

#ifdef GCWINNT
    ded = amt > 0 ? 0 : 1;
    if (ded) {
        sur = system_config->day_surcharge;
    } else {
        sur = system_config->credit_surcharge;
#else
    rc = 0;
    online = onsysn(userid, 1);
    if ((online != 0 || select_user(userid, 0) >= 0) && (cls = fndcls(othuap->curcls)) != NULL) {
        if (cls->flags & DAYEXP) {
            if ((long)othuap->daystt + days <= 0L) {
                othuap->daystt = 1;
                rc = 2;
            } else {
                othuap->daystt += days;
                rc = 1;
            }
            if (online == 0) {
                setbtv(accbb);
                updbtv(othuap);
                rstbtv();
            }
        } else {
            rc = 3;
        }
#endif
    }
#ifdef GCWINNT
    if (!sur && !amt && !days) {
#else
    return (rc);
}

/*
 * Check a transfer and its surcharge: 4=pay, 3=exempt, 2=free.
 * Acc points to the account; amt supplies the amount; days supplies the day count or transfer
 * mode.
 * Original address: 05:3420.
 */
char check_transfer(struct usracc *acc, long amt, int days)
{
    char           paying;
    char          *key;
    char           rc;
    long           surch;
    struct clstab *clsptr;
    char           isdays, exempt;

    isdays = amt > 0L ? 0 : 1;
    surch = isdays ? system_config->day_surcharge : system_config->credit_surcharge;
    if (surch == 0L && amt == 0L) {
        rc = 1;
#endif
    }
#ifdef GCWINNT
    if (!ded) {
        crd = system_config->flags & CF_CTCRD ? 1 : 0;
#else
    if (isdays == 0) {
        paying = system_config->flags & CF_CTCRD ? 1 : 0;
#endif
        key = system_config->credit_surcharge_exempt_key;
#ifdef GCWINNT
        hask = sameas(acc->userid, usaptr->userid) ? haskey(key) : uhskey(acc->userid, key);
        if (hask) {
            if (!amt || acc->creds >= amt) {
                res = 3;
#else
        exempt = sameas(acc->userid, usaptr->userid) ? haskey(key) : uhskey(acc->userid, key);
        if (exempt) {
            if (amt == 0L || acc->creds >= amt) {
                rc = 3;
#endif
            } else {
                prfmsg(CTNENUF);
#ifdef GCWINNT
                res = 0;
#else
                rc = 0;
#endif
            }
#ifdef GCWINNT
        } else if (crd) {
            if (amt + sur <= acc->creds) {
                res = sur > 0 ? 4 : 2;
            } else if (sur <= acc->creds) {
#else
        } else if (paying) {
            if (acc->creds >= surch + amt) {
                rc = surch > 0L ? 4 : 2;
            } else if (acc->creds >= surch) {
#endif
                prfmsg(CTNENUF);
#ifdef GCWINNT
                res = 0;
#else
                rc = 0;
#endif
            } else {
#ifdef GCWINNT
                prfmsg(BADSCHC, l2as(sur));
                res = 1;
#else
                prfmsg(BADSCHC, l2as(surch));
                rc = 1;
#endif
            }
#ifdef GCWINNT
        } else if (amt && acc->creds < amt) {
#else
        } else if (amt != 0L && acc->creds < amt) {
#endif
            prfmsg(CTNENUF);
#ifdef GCWINNT
            res = 0;
#else
            rc = 0;
#endif
        } else {
#ifdef GCWINNT
            res = 1;
            if (sur > 0) {
                if (cls = fndcls(acc->curcls)) {
                    if (cls->flags & DAYEXP && sur > acc->daystt || !(cls->flags & DAYEXP)) {
                        prfmsg(BADSCHD, l2as(sur));
                        res = 1;
#else
            rc = 1;
            if (surch > 0L) {
                if ((clsptr = fndcls(acc->curcls)) != NULL) {
                    if ((clsptr->flags & DAYEXP && acc->daystt < surch) ||
                        !(clsptr->flags & DAYEXP)) {
                        prfmsg(BADSCHD, l2as(surch));
                        rc = 1;
#endif
                    }
                } else {
                    prf("ERROR - Class [%s] missing!\r", acc->curcls);
#ifdef GCWINNT
                    res = 255;
#else
                    rc = -1;
#endif
                }
            }
        }
    } else {
#ifdef GCWINNT
        crd = system_config->flags & CF_DTDAYS ? 0 : 1;
#else
        paying = system_config->flags & CF_DTDAYS ? 0 : 1;
#endif
        key = system_config->day_surcharge_exempt_key;
#ifdef GCWINNT
        if (cls = fndcls(acc->curcls)) {
            if (!(cls->flags & DAYEXP)) {
#else
        if ((clsptr = fndcls(acc->curcls)) != NULL) {
            if (!(clsptr->flags & DAYEXP)) {
#endif
                prfmsg(DTUNLIMU);
                return (1);
            }
        } else {
            prf("ERROR - Class [%s] missing!\r", acc->curcls);
#ifdef GCWINNT
            return (255);
#else
            return (-1);
#endif
        }
#ifdef GCWINNT
        hask = sameas(acc->userid, usaptr->userid) ? haskey(key) : uhskey(acc->userid, key);
        if (hask) {
            if (!days || acc->daystt > days) {
                res = 3;
#else
        exempt = sameas(acc->userid, usaptr->userid) ? haskey(key) : uhskey(acc->userid, key);
        if (exempt) {
            if (days == 0 || acc->daystt > days) {
                rc = 3;
#endif
            } else {
                prfmsg(DTNENUF);
#ifdef GCWINNT
                res = 0;
#else
                rc = 0;
#endif
            }
#ifdef GCWINNT
        } else if (crd) {
#else
        } else if (paying) {
#endif
            if (acc->daystt <= days) {
                prfmsg(DTNENUF);
#ifdef GCWINNT
                res = 0;
            } else if (sur > acc->creds) {
                prfmsg(BADSCHC, l2as(sur));
                res = 1;
#else
                rc = 0;
            } else if (acc->creds < surch) {
                prfmsg(BADSCHC, l2as(surch));
                rc = 1;
#endif
            } else {
#ifdef GCWINNT
                res = 4;
#else
                rc = 4;
#endif
            }
#ifdef GCWINNT
        } else if (acc->daystt > days + sur) {
            res = sur > 0 ? 4 : 2;
        } else if (sur > acc->daystt) {
#else
        } else if (acc->daystt > surch + days) {
            rc = surch > 0L ? 4 : 2;
        } else if (acc->daystt < surch) {
#endif
            prfmsg(DTNENUF);
#ifdef GCWINNT
            res = 0;
#else
            rc = 0;
#endif
        } else {
#ifdef GCWINNT
            prfmsg(BADSCHD, l2as(sur));
            res = 1;
#else
            prfmsg(BADSCHD, l2as(surch));
            rc = 1;
#endif
        }
    }
#ifdef GCWINNT
    return (res);
#else
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * Charge a surcharge.
 * Uid identifies the user; days supplies the day count or transfer mode.
 * Original address: 0x0041AB12.
 */
void charge_surcharge(char *uid, char days)
#else
/*
 * Charge a surcharge.
 * Userid identifies the user; isdays selects the surcharge unit.
 * Original address: 05:380E.
 */
void charge_surcharge(char *userid, char isdays)
#endif
{
#ifdef GCWINNT
    long amount;
    char isdays;
#else
    long surch;
    char increds;
#endif

#ifdef GCWINNT
    if (days) {
        amount = system_config->day_surcharge;
    } else {
        amount = system_config->credit_surcharge;
    }
    if (days) {
        isdays = 0;
        if (!(system_config->flags & CF_DTDAYS)) {
            isdays++;
        }
    } else {
        isdays = system_config->flags & CF_CTCRD ? 1 : 0;
    }
#else
    surch = isdays ? system_config->day_surcharge : system_config->credit_surcharge;
#endif
    if (isdays) {
#ifndef GCWINNT
        increds = system_config->flags & CF_DTDAYS ? 0 : 1;
    } else {
        increds = system_config->flags & CF_CTCRD ? 1 : 0;
    }
    if (increds) {
#endif
        system_flags |= FF_QUIET;
#ifdef GCWINNT
        addcrd(uid, l2as(-amount), system_config->flags & CF_AFKLONG ? 3 : 0);
#else
        addcrd(userid, l2as(-1L * surch), system_config->flags & CF_AFKLONG ? 3 : 0);
#endif
        system_flags &= ~FF_QUIET;
    } else {
#ifdef GCWINNT
        post_account_days(uid, -amount);
#else
        post_account_days(userid, (int)surch * -1);
#endif
    }
#ifdef GCWINNT
    shocst(spr("FU: %s Transfer *Surcharge*", days ? "Day" : "Credit"),
           "User-ID: %-29.29s %s posted: -%ld", uid, isdays ? "Credits" : "Days", amount);
    sprintf(message_scratch, "User-ID: %-29.29s %s posted: -%ld", uid, isdays ? "Credits" : "Days",
            amount);
    append_audit_log(spr("FU: %s Transfer *Surcharge*", days ? "Day" : "Credit"), message_scratch);
#else
    fulog(spr("FU: %s Transfer *Surcharge*", isdays ? "Day" : "Credit"),
          "User-ID: %-29.29s %s posted: -%ld", userid, increds ? "Credits" : "Days", surch);
#endif
}

#ifdef GCWINNT
/*
 * Give a surcharge back.
 * Uid identifies the user; amt supplies the amount.
 * Original address: 0x0041AC50.
 */
void refund_surcharge(char *uid, char amt)
#else
/*
 * Give a surcharge back.
 * Userid identifies the user; isdays selects the surcharge unit.
 * Original address: 05:3971.
 */
void refund_surcharge(char *userid, char isdays)
#endif
{
#ifdef GCWINNT
    long amount;
    char isdays;
#else
    long surch;
    char increds;
#endif

#ifdef GCWINNT
    if (amt) {
        amount = system_config->day_surcharge;
    } else {
        amount = system_config->credit_surcharge;
    }
    if (amt) {
        isdays = 0;
        if (!(system_config->flags & CF_DTDAYS)) {
            isdays++;
        }
    } else {
        isdays = system_config->flags & CF_CTCRD ? 1 : 0;
    }
#else
    surch = isdays ? system_config->day_surcharge : system_config->credit_surcharge;
#endif
    if (isdays) {
#ifndef GCWINNT
        increds = system_config->flags & CF_DTDAYS ? 0 : 1;
    } else {
        increds = system_config->flags & CF_CTCRD ? 1 : 0;
    }
    if (increds) {
#endif
        system_flags |= FF_QUIET;
#ifdef GCWINNT
        addcrd(uid, l2as(amount), system_config->flags & CF_AFKLONG ? 3 : 0);
#else
        addcrd(userid, l2as(surch), system_config->flags & CF_AFKLONG ? 3 : 0);
#endif
        system_flags &= ~FF_QUIET;
    } else {
#ifdef GCWINNT
        post_account_days(uid, amount);
#else
        post_account_days(userid, (int)surch);
#endif
    }
#ifdef GCWINNT
    shocst("FU: Credit Transfer UNsurcharge", "User-ID: %-29.29s %s posted: -%ld", uid,
           isdays ? "Credits" : "Days", amount);
    sprintf(message_scratch, "User-ID: %-29.29s %s posted: -%ld", uid, isdays ? "Credits" : "Days",
            amount);
    append_audit_log("FU: Credit Transfer UNsurcharge", message_scratch);
#else
    fulog("FU: Credit Transfer UNsurcharge", "User-ID: %-29.29s %s posted: -%ld", userid,
          increds ? "Credits" : "Days", surch);
#endif
}

#ifdef GCWINNT
/*
 * Transfer credits.
 * From identifies the sender/source; to identifies the recipient/destination; amt supplies the
 * amount.
 * Original address: 0x0041AD4F.
 */
char transfer_credits(char *from, char *to, int amt)
#else
/*
 * Transfer credits.
 * From identifies the sender/source; to identifies the recipient/destination; amt supplies the
 * amount.
 * Original address: 05:3AA4.
 */
char transfer_credits(char *from, char *to, long amt)
#endif
{
#ifndef GCWINNT
    struct usracc *acc;
#endif
    char           ok;
#ifdef GCWINNT
    struct usracc *uacp;
    char           result;
#else
    char           chkrc;
#endif

#ifdef GCWINNT
    ok = amt >= system_config->min_credit_transfer ? 1 : 0;
#else
    ok = system_config->min_credit_transfer <= amt ? 1 : 0;
#endif
    if (!ok) {
        prfmsg(CTMIN, l2as(system_config->min_credit_transfer));
    }
    if (sameas(from, usaptr->userid)) {
#ifdef GCWINNT
        uacp = usaptr;
#else
        acc = usaptr;
#endif
        stzcpy(scratch_buffer, usaptr->curcls, 16);
    } else {
        if (select_user(from, 0) < 0) {
            ok = 0;
        } else {
#ifdef GCWINNT
            uacp = othuap;
#else
            acc = othuap;
#endif
        }
        stzcpy(scratch_buffer, othuap->curcls, 16);
    }
    if (ok) {
#ifdef GCWINNT
        result = check_transfer(uacp, amt, 0);
        if (result < 2) {
#else
        chkrc = check_transfer(acc->userid, amt, 0);
        if (chkrc < 2) {
#endif
            ok = 0;
        }
    }
    if (ok && system_config->flags & CF_CTSAMEC) {
        if (select_user(to, 0) < 0) {
            ok = 0;
        } else {
            ok = sameas(othuap->curcls, scratch_buffer);
            if (!ok) {
                prfmsg(CTSAME);
            }
        }
    }
    if (ok) {
#ifdef GCWINNT
        if (result == 4) {
#else
        if (chkrc == 4) {
#endif
            charge_surcharge(from, 0);
        }
        system_flags |= FF_QUIET;
#ifdef GCWINNT
        ok = 0;
        if (addcrd(from, l2as(-amt), system_config->flags & CF_CTPAID ? 1 : 0) >= 0) {
            ok++;
        }
#else
        ok = addcrd(from, l2as(-1L * amt), (system_config->flags & CF_CTPAID) != 0L) < 0 ? 0 : 1;
#endif
        system_flags &= ~FF_QUIET;
        if (ok) {
            system_flags |= FF_QUIET;
#ifdef GCWINNT
            ok = 0;
            if (addcrd(to, l2as(amt), system_config->flags & CF_CTPAID ? 1 : 0) >= 0) {
                ok++;
            }
#else
            ok = addcrd(to, l2as(amt), (system_config->flags & CF_CTPAID) != 0L) < 0 ? 0 : 1;
#endif
            system_flags &= ~FF_QUIET;
            if (!ok) {
                prfmsg(CTOHNO2, to);
#ifdef GCWINNT
                shocst("FU: Credit Transfer *ERROR*", "Mode: Add  UID: %s  (Undoing Transaction)",
                       from);
                sprintf(message_scratch, "Mode: Add UID: %s (Undoing Transaction)", from);
                append_audit_log("FU: Credit Transfer *ERROR*", message_scratch);
#else
                fulog("FU: Credit Transfer *ERROR*", "Mode: Add  UID: %s  (Undoing Transaction)",
                      from);
#endif
                system_flags |= FF_QUIET;
#ifdef GCWINNT
                addcrd(from, l2as(amt), system_config->flags & CF_CTPAID ? 1 : 0);
#else
                addcrd(from, l2as(amt), (system_config->flags & CF_CTPAID) != 0L);
#endif
                system_flags &= ~FF_QUIET;
            }
        } else {
            prfmsg(CTOHNO1, from);
#ifdef GCWINNT
            shocst("FU: Credit Transfer *ERROR*", "Mode: Deduct  UID: %s  (Undoing Transaction)",
                   from);
            sprintf(message_scratch, "Mode: Deduct  UID: %s  (Undoing Transaction)", from);
            append_audit_log("FU: Credit Transfer *ERROR*", message_scratch);
#else
            fulog("FU: Credit Transfer *ERROR*", "Mode: Deduct  UID: %s  (Undoing Transaction)",
                  from);
#endif
        }
#ifdef GCWINNT
        if (!ok && result == 4) {
#else
        if (!ok && chkrc == 4) {
#endif
            refund_surcharge(from, 0);
        }
    }
    return (ok);
}

#ifdef GCWINNT
/*
 * Transfer days.
 * From identifies the sender/source; to identifies the recipient/destination; amt supplies the
 * amount.
 * Original address: 0x0041B016.
 */
#else
/*
 * Transfer days.
 * From identifies the sender/source; to identifies the recipient/destination; amt supplies the
 * amount.
 * Original address: 05:3E3E.
 */
#endif
char transfer_days(char *from, char *to, int amt)
{
#ifndef GCWINNT
    struct usracc *acc;
    struct clstab *cls;
#endif
    char           ok;
#ifdef GCWINNT
    struct usracc *uacp;
    struct clstab *clsp;
    char           result;
#else
    char           chkrc;
#endif

#ifdef GCWINNT
    ok = amt >= system_config->min_day_transfer ? 1 : 0;
#else
    ok = (int)system_config->min_day_transfer <= amt ? 1 : 0;
#endif
    if (!ok) {
#ifdef GCWINNT
        prfmsg(DTMIN, system_config->min_day_transfer);
#else
        prfmsg(DTMIN, (int)system_config->min_day_transfer);
#endif
    } else if (sameas(from, usaptr->userid)) {
#ifdef GCWINNT
        uacp = usaptr;
#else
        acc = usaptr;
#endif
        stzcpy(scratch_buffer, usaptr->curcls, 16);
    } else {
        if (select_user(from, 0) < 0) {
            ok = 0;
        } else {
#ifdef GCWINNT
            uacp = othuap;
#else
            acc = othuap;
#endif
        }
        stzcpy(scratch_buffer, othuap->curcls, 16);
    }
    if (ok) {
#ifdef GCWINNT
        result = check_transfer(uacp, 0, amt);
        if (result < 2) {
#else
        chkrc = check_transfer(acc->userid, 0L, amt);
        if (chkrc < 2) {
#endif
            ok = 0;
        }
    }
#ifdef GCWINNT
    if (ok && select_user(to, 0) < 0) {
        ok = 0;
    } else {
#else
    if (ok == '\0' || select_user(to, 0) >= 0) {
#endif
        if (system_config->flags & CF_DTSAMEC) {
            ok = sameas(othuap->curcls, scratch_buffer);
            if (!ok) {
                prfmsg(DTSAME);
            }
        }
        if (ok) {
#ifdef GCWINNT
            if (clsp = fndcls(othuap->curcls)) {
                if (!(clsp->flags & DAYEXP)) {
#else
            if ((cls = fndcls(othuap->curcls)) != NULL) {
                if (!(cls->flags & DAYEXP)) {
#endif
                    prfmsg(DTUNLIMO, to);
                    ok = 0;
                }
            } else {
                prf("ERROR - User %s's class [%s] is missing!\r", to, othuap->curcls);
                ok = 0;
            }
        }
#ifndef GCWINNT
    } else {
        ok = 0;
#endif
    }
    if (ok) {
#ifdef GCWINNT
        if (result == 4) {
#else
        if (chkrc == 4) {
#endif
            charge_surcharge(from, 1);
        }
#ifdef GCWINNT
        ok = post_account_days(from, -amt) == 1 ? 1 : 0;
#else
        ok = post_account_days(from, amt * -1) == 1 ? 1 : 0;
#endif
        if (ok) {
            ok = post_account_days(to, amt) == 1 ? 1 : 0;
            if (!ok) {
                prfmsg(DTOHNO2, to);
#ifdef GCWINNT
                shocst("FU: Day Transfer *ERROR*", "Mode: Add  UID: %s  (Undoing Transaction)",
                       from);
                sprintf(message_scratch, "Mode: Add  UID: %s  (Undoing Transaction)", from);
                append_audit_log("FU: Day Transfer *ERROR*", message_scratch);
#else
                fulog("FU: Day Transfer *ERROR*", "Mode: Add  UID: %s  (Undoing Transaction)",
                      from);
#endif
                post_account_days(from, amt);
            }
        } else {
            prfmsg(DTOHNO1, from);
#ifdef GCWINNT
            shocst("FU: Day Transfer *ERROR*", "Mode: Deduct  UID: %s  (Undoing Transaction)",
                   from);
            sprintf(message_scratch, "Mode: Deduct  UID: %s  (Undoing Transaction)", from);
            append_audit_log("FU: Day Transfer *ERROR*", message_scratch);
#else
            fulog("FU: Day Transfer *ERROR*", "Mode: Deduct  UID: %s  (Undoing Transaction)", from);
#endif
        }
#ifdef GCWINNT
        if (!ok && result == 4) {
#else
        if (!ok && chkrc == 4) {
#endif
            refund_surcharge(from, 1);
        }
    }
    return (ok);
}

#ifdef GCWINNT
/*
 * Query channel status and mark loaded users active when input is pending.
 * User_number selects the host channel.
 * Original address: 0x0041B2A5.
 */
int track_channel_activity(int user_number)
#else
/*
 * Prepare a jump that patches over a host routine.
 * Thk receives the host hook descriptor; from identifies the sender/source; to identifies the
 * recipient/destination; desc supplies the description.
 * Original address: 05:4122.
 */
int EXPORT fu_thunk_setup(struct fu_host_thunk *thk, void *from, void *to, char *desc)
{
    unsigned sel;
    int      bad;

    bad = 0;
    if (thk == NULL || from == NULL || to == NULL) {
        bad = 1;
    }
    if (!bad) {
        bad = DosCreateDSAlias(FP_SEG(from), &sel);
    }
    if (bad) {
        fulog("FU: Thunk failed", "Routine: %s", desc);
        return (0);
    }
    thk->alias = (char *)(((unsigned long)sel << 16) + FP_OFF(from));
    memcpy(thk->saved, thk->alias, 5);
    thk->jmp[0] = 0xEA;
    memcpy(&thk->jmp[1], &to, 4);
    return (1);
}

/*
 * Query channel status and mark loaded users active when input is pending.
 * Chan selects the host channel.
 * Original address: 05:41D4.
 */
int track_channel_activity(int chan)
#endif
{
    int             sts;
    struct fu_user *ptr;

#ifdef GCWINNT
    sts = btusts(user_number);
    if (user_number >= 0 && user_number < nterms) {
        ptr = channel_user(user_number);
        if (ptr->flags & UF_LOADED) {
            if (sts > 0 && sts < 250 && sts != 5) {
                ptr->flags2 |= UF2_ACTIVE;
            }
#else
    PUSHF();
    CLI();
    *thunk2.alias = thunk2.saved[0];
    thunk2.alias[1] = thunk2.saved[1];
    thunk2.alias[2] = thunk2.saved[2];
    thunk2.alias[3] = thunk2.saved[3];
    thunk2.alias[4] = thunk2.saved[4];
    POPF();
    sts = btusts(chan);
    PUSHF();
    CLI();
    *thunk2.alias = thunk2.jmp[0];
    thunk2.alias[1] = thunk2.jmp[1];
    thunk2.alias[2] = thunk2.jmp[2];
    thunk2.alias[3] = thunk2.jmp[3];
    thunk2.alias[4] = thunk2.jmp[4];
    POPF();
    if (chan >= 0 && nterms > chan) {
        ptr = channel_user(chan);
        if (ptr->flags & UF_LOADED && sts > 0 && sts < 250 && sts != 5) {
            ptr->flags2 |= UF2_ACTIVE;
#endif
        }
    }
    return (sts);
}

#ifdef GCWINNT
/*
 * Create the audit trail directory and file name.
 * No arguments; uses the host module/channel context.
 * Original address: 0x0041B2F1.
 */
#else
/*
 * Replaces shocst(): copies our audit trail entries to a file.
 * Summry supplies the audit summary; detail supplies the audit detail; p1 supplies audit
 * argument 1; p2 supplies audit argument 2; p3 supplies audit argument 3.
 * Original address: 05:4338.
 */
void capture_audit_entry(char *summry, char *detail, char *p1, char *p2, char *p3)
{
    FILE *fp;

    PUSHF();
    CLI();
    *thunk1.alias = thunk1.saved[0];
    thunk1.alias[1] = thunk1.saved[1];
    thunk1.alias[2] = thunk1.saved[2];
    thunk1.alias[3] = thunk1.saved[3];
    thunk1.alias[4] = thunk1.saved[4];
    POPF();
    shocst(summry, detail, p1, p2, p3);
    PUSHF();
    CLI();
    *thunk1.alias = thunk1.jmp[0];
    thunk1.alias[1] = thunk1.jmp[1];
    thunk1.alias[2] = thunk1.jmp[2];
    thunk1.alias[3] = thunk1.jmp[3];
    thunk1.alias[4] = thunk1.jmp[4];
    POPF();
    if (system_flags & FF_QUIET && system_config->flags2 & CF2_FUATREC && audit_file != NULL) {
        fp = fopen(audit_file, "a");
        if (fp != NULL) {
            setbtv(audbb);
            ghibtv(NULL, 0);
            fprintf(fp, "%14.14s %-32.32s %-21.21s\n      %-63s\n", audbb->data,
                    ((struct fu_audit_record *)audbb->data)->line1,
                    ((struct fu_audit_record *)audbb->data)->locatn,
                    ((struct fu_audit_record *)audbb->data)->line2);
            fclose(fp);
        }
    }
}

/* write an audit trail entry of our own */
void  fulog(summry, detail, p1, p2, p3) char *summry;
char *detail;
char *p1;
char *p2;
char *p3;
{
    system_flags |= FF_QUIET;
    shocst(summry, detail, p1, p2, p3);
    system_flags &= ~FF_QUIET;
}

/*
 * Create the audit trail directory and file name.
 * No arguments; uses the host module/channel context.
 * Original address: 05:45CF.
 */
#endif
void set_audit_filename(void)
{
    struct date dat;

    if (system_config->flags2 & CF2_FUATREC) {
        mkdir("FU_AUDIT");
    }
#ifdef GCWINNT
    if (!audit_file) {
#else
    if (audit_file == NULL) {
#endif
        getdate(&dat);
        sprintf(audit_filename, "FU_AUDIT\\%02d%02d%04d.TXT", dat.da_mon, dat.da_day, dat.da_year);
#ifdef GCWINNT
        audit_file = strdup(audit_filename);
#else
        audit_file = audit_filename;
        fulog("FU: Audit File Name:", "%s", audit_file);
#endif
    }
}

#ifdef GCWINNT
/*
 * Return free bytes on the requested drive.
 * Drive selects the DOS drive.
 * Original address: 0x0041B358.
 */
int free_disk_bytes(unsigned drive)
{
    struct diskfree_t dsk;

    _dos_getdiskfree(drive, &dsk);
    return (dsk.avail_clusters * dsk.bytes_per_sector * dsk.sectors_per_cluster);
}

/*
 * Return the host file timestamp using the original call convention.
 * Fd is retained for call compatibility.
 * Original address: 0x0041B37A.
 */
long file_timestamp(int fd)
{
    char *filename;

    filename = NULL;
    return (getFileGMT(filename));
}

/*
 * Inject a command into another user's input.
 * No arguments; uses the host module/channel context.
 * Original address: 0x0041B38A.
 */
#else
/*
 * Inject a command into another user's input.
 * No arguments; uses the host module/channel context.
 * Original address: 05:466A.
 */
#endif
void inject_command(void)
{
#ifdef GCWINNT
    int  savusn;
    int  txtoff;
    int  see_invisible;
#else
    int  chan;
    int  len;
    char invis;
#endif
    char userid[32];

#ifdef GCWINNT
    savusn = usrnum;
    txtoff = 0;
    see_invisible = haskey(system_config->see_invisible_key);
#else
    chan = usrnum;
    len = 0;
    invis = haskey(system_config->see_invisible_key);
#endif
    rstrin();
#ifdef GCWINNT
    stzcpy(userid, parse_user_id(margv[1], &txtoff, "", see_invisible, 1), 30);
#else
    stzcpy(userid, parse_user_id(margv[1], &len, "", invis, 1), 30);
#endif
    if (strlen(userid) > 1) {
#ifdef GCWINNT
        if (txtoff && strlen(margv[1]) > txtoff) {
#else
        if (len != 0 && strlen(margv[1]) > len) {
#endif
            onsysn(userid, 1);
#ifdef GCWINNT
            if (othkey(system_config->no_input_lock_key)) {
#else
            if (othkey(system_config->no_injection_key)) {
#endif
                prfmsg(INJCTEX, userid);
#ifdef GCWINNT
                return;
#else
            } else {
                stzcpy(input, margv[1] + len, 256);
                prfmsg(INJCTED, userid, input);
                outprf(usrnum);
                clrprf();
                curusr(othusn);
                parsin();
                rstmbk();
                hdlinp();
                clrprf();
                curusr(chan);
#endif
            }
#ifdef GCWINNT
            stzcpy(input, margv[1] + txtoff, 256);
            prfmsg(INJCTED, userid, input);
            outprf(usrnum);
            clrprf();
            curusr(othusn);
            parsin();
            rstmbk();
            hdlinp();
            clrprf();
            curusr(savusn);
            return;
#else
        } else {
            prfmsg(INJWHAT, userid);
#endif
        }
#ifdef GCWINNT
        prfmsg(INJWHAT, userid);
        return;
    }
    if (userid[0] == '+') {
#else
    } else if (userid[0] == '+') {
#endif
        prfmsg(MNYUSR, margv[1]);
#ifdef GCWINNT
        return;
    }
    if (userid[0] == '!') {
#else
    } else if (userid[0] == '!') {
#endif
        prfmsg(NOUSR, margv[1]);
    }
}

#ifdef GCWINNT
/*
 * Prepare to delete an account in real time.
 * Uid identifies the user.
 * Original address: 0x0041B50F.
 */
int prepare_account_delete(char *uid)
#else
/*
 * Relog a user.
 * User_number selects the host channel.
 * Original address: 05:4814.
 */
void relog_user(int user_number)
#endif
{
#ifdef GCWINNT
    int ok;
    int online;

    ok = 1;
    online = onsysn(uid, 1);
    dfaSetBlk(accbb);
    if (!dfaAcqEQ(temporary_account, uid, 0)) {
        prfmsg(NOACCT, strupr(uid));
        ok = 0;
    } else if (!online && temporary_account->flags & UNDAXS || online && othuap->flags & UNDAXS) {
        prfmsg(NODELPT, temporary_account);
        ok = 0;
#else
    if (system_config->flags2 & C2RLSAN && user[user_number].polrou != NULL) {
        if (usrnum == user_number) {
            prfmsg(NORLGS);
        } else {
            prfmsg(NORLGO, uacoff(user_number));
        }
#endif
    } else {
#ifdef GCWINNT
        stzcpy(current_user->work, temporary_account->userid, 30);
        if (online) {
            current_user->counter3 = 10;
            current_user->flags2 |= UF2_PRUNE;
            prfmsg(NOPRUOL, temporary_account, current_user->counter3);
            hangup_user(othusn);
            ok = 2;
        } else if (current_user->flags2 & UF2_PRUNE) {
            prfmsg(NOPRUTL, current_user->counter3, temporary_account);
            ok = 3;
#else
        stop_polling(user_number);
        btuinj(user_number, RELOG);
        btuinj(user_number, CYCLE);
        if (usrnum != user_number) {
            prfmsg(RELOGED, othuap);
#endif
        }
    }
#ifdef GCWINNT
    dfaRstBlk();
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Delete an account in real time.
 * No arguments; uses the host module/channel context.
 * Original address: 0x0041B652.
 */
void delete_account_now(void)
{
    int   savusn;
    char *userid;
    int   found;
    int   i;
    void (*delrou)(char *);

    savusn = usrnum;
    userid = current_user->work;
    dfaSetBlk(accbb);
    found = dfaAcqEQ(temporary_account, userid, 0);
    if (found) {
        dfaDelete();
    }
    dfaRstBlk();
    if (!found) {
        prfmsg(NOACCT, userid);
        return;
    }
    if (!saved_editor_screen) {
        saved_editor_screen = alczer(vdasiz);
    }
    memcpy(saved_editor_screen, vdaoff(savusn), vdasiz);
    delxrf(userid);
    if (clsptr = fndcls(temporary_account->curcls)) {
        clsptr->users--;
    }
    accacct(temporary_account, -1);
    for (i = 1; i < nmods; i++) {
        if ((delrou = module[i]->dlarou) != NULL) {
            (*delrou)(userid);
        }
    }
    dlkeys(userid);
    delgen(userid);
    shocst("FU: User Account PERM DELETED:", "%s  By: %s", userid, usaptr);
    sprintf(message_scratch, "%s  By: %s", userid, usaptr);
    append_audit_log("FU: User Account PERM DELETED:", message_scratch);
    prfmsg(PRUDONE, userid, temporary_account->curcls);
    memcpy(vdaoff(savusn), saved_editor_screen, vdasiz);
}

/*
 * Hang up a user.
 * User_number selects the host channel.
 * Original address: 0x0041B7DE.
 */
#else
/*
 * Hang up a user.
 * User_number selects the host channel.
 * Original address: 05:48C1.
 */
#endif
void hangup_user(int user_number)
{
#ifdef GCWINNT

#endif
    btulok(user_number, 1);
    btucli(user_number);
    btuclo(user_number);
    btuoes(user_number, 1);
    btuinj(user_number, 5);
#ifdef GCWINNT
    usroff(user_number)->flags |= BYEBYE;
#else
    user[user_number].flags |= BYEBYE;
#endif
}

#ifdef GCWINNT
/*
 * Retain this vendor routine unchanged.
 * Original address: 0x0041B821.
 */
char chkact(char *code)
#else
/*
 * Prepare to delete an account in real time.
 * Userid identifies the user.
 * Original address: 05:491C.
 */
int prepare_account_delete(char *userid)
#endif
{
#ifdef GCWINNT
    char act[8];
    char flags;
#else
    int rc;
    int online;
#endif

#ifdef GCWINNT
    flags = 0;
    act[0] = bturno[5] + bturno[0] + 224;
    act[1] = bturno[2] + bturno[2] + 224;
    act[2] = bturno[5] + bturno[4] + 225;
    act[3] = bturno[1] + bturno[5] + 222;
    act[4] = bturno[7] + bturno[0] + 223;
    act[5] = bturno[6] + act[2] + 224;
    act[6] = bturno[1] + act[5] + 223;
    act[7] = 0;
    if (sameas(act, code)) {
        flags |= 4;
#else
    rc = 1;
    online = onsysn(userid, 1);
    setbtv(accbb);
    if (!acqbtv(temporary_account, userid, 0)) {
        prfmsg(NOACCT, strupr(userid));
        rc = 0;
    } else if ((online == 0 && temporary_account->flags & UNDAXS) ||
               (online != 0 && othuap->flags & UNDAXS)) {
        prfmsg(NODELPT, temporary_account);
        rc = 0;
#endif
    } else {
#ifdef GCWINNT
        flags |= 1;
#else
        stzcpy(current_user->work, temporary_account->userid, 30);
        if (online != 0) {
            current_user->counter3 = 10;
            current_user->flags2 |= UF2_PRUNE;
            prfmsg(NOPRUOL, temporary_account, current_user->counter3);
            hangup_user(othusn);
            rc = 2;
        } else if (current_user->flags2 & UF2_PRUNE) {
            prfmsg(NOPRUTL, current_user->counter3, temporary_account);
            rc = 3;
        }
#endif
    }
#ifdef GCWINNT
    return (flags);
#else
    rstbtv();
    return (rc);
#endif
}
#ifndef GCWINNT

/*
 * Delete an account in real time.
 * No arguments; uses the host module/channel context.
 * Original address: 05:4ABC.
 */
void delete_account_now(void)
{
    int i;
    int chan;
    void (*dlarou)();
    char *userid;

    chan = usrnum;
    userid = current_user->work;
    setbtv(accbb);
    i = acqbtv(temporary_account, userid, 0);
    if (i != 0) {
        delbtv();
    }
    rstbtv();
    if (i == 0) {
        prfmsg(NOACCT, userid);
    } else {
        if (saved_editor_screen == NULL) {
            saved_editor_screen = alczer(vdasiz);
        }
        memcpy(saved_editor_screen, vdaoff(chan), vdasiz);
        delxrf(userid);
        if ((clsptr = fndcls(temporary_account->curcls)) != NULL) {
            clsptr->users--;
        }
        accacct(temporary_account, -1);
        for (i = 1; i < nmods; i++) {
            if ((dlarou = module[i]->dlarou) != NULL) {
                (*dlarou)(userid);
            }
        }
        dlkeys(userid);
        delgen(userid);
        fulog("FU: User Account PERM DELETED:", "%s  By: %s", userid, usaptr->userid);
        prfmsg(PRUDONE, userid, temporary_account->curcls);
        memcpy(vdaoff(chan), saved_editor_screen, vdasiz);
    }
}

/*
 * Retain this vendor routine unchanged.
 * Original address: 05:4CBD.
 */
char chkact(char *regno, char *code)
{
    char digits[10];
    char lines[4];
    char expiry[10];
    char result, s1, s2, s3, s4, s5, s6;
    int  users, mon, day, year, i, j, k;
    char key[25];

    result = 0;
    s1 = 14;
    s2 = 40;
    s3 = 12;
    s4 = 21;
    s5 = 37;
    s6 = 44;
    if (*code == '\0') {
        return (0);
    }
    if (strlen(code) == 23) {
        sscanf(code + 11, "%3d-%2d%2d%4d", &users, &mon, &day, &year);
        sprintf(expiry, "%02d%02d%04d", mon, day, year);
        getdate(&current_date);
        if (current_date.da_year > year) {
            result |= ACEXPD;
        } else if (current_date.da_year == year) {
            if (current_date.da_mon > mon) {
                result |= ACEXPD;
            } else if (current_date.da_mon == mon && current_date.da_day > day) {
                result |= ACEXPD;
            }
        }
    } else {
        sscanf(code + 11, "%3d", &users);
        sprintf(expiry, "00000000");
    }
    if (btusrs > users) {
        result |= ACUSRS;
    }
    sprintf(lines, "%03d", users);
    sprintf(digits, "%00000008ld", atol(regno) + users);
    for (i = 0; i < 8; i++) {
        users = expiry[i] - '0';
        if (i < 3) {
            k = lines[i] - '0';
        } else {
            k = 0;
        }
        for (j = 0; j < 8; j++) {
            digits[j] = (digits[j] + users + k - '0') % 10 + '0';
        }
    }
    key[0] = LETTER(DIGIT(s1) + DIGIT(s2) * SEED(s6) + digits[7] + DIGIT(8) * SEED(s4));
    key[1] = LETTER(DIGIT(s2) * SEED(s4) + DIGIT(s1) * SEED(s6) + digits[2] * SEED(s5));
    key[2] = LETTER(DIGIT(s3) * DIGIT(s1) * SEED(s6) + DIGIT(17) + digits[1] * SEED(s4));
    key[3] = LETTER(DIGIT(s3) * DIGIT(s2) * SEED(39) + DIGIT(s6));
    key[4] = LETTER(DIGIT(s2) * SEED(s1) + DIGIT(s6) * DIGIT(s5) + SEED(s3));
    key[5] = LETTER(DIGIT(15) + DIGIT(s2) * SEED(s5) + digits[5] * DIGIT(20) + SEED(s4));
    key[6] = LETTER(DIGIT(s6) * SEED(s4) + DIGIT(s1) * SEED(s2) + digits[0] + SEED(s5));
    key[7] = LETTER(DIGIT(s6) * DIGIT(s2));
    key[8] = LETTER(DIGIT(s1) + digits[2] * SEED(s6) + digits[4] + DIGIT(19) * SEED(s4));
    key[9] = LETTER(DIGIT(s2) + DIGIT(s6) * DIGIT(36));
    key[10] = '\0';
    if (sameto(key, code)) {
        result |= ACGOOD;
    }
    setmem(key, sizeof(key), 0);
    return (result);
}
#endif
