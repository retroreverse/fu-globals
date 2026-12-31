#ifdef GCWINNT
/***************************************************************************
 * FU Globals | v0.99a NT | DIALGLO.C
 * Module lifecycle, configuration, menus and global commands.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#else
/***************************************************************************
 * FU Globals | v0.93 DOS | DIALGLO.C
 * Module lifecycle, configuration, menus and global commands.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/
#endif

#ifndef GCWINNT
#define DIALGLO_C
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

struct module      module_descriptor = {"",
                                        handle_logon,
                                        handle_input,
                                        handle_status,
                                        NULL,
                                        handle_logoff,
                                        handle_hangup,
                                        handle_midnight,
                                        handle_delete_account,
                                        handle_shutdown};
char              *module_label = "\367\367U\367\367F\367\367A\367\367I\367\367D\367\367";  /* Display name for FU Globals */
char              *text_on = "ON";  /* Shared option label for on */
char              *text_off = "OFF";  /* Shared option label for off */
char              *text_ok = "OK";  /* Shared option label for ok */
char              *text_disabled = "DISABLE";  /* Shared option label for disabled */
char              *text_list = "LIST";  /* Shared option label for list */
char              *text_public = "PUBLIC";  /* Shared option label for public */
char              *text_private = "PRIVATE";  /* Shared option label for private */
char              *text_view = "VIEW";  /* Shared option label for view */
char              *text_ask = "ASK";  /* Shared option label for ask */
char              *text_always = "ALWAYS";  /* Shared option label for always */
char              *text_free = "FREE";  /* Shared option label for free */
char              *text_paid = "PAID";  /* Shared option label for paid */
char              *text_days = "DAYS";  /* Shared option label for days */
char              *text_credits = "CREDITS";  /* Shared option label for credits */
char              *text_creds = "CREDS";  /* Shared option label for creds */
char              *text_long = "LONG";  /* Shared option label for long */
char              *text_short = "SHORT";  /* Shared option label for short */
char              *text_unlimited = "UNLIMITED";  /* Shared option label for unlimited */
char              *text_no = "NO";  /* Shared option label for no */
char              *text_yes = "YES";  /* Shared option label for yes */
char              *text_credit_units = "credit(s)";  /* Shared option label for credit units */
char              *text_day_units = "day(s)";  /* Shared option label for day units */
char              *text_exempt = "*EXEMPT*";  /* Shared option label for exempt */
char              *message_filename = "dialglo.mcv";  /* Name of the compiled message catalog */
char              *message_temp_filename = "dialglo.m$$";  /* Temporary catalog used during updates */
#ifdef GCWINNT
char               version_text[36] = "FU Globals 95/NT v0.99a Public Beta";  /* Printable module version */
char               short_version[7] = "v0.99a";  /* Abbreviated version for display */
#else
char              *version_text = "v0.93";  /* Printable module version */
#endif
char              *color_names[16] = {"BLACK", "RED",     "GREEN",  "YELLOW", "BLUE",   "PURPLE",
                                      "AQUA",  "WHITE",   "+BLACK", "+RED",   "+GREEN", "+YELLOW",
                                      "+BLUE", "+PURPLE", "+AQUA",  "+WHITE"};
char              *binary_extensions[13] = {"ans", "bat", "com", "dat", "dll", "dmd", "exe",
                                            "h",   "mdf", "msg", "txt", "vir", "zip"};
char              *file_attributes[8] = {"+r", "+h", "+s", "+a", "-r", "-h", "-s", "-a"};  /* Attribute switches accepted by the file editor */
#ifdef GCWINNT
unsigned long      system_flags = 0;  /* Host option bits */
#else
FILE              *listing_file = NULL;  /* Stream for the current listing */
long               system_flags = 0;  /* Host option bits */
#endif
long               last_fugram_number = 0;  /* Upper bound on FU-Gram record numbers */
long               first_recent_number = 0;  /* First retained recent caller */
long               last_recent_number = 0;  /* Last retained recent caller */
#ifdef GCWINNT
long               highest_command = -1;  /* Upper bound for command numbers */
char               regstat = 0;  /* Module registration status */
#else
int                highest_command = -1;  /* Upper bound for command numbers */
char               regchk = 0;  /* Registration check status */
#endif
char              *audit_file = NULL;  /* Destination for audit entries */
struct fu_command *command_record;  /* Command record being processed */
struct fu_command_entry *command_table;  /* Dispatch entries for global commands */
struct fu_command_entry *current_command;  /* Selected entry in the command table */
struct fu_picture       *picture_record;  /* Picture definition being processed */
#ifdef GCWINNT
struct fu_picture       *current_picture;  /* Selected picture record */
#else
char                    *selected_picture_number;  /* Picture number entered by the user */
#endif
struct fu_macro         *macro_record;  /* Macro definition being processed */
struct fu_settings      *settings_record;  /* Saved preferences for the selected account */
struct fu_user          *current_user;  /* FU Globals state for the active user */
struct fu_user          *other_user;  /* FU Globals state for the second user */
struct fu_user          *temporary_user;  /* Temporary session state */
struct fu_file_copy     *file_copy_table;  /* Outstanding file copy operations */
struct fu_file_copy     *current_file_copy;  /* File copy operation in progress */
struct fu_statistics    *statistics;  /* Accumulated module usage counts */
#ifdef GCWINNT
char                    *file_editor_buffer;  /* Text being edited in the file editor */
#else
struct fu_file_edit     *file_editor_buffer;  /* Text being edited in the file editor */
#endif
struct fu_config        *system_config;  /* Active configuration record */
#ifdef GCWINNT
int                      module_state;  /* Host state assigned to the module */
int                      transfer_state;  /* State of the current transfer */
int                      module_number;  /* Module index assigned by the host */
int                      max_file_edit_size;  /* Largest file accepted by the editor */
int                      max_email_size;  /* Length limit for outgoing mail */
int                      max_fugram_size;  /* Length limit for a FU-Gram */
int                      max_announcement_size;  /* Length limit for announcement text */
int                      editor_count;  /* Number of editor instances */
int                      editor_size;  /* Storage required per editor */
char                    *editor_blocks;  /* State blocks used by the editors */
struct msgblk           *message_block;  /* Module message catalog */
struct dfablk           *master_commands_db;  /* DFA handle for master commands */
struct dfablk           *commands_db;  /* DFA handle for commands */
struct dfablk           *macros_db;  /* DFA handle for macros */
struct dfablk           *fugrams_db;  /* DFA handle for fugrams */
struct dfablk           *pictures_db;  /* DFA handle for pictures */
struct dfablk           *recent_callers_db;  /* DFA handle for recent callers */
struct dfablk           *settings_db;  /* DFA handle for settings */
char                     regmode;  /* Module registration mode */
char                     legacy_host;  /* Selects compatibility with earlier hosts */
char                    *scratch_buffer;  /* Shared text workspace */
char                    *large_buffer;  /* Working storage for long text */
char                    *audit_text;  /* Text prepared for the audit log */
char                    *notification_buffer;  /* Outgoing notification text */
char                     command_name[9];  /* Verb used to look up the command */
char                     previous_input[256];  /* Input retained across command processing */
char                     command_toggle;  /* Whether the command is enabled */
struct time              current_time;  /* Time used for this operation */
struct date              current_date;  /* Date used for this operation */
struct usracc           *temporary_account;  /* Account loaded for this operation */
void (*previous_console_handler)(void);  /* Console callback to restore at shutdown */
#else
/* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
extern struct fu_host_thunk thunk2;  /* Second host callback adapter */
struct fu_host_thunk        thunk2;  /* Second host callback adapter */
/* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
extern struct fu_host_thunk thunk1;  /* First host callback adapter */
struct fu_host_thunk        thunk1;  /* First host callback adapter */
int                         module_state;  /* Host state assigned to the module */
int                         transfer_state;  /* State of the current transfer */
int                         module_number;  /* Module index assigned by the host */
int                         max_file_edit_size;  /* Largest file accepted by the editor */
int                         max_email_size;  /* Length limit for outgoing mail */
int                         max_fugram_size;  /* Length limit for a FU-Gram */
int                         max_announcement_size;  /* Length limit for announcement text */
int                         editor_count;  /* Number of editor instances */
int                         editor_size;  /* Storage required per editor */
char                       *editor_blocks;  /* State blocks used by the editors */
FILE                       *message_block;  /* Module message catalog */
struct btvblk              *master_commands_db;  /* Btrieve handle for master commands */
struct btvblk              *commands_db;  /* Btrieve handle for commands */
struct btvblk              *macros_db;  /* Btrieve handle for macros */
struct btvblk              *fugrams_db;  /* Btrieve handle for fugrams */
struct btvblk              *pictures_db;  /* Btrieve handle for pictures */
struct btvblk              *recent_callers_db;  /* Btrieve handle for recent callers */
struct btvblk              *settings_db;  /* Btrieve handle for settings */
char                        regstt;  /* Module registration status */
char                        legacy_host;  /* Selects compatibility with earlier hosts */
char                       *scratch_buffer;  /* Shared text workspace */
char                       *large_buffer;  /* Working storage for long text */
char                       *audit_text;  /* Text prepared for the audit log */
char                       *notification_buffer;  /* Outgoing notification text */
/* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
extern char command_name[9];  /* Verb used to look up the command */
char        command_name[9];  /* Verb used to look up the command */
/* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
extern char previous_input[256];  /* Input retained across command processing */
char        previous_input[256];  /* Input retained across command processing */
char        command_toggle;  /* Whether the command is enabled */
/* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
extern struct time current_time;  /* Time used for this operation */
struct time        current_time;  /* Time used for this operation */
/* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
extern struct date current_date;  /* Date used for this operation */
struct date        current_date;  /* Date used for this operation */
struct usracc     *temporary_account;  /* Account loaded for this operation */
void (*previous_console_handler)();  /* Console callback to restore at shutdown */
#endif
void (*previous_notify_handler)(char *);  /* Notification callback to restore */
#ifdef GCWINNT
char            message_scratch[500];  /* Working space for composing a message */
#endif
struct fu_user *channel_users;  /* Session state indexed by host channel */
#ifdef GCWINNT
void           *user_storage;  /* Per-channel session storage */
struct FILE    *listing_file;  /* Stream for the current listing */
char            actcode[25];  /* Module activation field */
#else
char           *user_storage;  /* Per-channel session storage */
char            actcod[25];  /* Module activation field */
#endif
char           *transfer_filename;  /* Name of the file being transferred */

#ifdef GCWINNT
/*
 * Read the statistics saved at the last midnight cleanup.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Read the statistics saved at the last midnight cleanup.
 * No arguments; uses the host module/channel context.
 */
#endif
void load_statistics(void)
{
#ifdef GCWINNT
    struct dfablk *vblbb;
#else
    struct btvblk *vblbb;
#endif

#ifdef GCWINNT
    vblbb = dfaOpen("wgsvbl2.dat", 3076, NULL);
    dfaSetBlk(vblbb);
    if (dfaAcqEQ(NULL, "old", 0)) {
#else
    vblbb = opnbtv("bbsvbl.dat", 3076);
    setbtv(vblbb);
    if (acqbtv(NULL, "old", 0)) {
#endif
        memcpy(statistics->calls, ((struct sysvbl *)vblbb->data)->calls, sizeof(statistics->calls));
        statistics->dwnlds = ((struct sysvbl *)vblbb->data)->dwnlds;
        statistics->uplds = ((struct sysvbl *)vblbb->data)->uplds;
#ifdef GCWINNT
        dfaGetEQ(NULL, "ol2", 0);
#else
        geqbtv(NULL, "ol2", 0);
#endif
        statistics->numact = ((struct sysvb2 *)vblbb->data)->numact;
        statistics->totcalls = ((struct sysvb2 *)vblbb->data)->totcalls;
        statistics->paidpst = ((struct sysvb2 *)vblbb->data)->paidpst;
        statistics->freepst = ((struct sysvb2 *)vblbb->data)->freepst;
#ifdef GCWINNT
        if (sv2.lstzer == ((struct sysvb2 *)vblbb->data)->lstzer) {
            dfaGetEQ(NULL, "ol3", 0);
#else
        if (((struct sysvb2 *)vblbb->data)->lstzer == sv2.lstzer) {
            geqbtv(NULL, "ol3", 0);
#endif
            memcpy(statistics->secghr, ((struct sysvb3 *)vblbb->data)->secghr,
                   sizeof(statistics->secghr));
            memcpy(statistics->crdghr, ((struct sysvb3 *)vblbb->data)->crdghr,
                   sizeof(statistics->crdghr));
        }
    }
#ifdef GCWINNT
    dfaRstBlk();
    dfaClose(vblbb);
#else
    rstbtv();
    clsbtv(vblbb);
#endif
}

#ifdef GCWINNT
/*
 * Get the module name from an .MDF file.
 * Filename names the module file; dst receives the module name.
 */
#else
/*
 * Get the module name from an .MDF file.
 * Filename names the module file; dst receives the module name.
 */
#endif
char read_module_name(char *filename, char *dst)
{
#ifdef GCWINNT
    char         found;
    struct FILE *fp;  /* Open file stream */
#else
    FILE *fp;  /* Open file stream */
    char  found;
#endif

    found = 0;
#ifdef GCWINNT
    if (fp = fopen(filename, "rt")) {
        while (fgets(scratch_buffer, 256, fp)) {
#else
    if ((fp = fopen(filename, "rt")) != NULL) {
        while (fgets(scratch_buffer, 256, fp) != NULL) {
#endif
            if (sameto("Module Name:", scratch_buffer)) {
                unpad(scratch_buffer);
                stzcpy(dst, skpwht(scratch_buffer + 12), 25);
                found = 1;
            }
        }
    }
    fclose(fp);
    return (found);
}

#ifdef GCWINNT
/*
 * Initialize FU Globals and register its host callbacks, databases and options.
 * No arguments; uses the host module/channel context.
 */
void EXPORT init__dialglo(void)
#else
/*
 * FU Globals initialisation.
 * No arguments; uses the host module/channel context.
 */
void EXPORT init__fu_globals(void)
#endif
{
#ifdef GCWINNT
    long  lastcmd;
    int   i;
    char *oldtxt;
    char *newtxt;
#else
    int i;
    int mstcmd;
    int n;
#endif

#ifdef GCWINNT
    lastcmd = -1;
    debug_log("Today's count is ", cofdat(today()));
    stzcpy(&module_descriptor, gmdnam("dialglo.mdf"), 25);
#else
    mstcmd = -1;
    stzcpy(module_descriptor.descrp, gmdnam("dialglo.mdf"), 25);
#endif
    module_state = register_module(&module_descriptor);
    message_block = opnmsg(message_filename);
    previous_console_handler = hdlcon;
    hdlcon = finish_console_setup;
#ifndef GCWINNT
    fu_thunk_setup(&thunk2, btusts, track_channel_activity, "btusts");
    PUSHF();
    CLI();
    *thunk2.alias = thunk2.jmp[0];
    thunk2.alias[1] = thunk2.jmp[1];
    thunk2.alias[2] = thunk2.jmp[2];
    thunk2.alias[3] = thunk2.jmp[3];
    thunk2.alias[4] = thunk2.jmp[4];
    POPF();
    fu_thunk_setup(&thunk1, shocst, capture_audit_entry, "shocst");
    PUSHF();
    CLI();
    *thunk1.alias = thunk1.jmp[0];
    thunk1.alias[1] = thunk1.jmp[1];
    thunk1.alias[2] = thunk1.jmp[2];
    thunk1.alias[3] = thunk1.jmp[3];
    thunk1.alias[4] = thunk1.jmp[4];
    POPF();
#endif
    system_config = alczer(sizeof(struct fu_config));
#ifdef GCWINNT
    large_buffer = alczer(8072);
#else
    large_buffer = alczer(3072);
#endif
    scratch_buffer = alczer(256);
    temporary_account = alczer(sizeof(struct usracc));
    chkreg(1);
    set_audit_filename();
    max_file_edit_size = system_config->max_file_edit_size;
    editor_count = system_config->shared_editor_count;
    editor_size = system_config->shared_editor_size;
#ifdef GCWINNT
    if (nterms < editor_count) {
        editor_count = nterms;
#else
    if ((n = nterms) < editor_count) {
        editor_count = n;
#endif
    }
#ifdef GCWINNT
    commands_db = dfaOpen("dialgloc.dat", sizeof(struct fu_command), NULL);
#else
    commands_db = opnbtv("dialgloc.dat", sizeof(struct fu_command));
#endif
    command_record = alczer(sizeof(struct fu_command));
#ifdef GCWINNT
    fugrams_db = dfaOpen("dialglof.dat", editor_size + 1244, NULL);
    macros_db = dfaOpen("dialglom.dat", sizeof(struct fu_macro), NULL);
#else
    fugrams_db = opnbtv("dialglof.dat", editor_size + 1240);
    macros_db = opnbtv("dialglom.dat", sizeof(struct fu_macro));
#endif
    macro_record = alczer(sizeof(struct fu_macro));
#ifdef GCWINNT
    pictures_db = dfaOpen("dialglop.dat", sizeof(struct fu_picture), NULL);
#else
    pictures_db = opnbtv("dialglop.dat", sizeof(struct fu_picture));
#endif
    picture_record = alczer(sizeof(struct fu_picture));
#ifdef GCWINNT
    current_picture = picture_record;
    recent_callers_db = dfaOpen("dialglor.dat", sizeof(struct fu_recent_caller), NULL);
    settings_db = dfaOpen("dialglou.dat", sizeof(struct fu_settings), NULL);
#else
    selected_picture_number = picture_record->num;
    recent_callers_db = opnbtv("dialglor.dat", sizeof(struct fu_recent_caller));
    settings_db = opnbtv("dialglou.dat", sizeof(struct fu_settings));
#endif
    settings_record = alczer(sizeof(struct fu_settings));
#ifdef GCWINNT
    dfaSetBlk(commands_db);
    if (dfaAcqHI(command_record, 0)) {
#else
    setbtv(commands_db);
    if (ahibtv(command_record, 0)) {
#endif
        highest_command = atol(command_record->num);
    }
#ifdef GCWINNT
    dfaRstBlk();
    dfaMode(RONLBV);
    master_commands_db = dfaOpen("dialgloc.mst", sizeof(struct fu_command), NULL);
    dfaMode(PRIMBV);
    dfaSetBlk(master_commands_db);
    if (dfaAcqHI(command_record, 0)) {
        lastcmd = atol(command_record->num);
#else
    rstbtv();
    omdbtv(-2);
    master_commands_db = opnbtv("dialgloc.mst", sizeof(struct fu_command));
    omdbtv(0);
    setbtv(master_commands_db);
    if (ahibtv(command_record, 0)) {
        mstcmd = atol(command_record->num);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
    dfaClose(master_commands_db);
    dfaMode(RONLBV);
    master_commands_db = dfaOpen("dialgloc.dat", sizeof(struct fu_command), NULL);
    dfaMode(PRIMBV);
    dfaSetBlk(fugrams_db);
    if (dfaAcqHI(NULL, 0)) {
        last_fugram_number = frmrec->num;
#else
    rstbtv();
    clsbtv(master_commands_db);
    omdbtv(-2);
    master_commands_db = opnbtv("dialgloc.dat", sizeof(struct fu_command));
    omdbtv(0);
    setbtv(fugrams_db);
    if (ahibtv(NULL, 0)) {
        last_fugram_number = FUGREC->num;
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
    dfaSetBlk(recent_callers_db);
    if (dfaAcqLO(NULL, 0)) {
        first_recent_number = rctrec->num;
        if (dfaAcqHI(NULL, 0)) {
            last_recent_number = rctrec->num;
#else
    rstbtv();
    setbtv(recent_callers_db);
    if (alobtv(NULL, 0)) {
        first_recent_number = RCTREC->num;
        if (ahibtv(NULL, 0)) {
            last_recent_number = RCTREC->num;
#endif
        } else {
            last_recent_number = first_recent_number;
        }
    }
#ifdef GCWINNT
    dfaRstBlk();
    command_table = alczer((lastcmd + 1) * sizeof(struct fu_command_entry));
#else
    rstbtv();
    command_table = alczer((mstcmd + 1) * sizeof(struct fu_command_entry));
#endif
    user_storage = alcblok(nterms, sizeof(struct fu_user));
    channel_users = channel_user(0);
    editor_blocks = alcblok(editor_count, editor_size + 31);
    temporary_user = alczer(sizeof(struct fu_user));
    notification_buffer = alczer(3072);
#ifdef GCWINNT
    file_copy_table = alczer(10 * sizeof(struct fu_file_copy));
#else
    file_copy_table = alczer(1640);
#endif
    statistics = alczer(sizeof(struct fu_statistics));
    transfer_filename = alczer(25);
    file_editor_buffer = alczer(max_file_edit_size + 31);
    if (sameas(system_config->master_male_foreground, "")) {
        reset_key_colors();
    }
#ifdef GCWINNT
    if (lastcmd > highest_command) {
        for (i = highest_command + 1; i <= lastcmd; i++) {
#else
    if (highest_command >= 104 && !(system_config->flags2 & C2CMD104)) {
        reset_command(104);
        system_config->flags2 |= C2CMD104;
        save_config();
    }
    if (mstcmd > highest_command) {
        for (i = highest_command + 1; i <= mstcmd; i++) {
#endif
            reset_command(i);
        }
#ifdef GCWINNT
        highest_command = lastcmd;
#else
        highest_command = mstcmd;
#endif
    }
#ifdef GCWINNT
    dfaSetBlk(commands_db);
    if (dfaAcqLO(command_record, 0)) {
#else
    setbtv(commands_db);
    if (alobtv(command_record, 0)) {
#endif
        do {
            i = atol(command_record->num);
            current_command = &command_table[i];
            stzcpy(current_command->name1, command_record->name1, 9);
            stzcpy(current_command->name2, command_record->name2, 9);
            stzcpy(current_command->key, command_record->key, 16);
            stzcpy(current_command->desc, command_record->desc, 30);
            current_command->flags = command_record->flags;
#ifdef GCWINNT
        } while (dfaAcqGT(command_record, command_record->num, 0));
#else
        } while (agtbtv(command_record, command_record, 0));
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    for (i = 0; i < nterms; i++) {
        current_user = channel_user(i);
#ifdef GCWINNT
        memset(current_user, 0, sizeof(struct fu_user));
#else
        setmem(current_user, sizeof(struct fu_user), 0);
#endif
        current_user->saved_state = current_user->saved_substate = current_user->module_state = -1;
    }
    for (i = 0; i < 3; i++) {
#ifdef GCWINNT
        stzcpy(notification_buffer + i * 1024, rawmsg(AUDSTY1 + i), 1024);
#else
        stzcpy(notification_buffer + i * 1024, rawmsg(i + AUDSTY1), 1024);
#endif
    }
    load_statistics();
    dclvda(fsdroom(EDTCMND, command_template, 0));
    dclvda(fsdroom(EDTCOLR, color_template, 0));
    dclvda(fsdroom(EDTNOPUL, modules_template, 0));
    dclvda(fsdroom(EDTSWMC1, switches_template, 0));
    dclvda(fsdroom(EDTPRFS, preferences_template, 0));
    dclvda(fsdroom(EDTMAC1, macros_template, 0));
    dclvda(fsdroom(EDTCNF1d, config_1_template, 0));
    dclvda(fsdroom(EDTCNF2b, config_2_template, 0));
    dclvda(fsdroom(EDTCNF3c, config_3_template, 0));
    dclvda(fsdroom(EDTCNF4c, config_4_template, 0));
    dclvda(fsdroom(EDTCNF5c, config_5_template, 0));
#ifdef GCWINNT
    dclvda(fsdroom(EDTCNF6e, config_6_template, 0));
#else
    dclvda(fsdroom(EDTCNF6g, config_6_template, 0));
#endif
    register_text_variables();
#ifdef GCWINNT
    register_pseudok("_FUMKEY_", (pseudoKeyFunc)has_master_key);
    register_pseudok("_NOT_", (pseudoKeyFunc)lacks_key);
    register_pseudok("_FU_AFK", (pseudoKeyFunc)is_away_key);
    register_pseudok("_FU_BBSPRV", (pseudoKeyFunc)is_private_key);
#else
    register_pseudok("_FUMKEY_", has_master_key);
    register_pseudok("_NOT_", lacks_key);
    register_pseudok("_FU_AFK", is_away_key);
    register_pseudok("_FU_BBSPRV", is_private_key);
#endif
    if (sameto("6.", version) || sameto("5.", version)) {
        legacy_host = 1;
    } else {
        legacy_host = 0;
    }
    if (legacy_host == 1 || !read_module_name("bbsftf.mdf", transfer_filename)) {
        stzcpy(transfer_filename, "File Transfer Service", 25);
    }
#ifdef GCWINNT
    oldtxt = galmalloc(500);
    newtxt = galmalloc(500);
    if (oldtxt) {
        galfree(oldtxt);
    }
    if (newtxt) {
        galfree(newtxt);
    }
    rtkick(15, FUrtkick_LoadUsers);
    rtkick(7, FUrtkick_SaveUsers);
    rtkick(5, FUrtkick_FUnotify);
    rtkick(1, FUrtkick_AutoBusy);
    rtkick(1, FUrtkick_AutoInvis);
    rtkick(2, FUrtkick_AutoAFK);
    rtkick(1, FUrtkick_UnbsyNtfy);
    rtkick(5, FUrtkick_globalcmd);
#else
    fulog(spr("BBS TYPE = %s", legacy_host == 1 ? "MBBS" : "WG"), "");
    rtkick(15, furtkick_loadusers);
    rtkick(7, furtkick_saveusers);
    rtkick(5, furtkick_funotify);
    rtkick(1, furtkick_autobusy);
    rtkick(1, furtkick_autoinvis);
    rtkick(2, furtkick_autoafk);
    rtkick(1, furtkick_unbsyntfy);
#endif
    if (system_config->heartbeat_seconds > 0) {
        system_flags |= FF_HMRUN;
#ifdef GCWINNT
        rtkick(system_config->heartbeat_seconds, FUrtkick_HeartMon);
#else
        rtkick(system_config->heartbeat_seconds, furtkick_heartmon);
#endif
    }
    initask(cycle_user_lists);
    initask(cycle_file_displays);
    initask(cycle_file_copies);
#ifdef GCWINNT
    debug_log("Done initing fu", 0);
#endif
}

#ifdef GCWINNT
/*
 * Console handler stage: reset this channel, finish initialising.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Console handler stage: reset this channel, finish initialising.
 * No arguments; uses the host module/channel context.
 */
#endif
void finish_console_setup(void)
{
#ifndef GCWINNT
    unsigned room;
#endif

    current_user = channel_user(usrnum);
    if (current_user->flags & UF_LOADED) {
        save_user_settings(current_user, NULL, NULL, NULL, 1);
    } else {
#ifdef GCWINNT
        memset(current_user, 0, sizeof(struct fu_user));
#else
        setmem(current_user, sizeof(struct fu_user), 0);
#endif
    }
    current_user->saved_state = current_user->saved_substate = current_user->module_state = -1;
    if (!(system_config->flags & CF_AUDON)) {
        current_user->flags |= UF_NOAUD;
    }
    if (!(system_flags & FF_INITED)) {
        system_flags |= FF_INITED;
#ifndef GCWINNT
        find_address_fixer();
#endif
        previous_notify_handler = ntfysopr;
        ntfysopr = notify_sysops;
#ifndef GCWINNT
        rtkick(5, furtkick_globalcmd);
#endif
        transfer_state = findmod(transfer_filename);
#ifdef GCWINNT
        max_email_size = editor_size - 818U;
        if (vdasiz - 672U < (unsigned)max_email_size) {
            max_email_size = vdasiz - 672U;
#else
        max_email_size = editor_size - 375U;
        if ((room = vdasiz - sizeof(struct message)) < max_email_size) {
            max_email_size = room;
#endif
        }
        max_fugram_size = editor_size - 163U;
        max_announcement_size = editor_size - 61U;
    }
#ifdef GCWINNT
    previous_console_handler();
#else
    (*previous_console_handler)();
#endif
}

#ifdef GCWINNT
/*
 * Read options from the message file, all (0) or one group.
 * Stopts selects an option group (zero reads all).
 */
#else
/*
 * Read options from the message file, all (0) or one group.
 * Stopts selects an option group (zero reads all).
 */
#endif
void read_config_options(char stopts)
{
    int i;
#ifdef GCWINNT
    int opt;
#endif

#ifdef GCWINNT
    if (!stopts) {
#else
    if (stopts == '\0') {
#endif
        for (i = 0; i < 20; i++) {
#ifdef GCWINNT
            stzcpy(system_config->no_pull_modules[i], rawmsg(NOPUL1 + i), 25);
            stzcpy(system_config->auto_busy_modules[i], rawmsg(ABSY1 + i), 25);
            stzcpy(system_config->auto_invisible_modules[i], rawmsg(AINV1 + i), 25);
            stzcpy(system_config->no_go_modules[i], rawmsg(NOGO1 + i), 25);
            stzcpy(system_config->swm[0].cmd[i], rawmsg(SWMC1 + i), 10);
            stzcpy(system_config->swm[0].ref[i], rawmsg(SWMD1 + i), 20);
            stzcpy(system_config->swm[1].cmd[i], rawmsg(SWMC21 + i), 10);
            stzcpy(system_config->swm[1].ref[i], rawmsg(SWMD21 + i), 20);
#else
            stzcpy(system_config->no_pull_modules[i], rawmsg(i + NOPUL1), 25);
            stzcpy(system_config->auto_busy_modules[i], rawmsg(i + ABSY1), 25);
            stzcpy(system_config->auto_invisible_modules[i], rawmsg(i + AINV1), 25);
            stzcpy(system_config->no_go_modules[i], rawmsg(i + NOGO1), 25);
            stzcpy(system_config->swmc[i], rawmsg(i + SWMC1), 10);
            stzcpy(system_config->swmd[i], rawmsg(i + SWMD1), 20);
            stzcpy(system_config->swmc21[i], rawmsg(i + SWMC21), 10);
            stzcpy(system_config->swmd21[i], rawmsg(i + SWMD21), 20);
#endif
        }
    }
#ifdef GCWINNT
    if (!stopts || stopts == 1) {
#else
    if (stopts == '\0' || stopts == 1) {
#endif
        stzcpy(system_config->master_key, rawmsg(FMODKEY), 16);
        stzcpy(system_config->logon_invisible_key, rawmsg(LINVKEY), 16);
        if (ynopt(PWDONLN)) {
            system_config->flags &= ~CF_HIDEPSW;
        } else {
            system_config->flags |= CF_HIDEPSW;
        }
        if (ynopt(MKEYINV)) {
            system_config->flags |= CF_MKEYINV;
        } else {
            system_config->flags &= ~CF_MKEYINV;
        }
        stzcpy(system_config->see_invisible_key, rawmsg(INVKEY), 16);
#ifdef GCWINNT
        switch (tokopt(AUDMODE, text_on, text_off, 0)) {
        case 1:
#else
        if (tokopt(AUDMODE, text_on, text_off, 0, 0) == 1) {
#endif
            system_config->flags |= CF_AUDON;
#ifdef GCWINNT
            break;
        default:
#else
        } else {
#endif
            system_config->flags &= ~CF_AUDON;
#ifdef GCWINNT
            break;
#endif
        }
        stzcpy(system_config->audit_key, rawmsg(AUDKEY), 16);
        system_config->adult_age = numopt(ISADULT, 1, 200);
        stzcpy(system_config->adult_age_key, rawmsg(AGE18KEY), 16);
        stzcpy(system_config->refused_adult_class, rawmsg(NOADULT), 9);
        stzcpy(system_config->minor_age_key, rawmsg(AGE17KEY), 16);
        stzcpy(system_config->refused_minor_class, rawmsg(NOMINOR), 9);
        stzcpy(system_config->postal_code_key, rawmsg(ZIPKEY), 16);
        stzcpy(system_config->sysop_flag_key, rawmsg(SFLGKEY), 16);
        stzcpy(system_config->go_ask_key, rawmsg(GASKKEY), 16);
        stzcpy(system_config->copy_password_key, rawmsg(COPWKEY), 16);
        stzcpy(system_config->page_override_key, rawmsg(POVRKEY), 16);
        stzcpy(system_config->sysop_info_key, rawmsg(SYSIKEY), 16);
        stzcpy(system_config->staff_info_key, rawmsg(STFIKEY), 16);
#ifdef GCWINNT
        if ((opt = tokopt(LULMODE, text_on, text_off, text_disabled, 0)) == 3) {
#else
        if ((i = tokopt(LULMODE, text_on, text_off, text_disabled, 0, 0)) == 3) {
#endif
            system_config->flags |= CF_LULDIS;
        } else {
            system_config->flags &= ~CF_LULDIS;
#ifdef GCWINNT
            switch (opt) {
            case 1:
#else
            if (i == 1) {
#endif
                system_config->flags |= CF_LULON;
#ifdef GCWINNT
                break;
            default:
#else
            } else {
#endif
                system_config->flags &= ~CF_LULON;
#ifdef GCWINNT
                break;
#endif
            }
        }
        stzcpy(system_config->logon_user_list_key, rawmsg(LNULKEY), 16);
        stzcpy(system_config->no_suspension_key, rawmsg(NOSSKEY), 16);
        stzcpy(system_config->no_broadcast_key, rawmsg(NOBTKEY), 16);
        stzcpy(system_config->no_input_lock_key, rawmsg(NLOKKEY), 16);
        system_config->max_waiting_fugrams = numopt(MAXFUG, 1, 99);
        system_config->fugram_expiry_days = numopt(FUGEXP, 0, 365);
        stzcpy(system_config->force_message_key, rawmsg(NFUBKEY), 16);
        stzcpy(system_config->toggle_globals_key, rawmsg(FUTGKEY), 16);
#ifdef GCWINNT
        if ((opt = tokopt(LONMODE, text_on, text_off, text_disabled, 0)) == 3) {
#else
        if ((i = tokopt(LONMODE, text_on, text_off, text_disabled, 0, 0)) == 3) {
#endif
            system_config->flags |= CF_LONDIS;
        } else {
            system_config->flags &= ~CF_LONDIS;
#ifdef GCWINNT
            switch (opt) {
            case 1:
#else
            if (i == 1) {
#endif
                system_config->flags |= CF_LONON;
#ifdef GCWINNT
                break;
            default:
#else
            } else {
#endif
                system_config->flags &= ~CF_LONON;
#ifdef GCWINNT
                break;
#endif
            }
        }
        stzcpy(system_config->private_logon_key, rawmsg(PVLNKEY), 16);
        stzcpy(system_config->default_logon_message, rawmsg(DEFLON), 75);
#ifdef GCWINNT
        if ((opt = tokopt(LOFMODE, text_on, text_off, text_disabled, 0)) == 3) {
#else
        if ((i = tokopt(LOFMODE, text_on, text_off, text_disabled, 0, 0)) == 3) {
#endif
            system_config->flags |= CF_LOFDIS;
        } else {
            system_config->flags &= ~CF_LOFDIS;
#ifdef GCWINNT
            switch (opt) {
            case 1:
#else
            if (i == 1) {
#endif
                system_config->flags |= CF_LOFON;
#ifdef GCWINNT
                break;
            default:
#else
            } else {
#endif
                system_config->flags &= ~CF_LOFON;
#ifdef GCWINNT
                break;
#endif
            }
        }
        stzcpy(system_config->private_logoff_key, rawmsg(PVLFKEY), 16);
        stzcpy(system_config->default_logoff_message, rawmsg(DEFLOF), 75);
        if (ynopt(NOCSLL)) {
            system_config->flags |= CF_NOCSLL;
        } else {
            system_config->flags &= ~CF_NOCSLL;
        }
        stzcpy(system_config->registry_description, rawmsg(REGDESC), 25);
        stzcpy(system_config->email_subject, rawmsg(FUMSUB), 51);
        if (ynopt(MHSMAIL)) {
            system_config->flags |= CF_MHSMAIL;
        } else {
            system_config->flags &= ~CF_MHSMAIL;
        }
        if (ynopt(ISIDPAG)) {
            system_config->flags |= CF_ISIDPAG;
        } else {
            system_config->flags &= ~CF_ISIDPAG;
        }
#ifdef GCWINNT
        if ((opt = tokopt(BSYMODE, text_on, text_off, text_disabled, 0)) == 3) {
#else
        if ((i = tokopt(BSYMODE, text_on, text_off, text_disabled, 0, 0)) == 3) {
#endif
            system_config->flags |= CF_BSYDIS;
        } else {
            system_config->flags &= ~CF_BSYDIS;
#ifdef GCWINNT
            switch (opt) {
            case 1:
#else
            if (i == 1) {
#endif
                system_config->flags |= CF_BSYON;
#ifdef GCWINNT
                break;
            default:
#else
            } else {
#endif
                system_config->flags &= ~CF_BSYON;
#ifdef GCWINNT
                break;
#endif
            }
        }
#ifdef GCWINNT
        if ((opt = tokopt(INVMODE, text_on, text_off, text_disabled, 0)) == 3) {
#else
        if ((i = tokopt(INVMODE, text_on, text_off, text_disabled, 0, 0)) == 3) {
#endif
            system_config->flags |= CF_INVDIS;
        } else {
            system_config->flags &= ~CF_INVDIS;
#ifdef GCWINNT
            switch (opt) {
            case 1:
#else
            if (i == 1) {
#endif
                system_config->flags |= CF_INVON;
#ifdef GCWINNT
                break;
            default:
#else
            } else {
#endif
                system_config->flags &= ~CF_INVON;
#ifdef GCWINNT
                break;
#endif
            }
        }
        system_config->max_recent_callers = numopt(MAXRCT, 10, 5000);
        if (ynopt(RCTMAST)) {
            system_config->flags |= CF_RCTMAST;
        } else {
            system_config->flags &= ~CF_RCTMAST;
        }
        system_config->max_file_edit_size = numopt(MAXFED, 560, 32720);
        system_config->shared_editor_count = numopt(GEDTNUM, 1, 256);
#ifdef GCWINNT
        system_config->shared_editor_size = numopt(GEDTSIZ, 1800, 4000);
#else
        system_config->shared_editor_size = numopt(GEDTSIZ, sizeof(struct fu_macro), 4000);
#endif
        system_config->flags |= CF_LOADED;
    }
#ifdef GCWINNT
    if (!stopts || stopts == 2) {
#else
    if (stopts == '\0' || stopts == 2) {
#endif
        if (ynopt(EXTFUNP)) {
            system_config->flags |= CF_EXTFUNP;
        } else {
            system_config->flags &= ~CF_EXTFUNP;
        }
        if (ynopt(EXTFUNS)) {
            system_config->flags |= CF_EXTFUNS;
        } else {
            system_config->flags &= ~CF_EXTFUNS;
        }
#ifdef GCWINNT
        system_config->min_credit_transfer = lngopt(CTMINXF, 1, 9999999);
#else
        system_config->min_credit_transfer = lngopt(CTMINXF, 1L, 9999999L);
#endif
        /* (sic) CTXFRTY is read in reverse: FREE enables paid-credit transfers. */
#ifdef GCWINNT
        switch (tokopt(CTXFRTY, text_free, text_paid, 0)) {
        case 1:
#else
        if (tokopt(CTXFRTY, text_free, text_paid, 0, 0) == 1) {
#endif
            system_config->flags |= CF_CTPAID;
#ifdef GCWINNT
            break;
        default:
#else
        } else {
#endif
            system_config->flags &= ~CF_CTPAID;
#ifdef GCWINNT
            break;
#endif
        }
#ifdef GCWINNT
        system_config->credit_surcharge = lngopt(CTSURCH, 0, 9999999);
        switch (tokopt(CTSCHTY, text_credits, text_days, 0)) {
        case 1:
#else
        system_config->credit_surcharge = lngopt(CTSURCH, 0L, 9999999L);
        if (tokopt(CTSCHTY, text_credits, text_days, 0, 0) == 1) {
#endif
            system_config->flags |= CF_CTCRD;
#ifdef GCWINNT
            break;
        default:
#else
        } else {
#endif
            system_config->flags &= ~CF_CTCRD;
#ifdef GCWINNT
            break;
#endif
        }
        stzcpy(system_config->credit_surcharge_exempt_key, rawmsg(CTSCHEX), 16);
        if (ynopt(CTSAMEC)) {
            system_config->flags |= CF_CTSAMEC;
        } else {
            system_config->flags &= ~CF_CTSAMEC;
        }
#ifdef GCWINNT
        system_config->min_day_transfer = lngopt(DTMINXF, 1, 9999999);
        system_config->day_surcharge = lngopt(DTSURCH, 0, 9999999);
        if (tokopt(DTSCHTY, text_credits, text_days, 0) == 2) {
#else
        system_config->min_day_transfer = lngopt(DTMINXF, 1L, 9999999L);
        system_config->day_surcharge = lngopt(DTSURCH, 0L, 9999999L);
        if (tokopt(DTSCHTY, text_credits, text_days, 0, 0) == 2) {
#endif
            system_config->flags |= CF_DTDAYS;
        } else {
            system_config->flags &= ~CF_DTDAYS;
        }
        stzcpy(system_config->day_surcharge_exempt_key, rawmsg(DTSCHEX), 16);
        if (ynopt(DTSAMEC)) {
            system_config->flags |= CF_DTSAMEC;
        } else {
            system_config->flags &= ~CF_DTSAMEC;
        }
#ifdef GCWINNT
        if (tokopt(CSCHGTY, text_free, text_paid, 0) == 2) {
#else
        if (tokopt(CSCHGTY, text_free, text_paid, 0, 0) == 2) {
#endif
            system_config->flags |= CF_AFKLONG;
        } else {
            system_config->flags &= ~CF_AFKLONG;
        }
        stzcpy(system_config->long_away_description, rawmsg(AFKLDSC), 25);
        stzcpy(system_config->short_away_description, rawmsg(AFKSDSC), 16);
#ifdef GCWINNT
        switch (tokopt(AFKDSCM, text_long, text_short)) {
        case 1:
#else
        if (tokopt(AFKDSCM, text_long, text_short) == 1) {
#endif
            system_config->flags |= CF_AFKLONG;
#ifdef GCWINNT
            break;
        default:
#else
        } else {
#endif
            system_config->flags &= ~CF_AFKLONG;
#ifdef GCWINNT
            break;
#endif
        }
        system_config->flags &= ~CF_AFKLIM;
        system_config->flags &= ~CF_AFKUNDO;
#ifdef GCWINNT
        switch (opt = tokopt(AFKTYPM, "LIMIT-INPUT", "UNAFK", "NONE", 0)) {
        case 1:
#else
        if ((i = tokopt(AFKTYPM, "LIMIT-INPUT", "UNAFK", "NONE", 0, 0)) == 1) {
#endif
            system_config->flags |= CF_AFKLIM;
#ifdef GCWINNT
            break;
        default:
            if (opt == 2) {
                system_config->flags |= CF_AFKUNDO;
            }
            break;
#else
        } else if (i == 2) {
            system_config->flags |= CF_AFKUNDO;
#endif
        }
        stzcpy(system_config->afk_limit_exempt_key, rawmsg(AFKNOLM), 16);
        system_config->afk_minutes = numopt(AFKATTM, 1, 30);
        system_config->pause_seconds = numopt(FUPAUSE, 1, 30);
        if (ynopt(FUATREC)) {
            system_config->flags2 |= CF2_FUATREC;
        } else {
            system_config->flags2 &= ~CF2_FUATREC;
        }
        system_config->flags2 |= CF2_LOADED;
    }
#ifndef GCWINNT
    if (stopts == '\0' || stopts == 3) {
        if (ynopt(FPRVINV)) {
            system_config->flags2 |= CF2_INVPRV;
        } else {
            system_config->flags2 &= ~CF2_INVPRV;
        }
        if (ynopt(RLGSANE)) {
            system_config->flags2 |= C2RLSAN;
        } else {
            system_config->flags2 &= ~C2RLSAN;
        }
        stzcpy(system_config->no_injection_key, rawmsg(NOINJKY), 16);
        system_config->flags |= CFOPTS3;
        system_config->flags2 &= ~C2CMD104;
    }
#endif
}

#ifdef GCWINNT
/*
 * Load the vendor configuration record and present its status when requested.
 * Inform selects the user-facing status notice.
 */
void chkreg(int inform)
#else
/*
 * Load the vendor configuration record and present its status when requested.
 * Inform selects the user-facing status notice.
 */
void chkreg(char inform)
#endif
{
#ifdef GCWINNT

#endif
    setmbk(message_block);
#ifdef GCWINNT
    memset(system_config, 0, sizeof(struct fu_config));
#else
    setmem(system_config, sizeof(struct fu_config), 0);
#endif
    sprintf(system_config->userid, module_label);
    strcpy(system_config->module_name, "Main Executive");
#ifdef GCWINNT
    dfaSetBlk(genbb);
    read_config_options(0);
    if (dfaAcqEQ(system_config, system_config, 0)) {
        if (!(system_config->flags & CF_LOADED) || !(system_config->flags2 & CF2_LOADED)) {
#else
    setbtv(genbb);
    if (acqbtv(system_config, system_config, 0)) {
        if (!(system_config->flags & CF_LOADED) || !(system_config->flags2 & CF2_LOADED) ||
            !(system_config->flags & CFOPTS3)) {
#endif
            if (!(system_config->flags & CF_LOADED)) {
                read_config_options(1);
            }
            if (!(system_config->flags2 & CF2_LOADED)) {
                read_config_options(2);
            }
#ifdef GCWINNT
            dfaUpdateV(system_config, sizeof(struct fu_config));
#else
            if (!(system_config->flags & CFOPTS3)) {
                read_config_options(3);
            }
            upvbtv(system_config, sizeof(struct fu_config));
#endif
        }
#ifdef GCWINNT
        stzcpy(actcode, system_config->actcode, 25);
        system_config->disflag = 0;
        if (system_config->disflag == '{') {
            regmode = 0;
#else
        stzcpy(actcod, system_config->actcod, 25);
        if (system_config->disflag == DISABLED) {
            regstt = 0;
#endif
            stzcpy(scratch_buffer, rawmsg(ATFDIS), 32);
            sprintf(large_buffer, rawmsg(ATFDRS), system_config->disdate);
        } else {
#ifdef GCWINNT
            regstat = chkact(actcode);
            if (regstat & 4) {
                shocst(version_text, "Thank you for registering!");
                append_audit_log(version_text, "Thank you for registering!");
                regmode = 3;
            } else if (!chkexp()) {
                regmode = 2;
                sprintf(scratch_buffer, "This beta expires in %d days",
                        15 - (cofdat(today()) - 7099));
                shocst(version_text, scratch_buffer);
                append_audit_log(version_text, scratch_buffer);
            } else if (system_config->demodays > 0) {
                regmode = 2;
                sprintf(scratch_buffer, rawmsg(ATFDMO1), version_text);
                sprintf(large_buffer, rawmsg(ATFDMO2), system_config->demodays);
            } else {
                regmode = 1;
                sprintf(scratch_buffer, rawmsg(ATFDMO1), version_text);
                sprintf(large_buffer, rawmsg(ATFDMOV));
#else
            regchk = chkact(bturno, actcod);
            if (regchk & ACGOOD) {
                if (!(regchk & ACEXPD) && !(regchk & ACUSRS)) {
                    regstt = 3;
                    sprintf(scratch_buffer, rawmsg(ATFRGD1), version_text);
                    sprintf(large_buffer, rawmsg(ATFRGD2));
                    if (system_config->demodays < 14) {
                        system_config->demodays = 14;
                        upvbtv(system_config, sizeof(struct fu_config));
                    }
                }
            }
            if (regstt != 3) {
                if (stricmp(version_text, system_config->version) > 0 &&
                    system_config->demodays <= 14) {
                    regstt = 2;
                    if (system_config->demodays < 3) {
                        system_config->demodays = 3;
                    }
                    stzcpy(system_config->version, version_text, 10);
                    upvbtv(system_config, sizeof(struct fu_config));
                    sprintf(scratch_buffer, rawmsg(ATFDMO1), version_text);
                    sprintf(large_buffer, rawmsg(ATFDMO2), system_config->demodays);
                } else if (system_config->demodays > 14) {
                    regstt = 0;
                    system_config->disflag = DISABLED;
                    stzcpy(system_config->disdate, "HACKED", 7);
                    upvbtv(system_config, sizeof(struct fu_config));
                    sprintf(scratch_buffer, rawmsg(ATFHCK1));
                    sprintf(large_buffer, rawmsg(ATFHCK2));
                } else if (system_config->demodays > 0) {
                    regstt = 2;
                    sprintf(scratch_buffer, rawmsg(ATFDMO1), version_text);
                    sprintf(large_buffer, rawmsg(ATFDMO2), system_config->demodays);
                } else {
                    regstt = 1;
                    sprintf(scratch_buffer, rawmsg(ATFDMO1), version_text);
                    sprintf(large_buffer, rawmsg(ATFDMOV));
                }
#endif
            }
        }
    } else {
#ifdef GCWINNT
        regmode = 2;
#else
        regstt = 2;
#endif
        system_config->demodays = 14;
        stzcpy(system_config->version, version_text, 10);
        read_config_options(0);
#ifdef GCWINNT
        dfaInsertV(system_config, sizeof(struct fu_config));
#else
        invbtv(system_config, sizeof(struct fu_config));
#endif
        sprintf(scratch_buffer, rawmsg(ATFDMO1), version_text);
        sprintf(large_buffer, rawmsg(ATFDMO2), system_config->demodays);
    }
#ifdef GCWINNT
    dfaRstBlk();
    memset(actcode, 0, 25);
    if (usrnum >= 0 && usrnum < nterms && usroff(usrnum)->usrcls > BBSPRV) {
#else
    rstbtv();
    setmem(actcod, 25, 0);
    if (inform) {
        fulog(scratch_buffer, large_buffer);
        fulog(spr("Size of MASTER = %d", sizeof(struct fu_config)), "");
    }
    if (usrnum >= 0 && usrnum < nterms && user[usrnum].class > BBSPRV) {
#endif
        prfmsg(ATFOUT, scratch_buffer, large_buffer);
        outprf(usrnum);
        clrprf();
    }
    rstmbk();
}

#ifdef GCWINNT
/*
 * Save the configuration record.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Save the configuration record.
 * No arguments; uses the host module/channel context.
 */
#endif
void save_config(void)
{
#ifdef GCWINNT

    dfaSetBlk(genbb);
    if (system_config->disflag != '{') {
#else
    setbtv(genbb);
    if (system_config->disflag != DISABLED) {
#endif
        /* (sic) Value and length are swapped; the original call clears no bytes. */
#ifdef GCWINNT
        memset(system_config->disdate, 7, 0);
#else
        setmem(system_config->disdate, 0, 7);
#endif
    }
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, system_config, 0)) {
        dfaUpdateV(system_config, sizeof(struct fu_config));
#else
    if (acqbtv(NULL, system_config, 0)) {
        upvbtv(system_config, sizeof(struct fu_config));
#endif
    } else {
#ifdef GCWINNT
        dfaInsertV(system_config, sizeof(struct fu_config));
#else
        invbtv(system_config, sizeof(struct fu_config));
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * Get a color option.
 * Message_number selects the message/screen; keybrd selects keyboard color encoding.
 */
#else
/*
 * Get a color option.
 * Message_number selects the message/screen; keybrd selects keyboard color encoding.
 */
#endif
char *read_color_option(int message_number, char keybrd)
{
#ifdef GCWINNT
    char val;
#else
    char idx;
#endif

#ifdef GCWINNT
    val =
#else
    idx =
#endif
        keybrd
            ? tokopt(message_number, color_names[0], color_names[1], color_names[2], color_names[3],
                     color_names[4], color_names[5], color_names[6], color_names[7], color_names[8],
                     color_names[9], color_names[10], color_names[11], color_names[12],
#ifdef GCWINNT
                     color_names[13], color_names[14], color_names[15], 0)
#else
                     color_names[13], color_names[14], color_names[15], NULL)
#endif
            : tokopt(message_number, color_names[0], color_names[1], color_names[2], color_names[3],
#ifdef GCWINNT
                     color_names[4], color_names[5], color_names[6], color_names[7], 0);
    return (!val ? "" : color_names[val - 1]);
#else
                     color_names[4], color_names[5], color_names[6], color_names[7], NULL);
    if (idx == 0) {
        return ("");
    }
    return (color_names[idx - 1]);
#endif
}

#ifdef GCWINNT
/*
 * Reset the colors by key to those in the message file.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Reset the colors by key to those in the message file.
 * No arguments; uses the host module/channel context.
 */
#endif
void reset_key_colors(void)
{
    int message_number;  /* Entry in the message catalog */
    int i;

    setmbk(message_block);
    stzcpy(system_config->master_male_foreground, read_color_option(MKYMF, 1), 8);
    stzcpy(system_config->master_male_background, read_color_option(MKYMB, 0), 8);
    stzcpy(system_config->master_female_foreground, read_color_option(MKYFF, 1), 8);
    stzcpy(system_config->master_female_background, read_color_option(MKYFB, 0), 8);
    message_number = KY2NM;
#ifdef GCWINNT
    i = 0;
    do {
#else
    for (i = 0; message_number < DFTMF; i++) {
#endif
        stzcpy(system_config->key_names[i], rawmsg(message_number), 16);
        message_number++;
        stzcpy(system_config->key_male_foreground[i], read_color_option(message_number, 1), 8);
        message_number++;
        stzcpy(system_config->key_male_background[i], read_color_option(message_number, 0), 8);
        message_number++;
        stzcpy(system_config->key_female_foreground[i], read_color_option(message_number, 1), 8);
        message_number++;
        stzcpy(system_config->key_female_background[i], read_color_option(message_number, 0), 8);
        message_number++;
#ifdef GCWINNT
        i++;
    } while (message_number < DFTMF);
#else
    }
#endif
    stzcpy(system_config->default_male_foreground, read_color_option(DFTMF, 1), 8);
    stzcpy(system_config->default_male_background, read_color_option(DFTMB, 0), 8);
    stzcpy(system_config->default_female_foreground, read_color_option(DFTFF, 1), 8);
    stzcpy(system_config->default_female_background, read_color_option(DFTFB, 0), 8);
    save_config();
#ifdef GCWINNT
    shocst("FU: Colors By KEY reset!", "");
    append_audit_log("FU: Colors By KEY reset!", "");
#else
    fulog("FU: Colors By KEY reset!", "");
#endif
    rstmbk();
}

#ifdef GCWINNT
/*
 * Get a channel's volatile FU Globals data.
 * User_number selects the host channel.
 */
#else
/*
 * Get a channel's volatile FU Globals data.
 * User_number selects the host channel.
 */
#endif
struct fu_user *channel_user(int user_number)
{
#ifdef GCWINNT

#endif
    return (ptrblok(user_storage, user_number));
}

#ifdef GCWINNT
/*
 * Load a user's settings, creating them if asked to.
 * Uid identifies the user; ptr points to the user record; create permits a new settings record.
 */
void load_user_settings(char *uid, struct fu_user *ptr, char create)
#else
/*
 * Load a user's settings, creating them if asked to.
 * Userid identifies the user; ptr points to the user record; create permits a new settings
 * record.
 */
void load_user_settings(char *userid, struct fu_user *ptr, char create)
#endif
{
#ifdef GCWINNT
    char isnew;
#endif
    char found;
#ifndef GCWINNT
    char update;
#endif

#ifdef GCWINNT
    isnew = 0;
    dfaSetBlk(settings_db);
    memset(settings_record, 0, sizeof(struct fu_settings));
    memset(ptr, 0, sizeof(struct fu_user));
#else
    update = 0;
    setbtv(settings_db);
    setmem(settings_record, sizeof(struct fu_settings), 0);
    setmem(ptr, sizeof(struct fu_user), 0);
#endif
    ptr->saved_state = ptr->saved_substate = ptr->module_state = -1;
#ifdef GCWINNT
    found = dfaAcqEQ(settings_record, uid, 0);
#else
    found = acqbtv(settings_record, userid, 0);
#endif
    if (!found && create) {
        found = 1;
#ifdef GCWINNT
        stzcpy(settings_record->userid, uid, 30);
#else
        stzcpy(settings_record->userid, userid, 30);
#endif
        settings_record->last_used = now();
#ifdef GCWINNT
        stzcpy(settings_record->nickname, uid, 50);
#else
        stzcpy(settings_record->nickname, userid, 50);
#endif
        stzcpy(settings_record->tagline, "<NONE SET>", 50);
        stzcpy(settings_record->logon_message, system_config->default_logon_message, 75);
        stzcpy(settings_record->logoff_message, system_config->default_logoff_message, 75);
        settings_record->flags |= UR_SPARE | UR_ALTGO | UR_PERKEY | UR_CLSKEY;
        if (system_config->flags & CF_LULON) {
            settings_record->flags |= UR_LUL;
        }
        if (system_config->flags & CF_LONON) {
            settings_record->flags |= UR_LONON;
        }
        if (system_config->flags & CF_LOFON) {
            settings_record->flags |= UR_LOFON;
        }
        if (system_config->flags & CF_BSYON) {
            settings_record->flags |= UR_AUTBSY;
        }
        if (system_config->flags & CF_INVON) {
            settings_record->flags |= UR_AUTINV;
        }
        if (!(system_config->flags & CF_AUDON)) {
            settings_record->flags |= UR_NOAUD;
        }
        settings_record->afk_minutes = system_config->afk_minutes;
#ifdef GCWINNT
        dfaInsert(settings_record);
#else
        insbtv(settings_record);
#endif
    }
#ifdef GCWINNT
    if (found && system_config->default_logon_message[0] && !settings_record->logon_message[0]) {
        isnew = 1;
#else
    if (found && system_config->default_logon_message[0] &&
        settings_record->logon_message[0] == '\0') {
        update = 1;
#endif
        stzcpy(settings_record->logon_message, system_config->default_logon_message, 75);
    } else if (found && system_config->default_logoff_message[0] &&
#ifdef GCWINNT
               !settings_record->logoff_message[0]) {
        isnew = 1;
#else
               settings_record->logoff_message[0] == '\0') {
        update = 1;
#endif
        stzcpy(settings_record->logoff_message, system_config->default_logoff_message, 75);
    }
#ifdef GCWINNT
    if (isnew) {
        dfaUpdate(settings_record);
#else
    if (update) {
        updbtv(settings_record);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    if (found) {
#ifdef GCWINNT
        stzcpy(ptr->userid, settings_record->userid, 30);
#else
        stzcpy(ptr, settings_record->userid, 30);
#endif
        ptr->last_used = settings_record->last_used;
        stzcpy(ptr->nickname, settings_record->nickname, 50);
        stzcpy(ptr->tagline, settings_record->tagline, 50);
        ptr->audit_style = settings_record->audit_style;
        stzcpy(ptr->last_page_user, settings_record->last_page_user, 30);
        ptr->waiting_fugrams = settings_record->waiting_fugrams;
        ptr->page_forward_mode = settings_record->page_forward_mode;
        ptr->suspension_date = settings_record->suspension_date;
        ptr->suspension_time = settings_record->suspension_time;
        ptr->afk_minutes = settings_record->afk_minutes;
#ifdef GCWINNT
        if (!ptr->afk_minutes) {
#else
        if (ptr->afk_minutes == 0) {
#endif
            ptr->afk_minutes = system_config->afk_minutes;
        }
        if (settings_record->flags & UR_LONON) {
            ptr->flags |= UF_LONON;
        }
        if (settings_record->flags & UR_LOFON) {
            ptr->flags |= UF_LOFON;
        }
        if (settings_record->flags & UR_LONPRV) {
            ptr->flags |= UF_LONPRV;
        }
        if (settings_record->flags & UR_LOFPRV) {
            ptr->flags |= UF_LOFPRV;
        }
        if (settings_record->flags & UR_LUL) {
            ptr->flags |= UF_LUL;
        }
        if (settings_record->flags & UR_SPARE) {
            ptr->flags |= UF_SPARE;
        }
        if (settings_record->flags & UR_AUTBSY) {
            ptr->flags |= UF_AUTBSY;
        }
        if (settings_record->flags & UR_ALTGO) {
            ptr->flags |= UF_ALTGO;
        }
        if (settings_record->flags & UR_NOAUD) {
            ptr->flags |= UF_NOAUD;
        }
        if (settings_record->flags & UR_NOFUGS) {
            ptr->flags |= UF_NOFUGS;
        }
        if (settings_record->flags & UR_PERKEY) {
            ptr->flags |= UF_PERKEY;
        }
        if (settings_record->flags & UR_CLSKEY) {
            ptr->flags |= UF_CLSKEY;
        }
        if (settings_record->flags & UR_NOPICS) {
            ptr->flags |= UF_NOPICS;
        }
        if (settings_record->flags & UR_AUTINV) {
            ptr->flags |= UF_AUTINV;
        }
        ptr->flags |= UF_LOADED;
        ptr->saved_state = ptr->saved_substate = ptr->module_state = -1;
#ifdef GCWINNT
        dfaSetBlk(macros_db);
        memset(macro_record, 0, sizeof(struct fu_macro));
        if (dfaAcqEQ(macro_record, uid, 0)) {
#else
        setbtv(macros_db);
        setmem(macro_record, sizeof(struct fu_macro), 0);
        if (acqbtv(macro_record, userid, 0)) {
#endif
            memcpy(ptr->macro_names, macro_record->name, 120);
        }
#ifdef GCWINNT
        dfaRstBlk();
#else
        rstbtv();
#endif
    }
}

#ifdef GCWINNT
/*
 * Stop whatever a user was doing in FU Globals.
 * Ptr points to the user record.
 */
#else
/*
 * Stop whatever a user was doing in FU Globals.
 * Ptr points to the user record.
 */
#endif
void clear_user_activity(struct fu_user *ptr)
{
#ifdef GCWINNT
    int savusn;  /* Channel to restore after switching users */
#else
    int savchn;  /* Channel to restore on return */
#endif

    switch (ptr->module_state) {
#ifdef GCWINNT
    default:
        return;
#endif
    case AVIEW:
    case BVIEW:
    case ATYPE:
    case BTYPE:
    case DODIR:
#ifdef GCWINNT
        if (onsysn(ptr->userid, 1)) {
            savusn = usrnum;
#else
        if (onsysn(ptr, 1)) {
            savchn = usrnum;
#endif
            curusr(othusn);
            restore_user_state(current_user, -1);
#ifdef GCWINNT
            curusr(savusn);
#else
            curusr(savchn);
#endif
        }
        break;
    }
}

#ifdef GCWINNT
/*
 * Save a user's settings, and record the call if logging off.
 * Ptr points to the user record; logon_message supplies the logon text; logoff_message supplies
 * the logoff text; rsn supplies the reason; logoff also records the completed call.
 */
#else
/*
 * Save a user's settings, and record the call if logging off.
 * Ptr points to the user record; logon_message supplies the logon text; logoff_message supplies
 * the logoff text; rsn supplies the reason; logoff also records the completed call.
 */
#endif
void save_user_settings(struct fu_user *ptr, char *logon_message, char *logoff_message, char *rsn,
                        char logoff)
{
#ifdef GCWINNT

#endif
    if (logoff) {
        clear_user_activity(ptr);
        ptr->last_used = now();
    }
#ifdef GCWINNT
    dfaSetBlk(settings_db);
    memset(settings_record, 0, sizeof(struct fu_settings));
    if (dfaAcqEQ(settings_record, ptr, 0)) {
#else
    setbtv(settings_db);
    setmem(settings_record, sizeof(struct fu_settings), 0);
    if (acqbtv(settings_record, ptr, 0)) {
#endif
        settings_record->last_used = ptr->last_used;
        stzcpy(settings_record->nickname, ptr->nickname, 50);
        stzcpy(settings_record->tagline, ptr->tagline, 50);
        settings_record->audit_style = ptr->audit_style;
        stzcpy(settings_record->last_page_user, ptr->last_page_user, 30);
        settings_record->waiting_fugrams = ptr->waiting_fugrams;
        settings_record->page_forward_mode = ptr->page_forward_mode;
        settings_record->suspension_date = ptr->suspension_date;
        settings_record->suspension_time = ptr->suspension_time;
        settings_record->afk_minutes = ptr->afk_minutes;
#ifdef GCWINNT
        if (logon_message) {
#else
        if (logon_message != NULL) {
#endif
            stzcpy(settings_record->logon_message, logon_message, 75);
        }
#ifdef GCWINNT
        if (logoff_message) {
#else
        if (logoff_message != NULL) {
#endif
            stzcpy(settings_record->logoff_message, logoff_message, 75);
        }
#ifdef GCWINNT
        if (rsn) {
#else
        if (rsn != NULL) {
#endif
            stzcpy(settings_record->suspension_reason, rsn, 50);
        }
#ifdef GCWINNT
        settings_record->flags = 0;
#else
        settings_record->flags = 0L;
#endif
        if (ptr->flags & UF_LONON) {
            settings_record->flags |= UR_LONON;
        }
        if (ptr->flags & UF_LOFON) {
            settings_record->flags |= UR_LOFON;
        }
        if (ptr->flags & UF_LONPRV) {
            settings_record->flags |= UR_LONPRV;
        }
        if (ptr->flags & UF_LOFPRV) {
            settings_record->flags |= UR_LOFPRV;
        }
        if (ptr->flags & UF_LUL) {
            settings_record->flags |= UR_LUL;
        }
        if (ptr->flags & UF_SPARE) {
            settings_record->flags |= UR_SPARE;
        }
        if (ptr->flags & UF_AUTBSY) {
            settings_record->flags |= UR_AUTBSY;
        }
        if (ptr->flags & UF_ALTGO) {
            settings_record->flags |= UR_ALTGO;
        }
        if (ptr->flags & UF_NOAUD) {
            settings_record->flags |= UR_NOAUD;
        }
        if (ptr->flags & UF_NOFUGS) {
            settings_record->flags |= UR_NOFUGS;
        }
        if (ptr->flags & UF_PERKEY) {
            settings_record->flags |= UR_PERKEY;
        }
        if (ptr->flags & UF_CLSKEY) {
            settings_record->flags |= UR_CLSKEY;
        }
        if (ptr->flags & UF_NOPICS) {
            settings_record->flags |= UR_NOPICS;
        }
        if (ptr->flags & UF_AUTINV) {
            settings_record->flags |= UR_AUTINV;
        }
#ifdef GCWINNT
        dfaUpdate(settings_record);
#else
        updbtv(settings_record);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    if (logoff) {
        notify_logon_logoff(ptr, LOFMSG, ptr->flags & UF_WASINV ? 1 : 0);
        if ((system_config->flags & CF_RCTMAST || !(ptr->flags & UF_MASTER)) && ptr->work[0]) {
#ifdef GCWINNT
            dfaSetBlk(recent_callers_db);
            memset(rctrec, 0, sizeof(struct fu_recent_caller));
#else
            setbtv(recent_callers_db);
            setmem(recent_callers_db->data, sizeof(struct fu_recent_caller), 0);
#endif
            last_recent_number++;
#ifdef GCWINNT
            rctrec->num = last_recent_number;
            rctrec->logon_time = ptr->logon_time;
            rctrec->logon_date = ptr->logon_date;
            rctrec->loftim = now();
            rctrec->lofdat = today();
            stzcpy(rctrec->userid, ptr->userid, 30);
            stzcpy(rctrec->cls, ptr->work, 16);
            stzcpy(rctrec->color, ptr->sender_id, 14);
            dfaInsert(rctrec);
            if (last_recent_number - first_recent_number >= system_config->max_recent_callers &&
                dfaAcqEQ(NULL, &first_recent_number, 0)) {
                dfaDelete();
#else
            RCTREC->num = last_recent_number;
            RCTREC->logon_time = ptr->logon_time;
            RCTREC->logon_date = ptr->logon_date;
            RCTREC->loftim = now();
            RCTREC->lofdat = today();
            stzcpy(RCTREC->userid, ptr->userid, 30);
            stzcpy(RCTREC->class, ptr->work, 16);
            stzcpy(RCTREC->color, ptr->sender_id, 14);
            insbtv(recent_callers_db->data);
            if ((long)system_config->max_recent_callers <=
                    last_recent_number - first_recent_number &&
                acqbtv(NULL, &first_recent_number, 0)) {
                delbtv();
#endif
                first_recent_number++;
            }
#ifdef GCWINNT
            dfaRstBlk();
#else
            rstbtv();
#endif
        }
#ifdef GCWINNT
        if (ptr->fb) {
            galfree(ptr->fb);
#else
        if (ptr->fb != NULL) {
            free(ptr->fb);
#endif
        }
#ifdef GCWINNT
        memset(ptr, 0, sizeof(struct fu_user));
#else
        setmem(ptr, sizeof(struct fu_user), 0);
#endif
        ptr->saved_state = ptr->saved_substate = ptr->module_state = -1;
    }
}

#ifdef GCWINNT
/*
 * Point to a user, on-line or not: >0 on-line, 0 not, -1 error.
 * Uid identifies the user; see_invisible permits invisible-user matches.
 */
int select_user(char *uid, char see_invisible)
#else
/*
 * Point to a user, on-line or not: >0 on-line, 0 not, -1 error.
 * Userid identifies the user; create permits a new settings record.
 */
int select_user(char *userid, char create)
#endif
{
#ifdef GCWINNT
    int  result;
#else
    int  online;
#endif
    char found;

#ifdef GCWINNT
    result = onsysn(uid, 1);
    if (!result) {
        dfaSetBlk(accbb);
#else
    online = onsysn(userid, 1);
    if (online == 0) {
        setbtv(accbb);
#endif
        othuap = temporary_account;
#ifdef GCWINNT
        memset(othuap, 0, sizeof(struct usracc));
        found = dfaAcqEQ(othuap, uid, 0);
        dfaRstBlk();
#else
        setmem(othuap, sizeof(struct usracc), 0);
        found = acqbtv(othuap, userid, 0);
        rstbtv();
#endif
        if (!found) {
#ifdef GCWINNT
            prf("\rERROR: BBS User Record information missing for %s!\r", uid);
            result = -1;
#else
            prf("\rERROR: BBS User Record information missing for %s!\r", userid);
            online = -1;
#endif
        } else {
            other_user = temporary_user;
#ifdef GCWINNT
            load_user_settings(uid, other_user, see_invisible);
#else
            load_user_settings(userid, temporary_user, create);
#endif
        }
    } else {
        other_user = channel_user(othusn);
        if (othusp->flags & INVISB && !haskey(system_config->see_invisible_key)) {
#ifdef GCWINNT
            result = 0;
#else
            online = 0;
#endif
        }
    }
#ifdef GCWINNT
    return (result);
#else
    return (online);
#endif
}

#ifdef GCWINNT
/*
 * _FUMKEY_ pseudokey: who has the master key.
 * User_number selects the host channel; lock names the requested key.
 */
int has_master_key(int user_number, const char *lock)
#else
/*
 * _FUMKEY_ pseudokey: who has the master key.
 * User_number selects the host channel; lock names the requested key.
 */
int has_master_key(int user_number, char *lock)
#endif
{
#ifdef GCWINNT
    char typ;
#else
    char type;
#endif

#ifdef GCWINNT
    sscanf(strupr((char *)lock), "_FUMKEY_%c", &typ);
    switch (typ) {
#else
    sscanf(strupr(lock), "_FUMKEY_%c", &type);
    switch (type) {
#endif
    case 'P':
#ifdef GCWINNT
        return (uacoff(user_number)->flags & HASMST ? 1 : 0);
#else
        if (uacoff(user_number)->flags & HASMST) {
            return (1);
        }
        return (0);
#endif
    case 'L':
#ifdef GCWINNT
        return (usroff(user_number)->flags & MASTER ? 1 : 0);
#else
        if (user[user_number].flags & MASTER) {
            return (1);
        }
        return (0);
#endif
    case 'B':
#ifdef GCWINNT
        return (uacoff(user_number)->flags & HASMST && usroff(user_number)->flags & MASTER ? 1 : 0);
#else
        if (uacoff(user_number)->flags & HASMST && user[user_number].flags & MASTER) {
            return (1);
        }
        return (0);
#endif
    default:
#ifdef GCWINNT
        return (usroff(user_number)->flags & MASTER || uacoff(user_number)->flags & HASMST ? 1 : 0);
#else
        if (user[user_number].flags & MASTER || uacoff(user_number)->flags & HASMST) {
            return (1);
        }
        return (0);
#endif
    }
#ifndef GCWINNT
    return (0);
#endif
}

#ifdef GCWINNT
/*
 * _NOT_ pseudokey: who doesn't have some other key.
 * User_number selects the host channel; lock names the requested key.
 */
int lacks_key(int user_number, const char *lock)
#else
/*
 * _NOT_ pseudokey: who doesn't have some other key.
 * User_number selects the host channel; lock names the requested key.
 */
int lacks_key(int user_number, char *lock)
#endif
{
    char key[16];

    sscanf(lock, "_NOT_%s", key);
#ifdef GCWINNT
    return (!(usroff(user_number)->flags & MASTER) &&
                    gen_haskey(key, user_number, usroff(user_number))
                ? 0
                : 1);
#else
    if (!(user[user_number].flags & MASTER) && gen_haskey(key, user_number, user + user_number)) {
        return (0);
    }
    return (1);
#endif
}

#ifdef GCWINNT
/*
 * _FU_AFK pseudokey: who is AFK.
 * User_number selects the host channel; lock names the requested key.
 */
int is_away_key(int user_number, const char *lock)
#else
/*
 * _FU_AFK pseudokey: who is AFK.
 * User_number selects the host channel; lock names the requested key.
 */
int is_away_key(int user_number, char *lock)
#endif
{
#ifdef GCWINNT
    /* (sic) lock is compared with itself */
    return (lock == lock && channel_user(user_number)->flags & UF_AFK ? 1 : 0);
#else
    if (lock == lock /* (sic) Preserve the original self-comparison. */ &&
        channel_user(user_number)->flags & UF_AFK) {
        return (1);
    }
    return (0);
#endif
}

#ifdef GCWINNT
/*
 * _FU_BBSPRV pseudokey: who is on a private channel.
 * User_number selects the host channel; lock names the requested key.
 */
int is_private_key(int user_number, const char *lock)
#else
/*
 * _FU_BBSPRV pseudokey: who is on a private channel.
 * User_number selects the host channel; lock names the requested key.
 */
int is_private_key(int user_number, char *lock)
#endif
{
#ifdef GCWINNT
    /* (sic) lock is compared with itself */
    return (lock == lock && usroff(user_number)->usrcls == BBSPRV ? 1 : 0);
#else
    if (lock == lock /* (sic) Preserve the original self-comparison. */ &&
        user[user_number].class == BBSPRV) {
        return (1);
    }
    return (0);
#endif
}

#ifdef GCWINNT
/*
 * Wrap one long line of text at spaces.
 * Str supplies the input text.
 */
#else
/*
 * Wrap one long line of text at spaces.
 * Str supplies the input text.
 */
#endif
char *wrap_text_line(char *str)
{
#ifdef GCWINNT
    int   cnt;
#else
    int   col;
#endif
    char *ptr;
#ifdef GCWINNT
    char *spc;
    char *lin;
#else
    char *lastsp;
    char *linbgn;
#endif

#ifdef GCWINNT
    cnt = 0;
#else
    col = 0;
#endif
    ptr = str;
#ifdef GCWINNT
    spc = str;
    lin = str;
    while (strlen(lin) > 70) {
#else
    lastsp = str;
    linbgn = str;
    while (strlen(linbgn) > 70) {
#endif
        while (*ptr && *ptr != ' ') {
            ptr++;
#ifdef GCWINNT
            cnt++;
#else
            col++;
#endif
        }
#ifdef GCWINNT
        if (cnt > 75) {
            lin = spc;
            *spc = '\r';
            cnt = 0;
#else
        if (col > 75) {
            linbgn = lastsp;
            *lastsp = 13;
            col = 0;
#endif
        }
        if (*ptr == ' ') {
#ifdef GCWINNT
            spc = ptr;
#else
            lastsp = ptr;
#endif
            ptr++;
#ifdef GCWINNT
            cnt++;
#else
            col++;
#endif
        }
#ifdef GCWINNT
        if (!*ptr) {
#else
        if (*ptr == '\0') {
#endif
            break;
        }
    }
    return (str);
}

#ifdef GCWINNT
/*
 * Cut the last word off a string, or cut it to length.
 * Str supplies the input text; ncut sets the cut length.
 */
#else
/*
 * Cut the last word off a string, or cut it to length.
 * Str supplies the input text; ncut sets the cut length.
 */
#endif
void trim_last_word(char *str, int ncut)
{
#ifdef GCWINNT
    int len;
#else
    char *lstwrd;
    int   len;
#endif

    len = strlen(str);
    if (len > ncut) {
        for (;;) {
            if (len > 0 && len <= ncut && str[len] == ' ') {
#ifdef GCWINNT
                while (str[len] == ' ' && len) {
#else
                while (str[len] == ' ' && len != 0) {
#endif
                    len--;
                }
                if (str[len] != ':') {
                    len++;
                }
#ifdef GCWINNT
                str[len] = 0;
                return;
#else
                str[len] = '\0';
                break;
#endif
            }
            if (len < 1) {
#ifdef GCWINNT
                *str = 0;
                return;
#else
                str[0] = '\0';
                break;
#endif
            }
            len--;
        }
#ifdef GCWINNT
    }
    *lastwd(str) = 0;
    unpad(str);
    len = strlen(str);
    if (len && str[len - 1] == ':') {
        str[len - 1] = 0;
#else
    } else {
        lstwrd = lastwd(str);
        *lstwrd = '\0';
        unpad(str);
        len = strlen(str);
        if (len != 0 && str[len - 1] == ':') {
            str[len - 1] = '\0';
        }
#endif
    }
}

#ifdef GCWINNT
/*
 * Find an on-line user by partial User-ID, "!" none "+" many.
 * Str supplies the input text; app limits the module search; see_invisible permits invisible-
 * user matches.
 */
#else
/*
 * Find an on-line user by partial User-ID, "!" none "+" many.
 * Str supplies the input text; app limits the module search; see_invisible permits invisible-
 * user matches.
 */
#endif
char *find_online_user(char *str, char *app, char see_invisible)
{
#ifdef GCWINNT
    int  nmatch;
    int  user_number;  /* Host channel for the selected user */
    char uidbuf[32];
#else
    int  i;
    int  count;
#endif
    int  match;
#ifndef GCWINNT
    char userid[30];  /* Account identifier */
#endif

#ifdef GCWINNT
    nmatch = 0;
    for (user_number = 0; user_number < nterms; user_number++) {
        if (usroff(user_number)->usrcls > BBSPRV) {
            if ((!(usroff(user_number)->flags & INVISB) || see_invisible)) {
                stzcpy(uidbuf, uacoff(user_number)->userid, 30);
                if (sameto(str, uidbuf) &&
                    (!*app || sameas(app, module[usroff(user_number)->state]->descrp))) {
                    if (sameas(str, uidbuf)) {
                        return (spr("%s", uidbuf));
                    }
                    nmatch++;
                    match = user_number;
#else
    count = 0;
    for (i = 0; i < nterms; i++) {
        if (user[i].class > BBSPRV && (!(user[i].flags & INVISB) || see_invisible)) {
            stzcpy(userid, uacoff(i), 30);
            if (sameto(str, userid) &&
                (*app == '\0' || sameas(app, module[user[i].state]->descrp))) {
                if (sameas(str, userid)) {
                    return (spr("%s", userid));
#endif
                }
#ifndef GCWINNT
                count++;
                match = i;
#endif
            }
        }
    }
#ifdef GCWINNT
    if (!nmatch) {
#else
    if (count == 0) {
#endif
        return ("!");
#ifdef GCWINNT
    } else if (nmatch > 1) {
#else
    }
    if (count > 1) {
#endif
        return ("+");
    }
#ifdef GCWINNT
    return (uacoff(match)->userid);
#else
    return (uacoff(match));
#endif
}

#ifdef GCWINNT
/*
 * Find any user by partial User-ID, "!" none "+" many.
 * Str supplies the input text.
 */
#else
/*
 * Find any user by partial User-ID, "!" none "+" many.
 * Str supplies the input text.
 */
#endif
char *find_account(char *str)
{
#ifdef GCWINNT
    int result;
#else
    int rc;
#endif

#ifdef GCWINNT
    result = hdluid(str);
    switch (result) {
#else
    rc = hdluid(str);
    switch (rc) {
#endif
    case -2:
        hdluid("y");
        clrprf();
    case 0:
        return (uidxrf.userid);
    case -1:
#ifdef GCWINNT
        result = hdluid("1");
#else
        rc = hdluid("1");
#endif
        clrprf();
#ifdef GCWINNT
        if (!result) {
#else
        if (rc == 0) {
#endif
            if (sameas(uidxrf.userid, str)) {
                return (uidxrf.userid);
#ifdef GCWINNT
            }
            hdluid(str);
        } else {
            if (result == -2) {
                hdluid("n");
#else
            } else {
#endif
                hdluid(str);
#ifdef GCWINNT
                return ("!");
#else
                break;
#endif
            }
#ifndef GCWINNT
        } else if (rc == -2) {
            hdluid("n");
#endif
            hdluid(str);
#ifndef GCWINNT
            return ("!");
#endif
        }
#ifndef GCWINNT
        hdluid(str);
#endif
        break;
    }
    return ("+");
}

#ifdef GCWINNT
/*
 * Take a User-ID off the front of a string.
 * Str supplies the input text; pos receives the consumed character count; app limits the module
 * search; online restricts matches to online users; see_invisible permits invisible-user
 * matches.
 */
char *parse_user_id(char *str, int *pos, char *app, char online, char see_invisible)
#else
/*
 * Take a User-ID off the front of a string.
 * Str supplies the input text; pos receives the consumed character count; app limits the module
 * search; see_invisible permits invisible-user matches; online restricts matches to online
 * users.
 */
char *parse_user_id(char *str, int *pos, char *app, char see_invisible, char online)
#endif
{
#ifdef GCWINNT
    char  buf[256];
    char  uid[32];
    char *end;
#else
    char *ptr;
#endif
    char  more;
#ifndef GCWINNT
    char  buf[256];
    char  userid[30];  /* Account identifier */
#endif

    more = 1;
    stzcpy(buf, str, 256);
    if (buf[0] == '"') {
#ifdef GCWINNT
        end = strchr(&buf[1], '"');
        if (end) {
            *end = 0;
            end++;
            while (*end == ' ') {
                end++;
            }
            *pos = end - buf;
            stzcpy(uid, find_account(&buf[1]), 30);
            return (spr("%s", uid));
        }
        *pos = 0;
        return ("*");
    }
    if (strlen(buf) > 29) {
        trim_last_word(buf, 29);
    }
    if (see_invisible) {
        stzcpy(uid, find_online_user(buf, app, online), 30);
    } else {
        stzcpy(uid, find_account(buf), 30);
    }
    if (strlen(uid) > 1) {
        more = 0;
    }
    while (more) {
        trim_last_word(buf, 29);
        if (strlen(buf) > 0) {
            if (see_invisible) {
                stzcpy(uid, find_online_user(buf, app, online), 30);
            } else {
                stzcpy(uid, find_account(buf), 30);
            }
            if (strlen(uid) > 1) {
                more = 0;
            }
#else
        ptr = strchr(&buf[1], '"');
        if (ptr != NULL) {
            *ptr = '\0';
            do {
                ptr++;
            } while (*ptr == ' ');
            *pos = ptr - buf;
            stzcpy(userid, find_account(&buf[1]), 30);
#endif
        } else {
#ifndef GCWINNT
            *pos = 0;
            return ("*");
        }
    } else {
        if (strlen(buf) > 29) {
            trim_last_word(buf, 29);
        }
        if (online) {
            stzcpy(userid, find_online_user(buf, app, see_invisible), 30);
        } else {
            stzcpy(userid, find_account(buf), 30);
        }
        if (strlen(userid) > 1) {
#endif
            more = 0;
        }
#ifdef GCWINNT
    }
    if (strlen(uid) > 1) {
        for (end = buf + strlen(buf); end > buf && !sameto(buf, uid); end--) {
            *end = 0;
        }
        end = strstr(str, buf);
        if (end) {
            end += strlen(buf);
            if (*end == ':') {
                end++;
#else
        while (more) {
            trim_last_word(buf, 29);
            if (strlen(buf) > 0) {
                if (online) {
                    stzcpy(userid, find_online_user(buf, app, see_invisible), 30);
                } else {
                    stzcpy(userid, find_account(buf), 30);
                }
                if (strlen(userid) > 1) {
                    more = 0;
                }
            } else {
                more = 0;
#endif
            }
#ifdef GCWINNT
            while (*end == ' ') {
                end++;
            }
            *pos = end - str;
        } else {
            *pos = strlen(buf);
#endif
        }
#ifdef GCWINNT
        return (spr("%s", uid));
    }
    *pos = 0;
    return (spr("%s", uid));
}

/*
 * Audit trail announcement to on-line sysops.
 * Str supplies the input text.
 */
void notify_sysops(char *str)
{
    int             savusn;  /* Channel to restore after switching users */
    struct user    *savusp;  /* User state pointer to restore */
    struct fu_user *savfuo;  /* FU Globals context to restore */
    char            sty;

    if (regmode < 2) {
        previous_notify_handler(str);
        return;
    }
    savusn = othusn;
    savusp = othusp;
    savfuo = other_user;
    audit_text = str;
    memmove(large_buffer, notification_buffer, 8072);
    xlttxv(large_buffer, 1024);
    xlttxv(large_buffer + 1024, 1024);
    xlttxv(large_buffer + 2048, 1024);
    audit_text = NULL;
    for (othusn = 0, othusp = usroff(0); othusn < nterms; othusn++, othusp++) {
        other_user = channel_user(othusn);
        if (othusp->usrcls > BBSPRV && !(other_user->flags & UF_NOAUD) &&
            othkey(system_config->audit_key) && !(othusp->flags & NOINJO) &&
            !(othusp->flags & BYEBYE) && (usrnum != othusn || status != 241)) {
            sty = other_user->audit_style < 3 ? other_user->audit_style : 0;
            btuxmt(othusn, large_buffer + sty * 1024);
            btuoes(othusn, 1);
            othusp->flags |= INJOIP;
#else
        if (strlen(userid) > 1) {
            ptr = buf + strlen(buf);
            while (buf < ptr && !sameto(buf, userid)) {
                *ptr = '\0';
                ptr--;
            }
            ptr = strstr(str, buf);
            if (ptr != NULL) {
                ptr += strlen(buf);
                if (*ptr == ':') {
                    ptr++;
                }
                while (*ptr == ' ') {
                    ptr++;
                }
                *pos = ptr - str;
            } else {
                *pos = strlen(buf);
            }
        } else {
            *pos = 0;
#endif
        }
    }
#ifdef GCWINNT
    othusn = savusn;
    othusp = savusp;
    other_user = savfuo;
#else
    return (spr("%s", userid));
#endif
}

#ifdef GCWINNT
/*
 * Save a user's state before FU Globals takes over.
 * Ptr points to the user record; usp points to host channel state; message_number selects the
 * message/screen.
 */
#else
/*
 * Audit trail announcement to on-line sysops.
 * Str supplies the input text.
 */
void notify_sysops(char *str)
{
    char            style;
    int             savusn;  /* Channel to restore after switching users */
    struct user    *savusp;  /* User state pointer to restore */
    struct fu_user *saved_user;  /* User context to restore */

    if (regstt < 2) {
        (*previous_notify_handler)(str);
    } else {
        savusn = othusn;
        savusp = othusp;
        saved_user = other_user;
        audit_text = str;
        movmem(notification_buffer, large_buffer, 3072);
        xlttxv(large_buffer, 1024);
        xlttxv(large_buffer + 1024, 1024);
        xlttxv(large_buffer + 2048, 1024);
        audit_text = NULL;
        othusn = 0;
        othusp = user;
        while (othusn < nterms) {
            other_user = channel_user(othusn);
            if (othusp->class > BBSPRV && !(other_user->flags & UF_NOAUD) &&
                othkey(system_config->audit_key) && !(othusp->flags & NOINJO) &&
                !(othusp->flags & BYEBYE) && (usrnum != othusn || status != RELOG)) {
                style = other_user->audit_style < 3 ? other_user->audit_style : 0;
                btuxmt(othusn, large_buffer + style * 1024);
                btuoes(othusn, 1);
                othusp->flags |= INJOIP;
            }
            othusn++;
            othusp++;
        }
        othusn = savusn;
        othusp = savusp;
        other_user = saved_user;
    }
}

/*
 * Save a user's state before FU Globals takes over.
 * Ptr points to the user record; usp points to host channel state; message_number selects the
 * message/screen.
 */
#endif
int save_user_state(struct fu_user *ptr, struct user *usp, int message_number)
{
#ifdef GCWINNT

    if ((usp->usrcls != SUPLON || ptr->flags & UF_LOADED) && !(ptr->flags & UF_PAUSED) &&
#else
    if ((usp->class != SUPLON || ptr->flags & UF_LOADED) && !(ptr->flags & UF_PAUSED) &&
#endif
        ptr->saved_state == -1 && ptr->saved_substate == -1 && ptr->module_state == -1) {
        ptr->saved_state = usp->state;
        ptr->saved_substate = usp->substt;
        prfmsg(ptr->module_state = message_number);
        return (1);
    }
    return (0);
}

#ifdef GCWINNT
/*
 * Restore a user's state.
 * Ptr points to the user record; message_number selects the message/screen.
 */
#else
/*
 * Restore a user's state.
 * Ptr points to the user record; message_number selects the message/screen.
 */
#endif
void restore_user_state(struct fu_user *ptr, int message_number)
{
#ifdef GCWINNT

#endif
    if (ptr->saved_state > -1 && ptr->module_state > -1) {
        usrptr->state = ptr->saved_state;
        usrptr->substt = ptr->saved_substate;
        echon();
        if (message_number >= 0) {
            prfmsg(message_number);
            outprf(usrnum);
            clrprf();
        }
    }
    ptr->saved_state = ptr->saved_substate = ptr->module_state = -1;
}

#ifdef GCWINNT
/*
 * Logon handler.
 * No arguments; uses the host module/channel context.
 */
short handle_logon(void)
#else
/*
 * Logon handler.
 * No arguments; uses the host module/channel context.
 */
int handle_logon(void)
#endif
{
#ifdef GCWINNT
    int nfound;
#else
    int waiting_fugrams;
#endif
    int nnew;

#ifdef GCWINNT
    nfound = 0;
#else
    waiting_fugrams = 0;
#endif
    nnew = 0;
    setmbk(message_block);
    current_user = channel_user(usrnum);
    if (!(current_user->flags & UF_LOADED)) {
        load_user_settings(usaptr->userid, current_user, 1);
        current_user->logon_time = now();
        current_user->logon_date = today();
#ifdef GCWINNT
        if (usrptr->flags & MASTER && system_config->flags & CF_MKEYINV ||
            !(usrptr->flags & MASTER) && haskey(system_config->logon_invisible_key)) {
#else
        if ((usrptr->flags & MASTER && system_config->flags & CF_MKEYINV) ||
            (!(usrptr->flags & MASTER) && haskey(system_config->logon_invisible_key))) {
#endif
            usrptr->flags |= INVISB;
        }
        if (user_is_suspended(current_user, NULL, NULL)) {
            prfmsg(settings_record->suspension_reason[0] ? SRMSGAA : SSMSGAA,
                   ncdate(current_user->suspension_date), nctime(current_user->suspension_time),
                   settings_record->suspension_reason);
            outprf(usrnum);
            tvar_fuu_seeya();
        } else {
            notify_logon_logoff(current_user, LONMSG, usrptr->flags & INVISB ? 1 : 0);
        }
    }
    if (current_user->flags2 & UF2_HANGUP) {
        rstmbk();
        return (1);
    }
#ifdef GCWINNT
    if (current_user->module_state != -1 && current_user->module_state != LONLH && usrptr->substt) {
#else
    if (current_user->module_state != -1 && current_user->module_state != LONLH &&
        usrptr->substt != 0) {
#endif
        rstmbk();
        return (handle_input());
    }
    if (!(system_config->flags & CF_LULDIS) && current_user->flags & UF_LUL &&
        haskey(system_config->logon_user_list_key)) {
        if (current_user->saved_state == -1 && current_user->saved_substate == -1 &&
            current_user->module_state == -1 && !(current_user->flags & UF_LULDUN)) {
            if (usrptr->flags & ABOIP) {
                current_user->counter1 = 0;
                current_user->flags |= UF_LULDUN;
            } else {
                save_user_state(current_user, usrptr, LONLH);
                current_user->counter1 = 0;
                current_user->work[0] = 0;
                outprf(usrnum);
                rstmbk();
                return (1);
            }
        } else if (!(current_user->flags & UF_LULDUN)) {
            if (usrptr->flags & ABOIP) {
                current_user->counter1 = 0;
                current_user->flags |= UF_LULDUN;
                restore_user_state(current_user, -1);
            } else {
#ifdef GCWINNT
                btuinj(usrnum, 3);
#else
                btuinj(usrnum, CRSTG);
#endif
                rstmbk();
                return (1);
            }
        }
    }
#ifdef GCWINNT
    memset(vdatmp, 0, 36);
#else
    setmem(vdatmp, sizeof(struct fu_gram_key), 0);
#endif
    stzcpy(vdatmp, usaptr->userid, 30);
#ifdef GCWINNT
    dfaSetBlk(fugrams_db);
    while (dfaAcqGE(NULL, vdatmp, 4)) {
        if (!sameas(vdatmp, frmrec->to)) {
#else
    setbtv(fugrams_db);
    while (agebtv(NULL, vdatmp, 4)) {
        if (!sameas(vdatmp, FUGREC->to)) {
#endif
            break;
        }
#ifdef GCWINNT
        nfound++;
        if (frmrec->status == 'N') {
#else
        waiting_fugrams++;
        if (FUGREC->status == 'N') {
#endif
            nnew++;
        }
#ifdef GCWINNT
        ((struct fu_gram_key *)vdatmp)->num = frmrec->num + 1;
#else
        ((struct fu_gram_key *)vdatmp)->num = FUGREC->num + 1L;
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
    if (nfound != current_user->waiting_fugrams) {
        current_user->waiting_fugrams = nfound;
#else
    rstbtv();
    if (waiting_fugrams != current_user->waiting_fugrams) {
        current_user->waiting_fugrams = waiting_fugrams;
#endif
        save_user_settings(current_user, NULL, NULL, NULL, 0);
    }
    clrprf();
#ifdef GCWINNT
    if (haskey(command_table[59].key)) {
        if (nnew) {
#else
    if (haskey(command_table[FCSNDF].key)) {
        if (nnew != 0) {
#endif
            prfmsg(nnew == 1 ? NEWFGM1 : NEWFGMS, nnew);
#ifdef GCWINNT
        } else if (nfound) {
            prfmsg(nfound == 1 ? OLDFGM1 : OLDFGMS, nfound);
#else
        } else if (waiting_fugrams != 0) {
            prfmsg(waiting_fugrams == 1 ? OLDFGM1 : OLDFGMS, waiting_fugrams);
#endif
        }
    }
#ifdef GCWINNT
    if (haskey(command_table[62].key) && current_user->flags & UF_NOFUGS) {
#else
    if (haskey(command_table[FCACCF].key) && current_user->flags & UF_NOFUGS) {
#endif
        prfmsg(FGMSOFF);
    }
    outprf(usrnum);
    rstmbk();
    return (0);
}

#ifdef GCWINNT
/*
 * List all commands.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * List all commands.
 * No arguments; uses the host module/channel context.
 */
#endif
void list_commands(void)
{
#ifdef GCWINNT
    int option_count;
    int found;
#else
    int more;
    int nlines;
#endif

#ifdef GCWINNT
    option_count = 0;
#else
    nlines = 0;
#endif
    prfmsg(CMDLSTH);
#ifdef GCWINNT
    dfaSetBlk(commands_db);
    found = dfaAcqLO(command_record, 0);
    while (found > 0) {
        if (btuoba(usrnum) < 8072 || option_count > 10) {
            found = -1;
#else
    setbtv(commands_db);
    more = alobtv(command_record, 0);
    while (more > 0) {
        if (btuoba(usrnum) < 3072 || nlines > 10) {
            more = -1;
#endif
            stzcpy(current_user->work, command_record->num, 56);
            current_user->flags |= UF_CMDLST;
#ifdef GCWINNT
            btuinj(usrnum, 240);
#else
            btuinj(usrnum, CYCLE);
#endif
        } else {
            if (haskey(command_record->key)) {
#ifdef GCWINNT
                prfmsg(CMDLSTL, command_record->num, command_record->name1, command_record->name2,
#else
                prfmsg(CMDLSTL, command_record, command_record->name1, command_record->name2,
#endif
                       command_record->permanent_description);
                outprf(usrnum);
#ifdef GCWINNT
                option_count++;
#else
                nlines++;
#endif
            }
#ifdef GCWINNT
            found = dfaAcqGT(command_record, command_record->num, 0);
#else
            more = agtbtv(command_record, command_record, 0);
#endif
        }
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
    clrprf();
#ifdef GCWINNT
    if (!found) {
#else
    if (more == 0) {
#endif
        prfmsg(CMDLSTB);
        outprf(usrnum);
        clrprf();
        injacr();
    }
}

#ifdef GCWINNT
/*
 * List pictures.
 * Tomenu selects the return menu; showkey includes access keys in the display.
 */
#else
/*
 * List pictures.
 * Tomenu selects the return menu; showkey includes access keys in the display.
 */
#endif
void list_pictures(int tomenu, char showkey)
{
#ifndef GCWINNT
    int   count;
#endif
    char *sep;
    char  col;
#ifdef GCWINNT
    int   nshown;
#endif

    sep = " \r";
    col = 1;
#ifdef GCWINNT
    nshown = 0;
#else
    count = 0;
#endif
    stzcpy(scratch_buffer, rawmsg(MNULINE), 256);
#ifdef GCWINNT
    dfaSetBlk(pictures_db);
    if (dfaAcqGT(picture_record, "\001\002\001", 0) &&
        sameto("\001\002\001", picture_record->prefix)) {
#else
    setbtv(pictures_db);
    if (agtbtv(picture_record, PICPFX, 0) && sameto(PICPFX, picture_record->num)) {
#endif
        do {
            if (haskey(picture_record->send_key) || showkey) {
#ifdef GCWINNT
                if (!nshown) {
#else
                if (count == 0) {
#endif
                    prfmsg(PICTOP);
                }
                col ^= 1;
                prf(scratch_buffer, picture_record->name, picture_record->desc, sep[col]);
#ifdef GCWINNT
                nshown++;
#else
                count++;
#endif
            }
#ifdef GCWINNT
        } while (dfaAcqGT(picture_record, picture_record, 0) &&
                 sameto("\001\002\001", picture_record->prefix));
        if (nshown) {
#else
        } while (agtbtv(picture_record, picture_record, 0) && sameto(PICPFX, picture_record->num));
        if (count != 0) {
#endif
            if (!col) {
                prf("\r");
            }
            prfmsg(tomenu);
        } else {
            prfmsg(PICNOAC);
        }
    } else {
        prfmsg(PICNODB);
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * Lay a command record out as strings.
 * Command_number selects the global command; buf receives the formatted record.
 */
#else
/*
 * Lay a command record out as strings.
 * Command_number selects the global command; buf receives the formatted record.
 */
#endif
void format_command_record(int command_number, char *buf)
{
#ifdef GCWINNT

    memset(buf, 0, 1024);
    memset(command_record, 0, sizeof(struct fu_command));
#else
    setmem(buf, 1024, 0);
    setmem(command_record, sizeof(struct fu_command), 0);
#endif
    sprintf(buf, "%0004d", command_number);
#ifdef GCWINNT
    dfaSetBlk(commands_db);
    if (dfaAcqEQ(command_record, buf, 0)) {
        stzcpy(buf + 5, command_record->permanent_description, 30);
        stzcpy(buf + 39, command_record->name1, 9);
        stzcpy(buf + 48, command_record->name2, 9);
        stzcpy(buf + 57, command_record->key, 16);
        stzcpy(buf + 73, command_record->desc, 30);
        stzcpy(buf + 109, command_record->syntax, 75);
        stzcpy(buf + 184, command_record->help, 75);
        stzcpy(buf + 259, command_record->help[1], 75);
        stzcpy(buf + 334, command_record->help[2], 75);
        stzcpy(buf + 409, command_record->help[3], 75);
        stzcpy(buf + 484, command_record->help[4], 75);
#else
    setbtv(commands_db);
    if (acqbtv(command_record, buf, 0)) {
        stzcpy(((struct fu_command_answers *)buf)->permanent_description,
               command_record->permanent_description, 30);
        stzcpy(((struct fu_command_answers *)buf)->name1, command_record->name1, 9);
        stzcpy(((struct fu_command_answers *)buf)->name2, command_record->name2, 9);
        stzcpy(((struct fu_command_answers *)buf)->key, command_record->key, 16);
        stzcpy(((struct fu_command_answers *)buf)->desc, command_record->desc, 30);
        stzcpy(((struct fu_command_answers *)buf)->syntax, command_record->syntax, 75);
        stzcpy(((struct fu_command_answers *)buf)->help[0], command_record->help[0], 75);
        stzcpy(((struct fu_command_answers *)buf)->help[1], command_record->help[1], 75);
        stzcpy(((struct fu_command_answers *)buf)->help[2], command_record->help[2], 75);
        stzcpy(((struct fu_command_answers *)buf)->help[3], command_record->help[3], 75);
        stzcpy(((struct fu_command_answers *)buf)->help[4], command_record->help[4], 75);
#endif
        if (command_record->flags & CM_DISABL) {
#ifdef GCWINNT
            stzcpy(buf + 35, "YES", 4);
#else
            stzcpy(((struct fu_command_answers *)buf)->disabled, "YES", 4);
#endif
        } else {
#ifdef GCWINNT
            stzcpy(buf + 35, "NO", 4);
#else
            stzcpy(((struct fu_command_answers *)buf)->disabled, "NO", 4);
#endif
        }
        if (command_record->flags & CM_MENU1 && command_record->flags & CM_MENU2) {
#ifdef GCWINNT
            stzcpy(buf + 103, "BOTH", 6);
#else
            stzcpy(((struct fu_command_answers *)buf)->menus, "BOTH", 6);
#endif
        } else if (command_record->flags & CM_MENU1) {
#ifdef GCWINNT
            stzcpy(buf + 103, "MENU1", 6);
#else
            stzcpy(((struct fu_command_answers *)buf)->menus, "MENU1", 6);
#endif
        } else if (command_record->flags & CM_MENU2) {
#ifdef GCWINNT
            stzcpy(buf + 103, "MENU2", 6);
#else
            stzcpy(((struct fu_command_answers *)buf)->menus, "MENU2", 6);
#endif
        } else {
#ifdef GCWINNT
            stzcpy(buf + 103, "NONE", 6);
#else
            stzcpy(((struct fu_command_answers *)buf)->menus, "NONE", 6);
#endif
        }
    } else {
#ifdef GCWINNT
        stzcpy(buf + 5, "<COMMAND MISSING FROM DATABASE>", 30);
        stzcpy(buf + 35, "NO", 4);
        stzcpy(buf + 103, "MENU1", 6);
#else
        stzcpy(((struct fu_command_answers *)buf)->permanent_description,
               "<COMMAND MISSING FROM DATABASE>", 30);
        stzcpy(((struct fu_command_answers *)buf)->disabled, "NO", 4);
        stzcpy(((struct fu_command_answers *)buf)->menus, "MENU1", 6);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * Reset a command from DIALGLOC.MST.
 * Command_number selects the global command.
 */
#else
/*
 * Reset a command from DIALGLOC.MST.
 * Command_number selects the global command.
 */
#endif
void reset_command(int command_number)
{
#ifdef GCWINNT
    struct FILE *fp;  /* Open file stream */
#else
    FILE *fp;  /* Open file stream */
#endif

    fp = fopen("dialgloc.mst", "r");
#ifdef GCWINNT
    if (fp) {
#else
    if (fp != NULL) {
#endif
        fclose(fp);
#ifdef GCWINNT
        dfaClose(master_commands_db);
        dfaMode(RONLBV);
        master_commands_db = dfaOpen("dialgloc.mst", sizeof(struct fu_command), NULL);
        dfaMode(PRIMBV);
        dfaSetBlk(master_commands_db);
        memset(command_record, 0, sizeof(struct fu_command));
#else
        clsbtv(master_commands_db);
        omdbtv(-2);
        master_commands_db = opnbtv("dialgloc.mst", sizeof(struct fu_command));
        omdbtv(0);
        setbtv(master_commands_db);
        setmem(command_record, sizeof(struct fu_command), 0);
#endif
        sprintf(command_record->num, "%0004d", command_number);
#ifdef GCWINNT
        if (dfaAcqEQ(command_record, command_record->num, 0)) {
            dfaRstBlk();
            dfaSetBlk(commands_db);
            if (dfaAcqEQ(NULL, command_record->num, 0)) {
                dfaUpdate(command_record);
#else
        if (acqbtv(command_record, command_record, 0)) {
            rstbtv();
            setbtv(commands_db);
            if (acqbtv(NULL, command_record, 0)) {
                updbtv(command_record);
#endif
                prf("\rCommand #%d has been reset!\r", command_number);
#ifdef GCWINNT
                shocst(spr("FU GLOB: Cmd #%d -- RESET", command_number), "");
                append_audit_log(spr("FU GLOB: Cmd #%d -- RESET", command_number), "");
#else
                fulog(spr("FU GLOB: Cmd #%d -- RESET", command_number), "");
#endif
            } else {
#ifdef GCWINNT
                dfaInsert(command_record);
#else
                insbtv(command_record);
#endif
                prf("\rCommand #%d has been added\r", command_number);
#ifdef GCWINNT
                shocst(spr("FU GLOB: Cmd #%d -- ADDED", command_number), "");
                append_audit_log(spr("FU GLOB: Cmd #%d -- ADDED", command_number), "");
#else
                fulog(spr("FU GLOB: Cmd #%d -- ADDED", command_number), "");
#endif
            }
#ifdef GCWINNT
            current_command = &command_table[command_number].flags;
#else
            current_command = command_table + command_number;
#endif
            stzcpy(current_command->name1, command_record->name1, 9);
            stzcpy(current_command->name2, command_record->name2, 9);
            stzcpy(current_command->key, command_record->key, 16);
            stzcpy(current_command->desc, command_record->desc, 30);
            current_command->flags = command_record->flags;
        } else {
            prf("\rCommand #%d is MISSING from DIALGLOC.MST !!!\r", command_number);
        }
#ifdef GCWINNT
        dfaRstBlk();
        dfaClose(master_commands_db);
        dfaMode(RONLBV);
        master_commands_db = dfaOpen("dialgloc.dat", sizeof(struct fu_command), NULL);
        dfaMode(PRIMBV);
        return;
#else
        rstbtv();
        clsbtv(master_commands_db);
        omdbtv(-2);
        master_commands_db = opnbtv("dialgloc.dat", sizeof(struct fu_command));
        omdbtv(0);
    } else {
        prf("\rDIALGLOC.MST missing!\r");
        fulog("FU GLOB: DIALGLOC.MST missing!", "");
#endif
    }
#ifdef GCWINNT
    prf("\rDIALGLOC.MST missing!\r");
    shocst("FU GLOB: DIALGLOC.MST missing!", "");
    append_audit_log("FU GLOB: DIALGLOC.MST missing!", "");
#endif
}

#ifdef GCWINNT
/*
 * Display a command's settings.
 * Command_number selects the global command.
 */
#else
/*
 * Display a command's settings.
 * Command_number selects the global command.
 */
#endif
void show_command(int command_number)
{
#ifdef GCWINNT

#endif
    format_command_record(command_number, vdatmp);
#ifdef GCWINNT
    prfmsg(VIEWCMD, vdatmp, vdatmp + 5, vdatmp + 35, vdatmp + 39, vdatmp + 48, vdatmp + 57,
           vdatmp + 73, vdatmp + 103, vdatmp + 109, vdatmp + 184, vdatmp + 259, vdatmp + 334,
           vdatmp + 409, vdatmp + 484);
#else
    prfmsg(
        VIEWCMD, vdatmp, ((struct fu_command_answers *)vdatmp)->permanent_description,
        ((struct fu_command_answers *)vdatmp)->disabled,
        ((struct fu_command_answers *)vdatmp)->name1, ((struct fu_command_answers *)vdatmp)->name2,
        ((struct fu_command_answers *)vdatmp)->key, ((struct fu_command_answers *)vdatmp)->desc,
        ((struct fu_command_answers *)vdatmp)->menus, ((struct fu_command_answers *)vdatmp)->syntax,
        ((struct fu_command_answers *)vdatmp)->help[0],
        ((struct fu_command_answers *)vdatmp)->help[1],
        ((struct fu_command_answers *)vdatmp)->help[2],
        ((struct fu_command_answers *)vdatmp)->help[3],
        ((struct fu_command_answers *)vdatmp)->help[4]);
#endif
}

#ifdef GCWINNT
/*
 * Input a command number.
 * Message_number selects the message/screen; hi sets the upper bound.
 */
int read_command_number(int message_number, int hi)
#else
/*
 * Input a command number.
 * Lo sets the lower bound; hi sets the upper bound.
 */
int read_command_number(int lo, int hi)
#endif
{
#ifdef GCWINNT
    int command_number;
#else
    int num;
#endif

    stzcpy(scratch_buffer, cncall(), 256);
    switch (toupper(*scratch_buffer)) {
    case 'L':
#ifdef GCWINNT
        usrptr->substt = message_number;
#else
        usrptr->substt = lo;
#endif
        list_commands();
        break;
    case 'X':
        prfmsg(MENU1h);
        prfmsg(usrptr->substt = MPROM1e);
        break;
#ifdef GCWINNT
    case 0:
        prfmsg(usrptr->substt = message_number, hi);
#else
    case '\0':
        prfmsg(usrptr->substt = lo, hi);
#endif
        break;
    default:
        if (!alldgs(scratch_buffer)) {
#ifdef GCWINNT
            if (sameto("CMD ", scratch_buffer) &&
                (command_number = find_command(scratch_buffer + 4)) >= 0) {
                return (command_number);
#else
            if (sameto("CMD ", scratch_buffer) && (num = find_command(scratch_buffer + 4)) >= 0) {
                return (num);
#endif
            }
#ifdef GCWINNT
        } else {
            if ((command_number = atol(scratch_buffer)) >= 0 && command_number <= hi) {
                return (command_number);
            }
#else
        } else if ((num = atol(scratch_buffer)) >= 0 && num <= hi) {
            return (num);
#endif
        }
        prfmsg(INVOPT, margv[0]);
#ifdef GCWINNT
        prfmsg(usrptr->substt = message_number, hi);
#else
        prfmsg(usrptr->substt = lo, hi);
#endif
        break;
    }
    return (-1);
}

#ifdef GCWINNT
/*
 * Input a picture name.
 * Prompt_message selects the prompt.
 */
#else
/*
 * Input a picture name.
 * Prompt_message selects the prompt.
 */
#endif
int read_picture_name(int prompt_message)
{
#ifdef GCWINNT
    int result;
#else
    int rc;
#endif

#ifdef GCWINNT
    result = 0;
#else
    rc = 0;
#endif
    stzcpy(scratch_buffer, cncall(), 256);
    switch (toupper(*scratch_buffer)) {
#ifdef GCWINNT
    case 76:
        list_pictures(21, 1);
#else
    case 'L':
        list_pictures(PICBOT2, 1);
#endif
        prfmsg(usrptr->substt = prompt_message);
        break;
#ifdef GCWINNT
    case 88:
#else
    case 'X':
#endif
        prfmsg(MENU3h);
        prfmsg(usrptr->substt = MPROM3e);
        break;
#ifdef GCWINNT
    case 0:
#else
    case '\0':
#endif
        prfmsg(usrptr->substt = prompt_message);
        break;
    default:
        if (strlen(scratch_buffer) > 8) {
            prfmsg(INVLONG, scratch_buffer);
            prfmsg(usrptr->substt = prompt_message);
        } else {
#ifdef GCWINNT
            memset(picture_record, 0, sizeof(struct fu_picture));
#else
            setmem(picture_record, sizeof(struct fu_picture), 0);
#endif
            stzcpy(scratch_buffer, strupr(scratch_buffer), 256);
#ifdef GCWINNT
            stzcpy(picture_record->prefix, spr("%s%s", "\001\002\001", scratch_buffer), 12);
            dfaSetBlk(pictures_db);
            if (!dfaAcqEQ(picture_record, picture_record, 0)) {
                result = -1;
#else
            stzcpy(picture_record->num, spr("%s%s", PICPFX, scratch_buffer), 12);
            setbtv(pictures_db);
            if (!acqbtv(picture_record, picture_record, 0)) {
                rc = -1;
#endif
            } else {
#ifdef GCWINNT
                result = 1;
#else
                rc = 1;
#endif
            }
#ifdef GCWINNT
            dfaRstBlk();
#else
            rstbtv();
#endif
        }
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
 * Input handler.
 * No arguments; uses the host module/channel context.
 */
short handle_input(void)
#else
/*
 * Input handler.
 * No arguments; uses the host module/channel context.
 */
int handle_input(void)
#endif
{
#ifdef GCWINNT
    char     stay;
    int      command_number;
    char     ch;
    unsigned pswlen;
#else
    int  n;
    int  rc;
    char chr;
#endif

#ifdef GCWINNT
    stay = 1;
    if (usrptr->usrcls < SUPIPG) {
#else
    rc = 1;
    if (usrptr->class < SUPIPG) {
#endif
        return (0);
    }
    current_user = channel_user(usrnum);
    setmbk(message_block);
#ifdef GCWINNT
    if (!regmode) {
#else
    if (regstt == '\0') {
#endif
        prfmsg(ATFHCK2);
#ifdef GCWINNT
        stay = 0;
#else
        rc = 0;
#endif
    } else {
        do {
            bgncnc();
            switch (usrptr->substt) {
            case 0:
                if (current_user->flags & UF_REINP) {
                    current_user->flags &= ~UF_REINP;
                    rstmbk();
                    return (0);
                }
                if (input[0]) {
                    rstrin();
#ifdef GCWINNT
                    memmove(input, &input[1], strlen(input));
#else
                    movmem(&input[1], input, strlen(input));
#endif
                    parsin();
                    if (fuglob()) {
                        current_user->flags |= UF_REINP;
                        rstmbk();
                        return (1);
                    }
                }
                if (!haskey(system_config->master_key)) {
                    prfmsg(NOACC);
                    outprf(usrnum);
                    rstmbk();
                    return (0);
                }
                cncchr();
#ifdef GCWINNT
                if (regmode == 3) {
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
                    break;
                }
                if (!chkexp()) {
                    endcnc();
                    prfmsg(UNDEMO2, 15 - (cofdat(today()) - 7099));
                    usrptr->substt = UNDEMO1;
                    break;
                }
                if (regmode == 2) {
#else
                if (regstt < 3) {
#endif
                    endcnc();
                    prfmsg(usrptr->substt = UNDEMO1, system_config->demodays);
#ifdef GCWINNT
                    break;
#else
                } else {
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#endif
                }
#ifdef GCWINNT
                if (regmode != 1) {
                    break;
                }
                endcnc();
                prfmsg(usrptr->substt = ENTACT);
#endif
                break;
            case UNDEMO1:
                switch (cncchr()) {
                case 'Y':
                    prfmsg(usrptr->substt = ENTACT);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'N':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prf("\rReturning to BBS...\r");
#ifdef GCWINNT
                    stay = 0;
                    continue;
                case 0:
#else
                    rc = 0;
                    break;
                case '\0':
#endif
                    prfmsg(usrptr->substt = UNDEMO1, system_config->demodays);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(usrptr->substt = UNDEMO1, system_config->demodays);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case ENTACT:
                stzcpy(scratch_buffer, cncall(), 256);
#ifdef GCWINNT
                if (!*scratch_buffer) {
#else
                if (*scratch_buffer == '\0') {
#endif
                    prfmsg(usrptr->substt = ENTACT);
#ifdef GCWINNT
                    break;
                }
                if (sameas("X", scratch_buffer)) {
#else
                } else if (sameas("X", scratch_buffer)) {
#endif
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    break;
#else
                } else {
                    stzcpy(actcod, strupr(scratch_buffer), 25);
                    regchk = chkact(bturno, actcod);
                    if (regchk & ACGOOD) {
                        if (regchk & ACEXPD) {
                            prfmsg(ACTEXPD);
                        } else if (regchk & ACUSRS) {
                            prfmsg(ACTLOW);
                        } else {
                            regstt = 3;
                            stzcpy(system_config->actcod, actcod, 25);
                            save_config();
                            prfmsg(NOWREG);
                        }
                    } else {
                        prfmsg(INVALID);
                    }
                    setmem(actcod, 25, 0);
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#endif
                }
#ifdef GCWINNT
                stzcpy(actcode, strupr(scratch_buffer), 25);
                regstat = chkact(actcode);
                if (regstat & 4) {
                    regmode = 3;
                    stzcpy(system_config->actcode, actcode, 25);
                    save_config();
                    prfmsg(NOWREG);
                    break;
                }
                prfmsg(INVALID);
                if (regmode == 1) {
                    usrptr->substt = 0;
                    return (0);
                }
                memset(actcode, 0, 25);
                prfmsg(MENU0h);
                prfmsg(usrptr->substt = MPROM0g);
#endif
                break;
            case MPROM0g:
                switch (cncchr()) {
                case 'A':
                    prfmsg(MENU3h);
                    prfmsg(usrptr->substt = MPROM3e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'C':
                    prfmsg(MENU1h);
                    prfmsg(usrptr->substt = MPROM1e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'M':
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'O':
                    prfmsg(MENU7b);
                    prfmsg(usrptr->substt = MPROM7b);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'S':
                    prfmsg(MENU6i);
                    prfmsg(usrptr->substt = MPROM6f);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'U':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
                        edit_key_colors(EDTCOLR, 1);
#ifdef GCWINNT
                        continue;
#else
                    } else {
                        prf("\rYou must be in ANSI mode to EDIT COLOR BY KEY\r\r");
                        prfmsg(MENU0h);
                        prfmsg(usrptr->substt = MPROM0g);
#endif
                    }
#ifdef GCWINNT
                    prf("\rYou must be in ANSI mode to EDIT COLOR BY KEY\r\r");
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
                    continue;
#else
                    break;
#endif
                case 'H':
                    prf("\rThis option hasn't been implemented yet!\r");
#ifdef GCWINNT
                case 0:
#else
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
                    break;
                case '\0':
#endif
                case '?':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prf("\rReturning to BBS...\r");
#ifdef GCWINNT
                    stay = 0;
                    continue;
#else
                    rc = 0;
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case MPROM1e:
                switch (cncchr()) {
                case 'E':
                    if (usaptr->ansifl & ANSON) {
                        prfmsg(usrptr->substt = PMPT1Ea, highest_command);
#ifdef GCWINNT
                        continue;
#else
                    } else {
                        prf("You must be in ANSI mode to on-line EDIT FU Commands\r\r");
                        prfmsg(MENU1h);
                        prfmsg(usrptr->substt = MPROM1e);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to on-line EDIT FU Commands\r\r");
                    prfmsg(MENU1h);
                    prfmsg(usrptr->substt = MPROM1e);
                    continue;
#else
                    break;
#endif
                case 'L':
                    usrptr->substt = MPROM1e;
                    list_commands();
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'R':
                    prfmsg(usrptr->substt = PMPT1Ra, highest_command);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'V':
                    prfmsg(usrptr->substt = PMPT1Va, highest_command);
#ifdef GCWINNT
                    continue;
                case 0:
#else
                    break;
                case '\0':
#endif
                case '?':
                    prfmsg(MENU1h);
                    prfmsg(usrptr->substt = MPROM1e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(MENU1h);
                    prfmsg(usrptr->substt = MPROM1e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case PMPT1Ea:
#ifdef GCWINNT
                if ((command_number = read_command_number(PMPT1Ea, highest_command)) < 0) {
                    break;
#else
                if ((n = read_command_number(PMPT1Ea, highest_command)) >= 0) {
                    endcnc();
                    if (haskey(command_table[n].key)) {
                        format_command_record(n, vdaptr);
                        edit_command(EDTCMND, 1);
                    } else {
                        prfmsg(NOACC);
                        prfmsg(MENU1h);
                        prfmsg(usrptr->substt = PMPT1Ea, highest_command);
                    }
#endif
                }
#ifdef GCWINNT
                endcnc();
                if (haskey(command_table[command_number].key)) {
                    format_command_record(command_number, vdaptr);
                    edit_command(EDTCMND, 1);
                    break;
                }
                prfmsg(NOACC);
                prfmsg(MENU1h);
                prfmsg(usrptr->substt = PMPT1Ea, highest_command);
#endif
                break;
            case PMPT1Ra:
#ifdef GCWINNT
                if ((command_number = read_command_number(PMPT1Ra, highest_command)) < 0) {
                    break;
#else
                if ((n = read_command_number(PMPT1Ra, highest_command)) >= 0) {
                    if (haskey(command_table[n].key)) {
                        reset_command(n);
                        prfmsg(MENU1h);
                        prfmsg(usrptr->substt = MPROM1e);
                    } else {
                        prfmsg(NOACC);
                        prfmsg(MENU1h);
                        prfmsg(usrptr->substt = PMPT1Ra, highest_command);
                    }
#endif
                }
#ifdef GCWINNT
                if (haskey(command_table[command_number].key)) {
                    reset_command(command_number);
                    prfmsg(MENU1h);
                    prfmsg(usrptr->substt = MPROM1e);
                    break;
                }
                prfmsg(NOACC);
                prfmsg(MENU1h);
                prfmsg(usrptr->substt = PMPT1Ra, highest_command);
#endif
                break;
            case PMPT1Va:
#ifdef GCWINNT
                if ((command_number = read_command_number(PMPT1Va, highest_command)) < 0) {
                    break;
                }
                if (haskey(command_table[command_number].key)) {
                    show_command(command_number);
#else
                if ((n = read_command_number(PMPT1Va, highest_command)) >= 0) {
                    if (haskey(command_table[n].key)) {
                        show_command(n);
                    } else {
                        prfmsg(NOACC);
                    }
#endif
                    prfmsg(usrptr->substt = PMPT1Va, highest_command);
#ifdef GCWINNT
                    break;
#endif
                }
#ifdef GCWINNT
                prfmsg(NOACC);
                prfmsg(usrptr->substt = PMPT1Va, highest_command);
#endif
                break;
            case MPROM3e:
#ifdef GCWINNT
                switch (ch = cncchr()) {
#else
                switch (chr = cncchr()) {
#endif
                case 'A':
                case 'E':
                    if (usaptr->ansifl & ANSON) {
#ifdef GCWINNT
                        prfmsg(usrptr->substt = ch == 'A' ? PRMPT3A : PRMPT3E);
                        continue;
#else
                        prfmsg(usrptr->substt = chr == 'A' ? PRMPT3A : PRMPT3E);
                    } else {
                        prf("You must be in ANSI mode to on-line ADD/EDIT FU Ansi Pictures\r\r");
                        prfmsg(MENU3h);
                        prfmsg(usrptr->substt = MPROM3e);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to on-line ADD/EDIT FU Ansi Pictures\r\r");
                    prfmsg(MENU3h);
                    prfmsg(usrptr->substt = MPROM3e);
                    continue;
#else
                    break;
#endif
                case 'D':
                    prfmsg(usrptr->substt = PRMPT3D);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'L':
#ifdef GCWINNT
                    list_pictures(21, 1);
#else
                    list_pictures(PICBOT2, 1);
#endif
                    prfmsg(usrptr->substt = MPROM3e);
#ifdef GCWINNT
                    continue;
                case 0:
#else
                    break;
                case '\0':
#endif
                case '?':
                    prfmsg(MENU3h);
                    prfmsg(usrptr->substt = MPROM3e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(MENU3h);
                    prfmsg(usrptr->substt = MPROM3e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case PRMPT3A:
                endcnc();
#ifdef GCWINNT
                if ((command_number = read_picture_name(usrptr->substt)) == -1) {
#else
                if ((n = read_picture_name(usrptr->substt)) == -1) {
#endif
                    edit_picture(EDTAPC, 1);
#ifdef GCWINNT
                    break;
                }
                switch (command_number) {
                case 1:
#else
                } else if (n == 1) {
#endif
                    prfmsg(PICXIST, scratch_buffer);
                    prfmsg(usrptr->substt = PRMPT3A);
#ifdef GCWINNT
                    continue;
#endif
                }
                break;
            case PRMPT3D:
#ifdef GCWINNT
                switch (command_number = read_picture_name(PRMPT3D)) {
                case 1:
                    dfaSetBlk(pictures_db);
                    if (dfaAcqEQ(NULL, picture_record, 0)) {
                        dfaDelete();
#else
                if ((n = read_picture_name(PRMPT3D)) == 1) {
                    setbtv(pictures_db);
                    if (acqbtv(NULL, picture_record, 0)) {
                        delbtv();
#endif
                    }
#ifdef GCWINNT
                    dfaRstBlk();
#else
                    rstbtv();
#endif
                    prfmsg(PICDLTD, picture_record->name);
                    prfmsg(usrptr->substt = MPROM3e);
#ifdef GCWINNT
                    continue;
                default:
                    if (++command_number) {
                        continue;
                    }
#else
                } else if (n == -1) {
#endif
                    prfmsg(PICNFND, scratch_buffer);
                    prfmsg(usrptr->substt = PRMPT3D);
#ifdef GCWINNT
                    continue;
#endif
                }
                break;
            case PRMPT3E:
                endcnc();
#ifdef GCWINNT
                switch (command_number = read_picture_name(usrptr->substt)) {
                case 1:
#else
                if ((n = read_picture_name(usrptr->substt)) == 1) {
#endif
                    edit_picture(EDTAPC, 1);
#ifdef GCWINNT
                    continue;
                default:
                    if (++command_number) {
                        continue;
                    }
#else
                } else if (n == -1) {
#endif
                    prfmsg(PICNFND, scratch_buffer);
                    prfmsg(usrptr->substt = PRMPT3E);
#ifdef GCWINNT
                    continue;
#endif
                }
                break;
            case MPROM5e:
#ifdef GCWINNT
                switch (ch = cncchr()) {
#else
                switch (cncchr()) {
#endif
                case 'B':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
                        edit_auto_busy_modules(EDTABSY, 1);
#ifdef GCWINNT
                        continue;
#else
                    } else {
                        prf("You must be in ANSI mode to access this command...\r\r");
                        prfmsg(MENU5i);
                        prfmsg(usrptr->substt = MPROM5e);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to access this command...\r\r");
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
                    continue;
#else
                    break;
#endif
                case 'E':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
                        edit_no_pull_modules(EDTNOPUL, 1);
#ifdef GCWINNT
                        continue;
#else
                    } else {
                        prf("You must be in ANSI mode to access this command...\r\r");
                        prfmsg(MENU5i);
                        prfmsg(usrptr->substt = MPROM5e);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to access this command...\r\r");
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
                    continue;
#else
                    break;
#endif
                case 'G':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
                        edit_no_go_modules(EDTNOGO, 1);
#ifdef GCWINNT
                        continue;
#else
                    } else {
                        prf("You must be in ANSI mode to access this command...\r\r");
                        prfmsg(MENU5i);
                        prfmsg(usrptr->substt = MPROM5e);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to access this command...\r\r");
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
                    continue;
#else
                    break;
#endif
                case 'I':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
                        edit_auto_invisible_modules(EDTAINV, 1);
#ifdef GCWINNT
                        continue;
#else
                    } else {
                        prf("You must be in ANSI mode to access this command...\r\r");
                        prfmsg(MENU5i);
                        prfmsg(usrptr->substt = MPROM5e);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to access this command...\r\r");
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
                    continue;
                case 0:
#else
                    break;
                case '\0':
#endif
                case '?':
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(MENU5i);
                    prfmsg(usrptr->substt = MPROM5e);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case MPROM6f:
#ifdef GCWINNT
                switch (ch = cncchr()) {
#else
                switch (chr = cncchr()) {
#endif
                case '1':
                case '2':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
#ifdef GCWINNT
                        edit_module_switches(ch == '1' ? EDTSWMC1 : EDTSWMC2, 1);
                        continue;
#else
                        edit_module_switches(chr == '1' ? EDTSWMC1 : EDTSWMC2, 1);
                    } else {
                        prf("\rYou must be in ANSI mode to EDIT SYSTEM MACROS\r\r");
                        prfmsg(MENU0h);
                        prfmsg(usrptr->substt = MPROM0g);
#endif
                    }
#ifdef GCWINNT
                    prf("\rYou must be in ANSI mode to EDIT SYSTEM MACROS\r\r");
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
                    continue;
                case 0:
#else
                    break;
                case '\0':
#endif
                case '?':
                    prfmsg(MENU6i);
                    prfmsg(usrptr->substt = MPROM6f);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(MENU6i);
                    prfmsg(usrptr->substt = MPROM6f);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case MPROM7b:
#ifdef GCWINNT
                switch (ch = cncchr()) {
#else
                switch (chr = cncchr()) {
#endif
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                    endcnc();
                    if (usaptr->ansifl & ANSON) {
#ifdef GCWINNT
                        switch (ch) {
#else
                        switch (chr) {
#endif
                        case '1':
                            edit_config_page_1(EDTCNF1d, 1);
#ifdef GCWINNT
                            continue;
#else
                            break;
#endif
                        case '2':
                            edit_config_page_2(EDTCNF2b, 1);
#ifdef GCWINNT
                            continue;
#else
                            break;
#endif
                        case '3':
                            edit_config_page_3(EDTCNF3c, 1);
#ifdef GCWINNT
                            continue;
#else
                            break;
#endif
                        case '4':
                            edit_config_page_4(EDTCNF4c, 1);
#ifdef GCWINNT
                            continue;
#else
                            break;
#endif
                        case '5':
                            edit_config_page_5(EDTCNF5c, 1);
#ifdef GCWINNT
                            continue;
#else
                            break;
#endif
                        default:
#ifdef GCWINNT
                            edit_config_page_6(EDTCNF6e, 1);
                            continue;
#else
                            edit_config_page_6(EDTCNF6g, 1);
                            break;
#endif
                        }
#ifndef GCWINNT
                    } else {
                        prf("You must be in ANSI mode to access this command...\r\r");
                        prfmsg(MENU7b);
                        prfmsg(usrptr->substt = MPROM7b);
#endif
                    }
#ifdef GCWINNT
                    prf("You must be in ANSI mode to access this command...\r\r");
                    prfmsg(MENU7b);
                    prfmsg(usrptr->substt = MPROM7b);
                    continue;
                case 0:
#else
                    break;
                case '\0':
#endif
                case '?':
                    prfmsg(MENU7b);
                    prfmsg(usrptr->substt = MPROM7b);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                case 'X':
                    prfmsg(MENU0h);
                    prfmsg(usrptr->substt = MPROM0g);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                default:
                    cncall();
                    prfmsg(INVOPT, margv[0]);
                    prfmsg(MENU7b);
                    prfmsg(usrptr->substt = MPROM7b);
#ifdef GCWINNT
                    continue;
#else
                    break;
#endif
                }
                break;
            case OLDPWD:
#ifdef GCWINNT
                echsec('*', 9);
#else
                echsec(42, 9);
#endif
                stzcpy(scratch_buffer, cncall(), 256);
#ifdef GCWINNT
                if (!*scratch_buffer) {
#else
                if (*scratch_buffer == '\0') {
#endif
                    prfmsg(usrptr->substt = OLDPWD);
#ifdef GCWINNT
                    break;
                }
                if (sameas(scratch_buffer, usaptr->psword)) {
#else
                } else if (sameas(scratch_buffer, usaptr->psword)) {
#endif
                    prfmsg(usrptr->substt = NEWPWD);
#ifdef GCWINNT
                    break;
                }
                if (sameas(scratch_buffer, "x")) {
                    command_number = -1;
#endif
                } else {
#ifdef GCWINNT
                    command_number = 28;
                }
                restore_user_state(current_user, command_number);
                rstmbk();
                injacr();
                return (stay);
            case NEWPWD:
                echsec('*', 9);
                stzcpy(scratch_buffer, cncall(), 256);
                if (!*scratch_buffer) {
                    prfmsg(usrptr->substt = NEWPWD);
                    break;
                }
                if (sameas(scratch_buffer, "x")) {
                    restore_user_state(current_user, -1);
#else
                    if (sameas(scratch_buffer, "x")) {
                        n = -1;
                    } else {
                        n = INVALID;
                    }
                    restore_user_state(current_user, n);
#endif
                    rstmbk();
                    injacr();
#ifdef GCWINNT
                    return (stay);
#else
                    return (rc);
#endif
                }
#ifdef GCWINNT
                if ((int)(pswlen = strlen(scratch_buffer)) > 2 && (int)pswlen < 10) {
                    stzcpy(current_user->newpsw, scratch_buffer, 10);
                    prfmsg(usrptr->substt = VFYPWD);
                    break;
#else
                break;
            case NEWPWD:
                echsec(42, 9);
                stzcpy(scratch_buffer, cncall(), 256);
                if (*scratch_buffer == '\0') {
                    prfmsg(usrptr->substt = NEWPWD);
                } else {
                    if (sameas(scratch_buffer, "x")) {
                        restore_user_state(current_user, -1);
                        rstmbk();
                        injacr();
                        return (rc);
                    }
                    if ((n = strlen(scratch_buffer)) > 2 && n < 10) {
                        stzcpy(&current_user->work[56], scratch_buffer, 10);
                        prfmsg(usrptr->substt = VFYPWD);
                    } else {
                        prfmsg(INVNEWP);
                        prfmsg(usrptr->substt = NEWPWD);
                    }
#endif
                }
#ifdef GCWINNT
                prfmsg(INVNEWP);
                prfmsg(usrptr->substt = NEWPWD);
#endif
                break;
            case VFYPWD:
#ifdef GCWINNT
                echsec('*', 9);
#else
                echsec(42, 9);
#endif
                stzcpy(scratch_buffer, cncall(), 256);
#ifdef GCWINNT
                if (!*scratch_buffer) {
#else
                if (*scratch_buffer == '\0') {
#endif
                    prfmsg(usrptr->substt = VFYPWD);
#ifdef GCWINNT
                    break;
                }
                if (sameas(scratch_buffer, "x")) {
                    command_number = -1;
                } else if (!strcmp(scratch_buffer, current_user->newpsw)) {
                    stzcpy(usaptr->psword, scratch_buffer, 10);
                    command_number = 65;
#endif
                } else {
#ifdef GCWINNT
                    command_number = 64;
                }
                restore_user_state(current_user, command_number);
                rstmbk();
                injacr();
                return (stay);
            case VFYCPW:
                echsec('*', 9);
                stzcpy(scratch_buffer, cncall(), 256);
                if (!*scratch_buffer) {
                    prfmsg(usrptr->substt = VFYCPW);
                    break;
                }
                command_number = 0;
                if (sameas(scratch_buffer, usaptr->psword)) {
                    show_user_password(current_user->work);
                } else if (!sameas(scratch_buffer, "x")) {
                    command_number = 28;
                }
                restore_user_state(current_user, command_number);
                rstmbk();
                injacr();
                return (stay);
            case VFYKPW:
                echsec('*', 9);
                stzcpy(scratch_buffer, cncall(), 256);
                if (!*scratch_buffer) {
                    prfmsg(usrptr->substt = VFYKPW);
                    break;
                }
                command_number = 0;
                if (sameas(scratch_buffer, usaptr->psword)) {
                    current_user->flags2 &= ~UF2_KBLOCK;
                    command_number = 74;
                } else if (!sameas(scratch_buffer, "x")) {
                    command_number = 28;
                }
                restore_user_state(current_user, command_number);
                rstmbk();
                if (command_number == 74) {
                    injacr();
                }
                return (stay);
            case FURDBGN:
                command_number = received_fugram_menu(usaptr->userid, 4);
                if (command_number >= 1) {
                    break;
                }
                if (!command_number) {
                    outprf(usrnum);
#else
                    if (sameas(scratch_buffer, "x")) {
                        n = -1;
                    } else if (strcmp(scratch_buffer, &current_user->work[56]) == 0) {
                        stzcpy(usaptr->psword, scratch_buffer, 10);
                        n = PWDONE;
                    } else {
                        n = INVPVFY;
                    }
                    restore_user_state(current_user, n);
#endif
                    rstmbk();
                    injacr();
#ifndef GCWINNT
                    return (rc);
#endif
                }
#ifdef GCWINNT
                return (stay);
            case FURDMOR:
                command_number = received_fugram_actions(usaptr->userid, 4);
                if (command_number >= 1) {
                    break;
                }
                if (!command_number) {
                    outprf(usrnum);
#else
                break;
            case VFYCPW:
                echsec(42, 9);
                stzcpy(scratch_buffer, cncall(), 256);
                if (*scratch_buffer == '\0') {
                    prfmsg(usrptr->substt = VFYCPW);
                } else {
                    n = 0;
                    if (sameas(scratch_buffer, usaptr->psword)) {
                        show_user_password(current_user->work);
                    } else if (!sameas(scratch_buffer, "x")) {
                        n = INVALID;
                    }
                    restore_user_state(current_user, n);
#endif
                    rstmbk();
                    injacr();
#ifndef GCWINNT
                    return (rc);
#endif
                }
#ifdef GCWINNT
                return (stay);
            case FURFBGN:
                command_number = sent_fugram_menu(usaptr->userid, 3);
                if (command_number >= 1) {
                    break;
#else
                break;
            case VFYKPW:
                echsec(42, 9);
                stzcpy(scratch_buffer, cncall(), 256);
                if (*scratch_buffer == '\0') {
                    prfmsg(usrptr->substt = VFYKPW);
                } else {
                    n = 0;
                    if (sameas(scratch_buffer, usaptr->psword)) {
                        current_user->flags2 &= ~UF2_KBLOCK;
                        n = KBUNLOK;
                    } else if (!sameas(scratch_buffer, "x")) {
                        n = INVALID;
                    }
                    restore_user_state(current_user, n);
                    rstmbk();
                    if (n == KBUNLOK) {
                        injacr();
                    }
                    return (rc);
#endif
                }
#ifdef GCWINNT
                if (!command_number) {
                    outprf(usrnum);
#else
                break;
            case VFYPRU:
                stzcpy(scratch_buffer, cncall(), 256);
                n = 0;
                if (*scratch_buffer == '\0') {
                    n = 1;
                } else if (sameto(scratch_buffer, text_yes)) {
                    switch (prepare_account_delete(current_user->work)) {
                    case 1:
                        delete_account_now();
                        break;
                    case 2:
                    case 3:
                        n = 1;
                        break;
                    }
                } else if (!sameto(scratch_buffer, text_no) && !sameas(scratch_buffer, "x")) {
                    n = 1;
                }
                if (n) {
                    prfmsg(usrptr->substt = VFYPRU, current_user->work);
                } else {
                    restore_user_state(current_user, 0);
                    current_user->flags2 &= ~UF2_PRUNE;
                    current_user->counter3 = 0;
#endif
                    rstmbk();
                    injacr();
#ifndef GCWINNT
                    return (rc);
#endif
                }
#ifdef GCWINNT
                return (stay);
            case FURFMOR:
                command_number = sent_fugram_actions(usaptr->userid, 3);
                if (command_number >= 1) {
                    break;
#else
                break;
            case FURDBGN:
                n = received_fugram_menu(usaptr, FKTO);
                if (n < 1) {
                    if (n == 0) {
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
                    return (rc);
#endif
                }
#ifdef GCWINNT
                if (!command_number) {
                    outprf(usrnum);
                    rstmbk();
                    injacr();
#else
                break;
            case FURDMOR:
                n = received_fugram_actions(usaptr, FKTO);
                if (n < 1) {
                    if (n == 0) {
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
                    return (rc);
#endif
                }
#ifdef GCWINNT
                return (stay);
            case FURDQT:
                command_number = quote_fugram_prompt(usaptr->userid, 4);
                if (command_number >= 1) {
                    break;
#else
                break;
            case FURFBGN:
                n = sent_fugram_menu(usaptr, FKFROM);
                if (n < 1) {
                    if (n == 0) {
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
                    return (rc);
#endif
                }
#ifdef GCWINNT
                if (!command_number) {
                    outprf(usrnum);
                    rstmbk();
                    injacr();
#else
                break;
            case FURFMOR:
                n = sent_fugram_actions(usaptr, FKFROM);
                if (n < 1) {
                    if (n == 0) {
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
                    return (rc);
#endif
                }
#ifdef GCWINNT
                return (stay);
#else
                break;
            case FURDQT:
                n = quote_fugram_prompt(usaptr, FKTO);
                if (n < 1) {
                    if (n == 0) {
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
                    return (rc);
                }
                break;
#endif
            case FURDCP1:
            case FURDCP2:
            case FURDCP3:
            case FURDCP4:
            case FURDFW1:
            case FURDFW2:
#ifdef GCWINNT
                command_number = forward_fugram_prompt(usaptr->userid, 4, usrptr->substt);
                if (command_number >= 1) {
                    break;
                }
                if (!command_number) {
                    outprf(usrnum);
                    rstmbk();
                    injacr();
                }
                return (stay);
            case FURFCP1:
            case FURFCP2:
            case FURFCP3:
            case FURFCP4:
                command_number = forward_fugram_prompt(usaptr->userid, 3, usrptr->substt);
                if (command_number < 1) {
                    if (!command_number) {
#else
                n = forward_fugram_prompt(usaptr, FKTO, usrptr->substt);
                if (n < 1) {
                    if (n == 0) {
#endif
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
#ifdef GCWINNT
                    return (stay);
#else
                    return (rc);
                }
                break;
            case FURFCP1:
            case FURFCP2:
            case FURFCP3:
            case FURFCP4:
                n = forward_fugram_prompt(usaptr, FKFROM, usrptr->substt);
                if (n < 1) {
                    if (n == 0) {
                        outprf(usrnum);
                        rstmbk();
                        injacr();
                    }
                    return (rc);
#endif
                }
                break;
            }
        } while (!endcnc());
    }
    outprf(usrnum);
    rstmbk();
    if (current_user->saved_state >= 0 && current_user->saved_substate >= 0 &&
        current_user->module_state >= 0 && current_user->module_state != GCOMEDT) {
        current_user->module_state = usrptr->substt;
        usrptr->state = current_user->saved_state;
        usrptr->substt = current_user->saved_substate;
    }
#ifdef GCWINNT
    return (stay);
#else
    return (rc);
#endif
}

#ifdef GCWINNT
/*
 * Status handler, carries on with a command list.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Status handler, carries on with a command list.
 * No arguments; uses the host module/channel context.
 */
#endif
void handle_status(void)
{
#ifdef GCWINNT
    int found;
#else
    int more;
#endif

#ifdef GCWINNT
    if (status == 240) {
        if (btuoba(usrnum) < 8072) {
            btuinj(usrnum, 240);
            return;
        }
        current_user = channel_user(usrnum);
        if (current_user->flags & UF_CMDLST) {
            setmbk(message_block);
            stzcpy(command_record->num, scratch_buffer, 5);
            dfaSetBlk(commands_db);
            found = dfaAcqGT(command_record, current_user->work, 0);
            clrprf();
            while (found > 0) {
                if (btuoba(usrnum) < 8072) {
                    found = -1;
                } else {
                    if (haskey(command_record->key)) {
                        prfmsg(CMDLSTL, command_record->num, command_record->name1,
                               command_record->name2, command_record->permanent_description);
                        outprf(usrnum);
                    }
                    stzcpy(current_user->work, command_record->num, 56);
                    found = dfaAcqGT(command_record, command_record->num, 0);
                }
            }
            dfaRstBlk();
            if (!found) {
                prfmsg(CMDLSTB);
                outprf(usrnum);
#else
    if (status == CYCLE) {
        if (btuoba(usrnum) < 3072) {
            btuinj(usrnum, CYCLE);
        } else {
            current_user = channel_user(usrnum);
            if (current_user->flags & UF_CMDLST) {
                setmbk(message_block);
                stzcpy(command_record->num, scratch_buffer, 5);
                setbtv(commands_db);
                more = agtbtv(command_record, current_user->work, 0);
#endif
                clrprf();
#ifdef GCWINNT
                current_user->flags &= ~UF_CMDLST;
                injacr();
#else
                while (more > 0) {
                    if (btuoba(usrnum) < 3072) {
                        more = -1;
                    } else {
                        if (haskey(command_record->key)) {
                            prfmsg(CMDLSTL, command_record->num, command_record->name1,
                                   command_record->name2, command_record->permanent_description);
                            outprf(usrnum);
                        }
                        stzcpy(current_user->work, command_record->num, 56);
                        more = agtbtv(command_record, command_record, 0);
                    }
                }
                rstbtv();
                if (more == 0) {
                    prfmsg(CMDLSTB);
                    outprf(usrnum);
                    clrprf();
                    current_user->flags &= ~UF_CMDLST;
                    injacr();
                } else {
                    btuinj(usrnum, CYCLE);
                }
                clrprf();
                rstmbk();
#endif
            } else {
#ifdef GCWINNT
                btuinj(usrnum, 240);
#else
                dfsthn();
#endif
            }
#ifdef GCWINNT
            clrprf();
            rstmbk();
            return;
#endif
        }
#ifndef GCWINNT
    } else {
#endif
        dfsthn();
#ifdef GCWINNT
        return;
#endif
    }
#ifdef GCWINNT
    dfsthn();
#endif
}

#ifdef GCWINNT
/*
 * Find a command by name.
 * Str supplies the input text.
 */
#else
/*
 * Find a command by name.
 * Str supplies the input text.
 */
#endif
int find_command(char *str)
{
    int i;

    for (i = 0; i <= highest_command; i++) {
#ifdef GCWINNT
        current_command = &command_table[i].flags;
#else
        current_command = command_table + i;
#endif
        if ((sameas(str, current_command->name1) || sameas(str, current_command->name2)) &&
            !(current_command->flags & CM_DISABL) && haskey(current_command->key)) {
            if (sameas(str, current_command->name1)) {
                command_toggle = 1;
                stzcpy(command_name, current_command->name1, 9);
            } else {
                command_toggle = 2;
                stzcpy(command_name, current_command->name2, 9);
            }
            return (i);
        }
    }
    return (-1);
}

#ifdef GCWINNT
/*
 * Put the command name in place of @CMD.
 * Str supplies the input text.
 */
#else
/*
 * Put the command name in place of @CMD.
 * Str supplies the input text.
 */
#endif
char *expand_command_name(char *str)
{
#ifdef GCWINNT
    char *ptr;
    char *cr;
#else
    char *src;
    char *tagline;
#endif

#ifdef GCWINNT
    ptr = str;
    cr = strstr(str, "@CMD");
#else
    src = str;
    tagline = strstr(str, "@CMD");
#endif
    *large_buffer = 0;
#ifdef GCWINNT
    while (cr) {
        *cr = 0;
        strcat(large_buffer, ptr);
#else
    while (tagline != NULL) {
        *tagline = 0;
        strcat(large_buffer, src);
#endif
        strcat(large_buffer, command_name);
#ifdef GCWINNT
        ptr = cr + 4;
        cr = strstr(ptr, "@CMD");
#else
        src = tagline + 4;
        tagline = strstr(src, "@CMD");
#endif
    }
#ifdef GCWINNT
    strcat(large_buffer, ptr);
#else
    strcat(large_buffer, src);
#endif
    return (large_buffer);
}

#ifdef GCWINNT
/*
 * Display help on a command.
 * Command_number selects the global command.
 */
#else
/*
 * Display help on a command.
 * Command_number selects the global command.
 */
#endif
void show_command_help(int command_number)
{
    int i;

#ifdef GCWINNT
    dfaSetBlk(commands_db);
    if (dfaAcqEQ(command_record, spr("%0004d", command_number), 0)) {
#else
    setbtv(commands_db);
    if (acqbtv(command_record, spr("%0004d", command_number), 0)) {
#endif
        stzcpy(vdatmp, expand_command_name(command_record->syntax), 256);
        for (i = 0; i < 5; i++) {
            stzcpy(vdatmp + i * 256 + 256, expand_command_name(command_record->help[i]), 256);
        }
        prfmsg(CMDHELP, command_name, spr("(%s)", command_record->desc), vdatmp, vdatmp + 256,
               vdatmp + 512, vdatmp + 768, vdatmp + 1024, vdatmp + 1280);
    } else {
        prfmsg(NOHELP, command_name);
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * Display a menu of commands.
 * Menu selects the command menu; showkey includes access keys in the display.
 */
#else
/*
 * Display a menu of commands.
 * Menu selects the command menu; showkey includes access keys in the display.
 */
#endif
void show_command_menu(int menu, int showkey)
{
#ifdef GCWINNT
    char *colsep;
    int   col;
    int   i;
#endif
    char *name;
#ifndef GCWINNT
    char *sep;
    int   i, col;
#endif

#ifdef GCWINNT
    colsep = " \r";
#else
    sep = " \r";
#endif
    col = 1;
    prfmsg(menu);
    stzcpy(scratch_buffer, rawmsg(MNULINE), 256);
    for (i = 0; i <= highest_command; i++) {
#ifdef GCWINNT
        current_command = &command_table[i].flags;
        if (!(current_command->flags & CM_DISABL) && current_command->flags & showkey) {
            if (haskey(current_command->key)) {
                name = command_toggle == 1 ? current_command->name1 : current_command->name2;
                if (!*name) {
                    name = command_toggle == 1 ? current_command->name2 : current_command->name1;
                }
                if (*name) {
                    prf(scratch_buffer, name, current_command->desc, colsep[col ^= 1]);
                }
#else
        current_command = command_table + i;
        if (!(current_command->flags & CM_DISABL) && current_command->flags & showkey &&
            haskey(current_command->key)) {
            name = command_toggle == 1 ? current_command->name1 : current_command->name2;
            if (*name == '\0') {
                name = command_toggle == 1 ? current_command->name2 : current_command->name1;
            }
            if (*name) {
                prf(scratch_buffer, name, current_command->desc, sep[col ^= 1]);
#endif
            }
        }
    }
#ifdef GCWINNT
    if (!col) {
#else
    if (col == 0) {
#endif
        prf("\r");
    }
}

#ifdef GCWINNT
/*
 * Audit trail display settings.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Audit trail display settings.
 * No arguments; uses the host module/channel context.
 */
#endif
void set_audit_display(void)
{
#ifdef GCWINNT
    char changed;
#else
    char chg;
#endif

#ifdef GCWINNT
    changed = 0;
#else
    chg = 0;
#endif
    current_user = channel_user(usrnum);
    if (margc == 1) {
        prfmsg(AUDSET, current_user->flags & UF_NOAUD ? text_off : text_on,
               current_user->audit_style < 3 ? current_user->audit_style + 1 : 1, strlwr(margv[0]));
    } else if (sameas(margv[1], text_on)) {
        current_user->flags &= ~UF_NOAUD;
        prfmsg(AUDON);
#ifdef GCWINNT
        changed = 1;
#else
        chg = 1;
#endif
    } else if (sameas(margv[1], text_off)) {
        current_user->flags |= UF_NOAUD;
        prfmsg(AUDOFF);
#ifdef GCWINNT
        changed = 1;
#else
        chg = 1;
#endif
    } else if (sameas(margv[1], "1") || sameas(margv[1], "2") || sameas(margv[1], "3")) {
        current_user->audit_style = *margv[1] + 207;
        prfmsg(AUDSEL, margv[1]);
#ifdef GCWINNT
        changed = 1;
#else
        chg = 1;
#endif
    } else if (sameto(margv[1], text_list)) {
#ifdef GCWINNT
        memset(large_buffer, 0, 8072);
#else
        setmem(large_buffer, 3072, 0);
#endif
        sprintf(large_buffer, "%-5.5s %s%-32.32s %-20.20s%s", nctime(now()), ncdate(today()),
                "Line 1 text", spr("Chan %02X", channel[usrnum]), "Line 2 text");
        audit_text = large_buffer;
#ifdef GCWINNT
        for (changed = 0; changed < 3; changed++) {
            prfmsg(AUDHDR1 + changed);
            prfmsg(AUDSTY1 + changed);
        }
#else
        chg = 0;
        do {
            prfmsg(chg + AUDHDR1);
            prfmsg(chg + AUDSTY1);
            chg = chg + 1;
        } while (chg < 3);
#endif
    } else {
        prfmsg(INVOPT, margv[1]);
    }
#ifdef GCWINNT
    if (changed) {
#else
    if (chg) {
#endif
        save_user_settings(current_user, NULL, NULL, NULL, 0);
    }
}

#ifdef GCWINNT
/*
 * Display digits in a big font.
 * Title supplies the display title; message_number selects the message/screen; nopts supplies
 * the option count.
 */
void show_large_digits(char *title, int message_number, int nopts)
#else
/*
 * Display digits in a big font.
 * Digits supplies the digits; message_number selects the message/screen; ndigs limits the
 * displayed digit count.
 */
void show_large_digits(char *digits, int message_number, int ndigs)
#endif
{
    int   i;
    int   j;
#ifdef GCWINNT
    int   ch;
#else
    char *cr;
#endif
    char *dst;
#ifdef GCWINNT
    char *ptr;
#endif

#ifdef GCWINNT
    memset(vdatmp, 0, 3584);
    for (i = 0; i < nopts; i++) {
        ch = title[i] - '0';
        stzcpy(vdatmp + i * 128, rawmsg(FONT0 + ch), 128);
#else
    setmem(vdatmp, 3584, 0);
    for (i = 0; i < ndigs; i++) {
        j = digits[i] - '0';
        stzcpy(vdatmp + i * 128, rawmsg(j + FONT0), 128);
#endif
        stpans(vdatmp + i * 128);
    }
    for (i = 0; i < 5; i++) {
#ifdef GCWINNT
        for (j = 0; j < nopts; j++) {
#else
        for (j = 0; j < ndigs; j++) {
#endif
            if (j < 2) {
#ifdef GCWINNT
                dst = vdatmp + i * 128 + 1024;
#else
                dst = &vdatmp[i * 128] + 1024;
#endif
            } else if (j < 4) {
#ifdef GCWINNT
                dst = vdatmp + i * 128 + 1664;
#else
                dst = &vdatmp[i * 128] + 1664;
#endif
            } else if (j < 6) {
#ifdef GCWINNT
                dst = vdatmp + i * 128 + 2304;
#else
                dst = &vdatmp[i * 128] + 2304;
#endif
            } else {
#ifdef GCWINNT
                dst = vdatmp + i * 128 + 2944;
#else
                dst = &vdatmp[i * 128] + 2944;
#endif
            }
#ifdef GCWINNT
            ptr = strstr(vdatmp + j * 128, "\r");
            if (ptr) {
                *ptr = 0;
#else
            cr = strstr(vdatmp + j * 128, "\r");
            if (cr != NULL) {
                *cr = 0;
#endif
                strcat(dst, spr("%-5.5s ", vdatmp + j * 128));
#ifdef GCWINNT
                stzcpy(vdatmp + j * 128, ptr + 1, 128);
#else
                stzcpy(vdatmp + j * 128, cr + 1, 128);
#endif
            } else {
                strcat(dst, "     ");
            }
        }
    }
    prfmsg(message_number, vdatmp + 1024, vdatmp + 1664, vdatmp + 2304, vdatmp + 2944,
           vdatmp + 1152, vdatmp + 1792, vdatmp + 2432, vdatmp + 3072, vdatmp + 1280, vdatmp + 1920,
           vdatmp + 2560, vdatmp + 3200, vdatmp + 1408, vdatmp + 2048, vdatmp + 2688, vdatmp + 3328,
           vdatmp + 1536, vdatmp + 2176, vdatmp + 2816, vdatmp + 3456);
}

#ifdef GCWINNT
/*
 * Display user information and keys.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Display user information and keys.
 * No arguments; uses the host module/channel context.
 */
#endif
void show_user_keys(void)
{
#ifdef GCWINNT
    int rc;
    int message_number;  /* Entry in the message catalog */
#else
    int online;
    int msg;
#endif

#ifdef GCWINNT
    if (margc == 2 && haskey(command_table[36].key) &&
#else
    if (margc == 2 && haskey(command_table[FCKEYS].key) &&
#endif
        (sameas(margv[1], "/pky") || sameas(margv[1], "/cky"))) {
        if (sameas(margv[1], "/pky")) {
            current_user->flags ^= UF_PERKEY;
            prfmsg(current_user->flags & UF_PERKEY ? PKYON : PKYOFF);
        } else {
            current_user->flags ^= UF_CLSKEY;
            prfmsg(current_user->flags & UF_CLSKEY ? CKYON : CKYOFF);
        }
        save_user_settings(current_user, NULL, NULL, NULL, 0);
#ifdef GCWINNT
        return;
    }
    rstrin();
    stzcpy(scratch_buffer, find_account(margv[1]), 30);
    if (sameas(scratch_buffer, "+")) {
        prfmsg(NOPID);
#endif
    } else {
#ifdef GCWINNT
        if (sameas(scratch_buffer, "!")) {
            return;
        }
        rc = select_user(scratch_buffer, 0);
        if (rc < 0) {
            return;
        }
        message_number = haskey(system_config->sysop_info_key)   ? rc ? UINFON1 : UINFFF1
                         : haskey(system_config->staff_info_key) ? rc ? UINFON2 : UINFFF2
                         : rc                                    ? UINFON3
                                                                 : UINFFF3;
        prfmsg(message_number);
        if (haskey(command_table[36].key)) {
            if (current_user->flags & UF_PERKEY) {
                list_keyring(othuap->userid);
            }
            if (current_user->flags & UF_CLSKEY) {
                list_keyring(spr("&%s", othuap->curcls));
#else
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
        } else if (!sameas(scratch_buffer, "!")) {
            online = select_user(scratch_buffer, 0);
            if (online >= 0) {
                if (haskey(system_config->sysop_info_key)) {
                    msg = online != 0 ? UINFON1 : UINFFF1;
                } else if (haskey(system_config->staff_info_key)) {
                    msg = online != 0 ? UINFON2 : UINFFF2;
                } else {
                    msg = online != 0 ? UINFON3 : UINFFF3;
                }
                prfmsg(msg);
                if (haskey(command_table[FCKEYS].key)) {
                    if (current_user->flags & UF_PERKEY) {
                        list_keyring(othuap);
                    }
                    if (current_user->flags & UF_CLSKEY) {
                        list_keyring(spr("&%s", othuap->curcls));
                    }
                }
#endif
            }
        }
    }
#ifdef GCWINNT
    return;
#endif
}

#ifdef GCWINNT
/*
 * Look up a user's password.
 * Uid identifies the user.
 */
void show_user_password(char *uid)
#else
/*
 * Look up a user's password.
 * Userid identifies the user.
 */
void show_user_password(char *userid)
#endif
{
#ifdef GCWINNT
    stzcpy(scratch_buffer, find_account(uid), 30);
#else
    stzcpy(scratch_buffer, find_account(userid), 30);
#endif
    if (sameas(scratch_buffer, "+")) {
        prfmsg(NOPID);
#ifdef GCWINNT
    } else {
        if (sameas(scratch_buffer, "!") || select_user(scratch_buffer, 0) < 0) {
            return;
        }
        shocst("FU: Password Lookup", "[%s] looked up [%s]'s password", usaptr, othuap);
        sprintf(message_scratch, "[%s] looked up [%s]'s password", usaptr, othuap);
        append_audit_log("FU: Password Lookup", message_scratch);
#else
    } else if (!sameas(scratch_buffer, "!") && select_user(scratch_buffer, 0) >= 0) {
        fulog("FU: Password Lookup", "[%s] looked up [%s]'s password", usaptr->userid,
              othuap->userid);
#endif
        prfmsg(OTHPSW, othuap->psword);
    }
#ifdef GCWINNT
    return;
#endif
}

#ifdef GCWINNT
/*
 * List the keys on a keyring.
 * Keylst supplies the keyring.
 */
#else
/*
 * List the keys on a keyring.
 * Keylst supplies the keyring.
 */
#endif
char list_keyring(char *keylst)
{
#ifdef GCWINNT
    char  cnt;
#endif
    char *ptr;
#ifdef GCWINNT
    char *spc;
#else
    char *end;
    char  count;
#endif

    if (*keylst == '&') {
        prfmsg(CKRNGH2, strupr(keylst + 1));
    } else {
        prfmsg(PKYRNGH);
    }
    if (!getlst(keylst, vdatmp)) {
        prfmsg(KYRMSNG);
        return (0);
    }
#ifdef GCWINNT
    if (!*vdatmp) {
#else
    if (*vdatmp == '\0') {
#endif
        prfmsg(NKYRNG);
    } else {
#ifdef GCWINNT
        cnt = 0;
#else
        count = 0;
#endif
        ptr = vdatmp;
#ifdef GCWINNT
        spc = strstr(ptr, " ");
        while (spc) {
            cnt++;
            *spc = 0;
#else
        end = strstr(ptr, " ");
        while (end != NULL) {
            count = count + 1;
            *end = 0;
#endif
            prfmsg(OUTKEYS, ptr);
#ifdef GCWINNT
            if (!(cnt % 4)) {
#else
            if (count % 4 == 0) {
#endif
                prf("\r");
            }
#ifdef GCWINNT
            ptr = spc + 1;
            spc = strstr(ptr, " ");
#else
            ptr = end + 1;
            end = strstr(ptr, " ");
#endif
        }
        if (*ptr) {
            prfmsg(OUTKEYS, ptr);
        }
        prf("\r");
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Start displaying a file to a user.
 * Path names the file/directory; desc supplies the description; uid identifies the user; conf
 * selects confirmation; ftype selects the file display mode.
 */
int show_user_file(char *path, char *desc, char *uid, char conf, int ftype)
#else
/*
 * Start displaying a file to a user.
 * Path names the file/directory; desc supplies the description; userid identifies the user; conf
 * selects confirmation; ftype selects the file display mode.
 */
int show_user_file(char *path, char *desc, char *userid, char conf, int ftype)
#endif
{
#ifdef GCWINNT
    char found;
#else
    char ok;
#endif

#ifdef GCWINNT
    found = 1;
    if (sameas(usaptr->userid, uid)) {
#else
    ok = 1;
    if (sameas(usaptr->userid, userid)) {
#endif
        othusn = usrnum;
        othusp = usrptr;
    } else {
#ifdef GCWINNT
        found = 0;
        stzcpy(scratch_buffer, find_online_user(uid, "", haskey(system_config->see_invisible_key)),
               30);
#else
        ok = 0;
        stzcpy(scratch_buffer,
               find_online_user(userid, "", haskey(system_config->see_invisible_key)), 30);
#endif
        if (sameas(scratch_buffer, "+")) {
#ifdef GCWINNT
            prfmsg(MNYUSR, uid);
#else
            prfmsg(MNYUSR, userid);
#endif
        } else if (sameas(scratch_buffer, "!")) {
#ifdef GCWINNT
            prfmsg(NOUSR, uid);
#else
            prfmsg(NOUSR, userid);
#endif
        } else {
#ifdef GCWINNT
            found = 1;
#else
            ok = 1;
#endif
            onsysn(scratch_buffer, 1);
        }
    }
#ifdef GCWINNT
    if (found) {
#else
    if (ok) {
#endif
        other_user = channel_user(othusn);
        if (othusn == usrnum || !(othusp->flags & NOINJO)) {
            if (save_user_state(other_user, othusp, conf ? AVIEW : BVIEW)) {
                stzcpy(other_user->sender_id, usaptr->userid, 30);
                if ((other_user->fp = fopen(path, "rt")) == NULL) {
                    fclose(other_user->fp);
#ifdef GCWINNT
                    if (!*desc) {
#else
                    if (*desc == '\0') {
#endif
                        prfmsg(NOFTYPE, strupr(path));
                    } else {
                        prfmsg(NOFPIC, desc);
                    }
                    restore_user_state(other_user, -1);
#ifndef GCWINNT
                    return (1);
                }
                if (ftype == 46) {
                    other_user->flags &= ~UF_XLTTXV;
#endif
                } else {
#ifdef GCWINNT
                    if (ftype == 46) {
                        other_user->flags &= ~UF_XLTTXV;
#else
                    other_user->flags |= UF_XLTTXV;
                }
                if (othusn != usrnum) {
                    if (*desc) {
                        prfmsg(PICSENT, desc, scratch_buffer);
                        return (1);
#endif
                    } else {
#ifdef GCWINNT
                        other_user->flags |= UF_XLTTXV;
                    }
                    if (othusn != usrnum) {
                        if (*desc) {
                            prfmsg(PICSENT, desc, scratch_buffer);
                        } else {
                            prfmsg(FILSENT, path, scratch_buffer);
                        }
                    } else {
                        return (-1);
#else
                        prfmsg(FILSENT, path, scratch_buffer);
                        return (1);
#endif
                    }
                }
#ifndef GCWINNT
                return (-1);
#endif
            } else {
                prfmsg(ISFUBSY, other_user);
            }
        } else {
            prfmsg(ISBUSY, other_user);
        }
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Start displaying a picture to a user.
 * Picnam names the picture; uid identifies the user.
 */
int show_user_picture(char *picnam, char *uid)
#else
/*
 * Start displaying a picture to a user.
 * Userid identifies the user; picnam names the picture.
 */
int show_user_picture(char *userid, char *picnam)
#endif
{
#ifdef GCWINNT

    onsysn(picnam, 1);
#else
    onsysn(userid, 1);
#endif
    other_user = channel_user(othusn);
#ifdef GCWINNT
    memset(picture_record, 0, sizeof(struct fu_picture));
    stzcpy(scratch_buffer, strupr(uid), 9);
    stzcpy(picture_record->prefix, spr("%s%s", "\001\002\001", scratch_buffer), 12);
    dfaSetBlk(pictures_db);
    if (dfaAcqEQ(picture_record, picture_record, 0)) {
        if (haskey(picture_record->send_key)) {
            if (othkey(picture_record->receive_key)) {
                if (usrnum == othusn || !(other_user->flags & UF_NOPICS) ||
                    haskey(system_config->page_override_key)) {
                    return (show_user_file(picture_record->path, picture_record->name,
                                           othuap->userid, 0, 48));
                }
                prfmsg(PICDISB, othuap);
            } else if (othusn == usrnum) {
                prfmsg(PICUNOA, picture_record->name);
            } else {
                prfmsg(PICONOA, othuap, picture_record->name);
#else
    setmem(picture_record, sizeof(struct fu_picture), 0);
    stzcpy(scratch_buffer, strupr(picnam), 9);
    stzcpy(picture_record->num, spr("%s%s", PICPFX, scratch_buffer), 12);
    setbtv(pictures_db);
    if (acqbtv(picture_record, picture_record, 0) && haskey(picture_record->send_key)) {
        if (othkey(picture_record->receive_key)) {
            if (usrnum == othusn || !(other_user->flags & UF_NOPICS) ||
                haskey(system_config->page_override_key)) {
                return (show_user_file(picture_record->path, picture_record->name, othuap->userid,
                                       0, 48));
#endif
            }
#ifndef GCWINNT
            prfmsg(PICDISB, othuap);
        } else if (othusn == usrnum) {
            prfmsg(PICUNOA, picture_record->name);
#endif
        } else {
#ifdef GCWINNT
            prfmsg(PICNFND, scratch_buffer);
#else
            prfmsg(PICONOA, othuap, picture_record->name);
#endif
        }
    } else {
        prfmsg(PICNFND, scratch_buffer);
    }
    return (1);
}

#ifdef GCWINNT
/*
 * Put commas in a number.
 * Byte_count supplies the count.
 */
char *format_byte_count(unsigned long byte_count)
#else
/*
 * Put commas in a number.
 * Byte_count supplies the count.
 */
char *format_byte_count(long byte_count)
#endif
{
#ifdef GCWINNT
    char  buf[20];
    char  i;
#endif
    char *src;
#ifndef GCWINNT
    char  dst;
    char  buf[18];
#endif

#ifdef GCWINNT
    i = 15;
#else
    dst = 15;
#endif
    stzcpy(buf, ul2as(byte_count), 17);
#ifdef GCWINNT
    for (src = &buf[strlen(buf) - 1]; src != buf; src--) {
        buf[i--] = *src;
        if (!(i % 4)) {
            buf[i--] = ',';
#else
    src = &buf[strlen(buf) - 1];
    while (src != buf) {
        buf[dst] = *src;
        dst--;
        if (dst % 4 == 0) {
            buf[dst] = ',';
            dst--;
#endif
        }
#ifndef GCWINNT
        src--;
#endif
    }
#ifdef GCWINNT
    buf[i] = *src;
    return (spr("%s", &buf[i]));
#else
    buf[dst] = *src;
    return (spr("%s", &buf[dst]));
#endif
}

#ifdef GCWINNT
/*
 * Start a directory listing.
 * Path names the file/directory.
 */
#else
/*
 * Start a directory listing.
 * Path names the file/directory.
 */
#endif
char start_directory_list(char *path)
{
#ifdef GCWINNT
    char  lastch;
    char  spec[63];
    char  drvltr;
    char *colon;
#else
    char *ptr;
    char  drv;
    char  letter;
    char  spec[62];
#endif

#ifdef GCWINNT
    lastch = path[strlen(path) - 1];
#else
    drv = path[strlen(path) - 1];
#endif
    stzcpy(spec, path, 56);
#ifdef GCWINNT
    switch (lastch) {
#else
    switch (drv) {
#endif
    case ':':
    case '\\':
        strcat(spec, "*.*");
        break;
    default:
        if (samend(spec, "..")) {
            strcat(spec, "\\*.*");
        } else if (fnd1st(current_user->fb, spec, 16) && current_user->fb->ff_attrib & FA_DIREC &&
                   fnd1st(current_user->fb, spr("%s\\*.*", spec), 16)) {
            strcat(spec, "\\*.*");
        }
#ifdef GCWINNT
        break;
#endif
    }
    strupr(spec);
#ifdef GCWINNT
    current_user->counter3 = lastch = volser(spec);
    if (lastch > 0) {
        drvltr = lastch + 64;
    } else {
        drvltr = getdisk() + 65;
    }
    debug_log("FOllowing is Path", 0);
    debug_log("Remember, A is 1", 0);
    debug_log(spec, 0);
    debug_log("Drvnum path is ", volser(spec));
    debug_log("c is ", lastch);
    debug_log("tempint is ", current_user->counter3);
    debug_log("DONE!", 0);
    memset(large_buffer, 0, 8072);
    memset(vdatmp, 0, vdasiz);
    if (!(colon = strstr(spec, ":"))) {
#else
    current_user->counter3 = drv = drvnum(spec);
    letter = drv > 0 ? drv + 64 : getdisk() + 65;
    setmem(large_buffer, 3072, 0);
    setmem(vdatmp, vdasiz, 0);
    if ((ptr = strstr(spec, ":")) == NULL) {
#endif
        if (spec[0] == '\\') {
#ifdef GCWINNT
            sprintf(large_buffer, "%c:%s", drvltr, spec);
#else
            sprintf(large_buffer, "%c:%s", letter, spec);
#endif
        } else {
#ifdef GCWINNT
            getcurdir(lastch, scratch_buffer);
            sprintf(large_buffer, "%c:%s\\%s", drvltr, scratch_buffer, spec);
#else
            getcurdir(drv, scratch_buffer);
            sprintf(large_buffer, "%c:%s\\%s", letter, scratch_buffer, spec);
#endif
        }
#ifdef GCWINNT
    } else if (colon[1] != '\\') {
        getcurdir(lastch, vdatmp);
        sprintf(large_buffer, "%c:%s\\%s", drvltr, vdatmp, colon + 1);
#else
    } else if (ptr[1] != '\\') {
        getcurdir(drv, vdatmp);
        sprintf(large_buffer, "%c:%s\\%s", letter, vdatmp, ptr + 1);
#endif
    } else {
        strcpy(large_buffer, spec);
    }
#ifdef GCWINNT
    if (fnd1st(current_user->fb, spr("%c:*.*", drvltr), 8)) {
#else
    if (fnd1st(current_user->fb, spr("%c:*.*", letter), 8)) {
#endif
        sprintf(scratch_buffer, spr("%.8s", current_user->fb->ff_name));
        if (strlen(current_user->fb->ff_name) > 9) {
#ifdef GCWINNT
            strcat(scratch_buffer, &current_user->fb->ff_name[9]);
#else
            strcat(scratch_buffer, current_user->fb->ff_name + 9);
#endif
        }
    } else {
        *scratch_buffer = 0;
    }
#ifdef GCWINNT
    fnsplit(large_buffer, vdatmp, vdatmp + 3, vdatmp + 256, vdatmp + 256);
    colon = vdatmp + 3;
    if (samend(colon, "\\.\\")) {
        colon[strlen(colon) - 3] = 0;
    } else if (strlen(colon) > 1 && samend(colon, "\\")) {
        colon[strlen(colon) - 1] = 0;
#else
    fnsplit(large_buffer, vdatmp, vdatmp + 3, vdatmp + 66, vdatmp + 9);
    ptr = vdatmp + 3;
    if (samend(ptr, "\\.\\")) {
        ptr[strlen(ptr) - 3] = 0;
    } else if (strlen(ptr) > 1 && samend(ptr, "\\")) {
        ptr[strlen(ptr) - 1] = 0;
#endif
    }
#ifdef GCWINNT
    if (*colon != '\\') {
#else
    if (*ptr != '\\') {
#endif
        sprintf(large_buffer, "%s\\%s", vdatmp, vdatmp + 3);
    } else {
        sprintf(large_buffer, "%s%s", vdatmp, vdatmp + 3);
    }
    if (*scratch_buffer) {
#ifdef GCWINNT
        prfmsg(DIRHD1, drvltr, scratch_buffer, large_buffer);
#else
        prfmsg(DIRHD1, letter, scratch_buffer, large_buffer);
#endif
    } else {
#ifdef GCWINNT
        prfmsg(DIRHD2, drvltr, large_buffer);
#else
        prfmsg(DIRHD2, letter, large_buffer);
#endif
    }
    if (fnd1st(current_user->fb, spec, 16)) {
        current_user->counter1 = current_user->counter2 = 0;
#ifdef GCWINNT
        current_user->total = 0;
#else
        current_user->total = 0L;
#endif
        prf("%s", format_directory_entry(current_user));
        return (1);
    }
    prfmsg(NODIR);
    return (0);
}

#ifdef GCWINNT
/*
 * Format one line of a directory listing.
 * Ptr points to the user record.
 */
#else
/*
 * Format one line of a directory listing.
 * Ptr points to the user record.
 */
#endif
char *format_directory_entry(struct fu_user *ptr)
{
#ifndef GCWINNT
    char *ptr2;
#endif
    char  hour;
#ifdef GCWINNT
    char  extn[7];
#else
    char  type;
    char  ext[4];
#endif
    char  name[8];
#ifdef GCWINNT
    char *ext;
    char  idx;
#endif

#ifdef GCWINNT
    if (ptr->fb->ff_name[0] != '.' && (ext = strstr(ptr->fb->ff_name, ".")) != NULL) {
        *ext = 0;
#else
    if (ptr->fb->ff_name[0] != '.' && (ptr2 = strstr(ptr->fb->ff_name, ".")) != NULL) {
        *ptr2 = 0;
#endif
        stzcpy(name, ptr->fb->ff_name, 9);
#ifdef GCWINNT
        stzcpy(extn, ext + 1, 4);
        *ext = '.';
#else
        stzcpy(ext, ptr2 + 1, 4);
        *ptr2 = '.';
#endif
    } else {
        stzcpy(name, ptr->fb->ff_name, 12);
    }
    hour = (ptr->fb->ff_ftime >> 11 & 0x1f) % 12;
    if (!hour) {
        hour = 12;
    }
    if (ptr->fb->ff_attrib & FA_DIREC) {
        ptr->counter2++;
    } else {
        ptr->counter1++;
        ptr->total += ptr->fb->ff_fsize;
    }
#ifdef GCWINNT
    ext = extn;
#else
    ptr2 = ext;
#endif
    if (ptr->fb->ff_attrib & FA_DIREC) {
#ifdef GCWINNT
        idx = 0;
#else
        type = 0;
#endif
    } else {
#ifdef GCWINNT
        for (idx = 0; idx < 13; idx++) {
            if (sameas(ext, binary_extensions[idx])) {
#else
        type = 0;
        do {
            if (sameas(ptr2, binary_extensions[type])) {
#endif
                break;
            }
#ifdef GCWINNT
        }
        idx++;
#else
            type = type + 1;
        } while (type < 13);
        type++;
#endif
    }
    setmbk(message_block);
    if (ptr->flags & UF_DIRWID) {
#ifdef GCWINNT
        stzcpy(scratch_buffer, rawmsg(DWIDDIR + idx), 256);
#else
        stzcpy(scratch_buffer, rawmsg(type + DWIDDIR), 256);
#endif
        sprintf(large_buffer, scratch_buffer, ptr->fb->ff_name);
        strcpy(vdatmp, large_buffer);
        stpans(vdatmp);
#ifdef GCWINNT
        if ((idx = strlen(vdatmp)) < 15) {
            for (; idx < 15; idx++) {
#else
        if ((type = strlen(vdatmp)) < 15) {
            while (type < 15) {
#endif
                strcat(large_buffer, " ");
#ifndef GCWINNT
                type = type + 1;
#endif
            }
        }
#ifdef GCWINNT
        if (!((ptr->counter1 + ptr->counter2) % 5)) {
#else
        if ((ptr->counter1 + ptr->counter2) % 5 == 0) {
#endif
            strcat(large_buffer, "\r");
        }
    } else {
#ifdef GCWINNT
        stzcpy(scratch_buffer, rawmsg(DLNGDIR + idx), 256);
        sprintf(large_buffer, scratch_buffer, name, extn,
#else
        stzcpy(scratch_buffer, rawmsg(type + DLNGDIR), 256);
        sprintf(large_buffer, scratch_buffer, name, ext,
#endif
                ptr->fb->ff_attrib & FA_DIREC ? "<DIR>" : format_byte_count(ptr->fb->ff_fsize),
                ncdate(ptr->fb->ff_fdate),
                spr("%2d:%02d%c", hour, ptr->fb->ff_ftime >> 5 & 0x3f,
#ifdef GCWINNT
                    (ptr->fb->ff_ftime >> 11 & 0x1f) / 12 ? 'p' : 'a'));
#else
                    (ptr->fb->ff_ftime >> 11 & 0x1f) / 12 != 0 ? 'p' : 'a'));
#endif
    }
    rstmbk();
    return (large_buffer);
}

#ifdef GCWINNT
/*
 * Suspend a user for some days or minutes.
 * Uid identifies the user; rsn supplies the reason; days supplies the day count or transfer
 * mode; perm selects permanent suspension.
 */
void suspend_user(char *uid, char *rsn, int days, char perm)
#else
/*
 * Suspend a user for some days or minutes.
 * Userid identifies the user; rsn supplies the reason; days supplies the day count or transfer
 * mode; perm selects permanent suspension.
 */
void suspend_user(char *userid, char *rsn, int days, char perm)
#endif
{
#ifdef GCWINNT
    int  mins;
    int  curtime;
    int  curdate;
    int  daycnt;
    int  addhrs;
    int  addmins;
#else
    int  tim;
    int  dat;
    int  cofd;
    int  minuts;
#endif
    int  hour;
    int  min;
    int  sec;
#ifdef GCWINNT
    char badtim;
    char datstr[11];
    char format_time[12];
#else
    char wassus;
    char enddat[10];
    char endtim[10];
    long newdat;
    int  hours, mins;
#endif

#ifdef GCWINNT
    if (uhskey(uid, system_config->no_suspension_key)) {
        prfmsg(SSERR1, uid);
#else
    if (uhskey(userid, system_config->no_suspension_key)) {
        prfmsg(SSERR1, userid);
#endif
        return;
    }
#ifdef GCWINNT
    if (select_user(uid, 0) >= 0) {
        curtime = now();
        curdate = today();
        daycnt = cofdat(curdate);
        if (!days) {
#else
    if (select_user(userid, 0) >= 0) {
        tim = now();
        dat = today();
        cofd = cofdat(dat);
        if (days == 0) {
#endif
            prfmsg(SSERR2);
            return;
        }
#ifdef GCWINNT
        if (!user_is_suspended(other_user, &curdate, &curtime)) {
#else
        if (!user_is_suspended(other_user, &dat, &tim)) {
#endif
            if (days < 0) {
#ifdef GCWINNT
                prfmsg(SSERR3, uid);
#else
                prfmsg(SSERR3, userid);
#endif
                return;
            }
#ifdef GCWINNT
            badtim = 0;
            prfmsg(SSPREV1, uid);
#else
            wassus = 0;
            prfmsg(SSPREV1, userid);
#endif
        } else {
#ifdef GCWINNT
            badtim = 1;
            prfmsg(SSPREV2, uid, ncdate(other_user->suspension_date),
#else
            wassus = 1;
            prfmsg(SSPREV2, userid, ncdate(other_user->suspension_date),
#endif
                   nctime(other_user->suspension_time));
        }
        if (perm) {
            if (days < -366 || days > 366) {
                clrprf();
                prfmsg(SSERR4, days);
                return;
            }
#ifdef GCWINNT
            if (!badtim) {
                other_user->suspension_date = datofc(daycnt + days);
                other_user->suspension_time = curtime;
#else
            if (!wassus) {
                other_user->suspension_date = datofc(cofd + days);
                other_user->suspension_time = tim;
#endif
            } else {
#ifdef GCWINNT
                days += cofdat(other_user->suspension_date);
                other_user->suspension_date = datofc(days);
#else
                newdat = cofdat(other_user->suspension_date) + days;
                other_user->suspension_date = datofc((int)newdat);
#endif
            }
        } else {
            if (days < -1439 || days > 1439) {
                clrprf();
                prfmsg(SSERR5, days);
                return;
            }
            mins = abs(days);
#ifdef GCWINNT
            addhrs = mins / 60;
            addmins = mins - addhrs * 60;
            if (!badtim) {
                other_user->suspension_date = curdate;
                other_user->suspension_time = curtime;
#else
            hours = mins / 60;
            minuts = mins - hours * 60;
            if (!wassus) {
                other_user->suspension_date = dat;
                other_user->suspension_time = tim;
#endif
            }
            sscanf(nctime(other_user->suspension_time), "%d:%d:%d", &hour, &min, &sec);
            if (days > 0) {
#ifdef GCWINNT
                min += addmins;
#else
                min += minuts;
#endif
                if (min > 59) {
#ifdef GCWINNT
                    addhrs++;
#else
                    hours++;
#endif
                    min -= 60;
                }
#ifdef GCWINNT
                hour += addhrs;
#else
                hour += hours;
#endif
                if (hour > 23) {
                    hour -= 24;
                    other_user->suspension_date = datofc(cofdat(other_user->suspension_date) + 1);
                }
            } else {
#ifdef GCWINNT
                min -= addmins;
#else
                min -= minuts;
#endif
                if (min < 0) {
                    min += 60;
#ifdef GCWINNT
                    addhrs++;
#else
                    hours++;
#endif
                }
#ifdef GCWINNT
                hour -= addhrs;
#else
                hour -= hours;
#endif
                if (hour < 0) {
                    hour += 24;
                    other_user->suspension_date = datofc(cofdat(other_user->suspension_date) - 1);
                }
            }
            other_user->suspension_time = dctime(spr("%d:%d:%d", hour, min, sec));
        }
#ifdef GCWINNT
        if (user_is_suspended(other_user, &curdate, &curtime)) {
            stzcpy(datstr, ncdate(other_user->suspension_date), 10);
            stzcpy(format_time, nctime(other_user->suspension_time), 10);
            prfmsg(SSNOW1, uid, datstr, format_time);
            shocst("FU: User Suspended", "Who? %s  By: %s", uid, usaptr);
            sprintf(message_scratch, "Who? %s  By: %s", uid, usaptr);
            append_audit_log("FU: User Suspended", message_scratch);
            shocst("FU: User Suspended <cont>", "Until: %s (%s)", datstr, format_time);
            sprintf(message_scratch, "Until: %s (%s)", datstr, format_time);
            append_audit_log("FU: User Suspended <cont>", message_scratch);
            if (onsysn(uid, 1)) {
#else
        if (user_is_suspended(other_user, &dat, &tim)) {
            stzcpy(enddat, ncdate(other_user->suspension_date), 10);
            stzcpy(endtim, nctime(other_user->suspension_time), 10);
            prfmsg(SSNOW1, userid, enddat, endtim);
            fulog("FU: User Suspended", "Who? %s  By: %s", userid, usaptr->userid);
            fulog("FU: User Suspended <cont>", "Until: %s (%s)", enddat, endtim);
            if (onsysn(userid, 1)) {
#endif
                outprf(usrnum);
                clrprf();
#ifdef GCWINNT
                if (rsn) {
                    prfmsg(othusp->flags & ISGCSU ? SRMSGCS : SRMSGAA,
#else
                if (rsn != NULL) {
                    prfmsg(othusp->flags & WGSUSR ? SRMSGCS : SRMSGAA,
#endif
                           ncdate(other_user->suspension_date), nctime(other_user->suspension_time),
                           rsn);
                } else {
#ifdef GCWINNT
                    prfmsg(othusp->flags & ISGCSU ? SSMSGCS : SSMSGAA,
#else
                    prfmsg(othusp->flags & WGSUSR ? SSMSGCS : SSMSGAA,
#endif
                           ncdate(other_user->suspension_date),
                           nctime(other_user->suspension_time));
                }
                othusp->flags &= ~NOINJO;
                othusp->flags &= ~INJOIP;
                tvar_fuo_seeya();
                injoth();
                clrprf();
                prfmsg(FUBOOT, scratch_buffer);
            }
        } else {
            rsn = "";
            other_user->suspension_date = other_user->suspension_time = 0;
#ifdef GCWINNT
            prfmsg(SSNOW2, uid);
            shocst("FU: User Unsuspended", "Who? %s  By: %s", uid, usaptr);
            sprintf(message_scratch, "Who? %s  By: %s", uid, usaptr);
            append_audit_log("FU: User Unsuspended", message_scratch);
#else
            prfmsg(SSNOW2, userid);
            fulog("FU: User Unsuspended", "Who? %s  By: %s", userid, usaptr->userid);
#endif
        }
        save_user_settings(other_user, NULL, NULL, rsn, 0);
    }
}

#ifdef GCWINNT
/*
 * Is a user suspended?.
 * Ptr points to the user record; date supplies the packed date; time supplies the packed time.
 */
char user_is_suspended(struct fu_user *ptr, long *date, long *time)
#else
/*
 * Is a user suspended?.
 * Ptr points to the user record; datp optionally receives the ending date; timp optionally
 * receives the ending time.
 */
char user_is_suspended(struct fu_user *ptr, int *datp, int *timp)
#endif
{
    unsigned dat;
    unsigned tim;

#ifdef GCWINNT
    dat = !date ? today() : *date;
    tim = !time ? now() : *time;
    if (dat < ptr->suspension_date || dat == ptr->suspension_date && tim < ptr->suspension_time) {
#else
    dat = datp == NULL ? today() : *datp;
    tim = timp == NULL ? now() : *timp;
    if ((unsigned)ptr->suspension_date > dat ||
        ((unsigned)ptr->suspension_date == dat && (unsigned)ptr->suspension_time > tim)) {
#endif
        return (1);
    }
    return (0);
}

#ifdef GCWINNT
/*
 * Start the list of recent callers.
 * Arg supplies the list command argument.
 */
#else
/*
 * Start the list of recent callers.
 * Arg supplies the list command argument.
 */
#endif
char start_recent_callers(char *arg)
{
#ifdef GCWINNT
    char found;
#else
    char ok;
#endif

#ifdef GCWINNT
    found = 0;
    current_user->total = last_recent_number + 1;
    dfaSetBlk(recent_callers_db);
    if (dfaAcqLT(NULL, &current_user->total, 0)) {
#else
    ok = 0;
    current_user->total = last_recent_number + 1L;
    setbtv(recent_callers_db);
    if (altbtv(NULL, &current_user->total, 0)) {
#endif
        if (save_user_state(current_user, usrptr, RCNTHDR)) {
            stzcpy(current_user->work, arg, 56);
            if (!(usrptr->flags & NOINJO)) {
                usrptr->flags |= NOINJO;
                current_user->flags |= UF_BSYFU;
            } else {
                current_user->flags &= ~UF_BSYFU;
            }
            current_user->counter1 = 0;
            current_user->counter2 = now();
#ifdef GCWINNT
            found = 1;
#else
            ok = 1;
#endif
        } else {
            prfmsg(RCTNOT);
        }
    } else {
        prfmsg(NORCNT);
    }
#ifdef GCWINNT
    dfaRstBlk();
    return (found);
#else
    rstbtv();
    return (ok);
#endif
}

#ifdef GCWINNT
/*
 * Do a global command: 1=done, -1=no prompt, -2=output is done.
 * Command_number selects the global command.
 */
#else
/*
 * Do a global command: 1=done, -1=no prompt, -2=output is done.
 * Command_number selects the global command.
 */
#endif
int dispatch_global_command(int command_number)
{
#ifdef GCWINNT
    long           num;
#else
    int            rc;
    int            tmp;
#endif
    int            i;
#ifdef GCWINNT
    int            result;
    int            quot;
#else
    int            num;
    int            attr;
    char           flag;
#endif
    char          *ptr;
#ifdef GCWINNT
    long           amount;
    unsigned       attr;
    char           flags;
    struct clstab *clsp;
#else
    long           amt;
    struct clstab *cls;
#endif

#ifdef GCWINNT
    result = 1;
#else
    rc = 1;
#endif
    switch (command_number) {
#ifdef GCWINNT
    case 0:
        show_command_menu(14, 16);
#else
    case 0: /* FU Globals MENU of commands */
        show_command_menu(MNUHDR1, CM_MENU1);
#endif
        prfmsg(MNUFTR);
        break;
#ifdef GCWINNT
    case 1:
        show_command_menu(15, 32);
#else
    case 1: /* FU Globals SYSOP menu */
        show_command_menu(MNUHDR2, CM_MENU2);
#endif
        prfmsg(MNUFTR);
        break;
#ifdef GCWINNT
    case 2:
        show_command_menu(14, 16);
        show_command_menu(16, 32);
#else
    case 2: /* FU Globals USER & SYSOP menus */
        show_command_menu(MNUHDR1, CM_MENU1);
        show_command_menu(MNUHDR3, CM_MENU2);
#endif
        prfmsg(MNUFTR);
        break;
#ifdef GCWINNT
    case 3:
#else
    case 3: /* ANSI Graphics toggle Command */
#endif
        usaptr->ansifl ^= ANSON;
        stansi();
        prfmsg(usaptr->ansifl & ANSON ? ANSION : ANSIOFF);
        break;
#ifdef GCWINNT
    case 4:
#else
    case 4: /* Default EDITOR Toggle Command */
#endif
        usaptr->usrprf ^= PRFLIN;
        prfmsg(usaptr->usrprf & PRFLIN ? EDLIN : EDFSE);
        break;
#ifdef GCWINNT
    case 5:
#else
    case 5: /* View an FU Global cmd setting */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if ((num = find_command(margv[1])) >= 0) {
#else
        } else if ((num = find_command(margv[1])) >= 0) {
#endif
            show_command(num);
#ifdef GCWINNT
            break;
#else
        } else {
            prfmsg(INVOPT, margv[1]);
#endif
        }
#ifdef GCWINNT
        prfmsg(INVOPT, margv[1]);
#endif
        break;
#ifdef GCWINNT
    case 6:
#else
    case 6: /* Toggle audit trail messages */
#endif
        set_audit_display();
        break;
#ifdef GCWINNT
    case 7:
#else
    case 7: /* Set your echo ON or OFF */
#endif
        if (margc > 1 && (sameas(margv[1], text_on) || sameas(margv[1], text_off))) {
            if (sameas(margv[1], text_on)) {
                echonu(usrnum);
                prfmsg(ECHOON);
#ifdef GCWINNT
                break;
#else
            } else {
                btuech(usrnum, 0);
                prfmsg(ECHOOFF);
#endif
            }
#ifdef GCWINNT
            btuech(usrnum, 0);
            prfmsg(ECHOOFF);
            break;
#else
        } else {
            show_command_help(command_number);
#endif
        }
#ifdef GCWINNT
        show_command_help(command_number);
#endif
        break;
#ifdef GCWINNT
    case 8:
#else
    case 8: /* Clear your screen */
#endif
        if (usaptr->ansifl & ANSON) {
            prf("\033[2J");
#ifdef GCWINNT
            break;
#else
        } else {
            prfmsg(NOCLS);
#endif
        }
#ifdef GCWINNT
        prfmsg(NOCLS);
#endif
        break;
#ifdef GCWINNT
    case 9:
#else
    case 9: /* Current TIME & DATE (Simple) */
#endif
        prfmsg(CURTD);
        break;
#ifdef GCWINNT
    case 10:
    case 11:
#else
    case 10: /* Current TIME & DATE (Fancy) */
    case 11: /* Current TIME (Fancy) */
#endif
        gettime(&current_time);
#ifdef GCWINNT
        if (!current_time.ti_hour) {
#else
        if (current_time.ti_hour == '\0') {
#endif
            i = 12;
#ifdef GCWINNT
        } else if (current_time.ti_hour > 12) {
            i = current_time.ti_hour - 12;
#endif
        } else {
#ifdef GCWINNT
            i = current_time.ti_hour;
#else
            i = current_time.ti_hour > 12 ? current_time.ti_hour - 12 : current_time.ti_hour;
#endif
        }
        sprintf(scratch_buffer, "%02d%02d%02d%02d", i, current_time.ti_min, current_time.ti_sec,
                current_time.ti_hund);
        show_large_digits(scratch_buffer, current_time.ti_hour < 12 ? FTIMEAM : FTIMEPM, 6);
        if (command_number == 11) {
            break;
        }
#ifdef GCWINNT
    case 12:
#else
    case 12: /* Today's DATE (Fancy) */
#endif
        getdate(&current_date);
        sprintf(scratch_buffer, "%02d%02d%04d", current_date.da_mon, current_date.da_day,
                current_date.da_year);
        show_large_digits(scratch_buffer, BIGDATE, 8);
        break;
#ifdef GCWINNT
    case 13:
#else
    case 13: /* Toggle/Set Screen Length */
#endif
        if (margc == 1) {
            num = usaptr->scnbrk != 2 ? 2 : 24;
        } else if (!alldgs(margv[1]) || (num = atol(margv[1])) < 3 || num > 99) {
            prfmsg(INVOPT, margv[1]);
            break;
        }
        usaptr->scnbrk = num;
        rstrxf();
        if (usaptr->scnbrk == 2) {
            prfmsg(SLCNT);
#ifdef GCWINNT
            break;
#else
        } else {
            prfmsg(SLSET, num);
#endif
        }
#ifdef GCWINNT
        prfmsg(SLSET, num);
#endif
        break;
#ifdef GCWINNT
    case 14:
#else
    case 14: /* Set your screen WIDTH */
#endif
        if (margc == 1) {
            prfmsg(SCWCUR, usaptr->scnwid);
#ifdef GCWINNT
            break;
        }
        if (alldgs(margv[1]) && (num = atol(margv[1])) > 33 && num < 133) {
#else
        } else if (alldgs(margv[1]) && (num = atol(margv[1])) > 33 && num < 133) {
#endif
            usaptr->scnwid = num;
            btutsw(usrnum, num);
            prfmsg(SCWSET, num);
#ifdef GCWINNT
            break;
#else
        } else {
            prfmsg(INVOPT, margv[1]);
#endif
        }
#ifdef GCWINNT
        prfmsg(INVOPT, margv[1]);
#endif
        break;
#ifdef GCWINNT
    case 15:
#else
    case 15: /* Change your language */
#endif
        if (margc == 1) {
            prfmsg(LANGHD);
#ifdef GCWINNT
            for (i = 0; i < nlingo; i++) {
#else
            for (i = 0; nlingo > i; i++) {
#endif
                prfmsg(LANGLN, i + 1, languages[i], languages[i]->desc);
            }
            prfmsg(LANGFT, command_name);
#ifdef GCWINNT
            break;
#else
        } else if (alldgs(margv[1]) && (i = atol(margv[1]) - 1) >= 0 && nlingo > i) {
            extptr->lingo = clingo = i;
            prfmsg(LANGCHG, languages[i]);
        } else {
            prfmsg(INVOPT, margv[1]);
#endif
        }
#ifdef GCWINNT
        if (alldgs(margv[1])) {
            i = atol(margv[1]);
            i--;
            if (i >= 0 && i < nlingo) {
                clingo = i;
                usrptr->lingo = i;
                prfmsg(LANGCHG, languages[i]);
                break;
            }
        }
        prfmsg(INVOPT, margv[1]);
#endif
        break;
#ifdef GCWINNT
    case 16:
#else
    case 16: /* Change your password */
#endif
        if (save_user_state(current_user, usrptr, OLDPWD)) {
#ifdef GCWINNT
            echsec('*', 9);
            result = -1;
            break;
#else
            echsec(42, 9);
            rc = -1;
        } else {
            prfmsg(PWDNOT);
#endif
        }
#ifdef GCWINNT
        prfmsg(PWDNOT);
#endif
        break;
#ifdef GCWINNT
    case 17:
#else
    case 17: /* Ask a staff member for help */
#endif
        if (margc == 1) {
            prfmsg(HLPHOW);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            num = 0;
            prfmsg(HLPREQ, usaptr, margv[1]);
            othusn = 0;
            othusp = user;
            while (othusn < nterms) {
                othuap = uacoff(othusn);
                othexp = extoff(othusn);
                if (othusp->class == ACTUSR && !(othusp->flags & NOINJO) &&
                    othkey(system_config->go_ask_key) && injoth() &&
                    (!(othusp->flags & INVISB) || haskey(system_config->see_invisible_key))) {
                    num++;
                }
                othusn++;
                othusp++;
            }
            clrprf();
            if (num > 1) {
                prfmsg(HLPSNTM);
            } else if (num != 0) {
                prfmsg(HLPSNT1);
            } else {
                prfmsg(HLPSNT0);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        num = 0;
        prfmsg(HLPREQ, usaptr, margv[1]);
        othuap = uacoff(othusn);
        if (othusp->usrcls == ACTUSR && !(othusp->flags & NOINJO) &&
            othkey(system_config->go_ask_key) && injoth() &&
            (!(othusp->flags & INVISB) || haskey(system_config->see_invisible_key))) {
            num++;
        }
        clrprf();
        if (num > 1) {
            prfmsg(HLPSNTM);
            break;
        }
        if (num) {
            prfmsg(HLPSNT1);
            break;
        }
        prfmsg(HLPSNT0);
#endif
        break;
#ifdef GCWINNT
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        /* commands 18-23 use screens FUL1H-FUL6H, which are 7 messages apart */
        if (save_user_state(current_user, usrptr, command_number * 7 - 38)) {
#else
    case 18: /* Who's on-line (STYLE #1) */
    case 19: /* Who's on-line (STYLE #2) */
    case 20: /* Who's on-line (STYLE #3) */
    case 21: /* Who's on-line (STYLE #4) */
    case 22: /* Who's on-line (Sysop List #1) */
    case 23: /* Who's on-line (Sysop List #2) */
        if (save_user_state(current_user, usrptr, (command_number - 18) * 7 + FUL1H)) {
#endif
            if (margc > 1) {
                rstrin();
                stzcpy(current_user->work, margv[1], 56);
            } else {
                current_user->work[0] = 0;
            }
            current_user->counter1 = current_user->counter2 = current_user->counter3 = 0;
#ifdef GCWINNT
            result = -1;
            break;
#else
            rc = -1;
        } else {
            prfmsg(FULNOT);
#endif
        }
#ifdef GCWINNT
        prfmsg(FULNOT);
#endif
        break;
#ifdef GCWINNT
    case 24:
#else
    case 24: /* See/Set your nickname */
#endif
        if (margc == 1) {
            prfmsg(NICKCUR);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            if (strlen(margv[1]) >= 50) {
                prfmsg(INVLONG, margv[1]);
            } else {
                stzcpy(current_user->nickname, margv[1], 50);
                save_user_settings(current_user, NULL, NULL, NULL, 0);
                prfmsg(NICKUPD);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        if (strlen(margv[1]) >= 50) {
            prfmsg(INVLONG, margv[1]);
            break;
        }
        stzcpy(current_user->nickname, margv[1], 50);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        prfmsg(NICKUPD);
#endif
        break;
#ifdef GCWINNT
    case 25:
#else
    case 25: /* See/Set your tagline */
#endif
        if (margc == 1) {
            prfmsg(TAGCUR);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            if (strlen(margv[1]) >= 50) {
                prfmsg(INVLONG, margv[1]);
            } else {
                stzcpy(current_user->tagline, margv[1], 50);
                save_user_settings(current_user, NULL, NULL, NULL, 0);
                prfmsg(TAGUPD);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        if (strlen(margv[1]) >= 50) {
            prfmsg(INVLONG, margv[1]);
            break;
        }
        stzcpy(current_user->tagline, margv[1], 50);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        prfmsg(TAGUPD);
#endif
        break;
#ifdef GCWINNT
    case 26:
#else
    case 26: /* System Information */
#endif
        prfmsg(SYSINF);
        break;
#ifdef GCWINNT
    case 27:
#else
    case 27: /* System Statistics */
#endif
        prfmsg(FUSTATS);
        break;
#ifdef GCWINNT
    case 28:
#else
    case 28: /* Toggle Logon User List ON/OFF */
#endif
        current_user->flags ^= UF_LUL;
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        prfmsg(current_user->flags & UF_LUL ? LULON : LULOFF);
        break;
#ifdef GCWINNT
    case 29:
#else
    case 29: /* Toggle Busy ON/OFF */
#endif
        usrptr->flags ^= NOINJO;
        prfmsg(usrptr->flags & NOINJO ? NOWBSY : NOTBSY);
        break;
#ifdef GCWINNT
    case 30:
#else
    case 30: /* Remaining time left */
#endif
        prfmsg(TIMELFT);
        break;
#ifdef GCWINNT
    case 31:
#else
    case 31: /* Repeat last command */
#endif
        stzcpy(current_user->last_input, previous_input, 256);
#ifdef GCWINNT
        if (!previous_input[0]) {
#else
        if (previous_input[0] == '\0') {
#endif
            prfmsg(NORPT);
#ifdef GCWINNT
            break;
        }
        stzcpy(current_user->last_input, previous_input, 256);
        stzcpy(input, previous_input, 256);
        parsin();
        if (sameas(margv[0], command_table[31].name1) ||
            sameas(margv[0], command_table[31].name2)) {
            prfmsg(WNTRPT, previous_input);
            break;
        }
        stzcpy(scratch_buffer, previous_input, 30);
        prfmsg(RPTING, scratch_buffer);
        outprf(usrnum);
        clrprf();
        rstmbk();
        hdlinp();
        result = -2;
        break;
    case 32:
        stzcpy(current_user->last_input, previous_input, 256);
        if (!previous_input[0]) {
            prfmsg(NORPT);
            break;
        }
        if (!edit_repeated_command(usaptr->userid, wrap_text_line(previous_input))) {
            break;
        }
        result = -2;
        break;
    case 33:
        if (!usrptr->crdrat) {
            num = 0;
#endif
        } else {
#ifdef GCWINNT
            i = usaptr->creds / usrptr->crdrat;
            quot = i / 60;
            i -= quot * 60;
            num = i;
#else
            stzcpy(current_user->last_input, previous_input, 256);
            stzcpy(input, previous_input, 256);
            parsin();
            if (sameas(margv[0], command_table[FCREPT].name1) ||
                sameas(margv[0], command_table[FCREPT].name2)) {
                prfmsg(WNTRPT, previous_input);
            } else {
                stzcpy(scratch_buffer, previous_input, 30);
                prfmsg(RPTING, scratch_buffer);
                outprf(usrnum);
                clrprf();
                rstmbk();
                hdlinp();
                rc = -2;
            }
#endif
        }
#ifdef GCWINNT
        prfmsg(REMCRED, quot, num);
#endif
        break;
#ifdef GCWINNT
    case 34:
        if (haskey(system_config->sysop_info_key)) {
            i = 154;
        } else if (haskey(system_config->staff_info_key)) {
            i = 155;
#else
    case 32: /* Editable repeat last command */
        stzcpy(current_user->last_input, previous_input, 256);
        if (previous_input[0] == '\0') {
            prfmsg(NORPT);
        } else if (edit_repeated_command(usaptr, wrap_text_line(previous_input))) {
            rc = -2;
        }
        break;
    case 33: /* Remaining credits */
        if (usrptr->crdrat == 0) {
            i = num = 0;
#endif
        } else {
#ifdef GCWINNT
            i = 156;
#else
            i = (int)(usaptr->creds / usrptr->crdrat);
            tmp = i / 60;
            num = i - tmp * 60;
        }
        prfmsg(REMCRED, tmp, num);
        break;
    case 34: /* Information about yourself */
        if (haskey(system_config->sysop_info_key)) {
            i = SLFINF1;
        } else if (haskey(system_config->staff_info_key)) {
            i = SLFINF2;
        } else {
            i = SLFINF3;
#endif
        }
        prfmsg(i);
#ifdef GCWINNT
        if (!haskey(command_table[36].key)) {
            break;
#else
        if (haskey(command_table[FCKEYS].key)) {
            if (current_user->flags & UF_PERKEY) {
                list_keyring(usaptr);
            }
            if (current_user->flags & UF_CLSKEY) {
                list_keyring(spr("&%s", usaptr->curcls));
            }
#endif
        }
#ifdef GCWINNT
        if (current_user->flags & UF_PERKEY) {
            list_keyring(usaptr->userid);
        }
        if (!(current_user->flags & UF_CLSKEY)) {
            break;
        }
        list_keyring(spr("&%s", usaptr->curcls));
#endif
        break;
#ifdef GCWINNT
    case 35:
#else
    case 35: /* Information on another user */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            if (!haskey(command_table[36].key)) {
                break;
#else
            if (haskey(command_table[FCKEYS].key)) {
                prfmsg(KYRNOTE);
#endif
            }
#ifdef GCWINNT
            prfmsg(KYRNOTE);
            break;
#else
        } else {
            show_user_keys();
#endif
        }
#ifdef GCWINNT
        show_user_keys();
#endif
        break;
#ifdef GCWINNT
    case 36:
#else
    case 36: /* Show keys held */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (sameto("&", margv[1])) {
            if (list_keyring(margv[1])) {
                break;
#else
        } else if (sameto("&", margv[1])) {
            if (!list_keyring(margv[1])) {
                clrprf();
                prfmsg(INVOPT, strupr(margv[1] + 1));
#endif
            }
#ifdef GCWINNT
            clrprf();
            prfmsg(INVOPT, strupr(margv[1] + 1));
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        i = select_user(scratch_buffer, 0);
        if (i < 0) {
            break;
        }
        prfmsg(KYR4USR);
        list_keyring(scratch_buffer);
        list_keyring(spr("&%s", othuap->curcls));
        break;
    case 37:
    case 38:
        result = -1;
        byenow(174);
        break;
    case 39:
        if (margc > 1 && haskey(command_table[40].key)) {
            if (command_toggle == 1) {
                ptr = command_table[40].name1;
            } else {
                ptr = command_table[40].name2;
            }
            if (!*ptr) {
                if (command_toggle == 1) {
                    ptr = command_table[40].name2;
                } else {
                    ptr = command_table[40].name1;
#else
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[1]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                i = select_user(scratch_buffer, 0);
                if (i >= 0) {
                    prfmsg(KYR4USR);
                    list_keyring(scratch_buffer);
                    list_keyring(spr("&%s", othuap->curcls));
#endif
                }
            }
#ifdef GCWINNT
            prfmsg(RLGWARN, ptr);
            break;
#endif
        }
#ifdef GCWINNT
        result = -1;
        btuinj(usrnum, 241);
        btuinj(usrnum, 240);
#endif
        break;
#ifdef GCWINNT
    case 40:
#else
    case 37: /* Instant Logoff (Command #1) */
    case 38: /* Instant Logoff (Command #2) */
        rc = -1;
        byenow(SEEYA);
        break;
    case 39: /* Relog onto this BBS */
        if (margc > 1 && haskey(command_table[FCRLGU].key)) {
            ptr = command_toggle == 1 ? command_table[FCRLGU].name1 : command_table[FCRLGU].name2;
            if (*ptr == '\0') {
                ptr =
                    command_toggle == 1 ? command_table[FCRLGU].name2 : command_table[FCRLGU].name1;
            }
            prfmsg(RLGWARN, ptr);
        } else {
            rc = -1;
            relog_user(usrnum);
        }
        break;
    case 40: /* Relog an on-line user */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            i = haskey(system_config->see_invisible_key);
            rstrin();
            stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
                onsysn(scratch_buffer, 1);
                relog_user(othusn);
            }
#endif
        }
#ifdef GCWINNT
        i = haskey(system_config->see_invisible_key);
        rstrin();
        stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        btuinj(othusn, 241);
        btuinj(othusn, 240);
        prfmsg(RELOGED, scratch_buffer);
#endif
        break;
#ifdef GCWINNT
    case 41:
#else
    case 41: /* Toggle an on-line user BUSY */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            i = haskey(system_config->see_invisible_key);
            rstrin();
            stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
                onsysn(scratch_buffer, 1);
                if (transfer_state > 0 && othusp->state == transfer_state &&
                    othusp->flags & NOINJO) {
                    prfmsg(NOUNBSY, scratch_buffer);
                } else {
                    othusp->flags ^= NOINJO;
                    prfmsg(othusp->flags & NOINJO ? ONOWBSY : ONOTBSY, scratch_buffer);
                }
            }
#endif
        }
#ifdef GCWINNT
        i = haskey(system_config->see_invisible_key);
        rstrin();
        stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        if (transfer_state > 0 && othusp->state == transfer_state && othusp->flags & NOINJO) {
            prfmsg(NOUNBSY, scratch_buffer);
            break;
        }
        othusp->flags ^= NOINJO;
        prfmsg(othusp->flags & NOINJO ? ONOWBSY : ONOTBSY, scratch_buffer);
#endif
        break;
#ifdef GCWINNT
    case 42:
#else
    case 42: /* Toggle INVISIBLE/VISIBLE */
#endif
        usrptr->flags ^= INVISB;
        if (usrptr->flags & INVISB) {
            usaptr->flags |= GOINVB;
        } else {
            usaptr->flags &= ~GOINVB;
        }
        prfmsg(usrptr->flags & INVISB ? NOWINVS : NOTINVS);
        break;
#ifdef GCWINNT
    case 43:
#else
    case 43: /* Toggle on-line user invisible */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_online_user(margv[1], "", 1), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
                onsysn(scratch_buffer, 1);
                othusp->flags ^= INVISB;
                prfmsg(othusp->flags & INVISB ? ONOWINV : ONOTINV, scratch_buffer);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        stzcpy(scratch_buffer, find_online_user(margv[1], "", 1), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        othusp->flags ^= INVISB;
        prfmsg(othusp->flags & INVISB ? ONOWINV : ONOTINV, scratch_buffer);
#endif
        break;
#ifdef GCWINNT
    case 44:
#else
    case 44: /* Toggle user's PERMANENT MKEY */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[1]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                i = select_user(scratch_buffer, 0);
                if (i >= 0) {
                    othuap->flags ^= HASMST;
                    prfmsg(othuap->flags & HASMST ? NOWPMK : NOTPMK, scratch_buffer);
                    if (i == 0) {
                        setbtv(accbb);
                        updbtv(othuap);
                        rstbtv();
                    }
                }
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        i = select_user(scratch_buffer, 0);
        if (i < 0) {
            break;
        }
        othuap->flags ^= HASMST;
        prfmsg(othuap->flags & HASMST ? NOWPMK : NOTPMK, scratch_buffer);
        if (i) {
            break;
        }
        dfaSetBlk(accbb);
        dfaUpdate(othuap);
        dfaRstBlk();
#endif
        break;
#ifdef GCWINNT
    case 45:
#else
    case 45: /* Toggle a user's LIVE MastrKey */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_online_user(margv[1], "", 1), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
                onsysn(scratch_buffer, 1);
                othusp->flags ^= MASTER;
                prfmsg(othusp->flags & MASTER ? NOWLMK : NOTLMK, scratch_buffer);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        stzcpy(scratch_buffer, find_online_user(margv[1], "", 1), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        othusp->flags ^= MASTER;
        prfmsg(othusp->flags & MASTER ? NOWLMK : NOTLMK, scratch_buffer);
#endif
        break;
#ifdef GCWINNT
    case 46:
    case 47:
#else
    case 46: /* Type a file */
    case 47: /* Type a file w/ TVAR xlation */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (margc > 2) {
#else
        } else if (margc > 2) {
#endif
            stzcpy(vdatmp, margv[1], 256);
            rstrin();
            show_user_file(vdatmp, "", margv[2], 1, command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rc = show_user_file(margv[1], "", usaptr->userid, 1, command_number);
#endif
        }
#ifdef GCWINNT
        result = show_user_file(margv[1], "", usaptr->userid, 1, command_number);
#endif
        break;
#ifdef GCWINNT
    case 48:
#else
    case 48: /* See/send an ANSI picture */
#endif
        if (margc < 2) {
            show_command_help(command_number);
            prfmsg(current_user->flags & UF_NOPICS ? PICHLP2 : PICHLP1);
#ifdef GCWINNT
            break;
        }
        if (sameto(margv[1], text_list)) {
            list_pictures(20, 0);
            break;
        }
        if (margc < 3) {
#else
        } else if (sameto(margv[1], text_list)) {
            list_pictures(PICBOT1, 0);
        } else if (margc < 3) {
#endif
            if (sameas(margv[1], text_on) || sameas(margv[1], text_off)) {
                if (sameas(margv[1], text_on)) {
                    current_user->flags &= ~UF_NOPICS;
                } else {
                    current_user->flags |= UF_NOPICS;
                }
                prfmsg(current_user->flags & UF_NOPICS ? PICOFF : PICON);
                save_user_settings(current_user, NULL, NULL, NULL, 0);
#ifdef GCWINNT
                break;
            }
            result = show_user_picture(usaptr->userid, margv[1]);
            break;
        }
        stzcpy(vdatmp, margv[1], 256);
        rstrin();
        i = haskey(system_config->see_invisible_key);
        stzcpy(scratch_buffer, find_online_user(margv[2], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[2]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[2]);
            break;
        }
        show_user_picture(scratch_buffer, vdatmp);
        break;
    case 49:
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        if (margc == 2 && sameas(margv[1], "/w")) {
            current_user->flags |= UF_DIRWID;
            strcpy(margv[1], ".\\*.*");
        } else if (margc > 2 && sameas(margv[2], "/w")) {
            current_user->flags |= UF_DIRWID;
        } else {
            current_user->flags &= ~UF_DIRWID;
        }
        if (sameas(margv[1], ".")) {
            strcpy(margv[1], ".\\*.*");
        }
        if (!current_user->fb) {
            current_user->fb = alczer(272);
        }
        if (!start_directory_list(margv[1])) {
            break;
        }
        if (save_user_state(current_user, usrptr, DODIR)) {
            if (!(usrptr->flags & NOINJO)) {
                usrptr->flags |= NOINJO;
                current_user->flags |= UF_BSYFU;
#endif
            } else {
#ifdef GCWINNT
                current_user->flags &= ~UF_BSYFU;
#else
                rc = show_user_picture(usaptr->userid, margv[1]);
#endif
            }
#ifdef GCWINNT
            result = -1;
            break;
        }
        clrprf();
        prfmsg(DIRNOT);
        break;
    case 50:
        if (margc < 3) {
            show_command_help(command_number);
            break;
        }
        for (num = 0; num < 10; num++) {
            current_file_copy = file_copy_table[num].userid;
            if (!current_file_copy->userid[0]) {
                break;
#else
        } else {
            stzcpy(vdatmp, margv[1], 256);
            rstrin();
            i = haskey(system_config->see_invisible_key);
            stzcpy(scratch_buffer, find_online_user(margv[2], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[2]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[2]);
            } else {
                show_user_picture(scratch_buffer, vdatmp);
#endif
            }
        }
#ifdef GCWINNT
        if (num < 10) {
            memset(current_file_copy, 0, sizeof(struct fu_file_copy));
            stzcpy(current_file_copy->src, strupr(margv[1]), 61);
            stzcpy(current_file_copy->dst, strupr(margv[2]), 61);
            i = 1;
            if (!(current_file_copy->in = fopen(current_file_copy->src, "rb"))) {
                fclose(current_file_copy->in);
                prfmsg(BADSRC, margv[1]);
                i = 0;
            }
            if (i && !(current_file_copy->out = fopen(current_file_copy->dst, "wb"))) {
                fclose(current_file_copy->in);
                fclose(current_file_copy->out);
                prfmsg(BADTGT, margv[2]);
                i = 0;
            }
            if (i) {
                stzcpy(current_file_copy->userid, usaptr->userid, 30);
                if (command_toggle == 1) {
                    ptr = command_table[54].name1;
                } else {
                    ptr = command_table[54].name2;
                }
                if (!*ptr) {
                    if (command_toggle == 1) {
                        ptr = command_table[54].name2;
                    } else {
                        ptr = command_table[54].name1;
                    }
                }
                prfmsg(CPSTART, num, ptr);
                break;
            }
            memset(current_file_copy, 0, sizeof(struct fu_file_copy));
            break;
        }
        prfmsg(CPNOT);
#endif
        break;
#ifdef GCWINNT
    case 51:
#else
    case 49: /* Get a DOS <DIR>ectory */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            if (margc == 2 && sameas(margv[1], "/w")) {
                current_user->flags |= UF_DIRWID;
                strcpy(margv[1], ".\\*.*");
            } else if (margc > 2 && sameas(margv[2], "/w")) {
                current_user->flags |= UF_DIRWID;
            } else {
                current_user->flags &= ~UF_DIRWID;
            }
            if (sameas(margv[1], ".")) {
                strcpy(margv[1], ".\\*.*");
            }
            if (current_user->fb == NULL) {
                current_user->fb = alczer(sizeof(struct ffblk));
            }
            if (start_directory_list(margv[1])) {
                if (save_user_state(current_user, usrptr, DODIR)) {
                    if (!(usrptr->flags & NOINJO)) {
                        usrptr->flags |= NOINJO;
                        current_user->flags |= UF_BSYFU;
                    } else {
                        current_user->flags &= ~UF_BSYFU;
                    }
                    rc = -1;
                } else {
                    clrprf();
                    prfmsg(DIRNOT);
                }
            }
#endif
        }
#ifdef GCWINNT
        if (!unlink(margv[1])) {
            prfmsg(FDELD, strupr(margv[1]));
            break;
        }
        prfmsg(NOFDELD);
#endif
        break;
#ifdef GCWINNT
    case 52:
#else
    case 50: /* Copy a file in the background */
        if (margc < 3) {
            show_command_help(command_number);
        } else {
            for (num = 0; num < 10; num++) {
                current_file_copy = &file_copy_table[num];
                if (current_file_copy->userid[0] == '\0') {
                    break;
                }
            }
            if (num < 10) {
                setmem(current_file_copy, sizeof(struct fu_file_copy), 0);
                stzcpy(current_file_copy->from, strupr(margv[1]), 61);
                stzcpy(current_file_copy->to, strupr(margv[2]), 61);
                i = 1;
                if ((current_file_copy->fin = fopen(current_file_copy->from, "rb")) == NULL) {
                    fclose(current_file_copy->fin);
                    prfmsg(BADSRC, margv[1]);
                    i = 0;
                }
                if (i && (current_file_copy->fout = fopen(current_file_copy->to, "wb")) == NULL) {
                    fclose(current_file_copy->fin);
                    fclose(current_file_copy->fout);
                    prfmsg(BADTGT, margv[2]);
                    i = 0;
                }
                if (i) {
                    stzcpy(current_file_copy->userid, usaptr->userid, 30);
                    ptr = command_toggle == 1 ? command_table[FCCOPY].name1
                                              : command_table[FCCOPY].name2;
                    if (*ptr == '\0') {
                        ptr = command_toggle == 1 ? command_table[FCCOPY].name2
                                                  : command_table[FCCOPY].name1;
                    }
                    prfmsg(CPSTART, num, ptr);
                } else {
                    setmem(current_file_copy, sizeof(struct fu_file_copy), 0);
                }
            } else {
                prfmsg(CPNOT);
            }
        }
        break;
    case 51: /* Delete a file */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else if (!unlink(margv[1])) {
            prfmsg(FDELD, strupr(margv[1]));
        } else {
            prfmsg(NOFDELD);
#endif
        }
#ifdef GCWINNT
        if (!mkdir(margv[1])) {
            prfmsg(MYMKDIR, strupr(margv[1]));
            break;
        }
        prfmsg(NOMKDIR);
#endif
        break;
#ifdef GCWINNT
    case 53:
#else
    case 52: /* Make a <DIR>ectory */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else if (!mkdir(margv[1])) {
            prfmsg(MKDIR, strupr(margv[1]));
        } else {
            prfmsg(NOMKDIR);
#endif
        }
#ifdef GCWINNT
        if (!rmdir(margv[1])) {
            prfmsg(RMDIR, strupr(margv[1]));
            break;
        }
        prfmsg(NORMDIR);
#endif
        break;
#ifdef GCWINNT
    case 54:
#else
    case 53: /* Remove a <DIR>ectory */
        if (margc < 2) {
            show_command_help(command_number);
        } else if (!rmdir(margv[1])) {
            prfmsg(RMDIR, strupr(margv[1]));
        } else {
            prfmsg(NORMDIR);
        }
        break;
    case 54: /* List or Abort file copies */
#endif
        if (margc < 2) {
            i = 0;
#ifdef GCWINNT
            for (num = 0; num < 10; num++) {
                current_file_copy = file_copy_table[num].userid;
#else
            num = 0;
            while (num < 10) {
                current_file_copy = file_copy_table + num;
#endif
                if (current_file_copy->userid[0]) {
#ifdef GCWINNT
                    if (!i) {
#else
                    if (i == 0) {
#endif
                        prfmsg(CPTSKHD);
                        i = 1;
                    }
#ifdef GCWINNT
                    amount = filelength(current_file_copy->in->fd);
                    if (current_file_copy->done > 9999999) {
                        quot = current_file_copy->done / (amount / 100);
#else
                    amt = filelength(current_file_copy->fin->fd);
                    if (current_file_copy->done > 9999999L) {
                        tmp = (int)(current_file_copy->done / (amt / 100L));
#endif
                    } else {
#ifdef GCWINNT
                        quot = current_file_copy->done * 100 / amount;
#else
                        tmp = (int)(100L * current_file_copy->done / amt);
#endif
                    }
#ifdef GCWINNT
                    prfmsg(CPTSKL1, num, current_file_copy, format_byte_count(amount),
                           format_byte_count(current_file_copy->done), quot);
                    prfmsg(CPTSKL2, current_file_copy->src, current_file_copy->dst);
#else
                    prfmsg(CPTSKL1, num, current_file_copy, format_byte_count(amt),
                           format_byte_count(current_file_copy->done), tmp);
                    prfmsg(CPTSKL2, current_file_copy->from, current_file_copy->to);
#endif
                }
#ifndef GCWINNT
                num++;
#endif
            }
            if (i) {
                prfmsg(CPTSKFT, 9);
#ifdef GCWINNT
                break;
            }
            prfmsg(CPTSKNA);
            break;
        }
        for (num = 1; num < margc; num++) {
            i = atol(margv[num]);
            if (!alldgs(margv[num]) || i < 0 || i >= 10) {
                prfmsg(INVOPT, margv[num]);
            } else if (!file_copy_table[i].userid[0]) {
                prfmsg(CPNOTSK, i);
#endif
            } else {
#ifdef GCWINNT
                current_file_copy = file_copy_table[i].userid;
                fclose(current_file_copy->in);
                fclose(current_file_copy->out);
                unlink(current_file_copy->dst);
                if (!sameas(usaptr->userid, current_file_copy->userid)) {
                    flags = 0;
                    sprintf(large_buffer, rawmsg(CPMABTD), i, usaptr, current_file_copy->src,
                            current_file_copy->dst);
                    if (onsysn(current_file_copy->userid, 1) && !(othusp->flags & NOINJO)) {
                        prf(large_buffer);
                        flags = injoth();
                        clrprf();
                    }
                    if (!flags) {
                        if (!send_fugram(current_file_copy->userid, current_file_copy->userid,
                                         large_buffer, "FU Globals Auto-generated", 16)) {
                            send_email(current_file_copy->userid, current_file_copy->userid,
                                       large_buffer, 0);
                        }
                        clrprf();
                    }
                }
                prfmsg(CPABORT, i, current_file_copy->dst);
                memset(current_file_copy, 0, sizeof(struct fu_file_copy));
#else
                prfmsg(CPTSKNA);
#endif
            }
#ifdef GCWINNT
            outprf(usrnum);
            clrprf();
#else
        } else {
            for (num = 1; margc > num; num++) {
                i = atol(margv[num]);
                if (!alldgs(margv[num]) || i < 0 || i >= 10) {
                    prfmsg(INVOPT, margv[num]);
                } else if (file_copy_table[i].userid[0] == '\0') {
                    prfmsg(CPNOTSK, i);
                } else {
                    current_file_copy = file_copy_table + i;
                    fclose(current_file_copy->fin);
                    fclose(current_file_copy->fout);
                    unlink(current_file_copy->to);
                    if (!sameas(usaptr->userid, current_file_copy->userid)) {
                        flag = 0;
                        sprintf(large_buffer, rawmsg(CPMABTD), i, usaptr, current_file_copy->from,
                                current_file_copy->to);
                        if (onsysn(current_file_copy->userid, 1) && !(othusp->flags & NOINJO)) {
                            prf(large_buffer);
                            flag = injoth();
                            clrprf();
                        }
                        if (!flag) {
                            if (!send_fugram(current_file_copy, current_file_copy, large_buffer,
                                             "FU Globals Auto-generated", PG_NFUB)) {
                                send_email(current_file_copy, current_file_copy, large_buffer,
                                           "FU Globals Auto-generated", 0);
                            }
                            clrprf();
                        }
                    }
                    prfmsg(CPABORT, i, current_file_copy->to);
                    setmem(current_file_copy, sizeof(struct fu_file_copy), 0);
                }
                outprf(usrnum);
                clrprf();
            }
#endif
        }
        break;
#ifdef GCWINNT
    case 55:
#else
    case 55: /* See/Set a file's attributes */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (!_dos_getfileattr(margv[1], &attr)) {
#else
        } else if (_dos_getfileattr(margv[1], &attr) == 0) {
#endif
            if (margc > 2) {
#ifdef GCWINNT
                for (i = 2; i < margc; i++) {
#else
                for (i = 2; margc > i; i++) {
#endif
                    for (num = 0; num < 8; num++) {
                        if (sameas(margv[i], file_attributes[num])) {
                            switch (num) {
                            case 0:
                                attr |= FA_RDONLY;
                                break;
                            case 1:
                                attr |= FA_HIDDEN;
                                break;
                            case 2:
                                attr |= FA_SYSTEM;
                                break;
                            case 3:
                                attr |= FA_ARCH;
                                break;
                            case 4:
                                attr &= ~FA_RDONLY;
                                break;
                            case 5:
                                attr &= ~FA_HIDDEN;
                                break;
                            case 6:
                                attr &= ~FA_SYSTEM;
                                break;
                            case 7:
                                attr &= ~FA_ARCH;
                                break;
                            }
                            break;
                        }
                    }
                    if (num >= 8) {
                        prfmsg(INVOPT, margv[i]);
                    }
                }
                if (_dos_setfileattr(margv[1], attr)) {
                    prfmsg(ATRFAIL, strupr(margv[1]));
                    break;
                }
            }
#ifdef GCWINNT
            *large_buffer = 0;
#else
            *large_buffer = '\0';
#endif
            if (attr & FA_RDONLY) {
#ifdef GCWINNT
                strcat(large_buffer, getMsgBlk(FATRRO));
#else
                strcat(large_buffer, getmsg(FATRRO));
#endif
            }
            if (attr & FA_HIDDEN) {
#ifdef GCWINNT
                strcat(large_buffer, getMsgBlk(FATRHI));
#else
                strcat(large_buffer, getmsg(FATRHI));
#endif
            }
            if (attr & FA_SYSTEM) {
#ifdef GCWINNT
                strcat(large_buffer, getMsgBlk(FATRSY));
#else
                strcat(large_buffer, getmsg(FATRSY));
#endif
            }
            if (attr & FA_DIREC) {
#ifdef GCWINNT
                strcat(large_buffer, getMsgBlk(FATRDR));
#else
                strcat(large_buffer, getmsg(FATRDR));
#endif
            }
            if (attr & FA_ARCH) {
#ifdef GCWINNT
                strcat(large_buffer, getMsgBlk(FATRAR));
#else
                strcat(large_buffer, getmsg(FATRAR));
#endif
            }
#ifdef GCWINNT
            if (!*large_buffer) {
                strcat(large_buffer, getMsgBlk(FATRNON));
#else
            if (*large_buffer == '\0') {
                strcat(large_buffer, getmsg(FATRNON));
#endif
            }
            prfmsg(margc > 2 ? FILATRU : FILATR, strupr(margv[1]), large_buffer);
#ifdef GCWINNT
            break;
#else
        } else {
            prfmsg(NOATTR, strupr(margv[1]));
#endif
        }
#ifdef GCWINNT
        prfmsg(NOATTR, strupr(margv[1]));
#endif
        break;
#ifdef GCWINNT
    case 56:
#else
    case 56: /* Edit/Create a file */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (strlen(margv[1]) > 55) {
#else
        } else if (strlen(margv[1]) > 55) {
#endif
            prfmsg(INVLONG, margv[1]);
#ifdef GCWINNT
            break;
        }
        if (*file_editor_buffer && onsysn(file_editor_buffer, 1) &&
            !sameas(file_editor_buffer, usaptr->userid)) {
#else
        } else if (file_editor_buffer->userid[0] && onsysn(file_editor_buffer->userid, 1) &&
                   !sameas(file_editor_buffer->userid, usaptr->userid)) {
#endif
            prfmsg(FEDNED, file_editor_buffer);
#ifdef GCWINNT
            break;
        }
        if (can_start_editor(usrnum)) {
#else
        } else if (can_start_editor(usrnum)) {
#endif
            if (save_user_state(current_user, usrptr, GCOMEDT)) {
#ifdef GCWINNT
                memset(file_editor_buffer, 0, max_file_edit_size + 31);
#else
                setmem(file_editor_buffer, max_file_edit_size + 31, 0);
#endif
                i = 1;
                stzcpy(current_user->work, strupr(margv[1]), 56);
#ifdef GCWINNT
                if (current_user->fp = fopen(current_user->work, "rt")) {
                    amount = filelength(current_user->fp->fd);
                    if (amount > max_file_edit_size) {
#else
                if ((current_user->fp = fopen(current_user->work, "rt")) != NULL) {
                    amt = filelength(fileno((FILE *)current_user->fp));
                    if ((long)max_file_edit_size < amt) {
#endif
                        prfmsg(FEDBIG, current_user->work);
                        fclose(current_user->fp);
                        i = 0;
                    } else {
#ifdef GCWINNT
                        fread(file_editor_buffer + 30, 1, max_file_edit_size, current_user->fp);
#else
                        fread(file_editor_buffer->text, 1, max_file_edit_size, current_user->fp);
#endif
                    }
                }
                fclose(current_user->fp);
                if (i) {
#ifdef GCWINNT
                    stzcpy(file_editor_buffer, usaptr->userid, 30);
#else
                    stzcpy(file_editor_buffer->userid, usaptr->userid, 30);
#endif
                    rstmbk();
#ifdef GCWINNT
                    bgnedt(max_file_edit_size, file_editor_buffer + 30, 0, NULL, finish_file_edit,
                           80);
#else
                    bgnedt(max_file_edit_size, file_editor_buffer->text, 0, NULL, finish_file_edit,
                           ED_FIXTOP | ED_FILESD);
#endif
                    return (-2);
                }
                restore_user_state(current_user, -1);
#ifdef GCWINNT
                break;
            }
            prfmsg(FEDNOT);
            break;
        }
        prfmsg(NOGOEDT);
        break;
    case 57:
        if (margc != 3) {
            show_command_help(command_number);
            break;
        }
        if (!rename(margv[1], margv[2])) {
            prfmsg(RENSUCC, strupr(margv[1]), strupr(margv[2]));
            break;
        }
        prfmsg(RENFAIL);
        break;
    case 58:
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        ptr = NULL;
        i = 0;
        flags = 1;
        if (*margv[1] == '"') {
            *scratch_buffer = 0;
            rstrin();
            ptr = strchr(margv[1] + 1, 34);
            if (ptr) {
                *ptr = 0;
                stzcpy(scratch_buffer, margv[1] + 1, 256);
                *ptr = '"';
#endif
            } else {
#ifdef GCWINNT
                prfmsg(INVNOQT);
                flags = 0;
#else
                prfmsg(FEDNOT);
#endif
            }
        } else {
#ifdef GCWINNT
            stzcpy(scratch_buffer, margv[1], 256);
#else
            prfmsg(NOGOEDT);
#endif
        }
#ifdef GCWINNT
        if (!flags) {
            break;
#else
        break;
    case 57: /* Rename a file */
        if (margc != 3) {
            show_command_help(command_number);
        } else if (!rename(margv[1], margv[2])) {
            prfmsg(RENSUCC, strupr(margv[1]), strupr(margv[2]));
        } else {
            prfmsg(RENFAIL);
#endif
        }
#ifdef GCWINNT
        if (system_config->flags & CF_MHSMAIL && is_network_address(scratch_buffer)) {
            i = 1;
#else
        break;
    case 58: /* Send LOCAL or MHS mail */
        if (margc < 2) {
            show_command_help(command_number);
        } else {
            ptr = NULL;
            i = 0;
            flag = 1;
#endif
            if (*margv[1] == '"') {
#ifdef GCWINNT
                if (ptr) {
                    ptr++;
                    while (*ptr == ' ') {
                        ptr++;
                    }
                    if (!*ptr) {
#else
                *scratch_buffer = 0;
                rstrin();
                ptr = strchr(margv[1] + 1, '"');
                if (ptr != NULL) {
                    *ptr = 0;
                    stzcpy(scratch_buffer, margv[1] + 1, 256);
                    *ptr = '"';
                } else {
                    prfmsg(INVNOQT);
                    flag = 0;
                }
            } else {
                stzcpy(scratch_buffer, margv[1], 256);
            }
            if (flag) {
                if (system_config->flags & CF_MHSMAIL && is_network_address(scratch_buffer)) {
                    i = 1;
                    if (*margv[1] == '"') {
                        if (ptr != NULL) {
                            while (*(++ptr) == ' ') {
                                continue;
                            }
                            if (*ptr == '\0') {
                                i = 2;
                            }
                        }
                    } else if (margc > 2) {
                        stzcpy(scratch_buffer, margv[1], 256);
                        rstrin();
                        ptr = margv[2];
                    } else {
#endif
                        i = 2;
                    }
#ifdef GCWINNT
                }
            } else if (margc > 2) {
                stzcpy(scratch_buffer, margv[1], 256);
                rstrin();
                ptr = margv[2];
            } else {
                i = 2;
            }
        } else {
            flags = haskey(system_config->see_invisible_key);
            if (*margv[1] != '"') {
                rstrin();
            }
            stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", flags, 0), 30);
            if (strlen(scratch_buffer) > 1) {
                if (num && strlen(margv[1]) > num) {
                    ptr = margv[1] + num;
                    i = 1;
#endif
                } else {
#ifdef GCWINNT
                    i = 2;
#else
                    flag = haskey(system_config->see_invisible_key);
                    if (*margv[1] != '"') {
                        rstrin();
                    }
                    stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", flag, 0), 30);
                    if (strlen(scratch_buffer) > 1) {
                        if (num != 0 && strlen(margv[1]) > num) {
                            ptr = margv[1] + num;
                            i = 1;
                        } else {
                            i = 2;
                        }
                    } else if (*scratch_buffer == '+') {
                        prfmsg(NOPID2);
                    }
#endif
                }
#ifdef GCWINNT
            } else if (*scratch_buffer == '+') {
                prfmsg(NOPID2);
            }
        }
        if (!i) {
            break;
        }
        flags = 0;
        if (haskey(system_config->see_invisible_key)) {
            flags |= PG_SEEINV;
        }
        if (usrptr->flags & INVISB) {
            flags |= PG_SNDINV;
        }
        switch (i) {
        case 1:
            send_email(usaptr->userid, scratch_buffer, wrap_text_line(ptr), flags);
            break;
        default:
            if (edit_email(usaptr->userid, scratch_buffer, "", "", flags)) {
                result = -2;
#else
                if (i) {
                    flag = 0;
                    if (haskey(system_config->see_invisible_key)) {
                        flag |= PG_SEEINV;
                    }
                    if (usrptr->flags & INVISB) {
                        flag |= PG_SNDINV;
                    }
                    if (i == 1) {
                        send_email(usaptr, scratch_buffer, wrap_text_line(ptr), "", flag);
                    } else if (edit_email(usaptr, scratch_buffer, "", "", flag)) {
                        rc = -2;
                    }
                }
#endif
            }
        }
        break;
#ifdef GCWINNT
    case 59:
#else
    case 59: /* Send an FUgram to a user */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        rstrin();
        flags = i = 0;
        if (haskey(system_config->see_invisible_key)) {
            i = 1;
            flags |= PG_SEEINV;
        }
        if (usrptr->flags & INVISB) {
            flags |= PG_SNDINV;
        }
        if (haskey(system_config->force_message_key)) {
            flags |= PG_NFUB;
        }
        stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", i, 0), 30);
        if (strlen(scratch_buffer) > 1) {
            if (num && strlen(margv[1]) > num) {
                send_fugram(usaptr->userid, scratch_buffer, wrap_text_line(margv[1] + num), "",
                            flags);
                break;
#else
        } else {
            rstrin();
            flag = i = 0;
            if (haskey(system_config->see_invisible_key)) {
                i = 1;
                flag |= PG_SEEINV;
#endif
            }
#ifdef GCWINNT
            if (!edit_fugram(usaptr->userid, scratch_buffer, "", "", flags)) {
                break;
#else
            if (usrptr->flags & INVISB) {
                flag |= PG_SNDINV;
#endif
            }
#ifdef GCWINNT
            result = -2;
            break;
#else
            if (haskey(system_config->force_message_key)) {
                flag |= PG_NFUB;
            }
            stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", i, 0), 30);
            if (strlen(scratch_buffer) > 1) {
                if (num != 0 && strlen(margv[1]) > num) {
                    send_fugram(usaptr, scratch_buffer, wrap_text_line(margv[1] + num), "", flag);
                } else if (edit_fugram(usaptr, scratch_buffer, "", "", flag)) {
                    rc = -2;
                }
            } else if (*scratch_buffer == '+') {
                prfmsg(NOPID2);
            } else if (*scratch_buffer == '*') {
                prfmsg(INVNOQT);
            }
#endif
        }
#ifdef GCWINNT
        if (*scratch_buffer == '+') {
            prfmsg(NOPID2);
            break;
        }
        if (*scratch_buffer != '*') {
            break;
        }
        prfmsg(INVNOQT);
#endif
        break;
#ifdef GCWINNT
    case 60:
        if (first_fugram(usaptr->userid, 4)) {
#else
    case 60: /* Read FUgrams TO you */
        if (first_fugram(usaptr, 4)) {
#endif
            if (save_user_state(current_user, usrptr, FURDBGN)) {
                if (margc > 1) {
                    strcpy(input, margv[1]);
#ifdef GCWINNT
                } else if (first_new_fugram(usaptr->userid)) {
#else
                } else if (first_new_fugram(usaptr)) {
#endif
                    strcpy(input, "N");
                } else {
                    strcpy(input, "F");
                }
                rstmbk();
                parsin();
                hdlinp();
#ifdef GCWINNT
                result = -2;
                break;
#else
                rc = -2;
            } else {
                prfmsg(FURDNOT);
#endif
            }
#ifdef GCWINNT
            prfmsg(FURDNOT);
            break;
#else
        } else {
            prfmsg(FUNOER2);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER2);
#endif
        break;
#ifdef GCWINNT
    case 61:
        if (first_fugram(usaptr->userid, 3)) {
#else
    case 61: /* Read FUgrams FROM you */
        if (first_fugram(usaptr, 3)) {
#endif
            if (save_user_state(current_user, usrptr, FURFBGN)) {
                if (margc > 1) {
                    strcpy(input, margv[1]);
                    rstmbk();
                    parsin();
                    hdlinp();
#ifdef GCWINNT
                    result = -2;
                    break;
#else
                    rc = -2;
                } else {
                    rc = -1;
#endif
                }
#ifdef GCWINNT
                result = -1;
                break;
#else
            } else {
                prfmsg(FURDNOT);
#endif
            }
#ifdef GCWINNT
            prfmsg(FURDNOT);
            break;
#else
        } else {
            prfmsg(FUNOER4);
#endif
        }
#ifdef GCWINNT
        prfmsg(FUNOER4);
#endif
        break;
#ifdef GCWINNT
    case 62:
#else
    case 62: /* Toggle ACCEPTING FUgrams */
#endif
        current_user->flags ^= UF_NOFUGS;
        prfmsg(current_user->flags & UF_NOFUGS ? FUGOFF : FUGON);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        break;
#ifdef GCWINNT
    case 63:
    case 64:
#else
    case 63: /* See/Set your LOGON message */
    case 64: /* See/Set your LOGOFF message */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            set_logon_message(margv[1], 64 - command_number);
#endif
        }
#ifdef GCWINNT
        rstrin();
        set_logon_message(margv[1], 64 - command_number);
#endif
        break;
#ifdef GCWINNT
    case 65:
#else
    case 65: /* FSE/FSD Auto Busy Toggle */
#endif
        current_user->flags ^= UF_AUTBSY;
        prfmsg(current_user->flags & UF_AUTBSY ? ABSYON : ABSYOFF);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        break;
#ifdef GCWINNT
    case 66:
#else
    case 66: /* Toggle Auto Invisibility */
#endif
        current_user->flags ^= UF_AUTINV;
        prfmsg(current_user->flags & UF_AUTINV ? AINVON : AINVOFF);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        break;
#ifdef GCWINNT
    case 67:
#else
    case 67: /* Switch a user's class */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", 1, 0), 30);
        if (strlen(scratch_buffer) > 1) {
            if (num && strlen(margv[1]) > num) {
                ptr = margv[1] + num;
                stzcpy(input, ptr, 256);
                parsin();
                if (clsp = fndcls(margv[0])) {
                    num = 0;
                    if (margc > 1 && (!alldgs(margv[1]) || atol(margv[1]) < 1)) {
                        prfmsg(INVDAYS, margv[1]);
                        break;
                    }
                    dfaSetBlk(accbb);
                    if (dfaAcqEQ(temporary_account, scratch_buffer, 0)) {
                        dfaRstBlk();
                        if (!(clsp->flags & DAYEXP) && clsp->flags & NOCRED &&
                            temporary_account->creds < 1) {
                            prfmsg(SHORTCD, temporary_account, clsp);
                            break;
                        }
                        num = 0;
                        if (clsp->flags & DAYEXP) {
                            num = margc > 1 ? atol(margv[1]) : clsp->dftday >= 0 ? clsp->dftday : 0;
                        }
                        i = temporary_account->daystt;
                        stzcpy(current_user->work, temporary_account->curcls, 16);
                        system_flags |= FF_QUIET;
                        swtcls(temporary_account, 1, clsp->clname, 3, num);
                        system_flags &= ~FF_QUIET;
                        num = select_user(scratch_buffer, 0);
                        prfmsg(SWITCH1, scratch_buffer, current_user->work,
                               i ? l2as(i) : "UNLIMITED", othuap->curcls,
                               othuap->daystt ? l2as(othuap->daystt) : "UNLIMITED");
                        if (num > 0) {
                            prfmsg(SWITCH2, scratch_buffer);
                        }
                        if (othuap->flags & DELTAG) {
                            prfmsg(SWITCH3, scratch_buffer);
                        }
                        shocst("FU: Class Switch Performed By:", "%s  On: %s", usaptr,
                               scratch_buffer);
                        sprintf(message_scratch, "%s  On: %s", usaptr, scratch_buffer);
                        append_audit_log("FU: Class Switch Performed By:", message_scratch);
                        sprintf(vdatmp, "From: %s (%s days)  To: %s (%s days)", current_user->work,
                                i ? l2as(i) : "UNLIM", othuap->curcls,
                                othuap->daystt ? l2as(othuap->daystt) : "UNLIM");
                        shocst("FU: Class Switch <cont>", vdatmp);
                        append_audit_log("FU: Class Switch <cont>", vdatmp);
                        break;
                    }
                    dfaRstBlk();
                    break;
                }
                prfmsg(INVCLS, margv[0]);
                break;
            }
            prfmsg(NOCLASS);
            break;
        }
        if (*scratch_buffer == '+') {
            prfmsg(NOPID2);
            break;
        }
        if (*scratch_buffer != '*') {
            break;
        }
        prfmsg(INVNOQT);
        break;
    case 68:
        if (margc < 3) {
            show_command_help(command_number);
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[2]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        num = atol(margv[1]);
        i = 1;
        switch (post_account_days(scratch_buffer, num)) {
        case 1:
            prfmsg(DAYPOST, scratch_buffer, num, l2as(othuap->daystt));
            break;
        case 2:
            prfmsg(DAYNEG, scratch_buffer, scratch_buffer);
            break;
        case 3:
            prfmsg(DAYUNLM, scratch_buffer);
        default:
            i = 0;
        }
        if (!i) {
            break;
        }
        shocst(spr("FU: %d Days Posted, %s Days Left", num, l2as(othuap->daystt)),
               "TO: %-26s  By: %-26s", scratch_buffer, usaptr);
        sprintf(message_scratch, "TO: %-26s  By: %-26s", scratch_buffer, usaptr);
        append_audit_log(spr("FU: %d Days Posted, %s Days Left", num, l2as(othuap->daystt)),
                         message_scratch);
        break;
    case 69:
        if (margc < 4) {
            show_command_help(command_number);
            break;
        }
        if (!sameto(margv[2], "FREE") && !sameto(margv[2], "PAID")) {
            prfmsg(INVOPT, margv[2]);
            break;
        }
        flags = toupper(*margv[2]) == 'F' ? 0 : 1;
        stzcpy(current_user->work, margv[1], 56);
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[3]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        system_flags |= FF_QUIET;
        if (addcrd(scratch_buffer, current_user->work, flags) < 0) {
            prfmsg(PCREDFL, scratch_buffer);
        } else {
            shocst("FU: Credits Posted By:", "%s", usaptr);
            append_audit_log("FU: Credits Posted By:", spr("%s", usaptr));
            prfmsg(PCREDOK, scratch_buffer, current_user->work, flags ? "PAID" : "FREE");
        }
        system_flags &= ~FF_QUIET;
        break;
    case 70:
        if (margc < 3) {
            show_command_help(command_number);
            break;
        }
        stzcpy(vdatmp, strupr(margv[1]), 256);
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[2]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        if (getlst(scratch_buffer, large_buffer)) {
            if (findkey(vdatmp, large_buffer, 0)) {
                rmvkey(scratch_buffer, vdatmp);
                prfmsg(PKEYREM, vdatmp, scratch_buffer);
                shocst(spr("FU: Key %s removed", vdatmp), "From: %s  By: %s", scratch_buffer,
                       usaptr);
                sprintf(message_scratch, "From: %s  By: %s", scratch_buffer, usaptr);
                append_audit_log(spr("FU: Key %s removed", vdatmp), message_scratch);
                break;
            }
            givkey(scratch_buffer, vdatmp);
            prfmsg(PKEYADD, vdatmp, scratch_buffer);
            shocst(spr("FU: Key %s added", vdatmp), "To: %s  By: %s", scratch_buffer, usaptr);
            sprintf(message_scratch, "To: %s  By: %s", scratch_buffer, usaptr);
            append_audit_log(spr("FU: Key %s added", vdatmp), message_scratch);
            break;
        }
        prfmsg(PKEYERR, scratch_buffer);
        break;
    case 71:
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        flags = onsysn(scratch_buffer, 1);
        if ((i = select_user(scratch_buffer, 0)) < 0) {
            break;
        }
        if (othuap->flags & UNDAXS) {
            prfmsg(NODELPT, scratch_buffer);
            break;
        }
        othuap->flags ^= DELTAG;
        if (othuap->flags & DELTAG) {
            prfmsg(DELTGD1, scratch_buffer, othuap->curcls);
            if (flags) {
                num = usrnum;
                curusr(othusn);
                byenow(0);
                curusr(num);
                prfmsg(DELTGD2, scratch_buffer);
            }
        } else {
            prfmsg(UNDELTD, scratch_buffer, othuap->curcls);
        }
        shocst(spr("FU: User %s tagged for deletion:", othuap->flags & DELTAG ? "" : "UN"),
               "%s  By: %s", scratch_buffer, usaptr);
        sprintf(message_scratch, "%s  By: %s", scratch_buffer, usaptr);
        append_audit_log(
            spr("FU: User %s tagged for deletion:", othuap->flags & DELTAG ? "" : "UN"),
            message_scratch);
        if (flags) {
            break;
        }
        dfaSetBlk(accbb);
        dfaUpdate(othuap);
        dfaRstBlk();
        break;
    case 72:
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        flags = onsysn(scratch_buffer, 1);
        if (!flags && (i = select_user(scratch_buffer, 0)) < 0) {
            break;
        }
        othuap->flags ^= UNDAXS;
        prfmsg(othuap->flags & UNDAXS ? NOWPROT : NOTPROT, scratch_buffer);
        shocst(spr("FU: User %s:", othuap->flags & UNDAXS ? "PROTECTED" : "UNPROTECTED"),
               "%s  By: %s", scratch_buffer, usaptr);
        sprintf(message_scratch, "%s  By: %s", scratch_buffer, usaptr);
        append_audit_log(spr("FU: User %s:", othuap->flags & UNDAXS ? "PROTECTED" : "UNPROTECTED"),
                         message_scratch);
        if (flags) {
            break;
        }
        dfaSetBlk(accbb);
        dfaUpdate(othuap);
        dfaRstBlk();
        break;
    case 73:
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        rstrin();
        stzcpy(scratch_buffer,
               find_online_user(margv[1], "", haskey(system_config->see_invisible_key)), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        if (othkey(system_config->no_broadcast_key)) {
            prfmsg(NOBOOT, scratch_buffer);
            break;
        }
        num = usrnum;
        curusr(othusn);
        byenow(0);
        curusr(num);
        prfmsg(FUBOOT, scratch_buffer);
        shocst("FU: User was BOOTED", "Who? %s  By: %s", scratch_buffer, usaptr);
        sprintf(message_scratch, "Who? %s  By: %s", scratch_buffer, usaptr);
        append_audit_log("FU: User was BOOTED", message_scratch);
        break;
    case 74:
        result = 0;
        if (sameas(margv[0], "/GO") || !(current_user->flags & UF_ALTGO) ||
            user_in_modules(usrnum, system_config->no_go_modules)) {
            break;
        }
        result = 1;
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, margv[1], 252);
        sprintf(input, "/GO %s", scratch_buffer);
        parsin();
        rstmbk();
        system_flags &= ~FF_GOEXIT;
        hdlinp();
        result = -2;
        break;
    case 75:
        current_user->flags ^= UF_ALTGO;
        prfmsg(current_user->flags & UF_ALTGO ? ALTGON : ALTGOFF);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        break;
    case 76:
        if (!current_user->last_page_user[0]) {
            prfmsg(NOREPAG);
            break;
        }
        rstrin();
        sprintf(large_buffer, "/p %s: %s", current_user->last_page_user, margc > 1 ? margv[1] : "");
        stzcpy(input, large_buffer, 256);
        parsin();
        rstmbk();
        hdlinp();
        result = -2;
        break;
    case 77:
        if (margc < 2) {
            show_command_help(command_number);
            break;
        }
        i = num = 0;
        if (sameas(margv[1], "ALL")) {
            stzcpy(scratch_buffer, "ALL", 4);
            i = 1;
            if (margc > 2) {
                rstrin();
                num = 4;
            }
#endif
        } else {
            rstrin();
#ifdef GCWINNT
            stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", flags, 1), 30);
#else
            stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", 1, 0), 30);
            if (strlen(scratch_buffer) > 1) {
                if (num != 0 && strlen(margv[1]) > num) {
                    ptr = margv[1] + num;
                    stzcpy(input, ptr, 256);
                    parsin();
                    if ((cls = fndcls(margv[0])) != NULL) {
                        num = 0;
                        if (margc > 1 && (!alldgs(margv[1]) || atoi(margv[1]) < 1)) {
                            prfmsg(INVDAYS, margv[1]);
                        } else {
                            setbtv(accbb);
                            if (acqbtv(temporary_account, scratch_buffer, 0)) {
                                rstbtv();
                                if (!(cls->flags & DAYEXP) && cls->flags & NOCRED &&
                                    temporary_account->creds < 1L) {
                                    prfmsg(SHORTCD, temporary_account, cls);
                                } else {
                                    num = 0;
                                    if (cls->flags & DAYEXP) {
                                        num = margc > 1          ? atol(margv[1])
                                              : cls->dftday >= 0 ? cls->dftday
                                                                 : 0;
                                    }
                                    i = temporary_account->daystt;
                                    stzcpy(current_user->work, temporary_account->curcls, 16);
                                    system_flags |= FF_QUIET;
                                    swtcls(temporary_account, 1, cls->clname, 3, num);
                                    system_flags &= ~FF_QUIET;
                                    num = select_user(scratch_buffer, 0);
                                    prfmsg(SWITCH1, scratch_buffer, current_user->work,
                                           i ? l2as(i) : "UNLIMITED", othuap->curcls,
                                           othuap->daystt != 0 ? l2as(othuap->daystt)
                                                               : "UNLIMITED");
                                    if (num > 0) {
                                        prfmsg(SWITCH2, scratch_buffer);
                                    }
                                    if (othuap->flags & DELTAG) {
                                        prfmsg(SWITCH3, scratch_buffer);
                                    }
                                    fulog("FU: Class Switch Performed By:", "%s  On: %s",
                                          usaptr->userid, scratch_buffer);
                                    sprintf(vdatmp, "From: %s (%s days)  To: %s (%s days)",
                                            current_user->work, i ? l2as(i) : "UNLIM",
                                            othuap->curcls,
                                            othuap->daystt != 0 ? l2as(othuap->daystt) : "UNLIM");
                                    fulog("FU: Class Switch <cont>", vdatmp);
                                }
                            } else {
                                rstbtv();
                            }
                        }
                    } else {
                        prfmsg(INVCLS, margv[0]);
                    }
                } else {
                    prfmsg(NOCLASS);
                }
            } else if (*scratch_buffer == '+') {
                prfmsg(NOPID2);
            } else if (*scratch_buffer == '*') {
                prfmsg(INVNOQT);
            }
        }
        break;
    case 68: /* Post days to a user */
        if (margc < 3) {
            show_command_help(command_number);
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[2]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                num = atol(margv[1]);
                i = 1;
                switch (post_account_days(scratch_buffer, num)) {
                case 1:
                    prfmsg(DAYPOST, scratch_buffer, num, l2as(othuap->daystt));
                    break;
                case 2:
                    prfmsg(DAYNEG, scratch_buffer, scratch_buffer);
                    break;
                case 3:
                    prfmsg(DAYUNLM, scratch_buffer);
                default:
                    i = 0;
                    break;
                }
                if (i) {
                    fulog(spr("FU: %d Days Posted, %s Days Left", num, l2as(othuap->daystt)),
                          "TO: %-26s  By: %-26s", scratch_buffer, usaptr->userid);
                }
            }
        }
        break;
    case 69: /* Post credits to a user */
        if (margc < 4) {
            show_command_help(command_number);
        } else if (!sameto(margv[2], "FREE") && !sameto(margv[2], "PAID")) {
            prfmsg(INVOPT, margv[2]);
        } else {
            flag = toupper(*margv[2]) == 'F' ? 0 : 1;
            stzcpy(current_user->work, margv[1], 56);
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[3]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                system_flags |= FF_QUIET;
                if (addcrd(scratch_buffer, current_user->work, flag) < 0) {
                    prfmsg(PCREDFL, scratch_buffer);
                } else {
                    fulog("FU: Credits Posted By:", "%s", usaptr->userid);
                    prfmsg(PCREDOK, scratch_buffer, current_user->work, flag ? "PAID" : "FREE");
                }
                system_flags &= ~FF_QUIET;
            }
        }
        break;
    case 70: /* Give a Key, Take a Key */
        if (margc < 3) {
            show_command_help(command_number);
        } else {
            stzcpy(vdatmp, strupr(margv[1]), 256);
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[2]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                if (getlst(scratch_buffer, large_buffer)) {
                    if (fndkey(vdatmp, large_buffer, 0)) {
                        rmvkey(scratch_buffer, vdatmp);
                        prfmsg(PKEYREM, vdatmp, scratch_buffer);
                        fulog(spr("FU: Key %s removed", vdatmp), "From: %s  By: %s", scratch_buffer,
                              usaptr->userid);
                    } else {
                        givkey(scratch_buffer, vdatmp);
                        prfmsg(PKEYADD, vdatmp, scratch_buffer);
                        fulog(spr("FU: Key %s added", vdatmp), "To: %s  By: %s", scratch_buffer,
                              usaptr->userid);
                    }
                } else {
                    prfmsg(PKEYERR, scratch_buffer);
                }
            }
        }
        break;
    case 71: /* Toggle user DELETED */
        if (margc < 2) {
            show_command_help(command_number);
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[1]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                flag = onsysn(scratch_buffer, 1);
                if ((i = select_user(scratch_buffer, 0)) >= 0) {
                    if (othuap->flags & UNDAXS) {
                        prfmsg(NODELPT, scratch_buffer);
                    } else {
                        othuap->flags ^= DELTAG;
                        if (othuap->flags & DELTAG) {
                            prfmsg(DELTGD1, scratch_buffer, othuap->curcls);
                            if (flag) {
                                num = usrnum;
                                curusr(othusn);
                                byenow(0);
                                curusr(num);
                                prfmsg(DELTGD2, scratch_buffer);
                            }
                        } else {
                            prfmsg(UNDELTD, scratch_buffer, othuap->curcls);
                        }
                        fulog(spr("FU: User %stagged for deletion:",
                                  othuap->flags & DELTAG ? "" : "UN"),
                              "%s  By: %s", scratch_buffer, usaptr->userid);
                        if (!flag) {
                            setbtv(accbb);
                            updbtv(othuap);
                            rstbtv();
                        }
                    }
                }
            }
        }
        break;
    case 72: /* Toggle a user PROTECTED */
        if (margc < 2) {
            show_command_help(command_number);
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[1]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                flag = onsysn(scratch_buffer, 1);
                if (flag || (i = select_user(scratch_buffer, 0)) >= 0) {
                    othuap->flags ^= UNDAXS;
                    prfmsg(othuap->flags & UNDAXS ? NOWPROT : NOTPROT, scratch_buffer);
                    fulog(spr("FU: User %s:", othuap->flags & UNDAXS ? "PROTECTED" : "UNPROTECTED"),
                          "%s  By: %s", scratch_buffer, usaptr->userid);
                    if (!flag) {
                        setbtv(accbb);
                        updbtv(othuap);
                        rstbtv();
                    }
                }
            }
        }
        break;
    case 73: /* Boot a user */
        if (margc < 2) {
            show_command_help(command_number);
        } else {
            rstrin();
            stzcpy(scratch_buffer,
                   find_online_user(margv[1], "", haskey(system_config->see_invisible_key)), 30);
#endif
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
#ifdef GCWINNT
                i = 1;
                if (num && strlen(margv[1]) <= num) {
                    num = 0;
#else
                onsysn(scratch_buffer, 1);
                if (othkey(system_config->no_broadcast_key)) {
                    prfmsg(NOBOOT, scratch_buffer);
                } else {
                    num = usrnum;
                    curusr(othusn);
                    byenow(0);
                    curusr(num);
                    prfmsg(FUBOOT, scratch_buffer);
                    fulog("FU: User was BOOTED", "Who? %s  By: %s", scratch_buffer, usaptr->userid);
#endif
                }
            }
        }
#ifdef GCWINNT
        if (!i) {
            break;
        }
        if (num) {
            send_announcement(usaptr->userid, scratch_buffer, margv[1] + num);
            break;
        }
        if (!edit_announcement(usaptr->userid, scratch_buffer)) {
            break;
        }
        result = -2;
#endif
        break;
#ifdef GCWINNT
    case 78:
#else
    case 74: /* Alternate /GO command */
        rc = 0;
        if (!sameas(margv[0], "/GO") && current_user->flags & UF_ALTGO &&
            !user_in_modules(usrnum, system_config->no_go_modules)) {
            rc = 1;
            if (margc < 2) {
                show_command_help(command_number);
            } else {
                rstrin();
                stzcpy(scratch_buffer, margv[1], 252);
                sprintf(input, "/GO %s", scratch_buffer);
                parsin();
                rstmbk();
                system_flags &= ~FF_GOEXIT;
                hdlinp();
                rc = -2;
            }
        }
        break;
    case 75: /* Toggle Alternate /GO command */
        current_user->flags ^= UF_ALTGO;
        prfmsg(current_user->flags & UF_ALTGO ? ALTGON : ALTGOFF);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        break;
    case 76: /* Repage last user [/p]aged */
        if (current_user->last_page_user[0] == '\0') {
            prfmsg(NOREPAG);
        } else {
            rstrin();
            sprintf(large_buffer, "/p %s: %s", current_user->last_page_user,
                    margc > 1 ? margv[1] : "");
            stzcpy(input, large_buffer, 256);
            parsin();
            rstmbk();
            hdlinp();
            rc = -2;
        }
        break;
    case 77: /* Make a system announcement */
        if (margc < 2) {
            show_command_help(command_number);
        } else {
            i = num = 0;
            if (sameas(margv[1], "ALL")) {
                stzcpy(scratch_buffer, "ALL", 4);
                i = 1;
                if (margc > 2) {
                    rstrin();
                    num = 4;
                }
            } else {
                rstrin();
                stzcpy(scratch_buffer, parse_user_id(margv[1], &num, "", flag, 1), 30);
                if (sameas(scratch_buffer, "+")) {
                    prfmsg(MNYUSR, margv[1]);
                } else if (sameas(scratch_buffer, "!")) {
                    prfmsg(NOUSR, margv[1]);
                } else {
                    i = 1;
                    if (num != 0 && strlen(margv[1]) <= num) {
                        num = 0;
                    }
                }
            }
            if (i) {
                if (num != 0) {
                    send_announcement(usaptr, scratch_buffer, margv[1] + num);
                } else if (edit_announcement(usaptr, scratch_buffer)) {
                    rc = -2;
                }
            }
        }
        break;
    case 78: /* Add an Audit Trail Entry */
#endif
        if (margc < 2) {
            if (!(usaptr->ansifl & ANSON)) {
                show_command_help(command_number);
#ifdef GCWINNT
                break;
#else
            } else {
                begin_audit_comment();
#endif
            }
#ifdef GCWINNT
            begin_audit_comment();
            break;
#else
        } else {
            rstrin();
            i = strlen(margv[1]);
            if (i > 94) {
                prfmsg(INVLONG, margv[1]);
            } else if (i < 33) {
                write_audit_comment(margv[1], "");
            } else {
                stzcpy(scratch_buffer, margv[1], 33);
                write_audit_comment(scratch_buffer, margv[1] + 32);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        i = strlen(margv[1]);
        if (i > 94) {
            prfmsg(INVLONG, margv[1]);
            break;
        }
        if (i < 33) {
            write_audit_comment(margv[1], "");
            break;
        }
        stzcpy(scratch_buffer, margv[1], 33);
        write_audit_comment(scratch_buffer, margv[1] + 32);
#endif
        break;
#ifdef GCWINNT
    case 79:
#else
    case 79: /* Configure /P Forward Mode */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            prfmsg(current_user->page_forward_mode < 3 ? PFWDIS0 + current_user->page_forward_mode
#else
            prfmsg(current_user->page_forward_mode < 3 ? current_user->page_forward_mode + PFWDIS0
#endif
                                                       : PFWDIS2);
#ifdef GCWINNT
            break;
        }
        flags = 1;
        if (sameas(margv[1], text_ask)) {
            current_user->page_forward_mode = 0;
        } else if (sameas(margv[1], text_always)) {
            current_user->page_forward_mode = 1;
        } else if (sameas(margv[1], text_off)) {
            current_user->page_forward_mode = 2;
#endif
        } else {
#ifdef GCWINNT
            flags = 0;
#else
            flag = 1;
            if (sameas(margv[1], text_ask)) {
                current_user->page_forward_mode = 0;
            } else if (sameas(margv[1], text_always)) {
                current_user->page_forward_mode = 1;
            } else if (sameas(margv[1], text_off)) {
                current_user->page_forward_mode = 2;
            } else {
                flag = 0;
            }
            if (flag) {
                prfmsg(current_user->page_forward_mode + PFWDNW0);
                save_user_settings(current_user, NULL, NULL, NULL, 0);
            } else {
                prfmsg(INVOPT, margv[1]);
            }
#endif
        }
#ifdef GCWINNT
        if (flags) {
            prfmsg(PFWDNW0 + current_user->page_forward_mode);
            save_user_settings(current_user, NULL, NULL, NULL, 0);
            break;
        }
        prfmsg(INVOPT, margv[1]);
#endif
        break;
#ifdef GCWINNT
    case 80:
#else
    case 80: /* Delete a user's Registry */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            module_number = findmod(system_config->registry_description);
            if (module_number > 0) {
                rstrin();
                (*module[module_number]->dlarou)(margv[1]);
                prfmsg(REGDEL, strupr(margv[1]));
            } else {
                prfmsg(NOREGD);
            }
#endif
        }
#ifdef GCWINNT
        module_number = findmod(system_config->registry_description);
        if (module_number > 0) {
            rstrin();
            module[module_number]->dlarou(margv[1]);
            prfmsg(REGDEL, strupr(margv[1]));
            break;
        }
        prfmsg(NOREGD);
#endif
        break;
#ifdef GCWINNT
    case 81:
#else
    case 81: /* Simulate Logging -ON- */
#endif
        load_user_settings(usaptr->userid, temporary_user, 0);
        notify_logon_logoff(temporary_user, LONMSG, 0);
        usrptr->minut4 = 0;
        usrptr->flags &= ~INVISB;
        prfmsg(SIMLON);
        break;
#ifdef GCWINNT
    case 82:
#else
    case 82: /* Simulate Logging -OFF- */
#endif
        load_user_settings(usaptr->userid, temporary_user, 0);
        notify_logon_logoff(temporary_user, LOFMSG, usrptr->flags & INVISB ? 1 : 0);
        usrptr->flags |= INVISB;
        prfmsg(SIMLOF);
        break;
#ifdef GCWINNT
    case 83:
#else
    case 83: /* Adjust a user's ON-LINE time */
#endif
        if (margc < 3) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (!alldgs(*margv[1] == '-' ? margv[1] + 1 : margv[1])) {
#else
        } else if (!alldgs(*margv[1] == '-' ? margv[1] + 1 : margv[1])) {
#endif
            prfmsg(INVOPT, margv[1]);
#ifdef GCWINNT
            break;
        }
        num = atol(margv[1]);
        rstrin();
        /* (sic) i, "may see invisible users", is not set in this command */
        stzcpy(scratch_buffer, find_online_user(margv[2], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[2]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[2]);
            break;
        }
        onsysn(scratch_buffer, 1);
        prfmsg(OLTMCHG);
        injoth();
        clrprf();
        if (num >= 0) {
            if (othusp->minut4 / 4 < num) {
                num = othusp->minut4 / 4;
                prfmsg(OLTMRST, scratch_buffer, num);
                othusp->minut4 = 0;
            } else {
                prfmsg(OLTMINC, scratch_buffer, num);
            }
#endif
        } else {
#ifdef GCWINNT
            prfmsg(OLTMDEC, scratch_buffer, num * -1);
#else
            num = atol(margv[1]);
            rstrin();
            stzcpy(scratch_buffer, find_online_user(margv[2], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[2]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[2]);
            } else {
                onsysn(scratch_buffer, 1);
                prfmsg(OLTMCHG);
                injoth();
                clrprf();
                if (num >= 0) {
                    if (othusp->minut4 / 4 < num) {
                        num = othusp->minut4 / 4;
                        prfmsg(OLTMRST, scratch_buffer, num);
                        othusp->minut4 = 0;
                    } else {
                        prfmsg(OLTMINC, scratch_buffer, num);
                    }
                } else {
                    prfmsg(OLTMDEC, scratch_buffer, num * -1);
                }
                if (othusp->minut4 != 0) {
                    othusp->minut4 -= num << 2;
                }
                fulog(spr("FU: LIVE Time Adjust: %d mins", num), "To: %s  By: %s", scratch_buffer,
                      usaptr->userid);
            }
#endif
        }
#ifdef GCWINNT
        if (othusp->minut4) {
            othusp->minut4 -= num * 4;
        }
        shocst(spr("FU: LIVE Time Adjust: %d mins", num), "To: %s  By: %s", scratch_buffer, usaptr);
        sprintf(message_scratch, "To: %s  By: %s", scratch_buffer, usaptr);
        append_audit_log(spr("FU: LIVE Time Adjust: %d mins", num), message_scratch);
#endif
        break;
#ifdef GCWINNT
    case 84:
#else
    case 84: /* Adjust a user's DAILY time */
#endif
        if (margc < 3) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (!alldgs(*margv[1] == '-' ? margv[1] + 1 : margv[1])) {
#else
        } else if (!alldgs(*margv[1] == '-' ? margv[1] + 1 : margv[1])) {
#endif
            prfmsg(INVOPT, margv[1]);
#ifdef GCWINNT
            break;
        }
        amount = atol(margv[1]);
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[2]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        i = select_user(scratch_buffer, 0);
        if (i < 0) {
            break;
        }
        if (i) {
            prfmsg(DLTMCHG);
            injoth();
            clrprf();
        }
        if (amount >= 0) {
            if (amount > othuap->timtdy / 60) {
                amount = othuap->timtdy / 60;
                prfmsg(DLTMRST, scratch_buffer, amount);
                othuap->timtdy = 0;
            } else {
                prfmsg(DLTMINC, scratch_buffer, amount);
            }
#endif
        } else {
#ifdef GCWINNT
            prfmsg(DLTMDEC, scratch_buffer, -amount);
#else
            amt = atol(margv[1]);
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[2]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                i = select_user(scratch_buffer, 0);
                if (i >= 0) {
                    if (i) {
                        prfmsg(DLTMCHG);
                        injoth();
                        clrprf();
                    }
                    if (amt >= 0L) {
                        if (othuap->timtdy / 60L < amt) {
                            amt = othuap->timtdy / 60L;
                            prfmsg(DLTMRST, scratch_buffer, amt);
                            othuap->timtdy = 0L;
                        } else {
                            prfmsg(DLTMINC, scratch_buffer, amt);
                        }
                    } else {
                        prfmsg(DLTMDEC, scratch_buffer, -1L * amt);
                    }
                    if (othuap->timtdy != 0) {
                        othuap->timtdy -= 60L * amt;
                    }
                    fulog(spr("FU: DAILY Time Adjust: %d mins", amt), "To: %s  By: %s",
                          scratch_buffer, usaptr->userid);
                    if (i == 0) {
                        setbtv(accbb);
                        updbtv(othuap);
                        rstbtv();
                    }
                }
            }
#endif
        }
#ifdef GCWINNT
        if (othuap->timtdy) {
            othuap->timtdy -= amount * 60;
        }
        shocst(spr("FU: DAILY Time Adjust: %d mins", amount), "To: %s  By: %s", scratch_buffer,
               usaptr);
        sprintf(message_scratch, "To: %s  By: %s", scratch_buffer, usaptr);
        append_audit_log(spr("FU: DAILY Time Adjust: %d mins", amount), message_scratch);
        if (i) {
            break;
        }
        dfaSetBlk(accbb);
        dfaUpdate(othuap);
        dfaRstBlk();
#endif
        break;
#ifdef GCWINNT
    case 85:
#else
    case 85: /* Request unbusy notification */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            i = haskey(system_config->see_invisible_key);
            stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
                onsysn(scratch_buffer, 1);
                i = othusn / 16;
                num = 1 << othusn % 16;
                if (current_user->ignore[i] & num) {
                    current_user->ignore[i] &= ~num;
                    prfmsg(RUNOFF, scratch_buffer);
                } else if (!(othusp->flags & NOINJO)) {
                    prfmsg(NOTBUSY, scratch_buffer);
                } else {
                    current_user->ignore[i] |= num;
                    prfmsg(RUNSET, scratch_buffer);
                }
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        i = haskey(system_config->see_invisible_key);
        stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        i = othusn / 16;
        num = 1 << othusn % 16;
        if (current_user->ignore[i] & num) {
            current_user->ignore[i] &= ~num;
            prfmsg(RUNOFF, scratch_buffer);
            break;
        }
        if (!(othusp->flags & NOINJO)) {
            prfmsg(NOTBUSY, scratch_buffer);
            break;
        }
        current_user->ignore[i] |= num;
        prfmsg(RUNSET, scratch_buffer);
#endif
        break;
#ifdef GCWINNT
    case 86:
        flags = 0;
        quot = haskey(system_config->see_invisible_key);
#else
    case 86: /* List of users awaiting unbusy */
        flag = 0;
        tmp = haskey(system_config->see_invisible_key);
#endif
        for (i = 0; i < 16; i++) {
#ifdef GCWINNT
            if (current_user->ignore[i]) {
#else
            if (current_user->ignore[i] != 0) {
#endif
                for (num = 0; num < 16; num++) {
#ifdef GCWINNT
                    if (1 << num & current_user->ignore[i]) {
                        othusn = i * 16 + num;
                        othusp = usroff(othusn);
#else
                    if (current_user->ignore[i] & 1 << num) {
                        othusn = (i << 4) + num;
                        othusp = user + othusn;
#endif
                        othuap = uacoff(othusn);
#ifndef GCWINNT
                        othexp = extoff(othusn);
#endif
                        other_user = channel_user(othusn);
#ifdef GCWINNT
                        if (!(othusp->flags & INVISB) || quot) {
                            if (!flags++) {
#else
                        if (!(othusp->flags & INVISB) || tmp != 0) {
                            if (!flag++) {
#endif
                                prfmsg(UBLSTH);
                            }
                            prfmsg(UBLSTL);
                        }
                    }
                }
            }
        }
#ifdef GCWINNT
        prfmsg(flags ? UBLSTF : UBNONE);
#else
        prfmsg(flag ? UBLSTF : UBNONE);
#endif
        break;
#ifdef GCWINNT
    case 87:
#else
    case 87: /* Suspend a user */
#endif
        if (margc < 4) {
            show_command_help(command_number);
            prfmsg(SSEXAMP);
#ifdef GCWINNT
            break;
        }
        if (!alldgs(*margv[1] == '-' ? margv[1] + 1 : margv[1])) {
#else
        } else if (!alldgs(*margv[1] == '-' ? margv[1] + 1 : margv[1])) {
#endif
            prfmsg(INVOPT, margv[1]);
#ifdef GCWINNT
            break;
        }
        if (sameto(margv[2], "days") || sameto(margv[2], "mins")) {
#else
        } else if (sameto(margv[2], "days") || sameto(margv[2], "mins")) {
#endif
            i = atol(margv[1]);
            rstrin();
#ifdef GCWINNT
            flags = haskey(system_config->see_invisible_key);
            stzcpy(scratch_buffer, parse_user_id(margv[3], &num, "", flags, 0), 30);
#else
            flag = haskey(system_config->see_invisible_key);
            stzcpy(scratch_buffer, parse_user_id(margv[3], &num, "", flag, 0), 30);
#endif
            if (strlen(scratch_buffer) > 1) {
#ifdef GCWINNT
                if (num && strlen(margv[3]) > num) {
#else
                if (num != 0 && strlen(margv[3]) > num) {
#endif
                    ptr = margv[3] + num;
                } else {
                    ptr = NULL;
                }
#ifdef GCWINNT
                suspend_user(scratch_buffer, ptr, i, toupper(*margv[2]) == 68);
                break;
            }
            if (*scratch_buffer == '+') {
#else
                suspend_user(scratch_buffer, ptr, i, toupper(*margv[2]) == 'D');
            } else if (*scratch_buffer == '+') {
#endif
                prfmsg(NOPID2);
#ifdef GCWINNT
                break;
#else
            } else if (*scratch_buffer == '*') {
                prfmsg(INVNOQT);
#endif
            }
#ifdef GCWINNT
            if (*scratch_buffer != '*') {
                break;
            }
            prfmsg(INVNOQT);
            break;
#else
        } else {
            prfmsg(INVOPT, margv[2]);
#endif
        }
#ifdef GCWINNT
        prfmsg(INVOPT, margv[2]);
#endif
        break;
#ifdef GCWINNT
    case 88:
#else
    case 88: /* Unsuspend/View Suspend Status */
#endif
        if (margc < 3) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (sameto(margv[1], text_view) || sameto(margv[1], "UNSUSPEND")) {
#else
        } else if (sameto(margv[1], text_view) || sameto(margv[1], "UNSUSPEND")) {
#endif
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[2]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
#ifdef GCWINNT
                break;
            }
            if (sameas(scratch_buffer, "!") || select_user(scratch_buffer, 0) < 0) {
                break;
            }
            if (toupper(*margv[1]) == 86) {
                if (user_is_suspended(other_user, NULL, NULL)) {
                    prfmsg(SSCUR1, scratch_buffer, ncdate(other_user->suspension_date),
                           nctime(other_user->suspension_time));
                    break;
#else
            } else if (!sameas(scratch_buffer, "!") && select_user(scratch_buffer, 0) >= 0) {
                if (toupper(*margv[1]) == 'V') {
                    if (user_is_suspended(other_user, NULL, NULL)) {
                        prfmsg(SSCUR1, scratch_buffer, ncdate(other_user->suspension_date),
                               nctime(other_user->suspension_time));
                    } else {
                        prfmsg(SSCUR2, scratch_buffer);
                    }
                } else if (!user_is_suspended(other_user, NULL, NULL)) {
                    prfmsg(UNSUS1, scratch_buffer);
                } else {
                    other_user->suspension_date = other_user->suspension_time = 0;
                    prfmsg(UNSUS2, scratch_buffer);
                    fulog("FU: User Unsuspended", "Who? %s  By: %s", scratch_buffer,
                          usaptr->userid);
                    save_user_settings(other_user, NULL, NULL, "", 0);
#endif
                }
#ifdef GCWINNT
                prfmsg(SSCUR2, scratch_buffer);
                break;
#endif
            }
#ifdef GCWINNT
            if (!user_is_suspended(other_user, NULL, NULL)) {
                prfmsg(UNSUS1, scratch_buffer);
                break;
            }
            other_user->suspension_date = other_user->suspension_time = 0;
            prfmsg(UNSUS2, scratch_buffer);
            shocst("FU: User Unsuspended", "Who? %s  By: %s", scratch_buffer, usaptr);
            sprintf(message_scratch, "Who? %s  By: %s", scratch_buffer, usaptr);
            append_audit_log("FU: User Unsuspended", message_scratch);
            save_user_settings(other_user, NULL, NULL, "", 0);
            break;
#else
        } else {
            prfmsg(INVOPT, margv[1]);
#endif
        }
#ifdef GCWINNT
        prfmsg(INVOPT, margv[1]);
#endif
        break;
#ifdef GCWINNT
    case 89:
#else
    case 89: /* Recent callers list */
#endif
        rstrin();
#ifdef GCWINNT
        if (!start_recent_callers(margc > 1 ? margv[1] : "")) {
            break;
#else
        if (start_recent_callers(margc > 1 ? margv[1] : "")) {
            rc = -1;
#endif
        }
#ifdef GCWINNT
        result = -1;
#endif
        break;
#ifdef GCWINNT
    case 90:
#else
    case 90: /* Configure your FU preferences */
#endif
        if (!(usaptr->ansifl & ANSON)) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            begin_preferences(usaptr, 0);
#endif
        }
#ifdef GCWINNT
        begin_preferences(usaptr->userid, 0);
#endif
        break;
#ifdef GCWINNT
    case 91:
#else
    case 91: /* Configure other user's prefs */
#endif
        if (margc < 2 || !(usaptr->ansifl & ANSON)) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[1]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                begin_preferences(scratch_buffer, haskey(system_config->copy_password_key) ? 1 : 0);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        begin_preferences(scratch_buffer, haskey(system_config->copy_password_key) ? 1 : 0);
#endif
        break;
#ifdef GCWINNT
    case 92:
#else
    case 92: /* Lock/Unlock a user's input */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        rstrin();
        i = haskey(system_config->see_invisible_key);
        stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        if (onsysn(scratch_buffer, 1)) {
            other_user = channel_user(othusn);
            if (othusn == usrnum) {
                prfmsg(NOSLFLK);
                break;
            }
            if (othkey(system_config->no_input_lock_key)) {
                prfmsg(NOINPLK, scratch_buffer);
                break;
            }
            other_user->flags ^= UF_INPLCK;
            if (other_user->flags & UF_INPLCK) {
                btucli(othusn);
                btuinj(othusn, 7);
                btulok(othusn, 1);
                other_user->counter3 = othuap->scnbrk;
                othuap->scnbrk = 2;
#else
        } else {
            rstrin();
            i = haskey(system_config->see_invisible_key);
            stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else if (onsysn(scratch_buffer, 1)) {
                other_user = channel_user(othusn);
                if (othusn == usrnum) {
                    prfmsg(NOSLFLK);
                } else if (othkey(system_config->no_input_lock_key)) {
                    prfmsg(NOINPLK, scratch_buffer);
                } else {
                    other_user->flags ^= UF_INPLCK;
                    if (other_user->flags & UF_INPLCK) {
                        btucli(othusn);
                        btuinj(othusn, 7);
                        btulok(othusn, 1);
                        other_user->counter3 = othuap->scnbrk;
                        othuap->scnbrk = 2;
                    } else {
                        btulok(othusn, 0);
                        othuap->scnbrk = other_user->counter3;
                        other_user->counter3 = 0;
                    }
                    prfmsg(other_user->flags & UF_INPLCK ? INPLOCK : INPUNLK, scratch_buffer);
                }
#endif
            } else {
#ifdef GCWINNT
                btulok(othusn, 0);
                othuap->scnbrk = other_user->counter3;
                other_user->counter3 = 0;
#else
                prfmsg(INPLKER);
#endif
            }
#ifdef GCWINNT
            prfmsg(other_user->flags & UF_INPLCK ? INPLOCK : INPUNLK, scratch_buffer);
            break;
#endif
        }
#ifdef GCWINNT
        prfmsg(INPLKER);
#endif
        break;
#ifdef GCWINNT
    case 93:
#else
    case 93: /* Relog a user's key-rings */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            i = haskey(system_config->see_invisible_key);
            stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else if (onsysn(scratch_buffer, 1)) {
                num = usrnum;
                curusr(othusn);
                loadkeys(usaptr->userid);
                loadkeys(usaptr->curcls);
                curusr(num);
                prfmsg(KYSLDED, scratch_buffer);
            } else {
                prfmsg(KYSLDER);
            }
#endif
        }
#ifdef GCWINNT
        rstrin();
        i = haskey(system_config->see_invisible_key);
        stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        if (onsysn(scratch_buffer, 1)) {
            num = usrnum;
            curusr(othusn);
            loadkeys(usaptr->userid);
            loadkeys(usaptr->curcls);
            curusr(num);
            prfmsg(KYSLDED, scratch_buffer);
            break;
        }
        prfmsg(KYSLDER);
#endif
        break;
#ifdef GCWINNT
    case 94:
#else
    case 94: /* Toggle console heart monitor */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (sameas(margv[1], text_off)) {
#else
        } else if (sameas(margv[1], text_off)) {
#endif
            system_flags |= FF_HMSTOP;
            system_config->heartbeat_seconds = 0;
            save_config();
            prfmsg(system_flags & FF_HMRUN ? HMOFF1 : HMOFF2);
#ifdef GCWINNT
            break;
        }
        if (alldgs(margv[1]) && (i = atol(margv[1])) > 0 && i < 601) {
#else
        } else if (alldgs(margv[1]) && (i = atol(margv[1])) > 0 && i < 601) {
#endif
            system_config->heartbeat_seconds = i;
            save_config();
            system_flags &= ~FF_HMSTOP;
            prfmsg(system_flags & FF_HMRUN ? HMON2 : HMON1, i);
            if (!(system_flags & FF_HMSTOP) && !(system_flags & FF_HMRUN)) {
#ifdef GCWINNT
                rtkick(1, FUrtkick_HeartMon);
#else
                rtkick(1, furtkick_heartmon);
#endif
            }
            system_flags |= FF_HMRUN;
#ifdef GCWINNT
            break;
#else
        } else {
            prfmsg(INVOPT, margv[1]);
#endif
        }
#ifdef GCWINNT
        prfmsg(INVOPT, margv[1]);
#endif
        break;
#ifdef GCWINNT
    case 95:
#else
    case 95: /* Macros Group #1 configuration */
#endif
        if (!(usaptr->ansifl & ANSON)) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            setbtv(macros_db);
            setmem(macro_record, sizeof(struct fu_macro), 0);
            acqbtv(macro_record, usaptr, 0);
            rstbtv();
            begin_macros(EDTMAC1);
#endif
        }
#ifdef GCWINNT
        dfaSetBlk(macros_db);
        memset(macro_record, 0, sizeof(struct fu_macro));
        dfaAcqEQ(macro_record, usaptr, 0);
        dfaRstBlk();
        begin_macros(EDTMAC1);
#endif
        break;
#ifdef GCWINNT
    case 96:
#else
    case 96: /* Macros Group #2 configuration */
#endif
        if (!(usaptr->ansifl & ANSON)) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            setbtv(macros_db);
            setmem(macro_record, sizeof(struct fu_macro), 0);
            acqbtv(macro_record, usaptr, 0);
            rstbtv();
            begin_macros(EDTMAC2);
#endif
        }
#ifdef GCWINNT
        dfaSetBlk(macros_db);
        memset(macro_record, 0, sizeof(struct fu_macro));
        dfaAcqEQ(macro_record, usaptr, 0);
        dfaRstBlk();
        begin_macros(EDTMAC2);
#endif
        break;
#ifdef GCWINNT
    case 97:
#else
    case 97: /* Toggle user GCOMM suspended */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[1]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        i = select_user(scratch_buffer, 0);
        if (i < 0) {
            break;
        }
        othuap->flags ^= SUSPEN;
        if (!i) {
            dfaSetBlk(accbb);
            dfaUpdate(othuap);
            dfaRstBlk();
        }
        shocst(spr("FU: User GCOMM %s", othuap->flags & SUSPEN ? "SUSPENDED" : "UNSUSPENDED"),
               "Who? %s  By: %s", scratch_buffer, usaptr);
        sprintf(message_scratch, "Who? %s  By: %s", scratch_buffer, usaptr);
        append_audit_log(
            spr("FU: User GCOMM %s", othuap->flags & SUSPEN ? "SUSPENDED" : "UNSUSPENDED"),
            message_scratch);
        if (othuap->flags & SUSPEN) {
            prfmsg(GCSUS, scratch_buffer);
            i = usrnum;
            if (!onsysn(scratch_buffer, 1)) {
                break;
#else
        } else {
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[1]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID);
            } else if (!sameas(scratch_buffer, "!")) {
                i = select_user(scratch_buffer, 0);
                if (i >= 0) {
                    othuap->flags ^= SUSPEN;
                    if (i == 0) {
                        setbtv(accbb);
                        updbtv(othuap);
                        rstbtv();
                    }
                    fulog(spr("FU: User GCOMM %s",
                              othuap->flags & SUSPEN ? "SUSPENDED" : "UNSUSPENDED"),
                          "Who? %s  By: %s", scratch_buffer, usaptr->userid);
                    if (othuap->flags & SUSPEN) {
                        prfmsg(GCSUS, scratch_buffer);
                        i = usrnum;
                        if (onsysn(scratch_buffer, 1)) {
                            prfmsg(GCSUSON, scratch_buffer);
                            curusr(othusn);
                            byenow(0);
                            curusr(i);
                        }
                    } else {
                        prfmsg(GCUNSUS, scratch_buffer);
                    }
                }
#endif
            }
#ifdef GCWINNT
            prfmsg(GCSUSON, scratch_buffer);
            curusr(othusn);
            byenow(0);
            curusr(i);
            break;
#endif
        }
#ifdef GCWINNT
        prfmsg(GCUNSUS, scratch_buffer);
#endif
        break;
#ifdef GCWINNT
    case 98:
#else
    case 98: /* Reverse a line of input */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            rstrin();
            stpans(margv[1]);
            *scratch_buffer = num = 0;
            for (i = strlen(margv[1]) - 1; i >= 0; i--) {
                scratch_buffer[num] = margv[1][i];
                num++;
            }
            scratch_buffer[num] = 0;
            stzcpy(input, scratch_buffer, 256);
            stzcpy(previous_input, scratch_buffer, 256);
            stzcpy(current_user->last_input, scratch_buffer, 256);
            rstmbk();
            parsin();
            hdlinp();
            rc = -2;
#endif
        }
#ifdef GCWINNT
        rstrin();
        stpans(margv[1]);
        *scratch_buffer = num = 0;
        for (i = strlen(margv[1]) - 1; i >= 0; i--) {
            scratch_buffer[num] = margv[1][i];
            num++;
        }
        scratch_buffer[num] = 0;
        stzcpy(input, scratch_buffer, 256);
        stzcpy(previous_input, scratch_buffer, 256);
        stzcpy(current_user->last_input, scratch_buffer, 256);
        rstmbk();
        parsin();
        hdlinp();
        result = -2;
#endif
        break;
#ifdef GCWINNT
    case 99:
#else
    case 99: /* Toggle AFK mode ON/OFF */
#endif
        current_user->flags ^= UF_AFK;
        prfmsg(current_user->flags & UF_AFK ? AFKON : AFKOFF);
#ifdef GCWINNT
        if (current_user->flags & UF_AFK) {
            break;
#else
        if (!(current_user->flags & UF_AFK)) {
            current_user->idle = 0;
#endif
        }
#ifdef GCWINNT
        current_user->idle = 0;
#endif
        break;
#ifdef GCWINNT
    case 100:
#else
    case 100: /* Toggle another user AFK */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            i = haskey(system_config->see_invisible_key);
            rstrin();
            stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(MNYUSR, margv[1]);
            } else if (sameas(scratch_buffer, "!")) {
                prfmsg(NOUSR, margv[1]);
            } else {
                onsysn(scratch_buffer, 1);
                other_user = channel_user(othusn);
                other_user->flags ^= UF_AFK;
                prfmsg(other_user->flags & UF_AFK ? ONOWAFK : ONOTAFK, scratch_buffer);
                if (!(other_user->flags & UF_AFK)) {
                    other_user->idle = 0;
                }
            }
#endif
        }
#ifdef GCWINNT
        i = haskey(system_config->see_invisible_key);
        rstrin();
        stzcpy(scratch_buffer, find_online_user(margv[1], "", i), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(MNYUSR, margv[1]);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            prfmsg(NOUSR, margv[1]);
            break;
        }
        onsysn(scratch_buffer, 1);
        other_user = channel_user(othusn);
        other_user->flags ^= UF_AFK;
        prfmsg(other_user->flags & UF_AFK ? ONOWAFK : ONOTAFK, scratch_buffer);
        if (other_user->flags & UF_AFK) {
            break;
        }
        other_user->idle = 0;
#endif
        break;
#ifdef GCWINNT
    case 101:
#else
    case 101: /* Set your AUTO-AFK time limit */
#endif
        if (margc < 2) {
            show_command_help(command_number);
            if (current_user->afk_minutes > 0) {
                prfmsg(AAFKTIS, current_user->afk_minutes);
#ifdef GCWINNT
                break;
#else
            } else {
                prfmsg(AAFKTFF);
#endif
            }
#ifdef GCWINNT
            prfmsg(AAFKTFF);
            break;
        }
        if (sameas(margv[1], text_off)) {
#else
        } else if (sameas(margv[1], text_off)) {
#endif
            current_user->afk_minutes = -1;
            save_user_settings(current_user, NULL, NULL, NULL, 0);
            prfmsg(AAFKNFF);
#ifdef GCWINNT
            break;
#else
        } else {
            i = atol(margv[1]);
            if (i < 1 || i > 30) {
                prfmsg(INVOPT, margv[1]);
            } else {
                current_user->afk_minutes = atol(margv[1]);
                save_user_settings(current_user, NULL, NULL, NULL, 0);
                prfmsg(AAFKNIS, current_user->afk_minutes);
            }
#endif
        }
#ifdef GCWINNT
        i = atol(margv[1]);
        if (i < 1 || i > 30) {
            prfmsg(INVOPT, margv[1]);
            break;
        }
        current_user->afk_minutes = atol(margv[1]);
        save_user_settings(current_user, NULL, NULL, NULL, 0);
        prfmsg(AAFKNIS, current_user->afk_minutes);
#endif
        break;
#ifdef GCWINNT
    case 102:
#else
    case 102: /* Transfer credits */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            if (system_config->credit_surcharge > 0) {
#else
            if (system_config->credit_surcharge > 0L) {
#endif
                if (haskey(system_config->credit_surcharge_exempt_key)) {
                    ptr = text_exempt;
                } else {
                    sprintf(scratch_buffer, "%ld %s", system_config->credit_surcharge,
                            system_config->flags & CF_CTCRD ? text_credit_units : text_day_units);
                    ptr = scratch_buffer;
                }
                prfmsg(CTNOTEA, l2as(system_config->min_credit_transfer), ptr);
#ifdef GCWINNT
                break;
#else
            } else {
                prfmsg(CTNOTEB, l2as(system_config->min_credit_transfer));
#endif
            }
#ifdef GCWINNT
            prfmsg(CTNOTEB, l2as(system_config->min_credit_transfer));
            break;
        }
        if (!alldgs(margv[1])) {
#else
        } else if (!alldgs(margv[1])) {
#endif
            prfmsg(INVOPT, margv[1]);
#ifdef GCWINNT
            break;
        }
        amount = atol(margv[1]);
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[2]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID3);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        if (sameas(scratch_buffer, usaptr->userid)) {
            prfmsg(CTNOSLF);
            break;
        }
        if (!sameas(scratch_buffer, margv[2])) {
            parsin();
            prfmsg(CTFULID, strlwr(margv[0]), margv[1], scratch_buffer);
            break;
        }
        strcpy(margv[2], scratch_buffer);
        if (transfer_credits(usaptr->userid, margv[2], amount)) {
            if (onsysn(margv[2], 1) &&
                (!(usrptr->flags & INVISB) || othkey(system_config->see_invisible_key))) {
                prfmsg(CTNOTIFY, usaptr, l2as(amount));
                injoth();
                clrprf();
#else
        } else {
            amt = atol(margv[1]);
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[2]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID3);
            } else if (!sameas(scratch_buffer, "!")) {
                if (sameas(scratch_buffer, usaptr->userid)) {
                    prfmsg(CTNOSLF);
                } else if (!sameas(scratch_buffer, margv[2])) {
                    parsin();
                    prfmsg(CTFULID, strlwr(margv[0]), margv[1], scratch_buffer);
                } else {
                    strcpy(margv[2], scratch_buffer);
                    if (transfer_credits(usaptr, margv[2], amt)) {
                        if (onsysn(margv[2], 1) && (!(usrptr->flags & INVISB) ||
                                                    othkey(system_config->see_invisible_key))) {
                            prfmsg(CTNOTIFY, usaptr, l2as(amt));
                            injoth();
                            clrprf();
                        }
                        fulog(spr("FU: Credit Xfer, %ld creds", amt), "From: %s  To: %s",
                              usaptr->userid, margv[2]);
                        prfmsg(CTGOOD, l2as(amt), margv[2]);
                    } else {
                        prfmsg(CTFAIL);
                    }
                }
#endif
            }
#ifdef GCWINNT
            shocst(spr("FU: Credit Xfer, %ld creds", amount), "From: %s  To: %s", usaptr, margv[2]);
            sprintf(message_scratch, "From: %s  To: %s", usaptr, margv[2]);
            append_audit_log(spr("FU: Credit Xfer, %ld creds", amount), message_scratch);
            prfmsg(CTGOOD, l2as(amount), margv[2]);
            break;
#endif
        }
#ifdef GCWINNT
        prfmsg(CTFAIL);
#endif
        break;
#ifdef GCWINNT
    case 103:
#else
    case 103: /* Transfer days */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            if (system_config->day_surcharge > 0) {
#else
            if (system_config->day_surcharge > 0L) {
#endif
                if (haskey(system_config->day_surcharge_exempt_key)) {
                    ptr = text_exempt;
                } else {
                    sprintf(scratch_buffer, "%ld %s", system_config->day_surcharge,
                            system_config->flags & CF_DTDAYS ? text_day_units : text_credit_units);
                    ptr = scratch_buffer;
                }
                prfmsg(DTNOTEA, l2as(system_config->min_day_transfer), ptr);
#ifdef GCWINNT
                break;
            }
            prfmsg(DTNOTEB, l2as(system_config->min_day_transfer));
            break;
        }
        if (!alldgs(margv[1])) {
            prfmsg(INVOPT, margv[1]);
            break;
        }
        i = atol(margv[1]);
        rstrin();
        stzcpy(scratch_buffer, find_account(margv[2]), 30);
        if (sameas(scratch_buffer, "+")) {
            prfmsg(NOPID3);
            break;
        }
        if (sameas(scratch_buffer, "!")) {
            break;
        }
        if (sameas(scratch_buffer, usaptr->userid)) {
            prfmsg(DTNOSLF);
            break;
        }
        if (!sameas(scratch_buffer, margv[2])) {
            parsin();
            prfmsg(DTFULID, strlwr(margv[0]), margv[1], scratch_buffer);
            break;
        }
        strcpy(margv[2], scratch_buffer);
        if (transfer_days(usaptr->userid, margv[2], i)) {
            if (onsysn(margv[2], 1) &&
                (!(usrptr->flags & INVISB) || othkey(system_config->see_invisible_key))) {
                prfmsg(DTNOTIFY, usaptr, i);
                injoth();
                clrprf();
            }
            shocst(spr("FU: Day Xfer, %d days", i), "From: %s  To: %s", usaptr, margv[2]);
            sprintf(message_scratch, "From: %s  To: %s", usaptr, margv[2]);
            append_audit_log(spr("FU: Day Xfer, %d days", i), message_scratch);
            prfmsg(DTGOOD, i, margv[2]);
            break;
        }
        prfmsg(DTFAIL);
        break;
    case 104:
        result = show_user_file(audit_file, "", usaptr->userid, 1, command_number);
        break;
    case 105:
        if (margc != 2) {
            show_command_help(command_number);
            break;
        }
        if (sameas(margv[1], message_temp_filename)) {
            prfmsg(INVOPT, margv[1]);
            break;
        }
        if (!(current_user->fp = fopen(margv[1], "rb"))) {
            prfmsg(BADSRC, margv[1]);
            break;
        }
        fclose(current_user->fp);
        clsmsg(message_block);
        if (sameas(margv[1], message_filename)) {
            i = 0;
        } else {
            unlink(message_temp_filename);
            rename(message_filename, message_temp_filename);
            if (rename(margv[1], message_filename)) {
                rename(message_temp_filename, message_filename);
                i = 1;
#endif
            } else {
#ifdef GCWINNT
                unlink(message_temp_filename);
                i = 2;
#else
                prfmsg(DTNOTEB, l2as(system_config->min_day_transfer));
            }
        } else if (!alldgs(margv[1])) {
            prfmsg(INVOPT, margv[1]);
        } else {
            i = atol(margv[1]);
            rstrin();
            stzcpy(scratch_buffer, find_account(margv[2]), 30);
            if (sameas(scratch_buffer, "+")) {
                prfmsg(NOPID3);
            } else if (!sameas(scratch_buffer, "!")) {
                if (sameas(scratch_buffer, usaptr->userid)) {
                    prfmsg(DTNOSLF);
                } else if (!sameas(scratch_buffer, margv[2])) {
                    parsin();
                    prfmsg(DTFULID, strlwr(margv[0]), margv[1], scratch_buffer);
                } else {
                    strcpy(margv[2], scratch_buffer);
                    if (transfer_days(usaptr, margv[2], i)) {
                        if (onsysn(margv[2], 1) && (!(usrptr->flags & INVISB) ||
                                                    othkey(system_config->see_invisible_key))) {
                            prfmsg(DTNOTIFY, usaptr, i);
                            injoth();
                            clrprf();
                        }
                        fulog(spr("FU: Day Xfer, %d days", i), "From: %s  To: %s", usaptr->userid,
                              margv[2]);
                        prfmsg(DTGOOD, i, margv[2]);
                    } else {
                        prfmsg(DTFAIL);
                    }
                }
#endif
            }
        }
#ifdef GCWINNT
        message_block = opnmsg(message_filename);
        switch (i) {
        case 0:
            prfmsg(MCVOK1, margv[1]);
            shocst("FU: MCV File RELOAD", "Re-loaded original FU Globals MCV file [%s]",
                   message_filename);
            sprintf(message_scratch, "Re-loaded original FU Globals MCV File [%s]",
                    message_filename);
            append_audit_log("FU: MCV File RELOAD", message_scratch);
            break;
        case 1:
            shocst("FU: MCV File RELOAD - Failed", "renaming [%s] to [%s] (Using original)",
                   margv[1], message_filename);
            sprintf(message_scratch, "renaming [%s] to [%s] (Using original)", margv[1],
                    message_filename);
            append_audit_log("FU: MCV File RELOAD - Failed", message_scratch);
            prfmsg(MCVBAD, margv[1], message_filename);
            break;
        case 2:
            prfmsg(MCVOK2, margv[1], message_filename);
            shocst("FU: MCV File RELOAD - Loaded", "NEW MCV file [%s], renamed to [%s]", margv[1],
                   message_filename);
            sprintf(message_scratch, "NEW MCV file [%s], renamed to [%s]", margv[1],
                    message_filename);
            append_audit_log("FU: MCV File RELOAD - Loaded", message_scratch);
            break;
        }
        shocst("FU: MCV File RELOAD <cont>", "Performed by: %s", usaptr);
        sprintf(message_scratch, "Performed by: %s", usaptr);
        append_audit_log("FU: MCV FILE RELOAD <cont>", message_scratch);
#endif
        break;
#ifdef GCWINNT
    case 106:
#else
    case 104: /* View an FU Audit Trail File */
        ptr = margc > 1 ? spr("FU_AUDIT\\%s.TXT", margv[1]) : audit_file;
        rc = show_user_file(ptr, "", usaptr->userid, 1, command_number);
        break;
    case 105: /* Load new FU Globals MCV file */
        if (margc != 2) {
            show_command_help(command_number);
        } else if (sameas(margv[1], message_temp_filename)) {
            prfmsg(INVOPT, margv[1]);
        } else if ((current_user->fp = fopen(margv[1], "rb")) == NULL) {
            prfmsg(BADSRC, margv[1]);
        } else {
            i = 0;
            fclose(current_user->fp);
            clsmsg(message_block);
            if (sameas(margv[1], message_filename)) {
                i = 0;
            } else {
                unlink(message_temp_filename);
                rename(message_filename, message_temp_filename);
                if (rename(margv[1], message_filename)) {
                    rename(message_temp_filename, message_filename);
                    i = 1;
                } else {
                    unlink(message_temp_filename);
                    i = 2;
                }
            }
            message_block = opnmsg(message_filename);
            switch (i) {
            case 0:
                prfmsg(MCVOK1, margv[1]);
                fulog("FU: MCV File RELOAD", "Re-loaded original FU Globals MCV file [%s]",
                      message_filename);
                break;
            case 1:
                fulog("FU: MCV File RELOAD - Failed", "renaming [%s] to [%s] (Using original)",
                      margv[1], message_filename);
                prfmsg(MCVBAD, margv[1], message_filename);
                break;
            case 2:
                prfmsg(MCVOK2, margv[1], message_filename);
                fulog("FU: MCV File RELOAD - Loaded", "NEW MCV file [%s], renamed to [%s]",
                      margv[1], message_filename);
                break;
            }
            fulog("FU: MCV File RELOAD <cont>", "Performed by: %s", usaptr->userid);
        }
        break;
    case 106: /* Look up a user's password */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
        }
        if (save_user_state(current_user, usrptr, VFYCPW)) {
#else
        } else if (save_user_state(current_user, usrptr, VFYCPW)) {
#endif
            rstrin();
            stzcpy(current_user->work, margv[1], 30);
#ifdef GCWINNT
            echsec('*', 9);
            result = -1;
            break;
#else
            echsec(42, 9);
            rc = -1;
        } else {
            prfmsg(PWLUNO);
#endif
        }
#ifdef GCWINNT
        prfmsg(PWLUNO);
#endif
        break;
#ifdef GCWINNT
    case 107:
#else
    case 107: /* Lock/Unlock your BBS Keyboard */
#endif
        if (!(current_user->flags2 & UF2_KBLOCK)) {
            if (save_user_state(current_user, usrptr, VFYKPW)) {
                current_user->flags2 |= UF2_KBLOCK;
                clrprf();
#ifdef GCWINNT
                restore_user_state(current_user, 72);
                result = -1;
                break;
#else
                restore_user_state(current_user, KYBLOK);
                rc = -1;
            } else {
                prfmsg(NOKBLK);
#endif
            }
#ifdef GCWINNT
            prfmsg(NOKBLK);
            break;
#else
        } else if (save_user_state(current_user, usrptr, VFYKPW)) {
            echsec(42, 9);
            rc = -1;
        } else {
            prfmsg(NOKBULK);
#endif
        }
#ifdef GCWINNT
        if (save_user_state(current_user, usrptr, VFYKPW)) {
            echsec('*', 9);
            result = -1;
            break;
        }
        prfmsg(NOKBULK);
#endif
        break;
#ifdef GCWINNT
    case 108:
#else
    case 108: /* Be like another on-line user */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else {
            inject_command();
#endif
        }
#ifdef GCWINNT
        inject_command();
#endif
        break;
#ifdef GCWINNT
    case 109:
#else
    case 109: /* Delete a user in REAL TIME */
#endif
        if (margc < 2) {
            show_command_help(command_number);
#ifdef GCWINNT
            break;
#else
        } else if (save_user_state(current_user, usrptr, VFYPRU)) {
            clrprf();
            rstrin();
            if (prepare_account_delete(margv[1])) {
                prfmsg(VFYPRU, current_user->work);
                rc = -1;
            } else {
                restore_user_state(current_user, -1);
            }
#endif
        }
#ifdef GCWINNT
        if (!save_user_state(current_user, usrptr, VFYPRU)) {
            break;
        }
        clrprf();
        rstrin();
        if (prepare_account_delete(margv[1])) {
            delete_account_now();
            restore_user_state(current_user, -1);
        } else {
            restore_user_state(current_user, -1);
        }
        result = -1;
#endif
        break;
    default:
        prf("\rThis command hasn't been implemented yet!\r");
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
 * Forward a page as a FUgram.
 * Uid identifies the user; txt supplies the message text.
 */
void forward_page(char *uid, char *txt)
#else
/*
 * Forward a page as a FUgram.
 * Userid identifies the user; txt supplies the message text.
 */
void forward_page(char *userid, char *txt)
#endif
{
    char flags;

    flags = 0;
    if (haskey(system_config->see_invisible_key)) {
        flags |= PG_SEEINV;
    }
    if (usrptr->flags & INVISB) {
        flags |= PG_SNDINV;
    }
    if (haskey(system_config->force_message_key)) {
        flags |= PG_NFUB;
    }
    setmbk(message_block);
#ifdef GCWINNT
    send_fugram(usaptr->userid, uid, wrap_text_line(txt), "/P Forwarded", flags);
#else
    send_fugram(usaptr, userid, wrap_text_line(txt), "/P Forwarded", flags);
#endif
    current_user->flags &= ~UF_PFWASK;
    outprf(usrnum);
    rstmbk();
}

#ifdef GCWINNT
/*
 * Handle global input and macro continuation for the current channel.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Handle global input and macro continuation for the current channel.
 * No arguments; uses the host module/channel context.
 */
#endif
int fuglob(void)
{
#ifdef GCWINNT
    int   result;
#else
    int   i;
#endif
    int   command_number;
#ifndef GCWINNT
    int   result;
    int   len;
    long  reg;
#endif
    char  see_invisible;  /* Whether hidden users may be listed */
#ifdef GCWINNT
    int   txtoff;
#else
    char *ptr;
    char *sep;
#endif
    char  gotmac;
#ifdef GCWINNT
    char *options;
    char *eol;
#endif

    result = 1;
    current_user = channel_user(usrnum);
    if (input[0]) {
        stzcpy(previous_input, current_user->last_input, 256);
        rstrin();
        stzcpy(current_user->last_input, input, 256);
        parsin();
    }
#ifdef GCWINNT
    debug_log("mm 0", 0);
#endif
    if (*margv[0] == '~') {
#ifdef GCWINNT
        debug_log("mm 1", 0);
        if (margv[0][1] == 'v') {
            prf(version_text);
            outprf(usrnum);
#else
        strcpy(vdatmp, ncdate(today()));
        sprintf(scratch_buffer, "%1.1s%-2.2s%1.1s%-2.2s%-2.2s", vdatmp + 4, vdatmp, vdatmp + 4,
                vdatmp + 3, vdatmp + 6);
        reg = atol(bturno);
        reg += atol(scratch_buffer);
        stzcpy(scratch_buffer, l2as(reg), 9);
        i = chkact(scratch_buffer, margv[0] + 1);
        if (i & ACGOOD) {
            if (system_config->disflag != DISABLED) {
                stzcpy(system_config->disdate, "MANUAL", 7);
                system_config->disflag = DISABLED;
            } else {
                system_config->disflag = 0;
            }
            save_config();
            chkreg(0);
        } else if (sameas(margv[0] + 1, "v")) {
            chkreg(0);
#endif
        }
    }
#ifdef GCWINNT
    if (regmode < 2 || current_user->flags & UF_PAUSED) {
#else
    if (regstt < 2 || (current_user->flags & UF_PAUSED)) {
#endif
        return (0);
    }
    if (!(usrptr->flags & INJOIP)) {
#ifdef GCWINNT
        if (current_user->flags2 & UF2_KBLOCK && current_user->saved_state < 0) {
#else
        if ((current_user->flags2 & UF2_KBLOCK) && current_user->saved_state < 0) {
#endif
            command_number = find_command(margv[0]);
#ifdef GCWINNT
            if (command_number != 37 && command_number != 38 && command_number != 107) {
#else
            if (command_number != FCOFF1 && command_number != FCOFF2 && command_number != FCKBLK) {
#endif
                setmbk(message_block);
                prfmsg(KBLBLOK);
                outprf(usrnum);
                rstmbk();
                return (-1);
            }
        } else if (current_user->flags & UF_AFK) {
            if (system_config->flags & CF_AFKLIM) {
                if (!haskey(system_config->afk_limit_exempt_key)) {
                    command_number = find_command(margv[0]);
#ifdef GCWINNT
                    if (command_number != 37 && command_number != 38 && command_number != 99) {
#else
                    if (command_number != FCOFF1 && command_number != FCOFF2 &&
                        command_number != FCAFK) {
#endif
                        setmbk(message_block);
                        prfmsg(AFKBLOK);
                        outprf(usrnum);
                        rstmbk();
                        return (-1);
                    }
                }
            } else if (system_config->flags & CF_AFKUNDO) {
                current_user->flags &= ~UF_AFK;
                current_user->idle = 0;
                setmbk(message_block);
                prfmsg(AFKUNDO);
                outprf(usrnum);
                rstmbk();
            }
        } else {
            current_user->idle = 0;
        }
    }
    if (current_user->flags & UF_PFWASK) {
        if (sameas(margv[0], "Y")) {
            forward_page(current_user->last_page_user, previous_input);
        } else if (sameas(margv[0], "N") || sameas(margv[0], "X")) {
            current_user->flags &= ~UF_PFWASK;
        } else {
            stzcpy(current_user->last_input, previous_input, 256);
            setmbk(message_block);
#ifdef GCWINNT
            if (*margv[0]) {
#else
            if (*margv[0] != '\0') {
#endif
                prfmsg(INVOPT, margv[0]);
            }
            prfmsg(PFWDASK);
            outprf(usrnum);
            rstmbk();
            return (-1);
        }
        return (1);
    }
    if (!(usrptr->flags & INVISB) && !(current_user->flags & UF_INPAGE) && sameas(margv[0], "/p") &&
        margc > 1 &&
#ifdef GCWINNT
        (margc > 2 ||
         !sameas(margv[1], text_on) && !sameas(margv[1], text_off) && !sameas(margv[1], text_ok))) {
#else
        (margc > 2 || (!sameas(margv[1], text_on) && !sameas(margv[1], text_off) &&
                       !sameas(margv[1], text_ok)))) {
#endif
        if (sameas(margv[1], "SYSOP") || sameas(margv[1], "SYSOP:")) {
            stzcpy(current_user->last_page_user, "Sysop", 30);
        } else {
            rstrin();
            see_invisible = haskey(system_config->see_invisible_key);
#ifdef GCWINNT
            stzcpy(scratch_buffer, parse_user_id(margv[1], &txtoff, "", see_invisible, 1), 30);
#else
            stzcpy(scratch_buffer, parse_user_id(margv[1], &len, "", see_invisible, 1), 30);
#endif
            clrprf();
            if (strlen(scratch_buffer) == 1) {
#ifdef GCWINNT
                stzcpy(scratch_buffer, parse_user_id(margv[1], &txtoff, "", 0, 0), 30);
#else
                stzcpy(scratch_buffer, parse_user_id(margv[1], &len, "", 0, 0), 30);
#endif
                clrprf();
            }
#ifdef GCWINNT
            if (strlen(scratch_buffer) > 1 && haskey(command_table[59].key) &&
#else
            if (strlen(scratch_buffer) > 1 && haskey(command_table[FCSNDF].key) &&
#endif
                (!(system_config->flags & CF_ISIDPAG) || !sameas(usaptr->userid, scratch_buffer))) {
                stzcpy(current_user->last_page_user, scratch_buffer, 30);
#ifdef GCWINNT
                if (current_user->page_forward_mode < 2 && strlen(margv[1]) > txtoff) {
#else
                if (current_user->page_forward_mode < 2 && strlen(margv[1]) > len) {
#endif
                    setmbk(message_block);
                    if (onsysn(scratch_buffer, 1)) {
                        other_user = channel_user(othusn);
                        if (othusp->flags & INVISB) {
                            if (see_invisible && !(othusp->flags & NOINJO) &&
#ifdef GCWINNT
                                haskey(command_table[77].key)) {
                                prfmsg(ANNCONE, usaptr, margv[1] + txtoff);
                                command_number = injoth();
#else
                                haskey(command_table[FCANNC].key)) {
                                prfmsg(ANNCONE, usaptr->userid, margv[1] + len);
                                i = injoth();
#endif
                                clrprf();
                                prfmsg(PFWDINV, scratch_buffer);
#ifdef GCWINNT
                                prfmsg(command_number ? ONESENT : NOTSNT1, scratch_buffer);
#else
                                prfmsg(i ? ONESENT : NOTSNT1, scratch_buffer);
#endif
                                outprf(usrnum);
                                if (other_user->flags & UF_AFK) {
                                    prfmsg(PFWDAFK);
                                    if (current_user->page_forward_mode == 1) {
                                        prfmsg(PFWDAUT);
                                        outprf(usrnum);
                                        rstmbk();
#ifdef GCWINNT
                                        forward_page(scratch_buffer, margv[1] + txtoff);
#else
                                        forward_page(scratch_buffer, margv[1] + len);
#endif
                                        return (1);
                                    }
                                    prfmsg(PFWDASK);
                                    current_user->flags |= UF_PFWASK;
                                } else {
                                    rstmbk();
                                    return (1);
                                }
                            } else {
                                if (!see_invisible) {
                                    prfmsg(PFWDNOL, scratch_buffer);
                                } else {
                                    prfmsg(other_user->flags & UF_AFK ? PFWDAFK : PFWDBSY,
                                           scratch_buffer);
                                }
                                if (current_user->page_forward_mode == 1) {
                                    prfmsg(PFWDAUT);
                                    outprf(usrnum);
                                    rstmbk();
#ifdef GCWINNT
                                    forward_page(scratch_buffer, margv[1] + txtoff);
#else
                                    forward_page(scratch_buffer, margv[1] + len);
#endif
                                    return (1);
#ifndef GCWINNT
                                } else {
                                    prfmsg(PFWDASK);
                                    current_user->flags |= UF_PFWASK;
#endif
                                }
#ifdef GCWINNT
                                prfmsg(PFWDASK);
                                current_user->flags |= UF_PFWASK;
#endif
                            }
#ifdef GCWINNT
                        } else if (othusp->flags & NOINJO || other_user->flags & UF_AFK) {
                            if (other_user->flags & UF_AFK && !(othusp->flags & NOINJO)) {
#else
                        } else if ((othusp->flags & NOINJO) || (other_user->flags & UF_AFK)) {
                            if ((other_user->flags & UF_AFK) && !(othusp->flags & NOINJO)) {
#endif
                                parsin();
                                current_user->flags |= UF_INPAGE;
                                rstmbk();
                                pass_global_input();
                                current_user->flags &= ~UF_INPAGE;
                                setmbk(message_block);
                                rstrin();
                            }
                            prfmsg(othusp->flags & NOINJO ? PFWDBSY : PFWDAFK, scratch_buffer);
                            if (current_user->page_forward_mode == 1) {
                                prfmsg(PFWDAUT);
                                outprf(usrnum);
                                rstmbk();
#ifdef GCWINNT
                                forward_page(scratch_buffer, margv[1] + txtoff);
#else
                                forward_page(scratch_buffer, margv[1] + len);
#endif
                                return (1);
#ifndef GCWINNT
                            } else {
                                prfmsg(PFWDASK);
                                current_user->flags |= UF_PFWASK;
#endif
                            }
#ifdef GCWINNT
                            prfmsg(PFWDASK);
                            current_user->flags |= UF_PFWASK;
#endif
                        }
                    } else {
                        if (current_user->page_forward_mode == 1) {
                            prfmsg(PFWDNOL, scratch_buffer);
                            prfmsg(PFWDAUT);
                            outprf(usrnum);
                            rstmbk();
#ifdef GCWINNT
                            forward_page(scratch_buffer, margv[1] + txtoff);
#else
                            forward_page(scratch_buffer, margv[1] + len);
#endif
                            return (1);
#ifndef GCWINNT
                        } else {
                            prfmsg(PFWDNOL, scratch_buffer);
                            prfmsg(PFWDASK);
                            current_user->flags |= UF_PFWASK;
#endif
                        }
#ifdef GCWINNT
                        prfmsg(PFWDNOL, scratch_buffer);
                        prfmsg(PFWDASK);
                        current_user->flags |= UF_PFWASK;
#endif
                    }
                    rstmbk();
                    if (current_user->flags & UF_PFWASK) {
#ifdef GCWINNT
                        stzcpy(current_user->last_input, margv[1] + txtoff, 256);
#else
                        stzcpy(current_user->last_input, margv[1] + len, 256);
#endif
                        outprf(usrnum);
                        return (-1);
                    }
                }
            }
            parsin();
        }
    }
    if (current_user->saved_state >= 0 && current_user->saved_substate >= 0 &&
        current_user->module_state >= 0 && current_user->module_state != GCOMEDT &&
#ifdef GCWINNT
        current_user->flags & UF_LOADED) {
#else
        (current_user->flags & UF_LOADED)) {
#endif
        if (current_user->module_state == ATYPE || current_user->module_state == BTYPE ||
            current_user->module_state == DODIR || current_user->module_state == RCNTHDR ||
#ifdef GCWINNT
            usrptr->flags & ABOIP && current_user->module_state != FURDBGN &&
                current_user->module_state != FURDMOR && current_user->module_state != FURFBGN &&
                current_user->module_state != FURFMOR) {
#else
            ((usrptr->flags & ABOIP) && current_user->module_state != FURDBGN &&
             current_user->module_state != FURDMOR && current_user->module_state != FURFBGN &&
             current_user->module_state != FURFMOR)) {
#endif
            if (!(usrptr->flags & ABOIP)) {
                btucli(usrnum);
                btuclo(usrnum);
            }
            if (current_user->module_state == ATYPE || current_user->module_state == BTYPE) {
                fclose(current_user->fp);
            }
            if (current_user->flags & UF_BSYFU) {
                usrptr->flags &= ~NOINJO;
                current_user->flags &= ~UF_BSYFU;
            }
            current_user->total = current_user->counter1 = current_user->counter2 =
                current_user->counter3 = 0;
            restore_user_state(current_user, -1);
            return (1);
#ifndef GCWINNT
        } else {
            usrptr->state = module_state;
            usrptr->substt = current_user->module_state;
#endif
        }
#ifdef GCWINNT
        usrptr->state = module_state;
        usrptr->substt = current_user->module_state;
#endif
    }
    if (margc > 0) {
        command_number = find_command(margv[0]);
        if (command_number > -1) {
            setmbk(message_block);
            if (margc == 2 && sameas(margv[1], "?")) {
                show_command_help(command_number);
            } else {
                result = dispatch_global_command(command_number);
            }
#ifdef GCWINNT
            if (result == -10) {
                return (1);
            }
#endif
            if (result != -2) {
                rstmbk();
                if (result) {
                    outprf(usrnum);
                }
                return (result);
#ifndef GCWINNT
            } else {
                return (-1);
#endif
            }
#ifdef GCWINNT
            return (-1);
        }
        if (!(system_flags & FF_GOEXIT)) {
            for (command_number = 0; command_number < 20; command_number++) {
                if (system_config->swm[0].cmd[command_number][0] &&
                    sameas(margv[0], system_config->swm[0].cmd[command_number])) {
                    memset(large_buffer, 0, 8072);
                    if (strstr(system_config->swm[0].ref[command_number], "%s")) {
                        rstrin();
                        sprintf(large_buffer, system_config->swm[0].ref[command_number],
                                margc > 1 ? margv[1] : "");
                    } else {
                        stzcpy(large_buffer, system_config->swm[0].ref[command_number], 256);
                    }
                    stzcpy(input, large_buffer, 256);
                    parsin();
                    if (!sameto("/GO", input)) {
                        system_flags |= FF_GOEXIT;
                    }
                    hdlinp();
                    system_flags &= ~FF_GOEXIT;
                    return (-1);
                }
                if (system_config->swm[1].cmd[command_number][0] &&
                    sameas(margv[0], system_config->swm[1].cmd[command_number])) {
                    memset(large_buffer, 0, 8072);
                    if (strstr(system_config->swm[1].ref[command_number], "%s")) {
                        rstrin();
                        sprintf(large_buffer, system_config->swm[1].ref[command_number],
                                margc > 1 ? margv[1] : "");
                    } else {
                        stzcpy(large_buffer, system_config->swm[1].ref[command_number], 256);
                    }
                    stzcpy(input, large_buffer, 256);
                    parsin();
                    if (!sameto("/GO", input)) {
                        system_flags |= FF_GOEXIT;
                    }
                    hdlinp();
                    system_flags &= ~FF_GOEXIT;
                    return (-1);
                }
            }
        }
        for (command_number = 0; command_number < 24; command_number++) {
            if (current_user->macro_names[command_number][0] &&
                sameas(margv[0], current_user->macro_names[command_number])) {
                if (current_user->flags & UF_INMAC) {
                    setmbk(message_block);
                    prfmsg(NOEXMAC, current_user->macro_names[command_number]);
                    outprf(usrnum);
                    rstmbk();
                    return (1);
                }
                dfaSetBlk(macros_db);
                memset(macro_record, 0, sizeof(struct fu_macro));
                gotmac = dfaAcqEQ(macro_record, usaptr, 0);
                dfaRstBlk();
                if (gotmac) {
                    options = macro_record->def[command_number];
                    while (eol = strchr(options, 126)) {
                        *eol = 0;
                        stzcpy(input, options, 256);
                        parsin();
                        if (sameto("/GO", input)) {
                            /* (sic) The macro bit is cleared in system flags, rather than the user record. */
                            system_flags &= ~FF_INMAC;
#else
        } else {
            if (!(system_flags & FF_GOEXIT)) {
                for (i = 0; i < 20; i++) {
                    if (system_config->swmc[i][0] && sameas(margv[0], system_config->swmc[i])) {
                        setmem(large_buffer, 3072, 0);
                        if (strstr(system_config->swmd[i], "%s") != NULL) {
                            rstrin();
                            sprintf(large_buffer, system_config->swmd[i],
                                    margc > 1 ? margv[1] : "");
#endif
                        } else {
#ifdef GCWINNT
                            current_user->flags |= UF_INMAC;
#else
                            stzcpy(large_buffer, system_config->swmd[i], 256);
                        }
                        stzcpy(input, large_buffer, 256);
                        parsin();
                        if (!sameto("/GO", input)) {
                            system_flags |= FF_GOEXIT;
#endif
                        }
                        hdlinp();
#ifdef GCWINNT
                        eol++;
                        options = eol;
                        current_user = channel_user(usrnum);
#else
                        system_flags &= ~FF_GOEXIT;
                        return (-1);
#endif
                    }
#ifdef GCWINNT
                    if (*options) {
                        stzcpy(input, options, 256);
                        parsin();
                        if (sameto("/GO", input)) {
                            /* (sic) The macro bit is cleared in system flags, rather than the user record. */
                            system_flags &= ~FF_INMAC;
#else
                    if (system_config->swmc21[i][0] && sameas(margv[0], system_config->swmc21[i])) {
                        setmem(large_buffer, 3072, 0);
                        if (strstr(system_config->swmd21[i], "%s") != NULL) {
                            rstrin();
                            sprintf(large_buffer, system_config->swmd21[i],
                                    margc > 1 ? margv[1] : "");
#endif
                        } else {
#ifdef GCWINNT
                            current_user->flags |= UF_INMAC;
#else
                            stzcpy(large_buffer, system_config->swmd21[i], 256);
                        }
                        stzcpy(input, large_buffer, 256);
                        parsin();
                        if (!sameto("/GO", input)) {
                            system_flags |= FF_GOEXIT;
#endif
                        }
                        hdlinp();
#ifdef GCWINNT
                        current_user = channel_user(usrnum);
#else
                        system_flags &= ~FF_GOEXIT;
                        return (-1);
#endif
                    }
#ifdef GCWINNT
                    current_user->flags &= ~UF_INMAC;
#endif
                }
#ifdef GCWINNT
                return (-1);
#else
            }
            for (i = 0; i < 24; i++) {
                if (current_user->macro_names[i][0] &&
                    sameas(margv[0], current_user->macro_names[i])) {
                    if (current_user->flags & UF_INMAC) {
                        setmbk(message_block);
                        prfmsg(NOEXMAC, current_user->macro_names[i]);
                        outprf(usrnum);
                        rstmbk();
                        return (1);
                    }
                    setbtv(macros_db);
                    setmem(macro_record, sizeof(struct fu_macro), 0);
                    gotmac = acqbtv(macro_record, usaptr->userid, 0);
                    rstbtv();
                    if (gotmac) {
                        ptr = macro_record->text[i];
                        while ((sep = strchr(ptr, '~')) != NULL) {
                            *sep = '\0';
                            stzcpy(input, ptr, 256);
                            parsin();
                            if (sameto("/GO", input)) {
                                /* (sic) The macro bit is cleared in system flags, rather than the user record. */
                                system_flags &= ~UF_INMAC;
                            } else {
                                current_user->flags |= UF_INMAC;
                            }
                            hdlinp();
                            sep++;
                            ptr = sep;
                            current_user = channel_user(usrnum);
                        }
                        if (*ptr) {
                            stzcpy(input, ptr, 256);
                            parsin();
                            if (sameto("/GO", input)) {
                                /* (sic) The macro bit is cleared in system flags, rather than the user record. */
                                system_flags &= ~UF_INMAC;
                            } else {
                                current_user->flags |= UF_INMAC;
                            }
                            hdlinp();
                            current_user = channel_user(usrnum);
                        }
                        current_user->flags &= ~UF_INMAC;
                        return (-1);
                    }
                    return (-1);
                }
#endif
            }
        }
    }
    return (0);
}

#ifdef GCWINNT
/*
 * Logoff supplement handler.
 * No arguments; uses the host module/channel context.
 */
short handle_logoff(void)
#else
/*
 * Logoff supplement handler.
 * No arguments; uses the host module/channel context.
 */
int handle_logoff(void)
#endif
{
#ifdef GCWINNT

#endif
    current_user = channel_user(usrnum);
    if (current_user->module_state != -1) {
        return (handle_input());
    }
    return (0);
}

#ifdef GCWINNT
/*
 * Hang-up handler.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Hang-up handler.
 * No arguments; uses the host module/channel context.
 */
#endif
void handle_hangup(void)
{
    int   i;
#ifdef GCWINNT
    char *block;
#else
    char *blk;
#endif

    current_user = channel_user(usrnum);
    clear_user_activity(current_user);
    stzcpy(current_user->work, usaptr->curcls, 16);
    stzcpy(current_user->sender_id, tvar_fuu_keycolor(), 14);
#ifdef GCWINNT
    if (sameas(file_editor_buffer, usaptr->userid)) {
        memset(file_editor_buffer, 0, max_file_edit_size + 31);
#else
    if (sameas(file_editor_buffer->userid, usaptr->userid)) {
        setmem(file_editor_buffer, max_file_edit_size + 31, 0);
#endif
    }
#ifdef GCWINNT
    for (i = 0; i < editor_count; i++) {
        block = ptrblok(editor_blocks, i);
        if (sameas(block, usaptr->userid)) {
            memset(block, 0, editor_size + 31);
        }
#else
    i = 0;
    if (i < editor_count) {
        do {
            blk = ptrblok(editor_blocks, i);
            if (sameas(blk, usaptr->userid)) {
                setmem(blk, editor_size + 31, 0);
            }
            i++;
        } while (i < editor_count);
#endif
    }
    if (usrptr->flags & INVISB) {
        current_user->flags |= UF_WASINV;
    } else {
        current_user->flags &= ~UF_WASINV;
    }
    if (usrptr->flags & MASTER) {
        current_user->flags |= UF_MASTER;
    } else {
        current_user->flags &= ~UF_MASTER;
    }
}

#ifdef GCWINNT
/*
 * Midnight cleanup handler.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * Midnight cleanup handler.
 * No arguments; uses the host module/channel context.
 */
#endif
void handle_midnight(void)
{
#ifdef GCWINNT
    int  num;
    int  rctnum;
    int  expdays;
    int  daycnt;
    char userid[32];  /* Account identifier */
    int  frmday;
#else
    int  expday;
    long num;
    long rctnum;
    int  tocofd;
    int  fucofd;
    char userid[30];  /* Account identifier */
#endif

#ifdef GCWINNT
    num = 0;
    rctnum = 0;
    if (regmode < 3) {
        memset(system_config, 0, sizeof(struct fu_config));
#else
    num = 0L;
    rctnum = 0L;
    if (regstt < 3) {
        setmem(system_config, sizeof(struct fu_config), 0);
#endif
        sprintf(system_config->userid, module_label);
        strcpy(system_config->module_name, "Main Executive");
#ifdef GCWINNT
        dfaSetBlk(genbb);
        if (!dfaAcqEQ(system_config, system_config, 0)) {
#else
        setbtv(genbb);
        if (!acqbtv(system_config, system_config, 0)) {
#endif
            system_config->demodays = 5;
            stzcpy(system_config->version, version_text, 10);
#ifdef GCWINNT
            dfaInsertV(system_config, sizeof(struct fu_config));
        } else if (system_config->disflag != '{' && system_config->demodays) {
            system_config->demodays += 255;
            dfaUpdateV(system_config, sizeof(struct fu_config));
#else
            invbtv(system_config, sizeof(struct fu_config));
        } else if (system_config->disflag != DISABLED && system_config->demodays) {
            system_config->demodays = system_config->demodays + 255;
            upvbtv(system_config, sizeof(struct fu_config));
#endif
        }
#ifdef GCWINNT
        dfaRstBlk();
#else
        rstbtv();
#endif
    }
    setmbk(message_block);
#ifdef GCWINNT
    expdays = numopt(FUGEXP, 0, 365);
#else
    expday = numopt(FUGEXP, 0, 365);
#endif
    rstmbk();
#ifdef GCWINNT
    if (expdays) {
        daycnt = cofdat(today());
        dfaSetBlk(fugrams_db);
        while (num >= 0 && dfaAcqGE(NULL, &num, 0)) {
            if (frmrec->num < 2147483647) {
                num = frmrec->num + 1;
#else
    if (expday != 0) {
        tocofd = cofdat(today());
        setbtv(fugrams_db);
        while (num >= 0L && agebtv(NULL, &num, 0)) {
            if (FUGREC->num < MAXFNO) {
                num = FUGREC->num + 1L;
#endif
            } else {
#ifdef GCWINNT
                num = -1;
#else
                num = -1L;
#endif
            }
#ifdef GCWINNT
            if (frmrec->status != 'P') {
                frmday = cofdat((frmrec->date.da_year << 9) + (frmrec->date.da_mon << 5) +
                                frmrec->date.da_day - (1980 << 9));
                if (daycnt - frmday >= expdays) {
                    stzcpy(userid, frmrec->to, 30);
                    dfaDelete();
                    dfaRstBlk();
                    dfaSetBlk(settings_db);
                    memset(settings_record, 0, sizeof(struct fu_settings));
                    if (dfaAcqEQ(settings_record, userid, 0)) {
#else
            if (FUGREC->status != 'P') {
                fucofd = cofdat((FUGREC->date.da_year - 1980 << 9) + (FUGREC->date.da_mon << 5) +
                                FUGREC->date.da_day);
                if (tocofd - fucofd >= expday) {
                    stzcpy(userid, FUGREC->to, 30);
                    delbtv();
                    rstbtv();
                    setbtv(settings_db);
                    setmem(settings_record, sizeof(struct fu_settings), 0);
                    if (acqbtv(settings_record, userid, 0)) {
#endif
                        if (settings_record->waiting_fugrams > 0) {
                            settings_record->waiting_fugrams--;
#ifdef GCWINNT
                            dfaUpdate(settings_record);
#else
                            updbtv(settings_record);
#endif
                        } else if (settings_record->waiting_fugrams < 0) {
                            settings_record->waiting_fugrams = 0;
#ifdef GCWINNT
                            dfaUpdate(settings_record);
#else
                            updbtv(settings_record);
#endif
                        }
                    }
#ifdef GCWINNT
                    dfaRstBlk();
                    dfaSetBlk(fugrams_db);
#else
                    rstbtv();
                    setbtv(fugrams_db);
#endif
                }
            }
        }
#ifdef GCWINNT
        dfaRstBlk();
#else
        rstbtv();
#endif
    }
#ifdef GCWINNT
    dfaSetBlk(recent_callers_db);
    if (dfaAcqLO(NULL, 0)) {
        first_recent_number = rctrec->num;
#else
    setbtv(recent_callers_db);
    if (alobtv(NULL, 0)) {
        first_recent_number = RCTREC->num;
#endif
    } else {
#ifdef GCWINNT
        first_recent_number = 0;
#else
        first_recent_number = 0L;
#endif
    }
#ifdef GCWINNT
    if (dfaAcqHI(NULL, 0)) {
        last_recent_number = rctrec->num;
#else
    if (ahibtv(NULL, 0)) {
        last_recent_number = RCTREC->num;
#endif
    } else {
        last_recent_number = first_recent_number;
    }
#ifdef GCWINNT
    for (num = 0, rctnum = last_recent_number;
         system_config->max_recent_callers > num && rctnum >= 0; rctnum--) {
        if (dfaQueryEQ(&rctnum, 0)) {
#else
    num = 0L;
    for (rctnum = last_recent_number; (long)system_config->max_recent_callers > num && rctnum >= 0L;
         rctnum--) {
        if (qeqbtv(&rctnum, 0)) {
#endif
            num++;
        }
    }
#ifdef GCWINNT
    for (; rctnum > 0; rctnum--) {
        if (dfaAcqEQ(NULL, &rctnum, 0)) {
            dfaDelete();
#else
    while (rctnum > 0L) {
        if (acqbtv(NULL, &rctnum, 0)) {
            delbtv();
#endif
        }
#ifndef GCWINNT
        rctnum--;
#endif
    }
#ifdef GCWINNT
    if (dfaAcqLO(NULL, 0)) {
        first_recent_number = rctrec->num;
#else
    if (alobtv(NULL, 0)) {
        first_recent_number = RCTREC->num;
#endif
    } else {
#ifdef GCWINNT
        first_recent_number = 0;
#else
        first_recent_number = 0L;
#endif
    }
#ifdef GCWINNT
    if (first_recent_number > 0) {
        num = 0;
#else
    if (first_recent_number > 0L) {
        num = 0L;
#endif
        rctnum = first_recent_number;
#ifdef GCWINNT
        while (dfaQueryGE(&rctnum, 0)) {
            if (dfaAcqGE(NULL, &rctnum, 0)) {
                rctnum = rctrec->num + 1;
                rctrec->num = num;
#else
        while (qgebtv(&rctnum, 0)) {
            if (agebtv(NULL, &rctnum, 0)) {
                rctnum = RCTREC->num + 1L;
                RCTREC->num = num;
#endif
                num++;
#ifdef GCWINNT
                dfaUpdate(rctrec);
#else
                updbtv(recent_callers_db->data);
#endif
            } else {
                rctnum++;
            }
        }
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * Delete-account handler.
 * Uid identifies the user.
 */
void handle_delete_account(char *uid)
#else
/*
 * Delete-account handler.
 * Userid identifies the user.
 */
void handle_delete_account(char *userid)
#endif
{
#ifdef GCWINNT
    char userid[32];  /* Account identifier */
#else
    char uid2[30];
#endif

#ifdef GCWINNT
    dfaSetBlk(settings_db);
    if (dfaAcqEQ(NULL, uid, 0)) {
        dfaDelete();
#else
    setbtv(settings_db);
    if (acqbtv(NULL, userid, 0)) {
        delbtv();
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
    dfaSetBlk(macros_db);
    if (dfaAcqEQ(macro_record, usaptr, 0)) {
        dfaDelete();
#else
    rstbtv();
    setbtv(macros_db);
    if (acqbtv(macro_record, userid, 0)) {
        delbtv();
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
    dfaSetBlk(fugrams_db);
    while (dfaAcqEQ(NULL, uid, 2)) {
        dfaDelete();
#else
    rstbtv();
    setbtv(fugrams_db);
    while (acqbtv(NULL, userid, 2)) {
        delbtv();
#endif
    }
#ifdef GCWINNT
    while (dfaAcqEQ(NULL, uid, 1)) {
        stzcpy(userid, frmrec->to, 30);
        dfaDelete();
        dfaRstBlk();
        dfaSetBlk(settings_db);
        memset(settings_record, 0, sizeof(struct fu_settings));
        if (dfaAcqEQ(settings_record, userid, 0)) {
#else
    while (acqbtv(NULL, userid, 1)) {
        stzcpy(uid2, FUGREC->to, 30);
        delbtv();
        rstbtv();
        setbtv(settings_db);
        setmem(settings_record, sizeof(struct fu_settings), 0);
        if (acqbtv(settings_record, uid2, 0)) {
#endif
            if (settings_record->waiting_fugrams > 0) {
                settings_record->waiting_fugrams--;
#ifdef GCWINNT
                dfaUpdate(settings_record);
#else
                updbtv(settings_record);
#endif
            } else if (settings_record->waiting_fugrams < 0) {
                settings_record->waiting_fugrams = 0;
#ifdef GCWINNT
                dfaUpdate(settings_record);
#else
                updbtv(settings_record);
#endif
            }
        }
#ifdef GCWINNT
        dfaRstBlk();
        dfaSetBlk(fugrams_db);
#else
        rstbtv();
        setbtv(fugrams_db);
#endif
    }
#ifdef GCWINNT
    dfaRstBlk();
#else
    rstbtv();
#endif
}

#ifdef GCWINNT
/*
 * System shutdown handler.
 * No arguments; uses the host module/channel context.
 */
#else
/*
 * System shutdown handler.
 * No arguments; uses the host module/channel context.
 */
#endif
void handle_shutdown(void)
{
#ifdef GCWINNT
    int user_number;  /* Host channel for the selected user */
#else
    int i;
#endif

    system_flags |= FF_SHUTDN;
#ifdef GCWINNT
    for (user_number = 0; user_number < nterms; user_number++) {
        other_user = channel_user(user_number);
        if (usroff(user_number)->usrcls < SUPIPG && other_user->flags & UF_LOADED) {
#else
    for (i = 0; i < nterms; i++) {
        other_user = channel_user(i);
        if (user[i].class < SUPIPG && other_user->flags & UF_LOADED) {
#endif
            save_user_settings(other_user, NULL, NULL, NULL, 1);
        }
    }
#ifdef GCWINNT
    if (listing_file) {
#else
    if (listing_file != NULL) {
#endif
        fclose(listing_file);
    }
    clsmsg(message_block);
#ifdef GCWINNT
    dfaClose(master_commands_db);
    dfaClose(commands_db);
    dfaClose(fugrams_db);
    dfaClose(macros_db);
    dfaClose(pictures_db);
    dfaClose(settings_db);
#else
    clsbtv(master_commands_db);
    clsbtv(commands_db);
    clsbtv(fugrams_db);
    clsbtv(macros_db);
    clsbtv(pictures_db);
    clsbtv(settings_db);
#endif
}
