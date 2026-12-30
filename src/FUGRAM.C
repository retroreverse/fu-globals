#ifdef GCWINNT
/***************************************************************************
 * FU Globals | v0.99a NT | FUGRAM.C
 * FUgrams, email, shared editor buffers and announcements.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#else
/***************************************************************************
 * FU Globals | v0.93 DOS | FUGRAM.C
 * FUgrams, email, shared editor buffers and announcements.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#endif

#ifndef GCWINNT
#define FUGRAM_C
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

char *fugram_status_names[3] = {"NEW", "", "PERMANENT"};
#ifdef GCWINNT
char  address_buffer[256];
#else
int (*address_fixer)(char *, char *);
char address_buffer[256];
char address_fix_status;
#endif

#ifdef GCWINNT
/*
 * Is this an Internet or MHS address?.
 * Adr supplies the address.
 * Original address: 0x004142E4.
 */
#else
/*
 * Is this an Internet or MHS address?.
 * Adr supplies the address.
 * Original address: 04:0000.
 */
#endif
char is_network_address(char *adr)
{
#ifdef GCWINNT
    return (strchr(adr, '@') || strchr(adr, '!'));
#else
    return (strchr(adr, '@') != NULL || strchr(adr, '!') != NULL);
#endif
}

#ifdef GCWINNT
/*
 * Get the user's shared editor buffer, or a free one.
 * Owner identifies the buffer owner.
 * Original address: 0x00414315.
 */
struct fu_repeat_edit *shared_editor_buffer(char *owner)
#else
/*
 * Find the host's address fixing routine.
 * No arguments; uses the host module/channel context.
 * Original address: 04:003B.
 */
void find_address_fixer(void)
#endif
{
#ifdef GCWINNT
    int   slot;
    int   i;
    char *block;
#else
    int handle;
#endif

#ifdef GCWINNT
    slot = -1;
#else
    if (legacy_host == '\0' && !DosGetModHandle("galme", &handle) &&
        !DosGetProcAddr(handle, "_FIXADR", &address_fixer)) {
        address_fix_status = 1;
    }
}

/*
 * Get the user's shared editor buffer, or a free one.
 * Owner identifies the buffer owner.
 * Original address: 04:0080.
 */
char *shared_editor_buffer(char *owner)
{
    int   i;
    int   blkno;
    char *blk;

    blkno = -1;
#endif
    for (i = 0; i < editor_count; i++) {
#ifdef GCWINNT
        block = ptrblok(editor_blocks, i);
        if (*block && !onsysn(block, 1)) {
            memset(block, 0, editor_size + 31);
#else
        blk = ptrblok(editor_blocks, i);
        if (*blk && !onsysn(blk, 1)) {
            setmem(blk, editor_size + 31, 0);
#endif
        }
#ifdef GCWINNT
        if (sameas(block, owner)) {
            slot = i;
        } else if (!*block && slot == -1) {
            slot = i;
#else
        if (sameas(blk, owner) || (*blk == '\0' && blkno == -1)) {
            blkno = i;
#endif
        }
    }
#ifdef GCWINNT
    if (slot != -1) {
        return (ptrblok(editor_blocks, slot));
#else
    if (blkno != -1) {
        return (ptrblok(editor_blocks, blkno));
#endif
    }
    return (NULL);
}

#ifdef GCWINNT
/*
 * May this user be pulled into an editor?.
 * User_number selects the host channel.
 * Original address: 0x004143A2.
 */
#else
/*
 * May this user be pulled into an editor?.
 * User_number selects the host channel.
 * Original address: 04:014C.
 */
#endif
char can_start_editor(int user_number)
{
#ifdef GCWINNT

#endif
    if (user_in_modules(user_number, system_config->no_pull_modules)) {
        return (0);
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Edit the last command, then repeat it.
 * Uid identifies the user; txt supplies the message text.
 * Original address: 0x004143C7.
 */
char edit_repeated_command(char *uid, char *txt)
#else
/*
 * Edit the last command, then repeat it.
 * Userid identifies the user; txt supplies the message text.
 * Original address: 04:017F.
 */
char edit_repeated_command(char *userid, char *txt)
#endif
{
#ifdef GCWINNT
    char                   result;
    struct fu_repeat_edit *block;
    char                   flg;
#else
    char                   ok;
    struct fu_repeat_edit *blk;
    char                   edtflg;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
        if (save_user_state(current_user, usrptr, GCOMEDT)) {
#ifdef GCWINNT
            block = shared_editor_buffer(current_user->userid);
            if (block) {
                result = 1;
                memset(block, 0, editor_size + 31);
                stzcpy(block->owner, uid, 30);
                sprintf(block->text, "\r%s", txt);
                block->text[256] = 0;
#else
            blk = (struct fu_repeat_edit *)shared_editor_buffer(current_user);
            if (blk != NULL) {
                ok = 1;
                setmem(blk, editor_size + 31, 0);
                stzcpy(blk->owner, userid, 30);
                sprintf(blk->text, "\r%s", txt);
                blk->text[256] = 0;
#endif
                rstmbk();
#ifdef GCWINNT
                flg = '@';
                if (!block->text[0]) {
                    flg += 8;
#else
                edtflg = ED_FIXTOP;
                if (blk->text[0] == '\0') {
                    edtflg += ED_CLRTXT;
#endif
                }
#ifdef GCWINNT
                bgnedt(350, block->text, 0, NULL, finish_repeated_command, flg);
#else
                bgnedt(350, blk->text, 0, NULL, finish_repeated_command, edtflg);
#endif
            } else {
                prfmsg(NORESRC);
                restore_user_state(current_user, -1);
            }
        } else {
            prfmsg(NOEDRPT);
        }
    } else {
        prfmsg(NOGOEDT);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Finish the repeated command editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x004144BE.
 */
short finish_repeated_command(short save)
#else
/*
 * Finish the repeated command editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 04:02CA.
 */
int finish_repeated_command(int save)
#endif
{
#ifdef GCWINNT
    char  ok;
    char *block;
    char *txt;
    char *ptr;
#else
    struct fu_repeat_edit *blk;
    char                  *ptr;
    char                  *txt;
    char                   inject;
#endif

#ifdef GCWINNT
    ok = 0;
#else
    inject = 0;
#endif
    setmbk(message_block);
    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
#ifdef GCWINNT
    block = shared_editor_buffer(current_user->userid);
    if (!save) {
        if (!block || !*block) {
#else
    blk = (struct fu_repeat_edit *)shared_editor_buffer(current_user);
    if (save == 0) {
        if (blk == NULL || blk->owner[0] == '\0') {
#endif
            prfmsg(RPTERRL);
        } else {
#ifdef GCWINNT
            for (txt = block + 30; *txt == '\r' || *txt == '\n' || *txt == ' '; txt++) {
#else
            txt = blk->text;
            while (*txt == '\r' || *txt == '\n' || *txt == ' ') {
                txt++;
#endif
            }
#ifdef GCWINNT
            for (ptr = txt; *ptr; ptr++) {
#else
            ptr = txt;
            while (*ptr) {
#endif
                if (*ptr == '\r' || *ptr == '\n') {
                    *ptr = ' ';
                }
#ifndef GCWINNT
                ptr++;
#endif
            }
            stzcpy(input, txt, 256);
            parsin();
#ifdef GCWINNT
            ok = 1;
#else
            inject = 1;
#endif
            stzcpy(scratch_buffer, txt, 30);
            prfmsg(RPTING, scratch_buffer);
        }
    } else {
        prfmsg(ABORTED);
    }
    outprf(usrnum);
    rstmbk();
#ifdef GCWINNT
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    if (ok) {
#else
    if (inject) {
#endif
        hdlinp();
    } else {
        injacr();
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Get an editor buffer for e-mail.
 * Owner identifies the buffer owner.
 * Original address: 0x004145DC.
 */
struct fu_email_edit *email_editor_buffer(char *owner)
#else
/*
 * Get an editor buffer for e-mail.
 * Owner identifies the buffer owner.
 * Original address: 04:0479.
 */
char *email_editor_buffer(char *owner)
#endif
{
#ifndef GCWINNT
    char *blk;
#endif

#ifdef GCWINNT
    return (shared_editor_buffer(owner));
#else
    blk = shared_editor_buffer(owner);
    return (blk);
#endif
}

#ifdef GCWINNT
/*
 * Edit an e-mail message.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 0x004145EA.
 */
#else
/*
 * Edit an e-mail message.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 04:049F.
 */
#endif
char edit_email(char *from, char *to, char *txt, char *topic, char flags)
{
#ifdef GCWINNT
    char                  result;
    struct fu_email_edit *block;
    int                   excess;
    char                  flg;
#else
    int                   skip;
    char                  ok;
    struct fu_email_edit *blk;
    char                  edtflg;
    int                   room;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
#ifdef GCWINNT
        result = 1;
#else
        ok = 1;
#endif
        stzcpy(address_buffer, to, 256);
#ifdef GCWINNT
        if (result) {
            result = 0;
#else
        if (address_fix_status) {
            ok = (*address_fixer)(from, address_buffer);
        }
        if (ok) {
            ok = 0;
#endif
            if (save_user_state(current_user, usrptr, GCOMEDT)) {
#ifdef GCWINNT
                block = email_editor_buffer(current_user->userid);
                if (block) {
                    result = 1;
                    excess = strlen(txt);
                    if (excess > max_fugram_size) {
                        excess -= max_fugram_size;
#else
                blk = (struct fu_email_edit *)email_editor_buffer(current_user);
                if (blk != NULL) {
                    ok = 1;
                    skip = strlen(txt);
                    if ((room = max_fugram_size) < skip) {
                        skip -= room;
#endif
                    } else {
#ifdef GCWINNT
                        excess = 0;
#else
                        skip = 0;
#endif
                    }
#ifdef GCWINNT
                    memset(block, 0, editor_size + 31);
                    stzcpy(block->owner, current_user->userid, 30);
                    stzcpy(block->from, from, 30);
                    stzcpy(block->to, address_buffer, 256);
                    stzcpy(block->topic, topic, 500);
                    stzcpy(block->text, &txt[excess], max_email_size);
                    block->flags = flags;
                    block->flags |= PG_EDITED;
#else
                    setmem(blk, editor_size + 31, 0);
                    stzcpy(blk->owner, current_user->userid, 30);
                    stzcpy(blk->from, from, 30);
                    stzcpy(blk->to, address_buffer, 256);
                    stzcpy(blk->topic, topic, 57);
                    stzcpy(blk->text, txt + skip, max_email_size);
                    blk->flags = flags;
                    blk->flags |= PG_EDITED;
#endif
                    rstmbk();
#ifdef GCWINNT
                    flg = '@';
                    if (!block->text[0]) {
                        flg += 8;
#else
                    edtflg = ED_FIXTOP;
                    if (blk->text[0] == '\0') {
                        edtflg += ED_CLRTXT;
#endif
                    }
#ifdef GCWINNT
                    bgnedt(max_email_size, block->text, 0, NULL, finish_email, flg);
#else
                    bgnedt(max_email_size, blk->text, 0, NULL, finish_email, edtflg);
#endif
                } else {
                    prfmsg(NORESRC);
                    restore_user_state(current_user, -1);
                }
            } else {
                prfmsg(FUMERR0);
            }
        } else {
            prfmsg(EMLBAD, address_buffer);
        }
    } else {
        prfmsg(NOGOEDT);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Finish the email editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x0041478E.
 */
short finish_email(short save)
#else
/*
 * Finish the email editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 04:06D7.
 */
int finish_email(int save)
#endif
{
#ifdef GCWINNT
    char                  ok;
    struct fu_email_edit *block;
#else
    struct fu_email_edit *blk;
    char                  reread;
#endif

#ifdef GCWINNT
    ok = 0;
#else
    reread = 0;
#endif
    setmbk(message_block);
    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
#ifdef GCWINNT
    block = email_editor_buffer(current_user->userid);
    if (!save) {
        if (!block || !block->owner[0]) {
#else
    blk = (struct fu_email_edit *)email_editor_buffer(current_user);
    if (save == 0) {
        if (blk == NULL || blk->owner[0] == '\0') {
#endif
            prfmsg(FUMERRL);
        } else {
#ifdef GCWINNT
            send_email(block->from, block->to, block->text, block->flags);
#else
            send_email(blk->from, blk->to, blk->text, blk->topic, blk->flags);
#endif
        }
    } else {
        prfmsg(ABORTED);
    }
    outprf(usrnum);
#ifdef GCWINNT
    if (block->flags & PG_REPLY) {
#else
    if (blk->flags & PG_REPLY) {
#endif
        save_user_state(current_user, usrptr, current_user->saved_message);
#ifdef GCWINNT
        ok = 1;
#else
        reread = 1;
#endif
    }
    rstmbk();
#ifdef GCWINNT
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    if (ok) {
#else
    if (reread) {
#endif
        strcpy(input, "U");
        parsin();
        hdlinp();
    } else {
        injacr();
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Send an e-mail message.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; flags selects message options.
 * Original address: 0x0041489D.
 */
char send_email(char *from, char *to, char *txt, char flags)
#else
/*
 * Send an e-mail message.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 04:085B.
 */
char send_email(char *from, char *to, char *txt, char *topic, char flags)
#endif
{
#ifdef GCWINNT
    char  ok;
    char  result;
    char  toaddr[259];
    char *workb;
#else
    char ok;
    char sent;
    int  skip;
    int  room;
    char addr[256];
#endif

    ok = 1;
#ifdef GCWINNT
    result = 0;
    stzcpy(toaddr, to, 256);
#else
    sent = 0;
    stzcpy(addr, to, 256);
    if (address_fix_status) {
        ok = (*address_fixer)(from, addr);
    }
#endif
    setmbk(message_block);
    if (ok) {
#ifdef GCWINNT
        memset(vdatmp, 0, vdasiz);
        ((struct message *)vdatmp)->msgid = ++sv.msgtot;
        stzcpy(((struct message *)vdatmp)->to, toaddr, 30);
#else
        skip = strlen(txt);
        room = max_fugram_size;
        if (skip > room) {
            skip -= room;
        } else {
            skip = 0;
        }
        setmem(vdatmp, vdasiz, 0);
        sv.msgtot++;
        ((struct message *)vdatmp)->msgno = sv.msgtot;
        stzcpy(((struct message *)vdatmp)->userto, addr, 30);
        stzcpy(((struct message *)vdatmp)->to, addr, 30);
#endif
        stzcpy(((struct message *)vdatmp)->from, from, 30);
        stzcpy(((struct message *)vdatmp)->topic, system_config->email_subject, 51);
#ifndef GCWINNT
        stzcpy(((struct message *)vdatmp)->auxtpc, topic, 57);
        if (!(flags & PG_EDITED)) {
            ((struct message *)vdatmp)->text[0] = '\r';
            stzcpy(&((struct message *)vdatmp)->text[1], txt, vdasiz - sizeof(struct message) - 1);
        } else {
            stzcpy(((struct message *)vdatmp)->text, txt, vdasiz - sizeof(struct message));
        }
#endif
        ((struct message *)vdatmp)->flags = 0;
        ((struct message *)vdatmp)->crdate = today();
        ((struct message *)vdatmp)->crtime = now();
    }
#ifdef GCWINNT
    workb = galmalloc(1536);
    inigmerq(workb);
    valadr(workb, ((struct message *)vdatmp)->from, ((struct message *)vdatmp)->to, 0);
    if (ok && gmeSendMsg(workb, vdatmp, txt, "", "")) {
#else
    if (ok && sendmsg(vdatmp, addr)) {
#endif
        ok = 0;
#ifdef GCWINNT
        result = 1;
#else
        sent = 1;
#endif
        if (onsysn(to, 1) && !(othusp->flags & NOINJO) &&
            (!(flags & PG_SNDINV) || othkey(system_config->see_invisible_key))) {
#ifdef GCWINNT
            prfmsg(othusp->flags & ISGCSU ? NEWMLCS : NEWMLAA, from);
#else
            prfmsg(othusp->flags & WGSUSR ? NEWMLCS : NEWMLAA, from);
#endif
            ok = injoth();
            clrprf();
            if (!(flags & PG_SEEINV) && othusp->flags & INVISB) {
                ok = 0;
            }
        }
#ifdef GCWINNT
        prfmsg(EMLSENT, toaddr);
#else
        prfmsg(EMLSENT, addr);
#endif
        if (ok) {
            prfmsg(ESNTNTF, to);
        }
    } else {
#ifdef GCWINNT
        prfmsg(EMLBAD, toaddr);
#else
        prfmsg(EMLBAD, addr);
#endif
    }
#ifdef GCWINNT
    clsgmerq(workb);
    galfree(workb);
#endif
    rstmbk();
#ifdef GCWINNT
    return (result);
#else
    return (sent);
#endif
}

#ifdef GCWINNT
/*
 * Can this user be sent a FUgram?.
 * Uid identifies the user; sysop selects the privileged view.
 * Original address: 0x00414AE2.
 */
char can_receive_fugram(char *uid, int sysop)
#else
/*
 * Can this user be sent a FUgram?.
 * Userid identifies the user; flags selects message options.
 * Original address: 04:0BB5.
 */
char can_receive_fugram(char *userid, int flags)
#endif
{
    int message_number;

    message_number = 0;
#ifdef GCWINNT
    if (select_user(uid, 1) >= 0) {
        if (!uhskey(uid, command_table[59].key)) {
#else
    if (select_user(userid, 1) >= 0) {
        if (!uhskey(userid, command_table[FCSNDF].key)) {
#endif
            message_number = FUGERR1;
#ifdef GCWINNT
        } else if (other_user->flags & UF_NOFUGS && !(sysop & PG_NFUB)) {
#else
        } else if (other_user->flags & UF_NOFUGS && !(flags & PG_NFUB)) {
#endif
            message_number = FUGERR2;
#ifdef GCWINNT
        } else if (other_user->waiting_fugrams >= system_config->max_waiting_fugrams) {
#else
        } else if (system_config->max_waiting_fugrams <= other_user->waiting_fugrams) {
#endif
            message_number = FUGERR3;
        }
#ifdef GCWINNT
        if (message_number) {
#else
        if (message_number != 0) {
#endif
            setmbk(message_block);
#ifdef GCWINNT
            prfmsg(message_number, uid);
#else
            prfmsg(message_number, userid);
#endif
            rstmbk();
            message_number = 0;
        } else {
            message_number = 1;
        }
    }
    return (message_number);
}

#ifdef GCWINNT
/*
 * Get an editor buffer for a FUgram.
 * Owner identifies the buffer owner.
 * Original address: 0x00414B89.
 */
struct fu_gram_edit *fugram_editor_buffer(char *owner)
#else
/*
 * Get an editor buffer for a FUgram.
 * Owner identifies the buffer owner.
 * Original address: 04:0C97.
 */
char *fugram_editor_buffer(char *owner)
#endif
{
#ifndef GCWINNT
    char *blk;
#endif

#ifdef GCWINNT
    return (shared_editor_buffer(owner));
#else
    blk = shared_editor_buffer(owner);
    return (blk);
#endif
}

#ifdef GCWINNT
/*
 * Edit a FUgram.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 0x00414B97.
 */
#else
/*
 * Edit a FUgram.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 04:0CBD.
 */
#endif
char edit_fugram(char *from, char *to, char *txt, char *topic, char flags)
{
#ifdef GCWINNT
    char                 result;
    struct fu_gram_edit *block;
    int                  excess;
    char                 flg;
#else
    int                  skip;
    char                 ok;
    char                 edtflg;
    struct fu_gram_edit *blk;
    int                  room;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
        if (can_receive_fugram(to, flags)) {
            if (save_user_state(current_user, usrptr, GCOMEDT)) {
#ifdef GCWINNT
                block = fugram_editor_buffer(current_user->userid);
                if (block) {
                    result = 1;
                    excess = strlen(txt);
                    if (excess > max_fugram_size) {
                        excess -= max_fugram_size;
#else
                blk = (struct fu_gram_edit *)fugram_editor_buffer(current_user);
                if (blk != NULL) {
                    ok = 1;
                    skip = strlen(txt);
                    if ((room = max_fugram_size) < skip) {
                        skip -= room;
#endif
                    } else {
#ifdef GCWINNT
                        excess = 0;
#else
                        skip = 0;
#endif
                    }
#ifdef GCWINNT
                    memset(block, 0, editor_size + 31);
                    stzcpy(block->owner, current_user->userid, 30);
                    stzcpy(block->from, from, 30);
                    stzcpy(block->to, to, 256);
                    stzcpy(&block->topic[1], topic, 71);
                    stzcpy(block->text, &txt[excess], max_fugram_size);
                    block->topic[0] = flags;
                    block->topic[0] |= PG_EDITED;
                    flg = '@';
                    if (!block->text[0]) {
                        flg += 8;
#else
                    setmem(blk, editor_size + 31, 0);
                    stzcpy(blk->owner, current_user->userid, 30);
                    stzcpy(blk->from, from, 30);
                    stzcpy(blk->to, to, 256);
                    stzcpy(blk->topic, topic, 71);
                    stzcpy(blk->text, txt + skip, max_fugram_size);
                    blk->flags = flags;
                    blk->flags |= PG_EDITED;
                    edtflg = ED_FIXTOP;
                    if (blk->text[0] == '\0') {
                        edtflg += ED_CLRTXT;
#endif
                    }
                    rstmbk();
#ifdef GCWINNT
                    bgnedt(max_fugram_size, block->text, 0, NULL, finish_fugram, flg);
#else
                    bgnedt(max_fugram_size, blk->text, 0, NULL, finish_fugram, edtflg);
#endif
                } else {
                    prfmsg(NORESRC);
                    restore_user_state(current_user, -1);
                }
            } else {
                prfmsg(NOGOEDT);
            }
        }
    } else {
        prfmsg(FUGERR0);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Finish the fugram editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x00414D19.
 */
short finish_fugram(short save)
#else
/*
 * Finish the fugram editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 04:0EC2.
 */
int finish_fugram(int save)
#endif
{
#ifdef GCWINNT
    char                 ok;
    struct fu_gram_edit *block;
#else
    struct fu_gram_edit *blk;
    char                 reread;
#endif

#ifdef GCWINNT
    ok = 0;
#else
    reread = 0;
#endif
    setmbk(message_block);
    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
#ifdef GCWINNT
    block = fugram_editor_buffer(current_user->userid);
    if (!save) {
        if (!block || !block->owner[0]) {
#else
    blk = (struct fu_gram_edit *)fugram_editor_buffer(current_user);
    if (save == 0) {
        if (blk == NULL || blk->owner[0] == '\0') {
#endif
            prfmsg(FUGERRL);
        } else {
#ifdef GCWINNT
            send_fugram(block->from, block->to, block->text, &block->topic[1], block->topic[0]);
#else
            send_fugram(blk->from, blk->to, blk->text, blk->topic, blk->flags);
#endif
        }
    } else {
        prfmsg(ABORTED);
    }
    outprf(usrnum);
#ifdef GCWINNT
    if (block->topic[0] & PG_REPLY) {
#else
    if (blk->flags & PG_REPLY) {
#endif
        save_user_state(current_user, usrptr, current_user->saved_message);
#ifdef GCWINNT
        ok = 1;
#else
        reread = 1;
#endif
    }
    rstmbk();
#ifdef GCWINNT
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    if (ok) {
#else
    if (reread) {
#endif
        strcpy(input, "U");
        parsin();
        hdlinp();
    } else {
        injacr();
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Send a FUgram.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 0x00414E26.
 */
#else
/*
 * Send a FUgram.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text; topic supplies the subject; flags selects message options.
 * Original address: 04:1044.
 */
#endif
char send_fugram(char *from, char *to, char *txt, char *topic, char flags)
{
#ifdef GCWINNT
    int  result;
    char online;
#else
    int  ok;
    char notifd;
#endif

#ifdef GCWINNT
    result = 0;
    online = 0;
#else
    ok = 0;
    notifd = 0;
#endif
    setmbk(message_block);
#ifdef GCWINNT
    if (last_fugram_number < 2147483647) {
        dfaSetBlk(fugrams_db);
        while (dfaQueryEQ(&last_fugram_number, 0) && last_fugram_number < 2147483647) {
#else
    if (last_fugram_number < MAXFNO) {
        setbtv(fugrams_db);
        while (qeqbtv(&last_fugram_number, 0) && last_fugram_number < MAXFNO) {
#endif
            last_fugram_number++;
        }
#ifdef GCWINNT
        dfaRstBlk();
        if (last_fugram_number < 2147483647) {
#else
        rstbtv();
        if (last_fugram_number < MAXFNO) {
#endif
            if (can_receive_fugram(to, flags)) {
                other_user->waiting_fugrams++;
                save_user_settings(other_user, NULL, NULL, NULL, 0);
#ifdef GCWINNT
                dfaSetBlk(fugrams_db);
                memset(frmrec, 0, editor_size + 220);
                frmrec->num = last_fugram_number;
                stzcpy(frmrec->from, from, 30);
                stzcpy(frmrec->to, to, 30);
                frmrec->status = 'N';
                getdate(&frmrec->date.da_year);
                gettime(&frmrec->time.ti_min);
                stzcpy(frmrec->topic, topic, 71);
                stzcpy(frmrec->text, txt, max_fugram_size);
                dfaInsertV(frmrec, strlen(txt) + 221);
                dfaRstBlk();
#else
                setbtv(fugrams_db);
                setmem(fugrams_db->data, editor_size + 216, 0);
                FUGREC->num = last_fugram_number;
                stzcpy(FUGREC->from, from, 30);
                stzcpy(FUGREC->to, to, 30);
                FUGREC->status = 'N';
                getdate(&FUGREC->date);
                gettime(&FUGREC->time);
                stzcpy(FUGREC->topic, topic, 71);
                stzcpy(FUGREC->text, txt, max_fugram_size);
                invbtv(fugrams_db->data, strlen(txt) + 217);
                rstbtv();
#endif
                strcpy(vdatmp, l2as(last_fugram_number));
                if (onsysn(to, 1)) {
                    if (!(othusp->flags & NOINJO) && !(other_user->flags & UF_AFK)) {
                        if (!(flags & PG_SNDINV) || othkey(system_config->see_invisible_key)) {
                            if (other_user->flags & UF_FUGWAI) {
#ifdef GCWINNT
                                prfmsg(othusp->flags & ISGCSU ? BSYGMCL : BSYGMAA);
#else
                                prfmsg(othusp->flags & WGSUSR ? BSYGMCL : BSYGMAA);
#endif
                                other_user->flags &= ~UF_FUGWAI;
                            }
#ifdef GCWINNT
                            prfmsg(othusp->flags & ISGCSU ? NEWGMCL : NEWGMAA, from, vdatmp);
                            online = injoth();
#else
                            prfmsg(othusp->flags & WGSUSR ? NEWGMCL : NEWGMAA, from, vdatmp);
                            notifd = injoth();
#endif
                            clrprf();
#ifdef GCWINNT
                            if (online && !(flags & PG_SEEINV) && othusp->flags & INVISB) {
                                online = 2;
#else
                            if (notifd && !(flags & PG_SEEINV) && othusp->flags & INVISB) {
                                notifd = 2;
#endif
                            }
                        } else {
#ifdef GCWINNT
                            online = 2;
#else
                            notifd = 2;
#endif
                        }
                    }
#ifdef GCWINNT
                    if (!online) {
#else
                    if (!notifd) {
#endif
                        other_user->flags |= UF_FUGWAI;
                    }
                }
                prfmsg(FUGSENT, vdatmp, to);
#ifdef GCWINNT
                if (online == 1) {
#else
                if (notifd == 1) {
#endif
                    prfmsg(FSNTNTF, to);
                }
                last_fugram_number++;
#ifdef GCWINNT
                result = 1;
#else
                ok = 1;
#endif
            }
        } else {
            prfmsg(FUGERR4);
        }
    } else {
        prfmsg(FUGERR4);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * List a user's FUgrams.
 * Uid identifies the user; mode selects the operation; sent selects the sent/received view.
 * Original address: 0x00415142.
 */
void list_fugrams(char *uid, char mode, char sent)
#else
/*
 * List a user's FUgrams.
 * Userid identifies the user; key_number selects the database index; ascend selects ascending
 * order.
 * Original address: 04:14D7.
 */
void list_fugrams(char *userid, char key_number, char ascend)
#endif
{
#ifdef GCWINNT
    char nold;
    char nnew;
    char nsaved;
    char status;
#else
    char nread, nnew, nperm, status;
#endif
    char found;

#ifdef GCWINNT
    nold = 0;
#else
    nread = 0;
#endif
    nnew = 0;
#ifdef GCWINNT
    nsaved = 0;
    prfmsg(mode == 4 ? FULSTFR : FULSTTO);
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
    ((struct fu_gram_key *)vdatmp)->num = sent ? 0 : 2147483647;
    dfaSetBlk(fugrams_db);
    found = sent ? dfaAcqGE(NULL, vdatmp, mode) : dfaAcqLE(NULL, vdatmp, mode);
#else
    nperm = 0;
    prfmsg(key_number == FKTO ? FULSTFR : FULSTTO);
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
    ((struct fu_gram_key *)vdatmp)->num = ascend ? 0L : MAXFNO;
    setbtv(fugrams_db);
    found = ascend ? agebtv(NULL, vdatmp, key_number) : alebtv(NULL, vdatmp, key_number);
#endif
    while (found) {
#ifdef GCWINNT
        if (!sameas(uid, mode == 4 ? frmrec->to : frmrec->from)) {
#else
        if (!sameas(userid, key_number == FKTO ? FUGREC->to : FUGREC->from)) {
#endif
            break;
        }
#ifdef GCWINNT
        switch (toupper(frmrec->status)) {
        case 78:
            nnew++;
#else
        switch (toupper(FUGREC->status)) {
        case 'N':
            nnew = nnew + 1;
#endif
            status = 0;
            break;
#ifdef GCWINNT
        case 80:
            nsaved++;
            nold++;
#else
        case 'P':
            nperm = nperm + 1;
            nread = nread + 1;
#endif
            status = 2;
            break;
        default:
#ifdef GCWINNT
            nold++;
#else
            nread = nread + 1;
#endif
            status = 1;
            break;
        }
#ifdef GCWINNT
        prfmsg(FULSTLN, fugram_status_names[status], l2as(frmrec->num),
               mode == 4 ? frmrec->from : frmrec->to, format_short_date(&frmrec->date.da_year),
               format_time(&frmrec->time.ti_min));
        if (sent && frmrec->num < 2147483647) {
            ((struct fu_gram_key *)vdatmp)->num = frmrec->num + 1;
        } else if (!sent && frmrec->num > 0) {
            ((struct fu_gram_key *)vdatmp)->num = frmrec->num - 1;
#else
        prfmsg(FULSTLN, fugram_status_names[status], l2as(FUGREC->num),
               key_number == FKTO ? FUGREC->from : FUGREC->to, format_short_date(&FUGREC->date),
               format_time(&FUGREC->time));
        if (ascend && FUGREC->num < MAXFNO) {
            ((struct fu_gram_key *)vdatmp)->num = FUGREC->num + 1;
        } else if (!ascend && FUGREC->num > 0L) {
            ((struct fu_gram_key *)vdatmp)->num = FUGREC->num - 1;
#endif
        } else {
#ifdef GCWINNT
            ((struct fu_gram_key *)vdatmp)->num = frmrec->num;
#else
            ((struct fu_gram_key *)vdatmp)->num = FUGREC->num;
#endif
            break;
        }
#ifdef GCWINNT
        found = sent ? dfaAcqGE(NULL, vdatmp, mode) : dfaAcqLE(NULL, vdatmp, mode);
#else
        found = ascend ? agebtv(NULL, vdatmp, key_number) : alebtv(NULL, vdatmp, key_number);
#endif
    }
#ifdef GCWINNT
    prfmsg(FULSTBT, nnew + nold, nnew, nold, nsaved);
    dfaRstBlk();
#else
    prfmsg(FULSTBT, nnew + nread, nnew, nread, nperm);
    rstbtv();
#endif
    outprf(usrnum);
}

#ifdef GCWINNT
/*
 * Get the first FUgram.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x004153B2.
 */
char first_fugram(char *uid, char sent)
#else
/*
 * Get the first FUgram.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:1842.
 */
char first_fugram(char *userid, char key_number)
#endif
{
    char found;

    found = 0;
#ifdef GCWINNT
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
    ((struct fu_gram_key *)vdatmp)->num = 0;
    dfaSetBlk(fugrams_db);
    if (dfaAcqGE(NULL, vdatmp, sent)) {
        found = sameas(sent == 3 ? frmrec->from : frmrec->to, uid);
#else
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
    ((struct fu_gram_key *)vdatmp)->num = 0L;
    setbtv(fugrams_db);
    if (agebtv(NULL, vdatmp, key_number)) {
        found = sameas(key_number == FKFROM ? FUGREC->from : FUGREC->to, userid);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    return (found);
}

#ifdef GCWINNT
/*
 * Get the last FUgram.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x00415457.
 */
char last_fugram(char *uid, char sent)
#else
/*
 * Get the last FUgram.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:1932.
 */
char last_fugram(char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    short found;
#else
    char found;
#endif

#ifdef GCWINNT
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
    ((struct fu_gram_key *)vdatmp)->num = 2147483647;
    dfaSetBlk(fugrams_db);
    found = sameas(sent == 3 ? frmrec->from : frmrec->to, uid);
    dfaRstBlk();
#else
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
    ((struct fu_gram_key *)vdatmp)->num = MAXFNO;
    setbtv(fugrams_db);
    alebtv(NULL, vdatmp, key_number);
    found = sameas(key_number == FKFROM ? FUGREC->from : FUGREC->to, userid);
    rstbtv();
#endif
    return (found);
}

#ifdef GCWINNT
/*
 * Get the first new FUgram.
 * Uid identifies the user.
 * Original address: 0x004154DA.
 */
char first_new_fugram(char *uid)
{
    int result;

    result = 0;
    memset(vdatmp, 0, 36);
    vdatmp[30] = 'N';
    stzcpy(vdatmp, uid, 30);
    ((struct fu_gram_key *)vdatmp)->num = 0;
    dfaSetBlk(fugrams_db);
    if (dfaAcqGE(NULL, vdatmp, 5)) {
        if (!sameas(frmrec->to, uid) || frmrec->status != 'N') {
            result = 0;
        } else {
            result = 1;
        }
    }
    dfaRstBlk();
    return (result);
}

/*
 * Get the next FUgram.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view.
 * Original address: 0x0041558F.
 */
char next_fugram(int num, char *uid, char sent)
#else
/*
 * Get the first new FUgram.
 * Userid identifies the user.
 * Original address: 04:1A1A.
 */
char first_new_fugram(char *userid)
#endif
{
    char found;

    found = 0;
#ifdef GCWINNT
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
    ((struct fu_gram_key *)vdatmp)->num = num;
    dfaSetBlk(fugrams_db);
    if (dfaAcqGT(NULL, vdatmp, sent)) {
        found = sameas(sent == 3 ? frmrec->from : frmrec->to, uid);
#else
    setmem(vdatmp, sizeof(struct fu_unread_key), 0);
    vdatmp[30] = 'N';
    stzcpy(vdatmp, userid, 30);
    ((struct fu_unread_key *)vdatmp)->num = 0L;
    setbtv(fugrams_db);
    if (agebtv(NULL, vdatmp, 5)) {
        found = sameas(FUGREC->to, userid) && FUGREC->status == 'N';
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    return (found);
}

#ifdef GCWINNT
/*
 * Get the previous FUgram.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view.
 * Original address: 0x00415635.
 */
char previous_fugram(int num, char *uid, char sent)
#else
/*
 * Get the next FUgram.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index.
 * Original address: 04:1B16.
 */
char next_fugram(long num, char *userid, char key_number)
#endif
{
    char found;

    found = 0;
#ifdef GCWINNT
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
#else
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
#endif
    ((struct fu_gram_key *)vdatmp)->num = num;
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    if (dfaAcqLT(NULL, vdatmp, sent)) {
        found = sameas(sent == 3 ? frmrec->from : frmrec->to, uid);
#else
    setbtv(fugrams_db);
    if (agtbtv(NULL, vdatmp, key_number)) {
        found = sameas(key_number == FKFROM ? FUGREC->from : FUGREC->to, userid);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    return (found);
}

#ifdef GCWINNT
/*
 * Toggle a FUgram permanent.
 * Num selects the record number; uid identifies the user.
 * Original address: 0x004156DB.
 */
void toggle_permanent_fugram(long num, char *uid)
#else
/*
 * Get the previous FUgram.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index.
 * Original address: 04:1C08.
 */
char previous_fugram(long num, char *userid, char key_number)
#endif
{
#ifndef GCWINNT
    char found;
#endif

#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    if (dfaAcqEQ(NULL, &num, 0)) {
        if (sameas(frmrec->to, uid) || haskey(system_config->toggle_globals_key)) {
            frmrec->status = frmrec->status == 'P' ? 'O' : 'P';
            dfaUpdateV(frmrec, dfaLastLen());
            if (frmrec->status == 'P') {
#else
    found = 0;
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
    ((struct fu_gram_key *)vdatmp)->num = num;
    setbtv(fugrams_db);
    if (altbtv(NULL, vdatmp, key_number)) {
        found = sameas(key_number == FKFROM ? FUGREC->from : FUGREC->to, userid);
    }
    rstbtv();
    return (found);
}

/*
 * Toggle a FUgram permanent.
 * Num selects the record number; userid identifies the user.
 * Original address: 04:1CFA.
 */
void toggle_permanent_fugram(long num, char *userid)
{
    setbtv(fugrams_db);
    if (acqbtv(NULL, &num, 0)) {
        if (sameas(FUGREC->to, userid) || haskey(system_config->toggle_globals_key)) {
            FUGREC->status = FUGREC->status == 'P' ? 'O' : 'P';
            upvbtv(fugrams_db->data, llnbtv());
            if (FUGREC->status == 'P') {
#endif
                prfmsg(FUPERM, l2as(num));
            } else {
                prfmsg(FUNPERM, l2as(num));
            }
        } else {
            prfmsg(FUNOTOG);
        }
    } else {
        prfmsg(FUGERRM, l2as(num));
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * Delete a FUgram.
 * Num selects the record number; uid identifies the user.
 * Original address: 0x004157ED.
 */
char delete_fugram(long num, char *uid)
#else
/*
 * Delete a FUgram.
 * Num selects the record number; userid identifies the user.
 * Original address: 04:1E40.
 */
char delete_fugram(long num, char *userid)
#endif
{
#ifndef GCWINNT
    char isown;
#endif
    char ok;
#ifdef GCWINNT
    char result;
#endif

#ifndef GCWINNT
    isown = 0;
#endif
    ok = 0;
#ifdef GCWINNT
    result = 0;
    dfaSetBlk(fugrams_db);
    if (dfaAcqEQ(NULL, &num, 0)) {
        if (frmrec->status == 'P') {
#else
    setbtv(fugrams_db);
    if (acqbtv(NULL, &num, 0)) {
        if (FUGREC->status == 'P') {
#endif
            prfmsg(FUNODL1, l2as(num));
#ifdef GCWINNT
        } else if (sameas(uid, frmrec->to) || sameas(uid, frmrec->from)) {
            ok = 1;
            dfaDelete();
#else
        } else if (sameas(userid, FUGREC->to) || sameas(userid, FUGREC->from)) {
            isown = 1;
            delbtv();
#endif
            prfmsg(FUDELD, l2as(num));
#ifdef GCWINNT
            result = 1;
#else
            ok = 1;
#endif
        } else {
            prfmsg(FUNODL2);
        }
    } else {
        prfmsg(FUNODL2);
    }
#ifdef GCWINNT
    dfaRstBlk();
    if (ok && select_user(uid, 1) >= 0) {
#else
    rstbtv();
    if (isown && select_user(userid, 1) >= 0) {
#endif
        if (other_user->waiting_fugrams > 0) {
            other_user->waiting_fugrams--;
        } else {
            other_user->waiting_fugrams = 0;
        }
        save_user_settings(other_user, NULL, NULL, NULL, 0);
    }
    outprf(usrnum);
    clrprf();
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Display a FUgram.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view.
 * Original address: 0x0041593A.
 */
char read_fugram(int num, char *uid, char sent)
#else
/*
 * Display a FUgram.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index.
 * Original address: 04:1FD3.
 */
char read_fugram(long num, char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    char  result;
    char *stsnam;
#else
    char *stsstr;
    char  found;
#endif

#ifdef GCWINNT
    result = 0;
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
#else
    found = 0;
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
#endif
    ((struct fu_gram_key *)vdatmp)->num = num;
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    if (dfaAcqEQ(NULL, vdatmp, sent)) {
        current_user->current_fugram = frmrec->num;
        stsnam = fugram_status_names[frmrec->status - 'N'];
        if (!frmrec->topic[0]) {
            prfmsg(FUGRMHD, frmrec->from, l2as(frmrec->num), frmrec->to,
                   *stsnam ? spr("*%s*", stsnam) : "", format_long_date(&frmrec->date.da_year),
                   format_time(&frmrec->time.ti_min));
#else
    setbtv(fugrams_db);
    if (acqbtv(NULL, vdatmp, key_number)) {
        current_user->current_fugram = FUGREC->num;
        stsstr = fugram_status_names[FUGREC->status - 'N'];
        if (FUGREC->topic[0] == '\0') {
            prfmsg(FUGRMHD, FUGREC->from, l2as(FUGREC->num), FUGREC->to,
                   *stsstr ? spr("*%s*", stsstr) : "", format_long_date(&FUGREC->date),
                   format_time(&FUGREC->time));
#endif
        } else {
#ifdef GCWINNT
            sprintf(scratch_buffer, "(%s)", frmrec->topic);
            prfmsg(FUGRMH2, frmrec->from, l2as(frmrec->num), frmrec->to,
                   *stsnam ? spr("*%s*", stsnam) : "", format_long_date(&frmrec->date.da_year),
                   format_time(&frmrec->time.ti_min), scratch_buffer);
#else
            sprintf(scratch_buffer, "(%s)", FUGREC->topic);
            prfmsg(FUGRMH2, FUGREC->from, l2as(FUGREC->num), FUGREC->to,
                   *stsstr ? spr("*%s*", stsstr) : "", format_long_date(&FUGREC->date),
                   format_time(&FUGREC->time), scratch_buffer);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUGRMDT, frmrec->text[0] == '\r' || frmrec->text[0] == '\n' ? &frmrec->text[1]
                                                                           : frmrec->text);
        result = 1;
        if (sameas(usaptr->userid, frmrec->to) && frmrec->status == 'N') {
            frmrec->status = 'O';
            dfaUpdateV(frmrec, dfaLastLen());
#else
        prfmsg(FUGRMDT, FUGREC->text[0] == '\r' || FUGREC->text[0] == '\n' ? &FUGREC->text[1]
                                                                           : FUGREC->text);
        found = 1;
        if (sameas(usaptr->userid, FUGREC->to) && FUGREC->status == 'N') {
            FUGREC->status = 'O';
            upvbtv(fugrams_db->data, llnbtv());
#endif
        }
    }
#ifdef GCWINNT
    dfaRstBlk();
    return (result);
#else
    rstbtv();
    return (found);
#endif
}

#ifdef GCWINNT
/*
 * Reply to a FUgram, or copy it with comments.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view;
 * quote includes the original text; from identifies the sender/source; topic supplies the
 * subject; message_number selects the message/screen.
 * Original address: 0x00415BA4.
 */
char reply_fugram(long num, char *uid, char sent, char quote, char *from, char *topic,
#else
/*
 * Reply to a FUgram, or copy it with comments.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index; quote includes the original text; from identifies the sender/source; topic supplies the
 * subject; message_number selects the message/screen.
 * Original address: 04:23A3.
 */
char reply_fugram(long num, char *userid, char key_number, char quote, char *from, char *topic,
#endif
                  int message_number)
{
#ifdef GCWINNT
    char flags;
#endif
    char found;
#ifdef GCWINNT
    char result;
#else
    char flags;
    char ok;
#endif

    flags = 0;
#ifdef GCWINNT
    result = 0;
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
#else
    ok = 0;
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
#endif
    ((struct fu_gram_key *)vdatmp)->num = num;
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    found = dfaAcqEQ(NULL, vdatmp, sent);
    dfaRstBlk();
#else
    setbtv(fugrams_db);
    found = acqbtv(NULL, vdatmp, key_number);
    rstbtv();
#endif
    if (found) {
        if (haskey(system_config->see_invisible_key)) {
            flags |= PG_SEEINV;
        }
        if (usrptr->flags & INVISB) {
            flags |= PG_SNDINV;
        }
        if (haskey(system_config->force_message_key)) {
            flags |= PG_NFUB;
        }
        flags |= PG_REPLY;
        current_user->saved_message = message_number;
        restore_user_state(current_user, -1);
        if (quote) {
#ifdef GCWINNT
            stzcpy(vdatmp, stpans(frmrec->text), max_fugram_size);
            sprintf(vdatmp + strlen(vdatmp), stpans(getMsgBlk(QTTEXT)), frmrec->from,
                    format_long_date(&frmrec->date.da_year), format_time(&frmrec->time.ti_min));
#else
            stzcpy(vdatmp, stpans(FUGREC->text), max_fugram_size);
            sprintf(vdatmp + strlen(vdatmp), stpans(getmsg(QTTEXT)), FUGREC->from,
                    format_long_date(&FUGREC->date), format_time(&FUGREC->time));
#endif
        } else {
            *vdatmp = 0;
        }
#ifdef GCWINNT
        if (!*from) {
            from = frmrec->from;
#else
        if (*from == '\0') {
            from = FUGREC->from;
#endif
        } else {
#ifdef GCWINNT
            uid = frmrec->from;
#else
            userid = FUGREC->from;
#endif
        }
        if (*topic) {
#ifdef GCWINNT
            if (frmrec->topic[0]) {
                stzcpy(large_buffer, spr("%s, %s", topic, frmrec->topic), 71);
#else
            if (FUGREC->topic[0]) {
                stzcpy(large_buffer, spr("%s, %s", topic, FUGREC->topic), 71);
#endif
            } else {
                stzcpy(large_buffer, topic, 71);
            }
        } else {
#ifdef GCWINNT
            stzcpy(large_buffer, frmrec->topic, 71);
#else
            stzcpy(large_buffer, FUGREC->topic, 71);
#endif
        }
#ifdef GCWINNT
        if (edit_fugram(uid, from, vdatmp, large_buffer, flags)) {
            result = 1;
#else
        if (edit_fugram(userid, from, vdatmp, large_buffer, flags)) {
            ok = 1;
#endif
        } else {
            save_user_state(current_user, usrptr, message_number);
        }
    } else {
        prfmsg(FUGERRM, l2as(num));
        prfmsg(message_number);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Copy a FUgram to e-mail with comments.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view;
 * quote includes the original text; from identifies the sender/source; topic supplies the
 * subject; message_number selects the message/screen.
 * Original address: 0x00415E4D.
 */
char reply_fugram_by_email(long num, char *uid, char sent, char quote, char *from, char *topic,
                           int message_number)
#else
/*
 * Copy a FUgram to e-mail with comments.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index; quote includes the original text; from identifies the sender/source; topic supplies the
 * subject; message_number selects the message/screen.
 * Original address: 04:273D.
 */
char reply_fugram_by_email(long num, char *userid, char key_number, char quote, char *from,
                           char *topic, int message_number)
#endif
{
#ifdef GCWINNT
    char flags;
#endif
    char found;
#ifdef GCWINNT
    char result;
#else
    char flags;
    char ok;
#endif

    flags = 0;
#ifdef GCWINNT
    result = 0;
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
#else
    ok = 0;
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
#endif
    ((struct fu_gram_key *)vdatmp)->num = num;
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    found = dfaAcqEQ(NULL, vdatmp, sent);
    dfaRstBlk();
#else
    setbtv(fugrams_db);
    found = acqbtv(NULL, vdatmp, key_number);
    rstbtv();
#endif
    if (found) {
        if (haskey(system_config->see_invisible_key)) {
            flags |= PG_SEEINV;
        }
        if (usrptr->flags & INVISB) {
            flags |= PG_SNDINV;
        }
        flags |= PG_EDITED;
        flags |= PG_REPLY;
        current_user->saved_message = message_number;
        restore_user_state(current_user, -1);
        if (quote) {
#ifdef GCWINNT
            stzcpy(vdatmp, stpans(frmrec->text), max_fugram_size);
            sprintf(vdatmp + strlen(vdatmp), stpans(getMsgBlk(QTTEXT)), frmrec->from,
                    format_long_date(&frmrec->date.da_year), format_time(&frmrec->time.ti_min));
#else
            stzcpy(vdatmp, stpans(FUGREC->text), max_fugram_size);
            sprintf(vdatmp + strlen(vdatmp), stpans(getmsg(QTTEXT)), FUGREC->from,
                    format_long_date(&FUGREC->date), format_time(&FUGREC->time));
#endif
        } else {
            *vdatmp = 0;
        }
#ifdef GCWINNT
        if (!*from) {
            from = frmrec->from;
#else
        if (*from == '\0') {
            from = FUGREC->from;
#endif
        } else {
#ifdef GCWINNT
            uid = frmrec->from;
#else
            userid = FUGREC->from;
#endif
        }
        if (*topic) {
#ifdef GCWINNT
            if (frmrec->topic[0]) {
                stzcpy(large_buffer, spr("%s, %s", topic, frmrec->topic), 71);
#else
            if (FUGREC->topic[0]) {
                stzcpy(large_buffer, spr("%s, %s", topic, FUGREC->topic), 71);
#endif
            } else {
                stzcpy(large_buffer, topic, 71);
            }
        } else {
#ifdef GCWINNT
            stzcpy(large_buffer, frmrec->topic, 71);
#else
            stzcpy(large_buffer, FUGREC->topic, 71);
#endif
        }
#ifdef GCWINNT
        if (edit_email(uid, from, vdatmp, large_buffer, flags)) {
            result = 1;
#else
        if (edit_email(userid, from, vdatmp, large_buffer, flags)) {
            ok = 1;
#endif
        } else {
            save_user_state(current_user, usrptr, message_number);
        }
    } else {
        prfmsg(FUGERRM, l2as(num));
        prfmsg(message_number);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Copy or forward a FUgram.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view;
 * to identifies the recipient/destination; fwd selects forwarding.
 * Original address: 0x004160DE.
 */
char copy_fugram(int num, char *uid, char sent, char *to, char fwd)
#else
/*
 * Copy or forward a FUgram.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index; to identifies the recipient/destination; fwd selects forwarding.
 * Original address: 04:2AB9.
 */
char copy_fugram(long num, char *userid, char key_number, char *to, char fwd)
#endif
{
#ifdef GCWINNT
    char flags;
#endif
    char found;
#ifdef GCWINNT
    char result;
#else
    char flags;
    char ok;
#endif

    flags = 0;
#ifdef GCWINNT
    result = 0;
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
#else
    ok = 0;
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
#endif
    ((struct fu_gram_key *)vdatmp)->num = num;
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    found = dfaAcqEQ(NULL, vdatmp, sent);
    dfaRstBlk();
#else
    setbtv(fugrams_db);
    found = acqbtv(NULL, vdatmp, key_number);
    rstbtv();
#endif
    if (found) {
        if (haskey(system_config->see_invisible_key)) {
            flags |= PG_SEEINV;
        }
        if (usrptr->flags & INVISB) {
            flags |= PG_SNDINV;
        }
        if (haskey(system_config->force_message_key)) {
            flags |= PG_NFUB;
        }
#ifdef GCWINNT
        stzcpy(vdatmp, frmrec->text, max_fugram_size);
        if (frmrec->topic[0]) {
#else
        stzcpy(vdatmp, FUGREC->text, max_fugram_size);
        if (FUGREC->topic[0]) {
#endif
            if (fwd) {
#ifdef GCWINNT
                stzcpy(large_buffer, spr("Fwd by %s, %s", uid, frmrec->topic), 71);
#else
                stzcpy(large_buffer, spr("Fwd by %s, %s", userid, FUGREC->topic), 71);
#endif
            } else {
#ifdef GCWINNT
                stzcpy(large_buffer, spr("Cpy by %s, %s", uid, frmrec->topic), 71);
#else
                stzcpy(large_buffer, spr("Cpy by %s, %s", userid, FUGREC->topic), 71);
#endif
            }
        } else if (fwd) {
#ifdef GCWINNT
            stzcpy(large_buffer, spr("Fwd by %s", uid), 71);
#else
            stzcpy(large_buffer, spr("Fwd by %s", userid), 71);
#endif
        } else {
#ifdef GCWINNT
            stzcpy(large_buffer, spr("Cpy by %s", uid), 71);
#else
            stzcpy(large_buffer, spr("Cpy by %s", userid), 71);
#endif
        }
#ifdef GCWINNT
        result = send_fugram(spr("%s", frmrec->from), to, vdatmp, large_buffer, flags);
#else
        ok = send_fugram(spr("%s", FUGREC->from), to, vdatmp, large_buffer, flags);
#endif
    } else {
        prfmsg(FUGERRM, l2as(num));
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Copy or forward a FUgram as e-mail.
 * Num selects the record number; uid identifies the user; sent selects the sent/received view;
 * to identifies the recipient/destination; fwd selects forwarding.
 * Original address: 0x004162DF.
 */
char copy_fugram_to_email(int num, char *uid, char sent, char *to, char fwd)
#else
/*
 * Copy or forward a FUgram as e-mail.
 * Num selects the record number; userid identifies the user; key_number selects the database
 * index; to identifies the recipient/destination; fwd selects forwarding.
 * Original address: 04:2D33.
 */
char copy_fugram_to_email(long num, char *userid, char key_number, char *to, char fwd)
#endif
{
#ifdef GCWINNT
    char flags;
    char found;
    char result;
#endif
    int  skip;
#ifndef GCWINNT
    char found;
    char flags;
    char ok;
    int  room;
#endif

    flags = 0;
#ifdef GCWINNT
    result = 0;
    memset(vdatmp, 0, 36);
    stzcpy(vdatmp, uid, 30);
#else
    ok = 0;
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
    stzcpy(vdatmp, userid, 30);
#endif
    ((struct fu_gram_key *)vdatmp)->num = num;
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    found = dfaAcqEQ(NULL, vdatmp, sent);
    dfaRstBlk();
#else
    setbtv(fugrams_db);
    found = acqbtv(NULL, vdatmp, key_number);
    rstbtv();
#endif
    if (found) {
        if (haskey(system_config->see_invisible_key)) {
            flags |= PG_SEEINV;
        }
        if (usrptr->flags & INVISB) {
            flags |= PG_SNDINV;
        }
#ifdef GCWINNT
        skip = strlen(frmrec->text);
        if (skip > max_email_size) {
            skip -= max_email_size;
#else
        skip = strlen(FUGREC->text);
        if ((room = max_email_size) < skip) {
            skip -= room;
#endif
        } else {
            skip = 0;
        }
#ifdef GCWINNT
        if (frmrec->topic[0]) {
#else
        if (FUGREC->topic[0]) {
#endif
            if (fwd) {
#ifdef GCWINNT
                stzcpy(large_buffer, spr("FUgram Fwd by %s, %s", uid, frmrec->topic), 71);
#else
                stzcpy(large_buffer, spr("FUgram Fwd by %s, %s", userid, FUGREC->topic), 71);
#endif
            } else {
#ifdef GCWINNT
                stzcpy(large_buffer, spr("FUgram Cpy by %s, %s", uid, frmrec->topic), 71);
#else
                stzcpy(large_buffer, spr("FUgram Cpy by %s, %s", userid, FUGREC->topic), 71);
#endif
            }
        } else if (fwd) {
#ifdef GCWINNT
            stzcpy(large_buffer, spr("FUgram Fwd by %s", uid), 71);
#else
            stzcpy(large_buffer, spr("FUgram Fwd by %s", userid), 71);
#endif
        } else {
#ifdef GCWINNT
            stzcpy(large_buffer, spr("FUgram Cpy by %s", uid), 71);
#else
            stzcpy(large_buffer, spr("FUgram Cpy by %s", userid), 71);
#endif
        }
#ifdef GCWINNT
        result = send_email(frmrec->from, to, &frmrec->text[skip], flags);
#else
        ok = send_email(FUGREC->from, to, &FUGREC->text[skip], large_buffer, flags);
#endif
    } else {
        prfmsg(FUGERRM, l2as(num));
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * FUgrams to you: which one to start with.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x004164C2.
 */
int received_fugram_menu(char *uid, char sent)
#else
/*
 * FUgrams to you: which one to start with.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:2F8A.
 */
int received_fugram_menu(char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    int result;
#else
    int rc;
#endif

#ifdef GCWINNT
    result = 1;
#else
    rc = 1;
#endif
    switch (cncchr()) {
#ifdef GCWINNT
    case 65:
        list_fugrams(uid, sent, 1);
        prfmsg(usrptr->substt = FURDBGN);
#else
    case 'A':
        list_fugrams(userid, key_number, 1);
#endif
        break;
#ifdef GCWINNT
    case 68:
        list_fugrams(uid, sent, 0);
        prfmsg(usrptr->substt = FURDBGN);
#else
    case 'D':
        list_fugrams(userid, key_number, 0);
#endif
        break;
#ifdef GCWINNT
    case 70:
        if (first_fugram(uid, sent)) {
            if (read_fugram(frmrec->num, uid, sent)) {
#else
    case 'F':
        if (first_fugram(userid, key_number)) {
            if (read_fugram(FUGREC->num, userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
                break;
#else
                return (rc);
            } else {
                prfmsg(FUNOER1, margv[0]);
#endif
            }
#ifdef GCWINNT
            prfmsg(FUNOER1, margv[0]);
            prfmsg(usrptr->substt = FURDBGN);
            break;
#else
        } else {
            prfmsg(FUNOER2);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER2);
        prfmsg(usrptr->substt = FURDBGN);
#endif
        break;
#ifdef GCWINNT
    case 76:
        if (last_fugram(uid, sent)) {
            if (read_fugram(frmrec->num, uid, sent)) {
#else
    case 'L':
        if (last_fugram(userid, key_number)) {
            if (read_fugram(FUGREC->num, userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
                break;
#else
                return (rc);
            } else {
                prfmsg(FUNOER1, margv[0]);
#endif
            }
#ifdef GCWINNT
            prfmsg(FUNOER1, margv[0]);
            prfmsg(usrptr->substt = FURDBGN);
            break;
#else
        } else {
            prfmsg(FUNOER2);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER2);
        prfmsg(usrptr->substt = FURDBGN);
#endif
        break;
#ifdef GCWINNT
    case 78:
        if (first_new_fugram(uid)) {
            if (read_fugram(frmrec->num, uid, sent)) {
#else
    case 'N':
        if (first_new_fugram(userid)) {
            if (read_fugram(FUGREC->num, userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
                break;
#else
                return (rc);
            } else {
                prfmsg(FUNOER1, l2as(FUGREC->num));
#endif
            }
#ifdef GCWINNT
            prfmsg(FUNOER1, l2as(frmrec->num));
            prfmsg(usrptr->substt = FURDBGN);
            break;
#else
        } else {
            prfmsg(FUNOER3);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER3);
        prfmsg(usrptr->substt = FURDBGN);
#endif
        break;
#ifdef GCWINNT
    case 88:
#else
    case 'X':
#endif
        endcnc();
        restore_user_state(current_user, -1);
#ifdef GCWINNT
        result = 0;
        break;
    case 0:
#else
        rc = 0;
        goto done; /* (sic) BCC 3.1 shares this exit; a direct return changes the bytes. */
    case '\0':
#endif
        prfmsg(usrptr->substt = FURDBGN);
#ifdef GCWINNT
        break;
#else
        return (rc);
#endif
    default:
        cncall();
        if (alldgs(margv[0])) {
#ifdef GCWINNT
            if (read_fugram(atol(margv[0]), uid, sent)) {
#else
            if (read_fugram(atol(margv[0]), userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURDMOR);
#ifndef GCWINNT
                return (rc);
#endif
            } else {
                prfmsg(FUNOER1, margv[0]);
#ifdef GCWINNT
                prfmsg(usrptr->substt = FURDBGN);
#endif
            }
        } else {
            prfmsg(INVOPT, margv[0]);
#ifdef GCWINNT
            prfmsg(usrptr->substt = FURDBGN);
#endif
        }
        break;
    }
#ifdef GCWINNT
    return (result);
#else
    prfmsg(usrptr->substt = FURDBGN);
done:
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * FUgrams to you: what to do with this one.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x0041684C.
 */
int received_fugram_actions(char *uid, char sent)
#else
/*
 * FUgrams to you: what to do with this one.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:31C4.
 */
int received_fugram_actions(char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    int  result;
    char quote;
#else
    int  rc;
    char done;
#endif

#ifdef GCWINNT
    result = 1;
    quote = 0;
#else
    rc = 1;
    done = 0;
#endif
    switch (cncchr()) {
#ifdef GCWINNT
    case 65:
        list_fugrams(uid, sent, 1);
#else
    case 'A':
        list_fugrams(userid, key_number, 1);
#endif
        prfmsg(usrptr->substt = FURDMOR);
        break;
#ifdef GCWINNT
    case 67:
#else
    case 'C':
#endif
        prfmsg(usrptr->substt = FURDCP1);
        break;
#ifdef GCWINNT
    case 68:
        list_fugrams(uid, sent, 0);
#else
    case 'D':
        list_fugrams(userid, key_number, 0);
#endif
        prfmsg(usrptr->substt = FURDMOR);
        break;
#ifdef GCWINNT
    case 69:
        delete_fugram(current_user->current_fugram, uid);
        if (next_fugram(current_user->current_fugram, uid, sent)) {
            read_fugram(frmrec->num, uid, sent);
#else
    case 'E':
        delete_fugram(current_user->current_fugram, userid);
        if (next_fugram(current_user->current_fugram, userid, key_number)) {
            read_fugram(FUGREC->num, userid, key_number);
#endif
            prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
            break;
        }
        if (!first_fugram(uid, sent)) {
#else
        } else if (!first_fugram(userid, key_number)) {
#endif
            prfmsg(FUNOMOR);
#ifdef GCWINNT
            quote = 1;
            break;
#else
            done = 1;
        } else {
            prfmsg(FUNOSUB);
            if (system_config->flags & CF_EXTFUNS) {
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURDMOR);
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOSUB);
        if (system_config->flags & CF_EXTFUNS) {
            quote = 1;
            break;
        }
        prfmsg(usrptr->substt = FURDMOR);
#endif
        break;
#ifdef GCWINNT
    case 70:
#else
    case 'F':
#endif
        prfmsg(usrptr->substt = FURDFW1);
        break;
#ifdef GCWINNT
    case 0:
#else
    case '\0':
#endif
        if (usrptr->flags & INJOIP) {
            prfmsg(usrptr->substt = FURDMOR);
            break;
        }
#ifdef GCWINNT
    case 78:
        if (next_fugram(current_user->current_fugram, uid, sent)) {
            read_fugram(frmrec->num, uid, sent);
#else
    case 'N':
        if (next_fugram(current_user->current_fugram, userid, key_number)) {
            read_fugram(FUGREC->num, userid, key_number);
#endif
            prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
            break;
        }
        if (!first_fugram(uid, sent)) {
#else
        } else if (!first_fugram(userid, key_number)) {
#endif
            prfmsg(FUNOMOR);
#ifdef GCWINNT
            quote = 1;
            break;
#else
            done = 1;
        } else {
            prfmsg(FUNOSUB);
            if (system_config->flags & CF_EXTFUNS) {
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURDMOR);
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOSUB);
        if (system_config->flags & CF_EXTFUNS) {
            quote = 1;
            break;
        }
        prfmsg(usrptr->substt = FURDMOR);
#endif
        break;
#ifdef GCWINNT
    case 79:
#else
    case 'O':
#endif
        prfmsg(usrptr->substt = FURDCP3);
        break;
#ifdef GCWINNT
    case 80:
        if (previous_fugram(current_user->current_fugram, uid, sent)) {
            read_fugram(frmrec->num, uid, sent);
#else
    case 'P':
        if (previous_fugram(current_user->current_fugram, userid, key_number)) {
            read_fugram(FUGREC->num, userid, key_number);
#endif
            prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
            break;
        }
        if (!first_fugram(uid, sent)) {
#else
        } else if (!first_fugram(userid, key_number)) {
#endif
            prfmsg(FUNOMOR);
#ifdef GCWINNT
            quote = 1;
            break;
#else
            done = 1;
        } else {
            prfmsg(FUNOPRV);
            if (system_config->flags & CF_EXTFUNP) {
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURDMOR);
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOPRV);
        if (system_config->flags & CF_EXTFUNP) {
            quote = 1;
            break;
        }
        prfmsg(usrptr->substt = FURDMOR);
#endif
        break;
#ifdef GCWINNT
    case 82:
#else
    case 'R':
#endif
        prfmsg(usrptr->substt = FURDQT);
        break;
#ifdef GCWINNT
    case 84:
        toggle_permanent_fugram(current_user->current_fugram, uid);
#else
    case 'T':
        toggle_permanent_fugram(current_user->current_fugram, userid);
#endif
        prfmsg(usrptr->substt = FURDMOR);
        break;
#ifdef GCWINNT
    case 85:
        if (!read_fugram(current_user->current_fugram, uid, sent)) {
#else
    case 'U':
        if (!read_fugram(current_user->current_fugram, userid, key_number)) {
#endif
            prfmsg(FUNOCRT);
#ifdef GCWINNT
            if (!first_fugram(uid, sent)) {
#else
            if (!first_fugram(userid, key_number)) {
#endif
                prfmsg(FUNOMOR);
#ifdef GCWINNT
                quote = 1;
                break;
#else
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURDMOR);
#endif
            }
#ifndef GCWINNT
        } else {
#endif
            prfmsg(usrptr->substt = FURDMOR);
#ifdef GCWINNT
            break;
#endif
        }
#ifdef GCWINNT
        prfmsg(usrptr->substt = FURDMOR);
#endif
        break;
#ifdef GCWINNT
    case 87:
#else
    case 'W':
#endif
        prfmsg(usrptr->substt = FURDFW2);
        break;
#ifdef GCWINNT
    case 88:
        quote = 1;
#else
    case 'X':
        done = 1;
#endif
        break;
#ifdef GCWINNT
    case 63:
#else
    case '?':
#endif
        prfmsg(FURDMOP);
        prfmsg(usrptr->substt = FURDMOR);
        break;
    default:
        cncall();
        if (alldgs(margv[0])) {
#ifdef GCWINNT
            if (!read_fugram(atol(margv[0]), uid, sent)) {
#else
            if (!read_fugram(atol(margv[0]), userid, key_number)) {
#endif
                prfmsg(FUNOER1, margv[0]);
            }
            prfmsg(usrptr->substt = FURDMOR);
#ifndef GCWINNT
            break;
#endif
        } else {
            prfmsg(INVOPT, margv[0]);
#ifdef GCWINNT
            prfmsg(usrptr->substt = FURDMOR);
#endif
        }
#ifndef GCWINNT
        prfmsg(usrptr->substt = FURDMOR);
#endif
        break;
    }
#ifdef GCWINNT
    if (quote) {
#else
    if (done) {
#endif
        endcnc();
        restore_user_state(current_user, -1);
#ifdef GCWINNT
        result = 0;
#else
        rc = 0;
#endif
    }
#ifdef GCWINNT
    return (result);
#else
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * FUgrams from you: which one to start with.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x00416DC4.
 */
int sent_fugram_menu(char *uid, char sent)
#else
/*
 * FUgrams from you: which one to start with.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:35A9.
 */
int sent_fugram_menu(char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    int result;
#else
    int rc;
#endif

#ifdef GCWINNT
    result = 1;
#else
    rc = 1;
#endif
    switch (cncchr()) {
#ifdef GCWINNT
    case 65:
        list_fugrams(uid, sent, 1);
        prfmsg(usrptr->substt = FURFBGN);
#else
    case 'A':
        list_fugrams(userid, key_number, 1);
#endif
        break;
#ifdef GCWINNT
    case 68:
        list_fugrams(uid, sent, 0);
        prfmsg(usrptr->substt = FURFBGN);
#else
    case 'D':
        list_fugrams(userid, key_number, 0);
#endif
        break;
#ifdef GCWINNT
    case 70:
        if (first_fugram(uid, sent)) {
            if (read_fugram(frmrec->num, uid, sent)) {
#else
    case 'F':
        if (first_fugram(userid, key_number)) {
            if (read_fugram(FUGREC->num, userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURFMOR);
#ifdef GCWINNT
                break;
#else
                return (rc);
            } else {
                prfmsg(FUNOER1, margv[0]);
#endif
            }
#ifdef GCWINNT
            prfmsg(FUNOER1, margv[0]);
            prfmsg(usrptr->substt = FURFBGN);
            break;
#else
        } else {
            prfmsg(FUNOER4);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER4);
        prfmsg(usrptr->substt = FURFBGN);
#endif
        break;
#ifdef GCWINNT
    case 76:
        if (last_fugram(uid, sent)) {
            if (read_fugram(frmrec->num, uid, sent)) {
#else
    case 'L':
        if (last_fugram(userid, key_number)) {
            if (read_fugram(FUGREC->num, userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURFMOR);
#ifdef GCWINNT
                break;
#else
                return (rc);
            } else {
                prfmsg(FUNOER1, margv[0]);
#endif
            }
#ifdef GCWINNT
            prfmsg(FUNOER1, margv[0]);
            prfmsg(usrptr->substt = FURFBGN);
            break;
#else
        } else {
            prfmsg(FUNOER4);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER4);
        prfmsg(usrptr->substt = FURFBGN);
#endif
        break;
#ifdef GCWINNT
    case 88:
#else
    case 'X':
#endif
        endcnc();
        restore_user_state(current_user, -1);
#ifdef GCWINNT
        result = 0;
        break;
    case 0:
#else
        rc = 0;
        goto done; /* (sic) BCC 3.1 shares this exit; a direct return changes the bytes. */
    case '\0':
#endif
        prfmsg(usrptr->substt = FURFBGN);
#ifdef GCWINNT
        break;
#else
        return (rc);
#endif
    default:
        cncall();
        if (alldgs(margv[0])) {
#ifdef GCWINNT
            if (read_fugram(atol(margv[0]), uid, sent)) {
#else
            if (read_fugram(atol(margv[0]), userid, key_number)) {
#endif
                prfmsg(usrptr->substt = FURFMOR);
#ifndef GCWINNT
                return (rc);
#endif
            } else {
                prfmsg(FUNOER1, margv[0]);
#ifdef GCWINNT
                prfmsg(usrptr->substt = FURFBGN);
#endif
            }
        } else {
            prfmsg(INVOPT, margv[0]);
#ifdef GCWINNT
            prfmsg(usrptr->substt = FURFBGN);
#endif
        }
        break;
    }
#ifdef GCWINNT
    return (result);
#else
    prfmsg(usrptr->substt = FURFBGN);
done:
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * FUgrams from you: what to do with this one.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x00417098.
 */
int sent_fugram_actions(char *uid, char sent)
#else
/*
 * FUgrams from you: what to do with this one.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:377A.
 */
int sent_fugram_actions(char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    int  result;
    char quote;
#else
    int  rc;
    char done;
#endif

#ifdef GCWINNT
    result = 1;
    quote = 0;
#else
    rc = 1;
    done = 0;
#endif
    switch (cncchr()) {
#ifdef GCWINNT
    case 65:
        list_fugrams(uid, sent, 1);
#else
    case 'A':
        list_fugrams(userid, key_number, 1);
#endif
        prfmsg(usrptr->substt = FURFMOR);
        break;
#ifdef GCWINNT
    case 67:
#else
    case 'C':
#endif
        prfmsg(usrptr->substt = FURFCP1);
        break;
#ifdef GCWINNT
    case 68:
        list_fugrams(uid, sent, 0);
#else
    case 'D':
        list_fugrams(userid, key_number, 0);
#endif
        prfmsg(usrptr->substt = FURFMOR);
        break;
#ifdef GCWINNT
    case 69:
        delete_fugram(current_user->current_fugram, uid);
        if (next_fugram(current_user->current_fugram, uid, sent)) {
            read_fugram(frmrec->num, uid, sent);
#else
    case 'E':
        delete_fugram(current_user->current_fugram, userid);
        if (next_fugram(current_user->current_fugram, userid, key_number)) {
            read_fugram(FUGREC->num, userid, key_number);
#endif
            prfmsg(usrptr->substt = FURFMOR);
#ifdef GCWINNT
            break;
        }
        if (!first_fugram(uid, sent)) {
#else
        } else if (!first_fugram(userid, key_number)) {
#endif
            prfmsg(FUNOMOR);
#ifdef GCWINNT
            quote = 1;
            break;
#else
            done = 1;
        } else {
            prfmsg(FUNOSUB);
            if (system_config->flags & CF_EXTFUNS) {
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURFMOR);
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOSUB);
        if (system_config->flags & CF_EXTFUNS) {
            quote = 1;
            break;
        }
        prfmsg(usrptr->substt = FURFMOR);
#endif
        break;
#ifdef GCWINNT
    case 0:
#else
    case '\0':
#endif
        if (usrptr->flags & INJOIP) {
            prfmsg(usrptr->substt = FURFMOR);
            break;
        }
#ifdef GCWINNT
    case 78:
        if (next_fugram(current_user->current_fugram, uid, sent)) {
            read_fugram(frmrec->num, uid, sent);
#else
    case 'N':
        if (next_fugram(current_user->current_fugram, userid, key_number)) {
            read_fugram(FUGREC->num, userid, key_number);
#endif
            prfmsg(usrptr->substt = FURFMOR);
#ifdef GCWINNT
            break;
        }
        if (!first_fugram(uid, sent)) {
#else
        } else if (!first_fugram(userid, key_number)) {
#endif
            prfmsg(FUNOMOR);
#ifdef GCWINNT
            quote = 1;
            break;
#else
            done = 1;
        } else {
            prfmsg(FUNOSUB);
            if (system_config->flags & CF_EXTFUNS) {
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURFMOR);
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOSUB);
        if (system_config->flags & CF_EXTFUNS) {
            quote = 1;
            break;
        }
        prfmsg(usrptr->substt = FURFMOR);
#endif
        break;
#ifdef GCWINNT
    case 79:
#else
    case 'O':
#endif
        prfmsg(usrptr->substt = FURFCP3);
        break;
#ifdef GCWINNT
    case 80:
        if (previous_fugram(current_user->current_fugram, uid, sent)) {
            read_fugram(frmrec->num, uid, sent);
#else
    case 'P':
        if (previous_fugram(current_user->current_fugram, userid, key_number)) {
            read_fugram(FUGREC->num, userid, key_number);
#endif
            prfmsg(usrptr->substt = FURFMOR);
#ifdef GCWINNT
            break;
        }
        if (!first_fugram(uid, sent)) {
#else
        } else if (!first_fugram(userid, key_number)) {
#endif
            prfmsg(FUNOMOR);
#ifdef GCWINNT
            quote = 1;
            break;
#else
            done = 1;
        } else {
            prfmsg(FUNOPRV);
            prfmsg(usrptr->substt = FURFMOR);
            if (system_config->flags & CF_EXTFUNP) {
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURDMOR);
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOPRV);
        prfmsg(usrptr->substt = FURFMOR);
        if (system_config->flags & CF_EXTFUNP) {
            quote = 1;
            break;
        }
        prfmsg(usrptr->substt = FURDMOR);
#endif
        break;
#ifdef GCWINNT
    case 84:
        toggle_permanent_fugram(current_user->current_fugram, uid);
#else
    case 'T':
        toggle_permanent_fugram(current_user->current_fugram, userid);
#endif
        prfmsg(usrptr->substt = FURFMOR);
        break;
#ifdef GCWINNT
    case 85:
        if (!read_fugram(current_user->current_fugram, uid, sent)) {
#else
    case 'U':
        if (!read_fugram(current_user->current_fugram, userid, key_number)) {
#endif
            prfmsg(FUNOCRF);
#ifdef GCWINNT
            if (!first_fugram(uid, sent)) {
#else
            if (!first_fugram(userid, key_number)) {
#endif
                prfmsg(FUNOMOR);
#ifdef GCWINNT
                quote = 1;
                break;
#else
                done = 1;
            } else {
                prfmsg(usrptr->substt = FURFMOR);
#endif
            }
#ifndef GCWINNT
        } else {
#endif
            prfmsg(usrptr->substt = FURFMOR);
#ifdef GCWINNT
            break;
#endif
        }
#ifdef GCWINNT
        prfmsg(usrptr->substt = FURFMOR);
#endif
        break;
#ifdef GCWINNT
    case 88:
        quote = 1;
#else
    case 'X':
        done = 1;
#endif
        break;
#ifdef GCWINNT
    case 63:
#else
    case '?':
#endif
        prfmsg(FURFMOP);
        prfmsg(usrptr->substt = FURFMOR);
        break;
    default:
        cncall();
        if (alldgs(margv[0])) {
#ifdef GCWINNT
            if (!read_fugram(atol(margv[0]), uid, sent)) {
#else
            if (!read_fugram(atol(margv[0]), userid, key_number)) {
#endif
                prfmsg(FUNOER1, margv[0]);
            }
            prfmsg(usrptr->substt = FURFMOR);
#ifndef GCWINNT
            break;
#endif
        } else {
            prfmsg(INVOPT, margv[0]);
#ifdef GCWINNT
            prfmsg(usrptr->substt = FURFMOR);
#endif
        }
#ifndef GCWINNT
        prfmsg(usrptr->substt = FURFMOR);
#endif
        break;
    }
#ifdef GCWINNT
    if (quote) {
#else
    if (done) {
#endif
        endcnc();
        restore_user_state(current_user, -1);
#ifdef GCWINNT
        result = 0;
#else
        rc = 0;
#endif
    }
#ifdef GCWINNT
    return (result);
#else
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * Reply to a FUgram: quote it?.
 * Uid identifies the user; sent selects the sent/received view.
 * Original address: 0x004175B0.
 */
int quote_fugram_prompt(char *uid, char sent)
#else
/*
 * Reply to a FUgram: quote it?.
 * Userid identifies the user; key_number selects the database index.
 * Original address: 04:3B45.
 */
int quote_fugram_prompt(char *userid, char key_number)
#endif
{
#ifdef GCWINNT
    int  result;
#else
    int  rc;
    char chr;
#endif
    char quote;
#ifdef GCWINNT
    char ch;
#endif

#ifdef GCWINNT
    result = 1;
#else
    rc = 1;
#endif
    quote = 0;
#ifdef GCWINNT
    ch = cncchr();
#else
    chr = cncchr();
#endif
    endcnc();
#ifdef GCWINNT
    switch (ch) {
#else
    switch (chr) {
#endif
    case 'Y':
        quote = 1;
    case 'N':
#ifdef GCWINNT
        if (reply_fugram(current_user->current_fugram, uid, sent, quote, "", "", FURDMOR)) {
            result = -1;
            break;
#else
        if (reply_fugram(current_user->current_fugram, userid, key_number, quote, "", "",
                         FURDMOR)) {
            rc = -1;
        } else {
            usrptr->substt = FURDMOR;
#endif
        }
#ifdef GCWINNT
        usrptr->substt = FURDMOR;
#endif
        break;
    case 'X':
        prfmsg(usrptr->substt = FURDMOR);
        break;
#ifdef GCWINNT
    case 0:
#else
    case '\0':
#endif
        prfmsg(usrptr->substt = FURDQT);
        break;
    default:
        prfmsg(INVOPT, margv[0]);
        prfmsg(usrptr->substt = FURDQT);
        break;
    }
#ifdef GCWINNT
    return (result);
#else
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * Copy and forward prompts.
 * Uid identifies the user; sent selects the sent/received view; stt selects the continuation
 * state.
 * Original address: 0x0041768A.
 */
int forward_fugram_prompt(char *uid, char sent, int stt)
#else
/*
 * Copy and forward prompts.
 * Userid identifies the user; key_number selects the database index; stt selects the
 * continuation state.
 * Original address: 04:3C30.
 */
int forward_fugram_prompt(char *userid, char key_number, int stt)
#endif
{
#ifndef GCWINNT
    int  nxtstt;
#endif
    char ok;
#ifdef GCWINNT
    int  result;
    int  state;
#else
    int  rc;
#endif

    ok = 0;
#ifdef GCWINNT
    result = 1;
#else
    rc = 1;
#endif
    stzcpy(scratch_buffer, cncall(), 256);
#ifdef GCWINNT
    if (!*scratch_buffer) {
#else
    if (*scratch_buffer == '\0') {
#endif
        endcnc();
        prfmsg(usrptr->substt = stt);
    } else if (sameas(scratch_buffer, "X")) {
        endcnc();
        prfmsg(usrptr->substt = FURDMOR);
    } else {
        switch (stt) {
        case FURDCP1:
        case FURFCP1:
#ifdef GCWINNT
            state = stt == FURDCP1 ? FURDMOR : FURFMOR;
#else
            nxtstt = stt == FURDCP1 ? FURDMOR : FURFMOR;
#endif
            stzcpy(scratch_buffer, find_account(scratch_buffer), 30);
            if (!sameas(scratch_buffer, "+") && !sameas(scratch_buffer, "!")) {
#ifdef GCWINNT
                if (can_start_editor(usrnum) && shared_editor_buffer(current_user->userid)) {
#else
                if (can_start_editor(usrnum) && shared_editor_buffer(current_user) != NULL) {
#endif
                    ok = 1;
                    stzcpy(current_user->work, scratch_buffer, 30);
                    prfmsg(usrptr->substt = stt + 1);
                } else {
#ifdef GCWINNT
                    copy_fugram(current_user->current_fugram, uid, sent, scratch_buffer, 0);
#else
                    copy_fugram(current_user->current_fugram, userid, key_number, scratch_buffer,
                                0);
#endif
                    if (!(usrptr->flags & INJOIP)) {
#ifdef GCWINNT
                        prfmsg(usrptr->substt = state);
#else
                        prfmsg(usrptr->substt = nxtstt);
#endif
                    } else {
#ifdef GCWINNT
                        usrptr->substt = state;
#else
                        usrptr->substt = nxtstt;
#endif
                    }
                }
            }
#ifdef GCWINNT
            if (ok) {
                break;
#else
            if (!ok) {
                prfmsg(usrptr->substt = stt);
#endif
            }
#ifdef GCWINNT
            prfmsg(usrptr->substt = stt);
#endif
            break;
        case FURDCP2:
        case FURFCP2:
#ifdef GCWINNT
            state = stt == FURDCP2 ? FURDMOR : FURFMOR;
#else
            nxtstt = stt == FURDCP2 ? FURDMOR : FURFMOR;
#endif
            if (strlen(scratch_buffer) > 1) {
                *scratch_buffer = 0;
                cncall();
            }
            switch (toupper(*scratch_buffer)) {
#ifdef GCWINNT
            case 78:
                copy_fugram(current_user->current_fugram, uid, sent, current_user->work, 0);
#else
            case 'N':
                copy_fugram(current_user->current_fugram, userid, key_number, current_user->work,
                            0);
#endif
                if (!(usrptr->flags & INJOIP)) {
#ifdef GCWINNT
                    prfmsg(usrptr->substt = state);
#else
                    prfmsg(usrptr->substt = nxtstt);
#endif
                } else {
#ifdef GCWINNT
                    usrptr->substt = state;
#else
                    usrptr->substt = nxtstt;
#endif
                }
                break;
#ifdef GCWINNT
            case 89:
                if (reply_fugram(current_user->current_fugram, uid, sent, 1, current_user->work,
                                 spr("Cpy by %s", uid), state)) {
                    result = -1;
#else
            case 'Y':
                if (reply_fugram(current_user->current_fugram, userid, key_number, 1,
                                 current_user->work, spr("Cpy by %s", userid), nxtstt)) {
                    rc = -1;
#endif
                } else {
                    usrptr->substt = FURDMOR;
                }
                break;
            default:
                prfmsg(INVOPT, margv[0]);
                prfmsg(usrptr->substt = stt);
                break;
            }
            break;
        case FURDCP3:
        case FURFCP3:
#ifdef GCWINNT
            state = stt == FURDCP3 ? FURDMOR : FURFMOR;
#else
            nxtstt = stt == FURDCP3 ? FURDMOR : FURFMOR;
#endif
            if (system_config->flags & CF_MHSMAIL && is_network_address(scratch_buffer)) {
                ok = 1;
#ifndef GCWINNT
                if (address_fix_status && !(*address_fixer)(userid, scratch_buffer)) {
                    ok = 0;
                    prfmsg(FUNOEC1, scratch_buffer);
                }
#endif
            } else {
                stzcpy(scratch_buffer, find_account(scratch_buffer), 30);
                if (!sameas(scratch_buffer, "+") && !sameas(scratch_buffer, "!")) {
                    ok = 1;
                }
            }
            if (ok) {
#ifdef GCWINNT
                if ((ok = strlen(scratch_buffer)) >= '8') {
#else
                if ((ok = strlen(scratch_buffer)) >= 56) {
#endif
                    prfmsg(FUNOEC2, ok, 55);
#ifdef GCWINNT
                    break;
                }
                if (can_start_editor(usrnum) && shared_editor_buffer(current_user->userid)) {
#else
                } else if (can_start_editor(usrnum) && shared_editor_buffer(current_user) != NULL) {
#endif
                    stzcpy(current_user->work, scratch_buffer, 56);
#ifdef GCWINNT
                    prfmsg(usrptr->substt = ++stt);
                    break;
#else
                    prfmsg(usrptr->substt = stt + 1);
                } else {
                    copy_fugram_to_email(current_user->current_fugram, userid, key_number,
                                         scratch_buffer, 0);
                    if (!(usrptr->flags & INJOIP)) {
                        prfmsg(usrptr->substt = nxtstt);
                    } else {
                        usrptr->substt = nxtstt;
                    }
#endif
                }
#ifdef GCWINNT
                copy_fugram_to_email(current_user->current_fugram, uid, sent, scratch_buffer, 0);
                if (!(usrptr->flags & INJOIP)) {
                    prfmsg(usrptr->substt = state);
                    break;
                }
                usrptr->substt = state;
                break;
#else
            } else {
                prfmsg(usrptr->substt = stt);
#endif
            }
#ifdef GCWINNT
            prfmsg(usrptr->substt = stt);
#endif
            break;
        case FURDCP4:
        case FURFCP4:
#ifdef GCWINNT
            state = stt == FURDCP4 ? FURDMOR : FURFMOR;
#else
            nxtstt = stt == FURDCP4 ? FURDMOR : FURFMOR;
#endif
            if (strlen(scratch_buffer) > 1) {
                *scratch_buffer = 0;
                cncall();
            }
            switch (toupper(*scratch_buffer)) {
#ifdef GCWINNT
            case 78:
                copy_fugram_to_email(current_user->current_fugram, uid, sent, current_user->work,
                                     0);
#else
            case 'N':
                copy_fugram_to_email(current_user->current_fugram, userid, key_number,
                                     current_user->work, 0);
#endif
                if (!(usrptr->flags & INJOIP)) {
#ifdef GCWINNT
                    prfmsg(usrptr->substt = state);
#else
                    prfmsg(usrptr->substt = nxtstt);
#endif
                } else {
#ifdef GCWINNT
                    usrptr->substt = state;
#else
                    usrptr->substt = nxtstt;
#endif
                }
                break;
#ifdef GCWINNT
            case 89:
                if (reply_fugram_by_email(current_user->current_fugram, uid, sent, 1,
                                          current_user->work, spr("FUgram Cpy by %s", uid),
                                          state)) {
                    result = -1;
#else
            case 'Y':
                if (reply_fugram_by_email(current_user->current_fugram, userid, key_number, 1,
                                          current_user->work, spr("FUgram Cpy by %s", userid),
                                          nxtstt)) {
                    rc = -1;
#endif
                } else {
#ifdef GCWINNT
                    usrptr->substt = state;
#else
                    usrptr->substt = nxtstt;
#endif
                }
                break;
            default:
                prfmsg(INVOPT, margv[0]);
                prfmsg(usrptr->substt = stt);
                break;
            }
            break;
        case FURDFW1:
            stzcpy(scratch_buffer, find_account(scratch_buffer), 30);
#ifdef GCWINNT
            if (sameas(scratch_buffer, "+") || sameas(scratch_buffer, "!")) {
                break;
            }
            if (copy_fugram(current_user->current_fugram, uid, sent, scratch_buffer, 1)) {
                if (delete_fugram(current_user->current_fugram, uid)) {
                    if (next_fugram(current_user->current_fugram, uid, sent)) {
                        read_fugram(frmrec->num, uid, sent);
                    } else if (!first_fugram(uid, sent)) {
                        prfmsg(FUNOMOR);
                        endcnc();
                        restore_user_state(current_user, -1);
                        result = 0;
                    } else {
                        prfmsg(FUNOSUB);
                        if (system_config->flags & CF_EXTFUNS) {
#else
            if (!sameas(scratch_buffer, "+") && !sameas(scratch_buffer, "!")) {
                if (copy_fugram(current_user->current_fugram, userid, key_number, scratch_buffer,
                                1)) {
                    if (delete_fugram(current_user->current_fugram, userid)) {
                        if (next_fugram(current_user->current_fugram, userid, key_number)) {
                            read_fugram(FUGREC->num, userid, key_number);
                        } else if (!first_fugram(userid, key_number)) {
                            prfmsg(FUNOMOR);
#endif
                            endcnc();
                            restore_user_state(current_user, -1);
#ifdef GCWINNT
                            result = 0;
#else
                            rc = 0;
                        } else {
                            prfmsg(FUNOSUB);
                            if (system_config->flags & CF_EXTFUNS) {
                                endcnc();
                                restore_user_state(current_user, -1);
                                rc = 0;
                            }
#endif
                        }
                    }
#ifndef GCWINNT
                    if (rc != 0) {
                        if (!(usrptr->flags & INJOIP)) {
                            prfmsg(usrptr->substt = FURDMOR);
                        } else {
                            usrptr->substt = FURDMOR;
                        }
                    }
                } else {
                    prfmsg(usrptr->substt = stt);
#endif
                }
#ifdef GCWINNT
                if (!result) {
                    break;
                }
                if (!(usrptr->flags & INJOIP)) {
                    prfmsg(usrptr->substt = FURDMOR);
                    break;
                }
                usrptr->substt = FURDMOR;
                break;
#endif
            }
#ifdef GCWINNT
            prfmsg(usrptr->substt = stt);
#endif
            break;
        case FURDFW2:
            if (system_config->flags & CF_MHSMAIL && is_network_address(scratch_buffer)) {
                ok = 1;
#ifndef GCWINNT
                if (address_fix_status && !(*address_fixer)(userid, scratch_buffer)) {
                    ok = 0;
                    prfmsg(FUNOEC1, scratch_buffer);
                }
#endif
            } else {
                stzcpy(scratch_buffer, find_account(scratch_buffer), 30);
                if (!sameas(scratch_buffer, "+") && !sameas(scratch_buffer, "!")) {
                    ok = 1;
                }
            }
            if (ok) {
#ifdef GCWINNT
                if (copy_fugram_to_email(current_user->current_fugram, uid, sent, scratch_buffer,
                                         1)) {
                    if (delete_fugram(current_user->current_fugram, uid)) {
                        if (next_fugram(current_user->current_fugram, uid, sent)) {
                            read_fugram(frmrec->num, uid, sent);
                        } else if (!first_fugram(uid, sent)) {
#else
                if (copy_fugram_to_email(current_user->current_fugram, userid, key_number,
                                         scratch_buffer, 1)) {
                    if (delete_fugram(current_user->current_fugram, userid)) {
                        if (next_fugram(current_user->current_fugram, userid, key_number)) {
                            read_fugram(FUGREC->num, userid, key_number);
                        } else if (!first_fugram(userid, key_number)) {
#endif
                            prfmsg(FUNOMOR);
                            endcnc();
                            restore_user_state(current_user, -1);
#ifdef GCWINNT
                            result = 0;
#else
                            rc = 0;
#endif
                        } else {
                            prfmsg(FUNOSUB);
                            if (system_config->flags & CF_EXTFUNS) {
                                endcnc();
                                restore_user_state(current_user, -1);
#ifdef GCWINNT
                                result = 0;
#else
                                rc = 0;
#endif
                            }
                        }
                    }
#ifdef GCWINNT
                    if (result) {
#else
                    if (rc != 0) {
#endif
                        if (!(usrptr->flags & INJOIP)) {
                            prfmsg(usrptr->substt = FURDMOR);
                        } else {
                            usrptr->substt = FURDMOR;
                        }
                    }
                } else {
                    prfmsg(usrptr->substt = stt);
                }
            } else {
                prfmsg(usrptr->substt = FURDCP3);
            }
            break;
        }
    }
#ifdef GCWINNT
    return (result);
#else
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * Get an editor buffer for an announcement.
 * Owner identifies the buffer owner.
 * Original address: 0x00417FE9.
 */
struct fu_announcement_edit *announcement_editor_buffer(char *owner)
#else
/*
 * Get an editor buffer for an announcement.
 * Owner identifies the buffer owner.
 * Original address: 04:470A.
 */
char *announcement_editor_buffer(char *owner)
#endif
{
#ifndef GCWINNT
    char *blk;
#endif

#ifdef GCWINNT
    return (shared_editor_buffer(owner));
#else
    blk = shared_editor_buffer(owner);
    return (blk);
#endif
}

#ifdef GCWINNT
/*
 * Edit an announcement.
 * Uid identifies the user; txt supplies the message text.
 * Original address: 0x00417FF7.
 */
char edit_announcement(char *uid, char *txt)
#else
/*
 * Edit an announcement.
 * From identifies the sender/source; to identifies the recipient/destination.
 * Original address: 04:4730.
 */
char edit_announcement(char *from, char *to)
#endif
{
#ifdef GCWINNT
    char                         result;
    struct fu_announcement_edit *block;
    char                         flg;
#else
    char                         ok;
    struct fu_announcement_edit *blk;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
        if (save_user_state(current_user, usrptr, GCOMEDT)) {
#ifdef GCWINNT
            block = announcement_editor_buffer(current_user->userid);
            if (block) {
                result = 1;
                memset(block, 0, editor_size + 31);
                stzcpy(block->owner, uid, 30);
                stzcpy(block->to, txt, 30);
#else
            blk = (struct fu_announcement_edit *)announcement_editor_buffer(current_user);
            if (blk != NULL) {
                ok = 1;
                setmem(blk, editor_size + 31, 0);
                stzcpy(blk->owner, from, 30);
                stzcpy(blk->to, to, 30);
#endif
                rstmbk();
#ifdef GCWINNT
                flg = 'H';
                bgnedt(max_announcement_size, block->text, 0, NULL, finish_announcement, flg);
#else
                bgnedt(max_announcement_size, blk->text, 0, NULL, finish_announcement,
                       ED_FIXTOP | ED_CLRTXT);
#endif
            } else {
                prfmsg(NORESRC);
                restore_user_state(current_user, -1);
            }
        } else {
            prfmsg(NOEDRPT);
        }
    } else {
        prfmsg(NOGOEDT);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Finish the announcement editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 0x004180DD.
 */
short finish_announcement(short save)
#else
/*
 * Finish the announcement editor and save its answers when requested.
 * Save selects save or cancel.
 * Original address: 04:4863.
 */
int finish_announcement(int save)
#endif
{
#ifdef GCWINNT
    struct fu_announcement_edit *block;
#else
    struct fu_announcement_edit *blk;
#endif

    setmbk(message_block);
    current_user = channel_user(usrnum);
    restore_user_state(current_user, -1);
#ifdef GCWINNT
    block = announcement_editor_buffer(current_user->userid);
    if (!save) {
        if (!block || !block->owner[0]) {
#else
    blk = (struct fu_announcement_edit *)announcement_editor_buffer(current_user);
    if (save == 0) {
        if (blk == NULL || blk->owner[0] == '\0') {
#endif
            prfmsg(ANCERRL);
        } else {
#ifdef GCWINNT
            send_announcement(block->owner, block->to, &block->text[1]);
#else
            send_announcement(blk->owner, blk->to, &blk->text[1]);
#endif
        }
    } else {
        prfmsg(ABORTED);
    }
    outprf(usrnum);
    rstmbk();
#ifdef GCWINNT
    if (block) {
        memset(block, 0, editor_size + 31);
#else
    if (blk != NULL) {
        setmem(blk, editor_size + 31, 0);
#endif
    }
    injacr();
    return (1);
}

#ifdef GCWINNT
/*
 * Send an announcement.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text.
 * Original address: 0x0041818C.
 */
#else
/*
 * Send an announcement.
 * From identifies the sender/source; to identifies the recipient/destination; txt supplies the
 * message text.
 * Original address: 04:4964.
 */
#endif
void send_announcement(char *from, char *to, char *txt)
{
#ifdef GCWINNT
    char online;
#else
    char ok;
#endif

    setmbk(message_block);
    if (sameas(to, "ALL")) {
        prfmsg(ANNCALL, from, txt);
        othusn = 0;
#ifdef GCWINNT
        othusp = usroff(0);
#else
        othusp = user;
#endif
        while (othusn < nterms) {
#ifdef GCWINNT
            if (othusn != usrnum && othusp->usrcls > SUPIPG) {
#else
            if (othusn != usrnum && othusp->class > SUPIPG) {
#endif
                injoth();
            }
            othusn++;
            othusp++;
        }
        clrprf();
        prfmsg(ALLSENT);
    } else if (onsysn(to, 1)) {
        prfmsg(ANNCONE, from, txt);
#ifdef GCWINNT
        online = injoth();
#else
        ok = injoth();
#endif
        clrprf();
#ifdef GCWINNT
        prfmsg(online ? ONESENT : NOTSNT1, to);
#else
        prfmsg(ok ? ONESENT : NOTSNT1, to);
#endif
    } else {
        prfmsg(NOTSNT2, to);
    }
    rstmbk();
}

#ifdef GCWINNT
/*
 * Begin editing an audit trail comment.
 * No arguments; uses the host module/channel context.
 * Original address: 0x0041829B.
 */
#else
/*
 * Begin editing an audit trail comment.
 * No arguments; uses the host module/channel context.
 * Original address: 04:4AA8.
 */
#endif
char begin_audit_comment(void)
{
#ifdef GCWINNT
    char  result;
    char *block;
#else
    char                   ok;
    struct fu_repeat_edit *blk;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
        if (save_user_state(current_user, usrptr, GCOMEDT)) {
            clrprf();
#ifdef GCWINNT
            block = shared_editor_buffer(usaptr->userid);
            if (block) {
                result = 1;
                memset(block, 0, editor_size + 31);
                stzcpy(block, usaptr->userid, 30);
                block += 30;
                edit_audit_comment(EDTAUDT, 1, block);
#else
            blk = (struct fu_repeat_edit *)shared_editor_buffer(usaptr);
            if (blk != NULL) {
                ok = 1;
                setmem(blk, editor_size + 31, 0);
                stzcpy(blk->owner, usaptr->userid, 30);
                edit_audit_comment(EDTAUDT, 1, blk->text);
#endif
            } else {
                prfmsg(NORESRC);
                restore_user_state(current_user, -1);
            }
        } else {
            prfmsg(NOEDAUD);
        }
    } else {
        prfmsg(NOGOEDT);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Begin editing preferences.
 * Uid identifies the user; psw supplies the password.
 * Original address: 0x0041835E.
 */
char begin_preferences(char *uid, char psw)
#else
/*
 * Begin editing preferences.
 * Userid identifies the user; set_password permits a password change.
 * Original address: 04:4BB4.
 */
char begin_preferences(char *userid, char set_password)
#endif
{
#ifdef GCWINNT
    char  result;
    char *block;
#else
    char                   ok;
    struct fu_repeat_edit *blk;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
        if (save_user_state(current_user, usrptr, GCOMEDT)) {
            clrprf();
#ifdef GCWINNT
            block = shared_editor_buffer(usaptr->userid);
            if (block) {
                memset(block, 0, editor_size + 31);
                stzcpy(block, usaptr->userid, 30);
                if (edit_preferences(EDTPRFS, uid, psw, block + 30)) {
                    result = 1;
#else
            blk = (struct fu_repeat_edit *)shared_editor_buffer(usaptr);
            if (blk != NULL) {
                setmem(blk, editor_size + 31, 0);
                stzcpy(blk->owner, usaptr->userid, 30);
                if (edit_preferences(EDTPRFS, userid, set_password, blk->text)) {
                    ok = 1;
#endif
                } else {
#ifdef GCWINNT
                    memset(block, 0, editor_size + 31);
#else
                    setmem(blk, editor_size + 31, 0);
#endif
                    restore_user_state(current_user, -1);
                }
            } else {
                prfmsg(NORESRC);
                restore_user_state(current_user, -1);
            }
        } else {
            prfmsg(NOEDAUD);
        }
    } else {
        prfmsg(NOGOEDT);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Begin editing macros.
 * Grp selects the macro group.
 * Original address: 0x00418458.
 */
char begin_macros(int grp)
#else
/*
 * Begin editing macros.
 * Message_number selects the message/screen.
 * Original address: 04:4D07.
 */
char begin_macros(int message_number)
#endif
{
#ifdef GCWINNT
    char  result;
    char *block;
#else
    char                   ok;
    struct fu_repeat_edit *blk;
#endif

#ifdef GCWINNT
    result = 0;
#else
    ok = 0;
#endif
    if (can_start_editor(usrnum)) {
        if (save_user_state(current_user, usrptr, GCOMEDT)) {
            clrprf();
#ifdef GCWINNT
            block = shared_editor_buffer(usaptr->userid);
            if (block) {
                result = 1;
                memset(block, 0, editor_size + 31);
                stzcpy(block, usaptr->userid, 30);
                block += 30;
                edit_macros(grp, 1, block);
#else
            blk = (struct fu_repeat_edit *)shared_editor_buffer(usaptr);
            if (blk != NULL) {
                ok = 1;
                setmem(blk, editor_size + 31, 0);
                stzcpy(blk->owner, usaptr->userid, 30);
                edit_macros(message_number, 1, blk->text);
#endif
            } else {
                prfmsg(NORESRC);
                restore_user_state(current_user, -1);
            }
        } else {
            prfmsg(NOEDMAC);
        }
    } else {
        prfmsg(NOGOEDT);
    }
#ifdef GCWINNT
    return (result);
#else
    return (ok);
#endif
}
