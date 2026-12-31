#ifdef GCWINNT
/***************************************************************************
 * FU Globals | v0.99a NT | fuglob.h
 * Shared records, flags and interfaces; offsets follow the original compiler ABI.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/

#define CF_MKEYINV 0x1        /* MKEYINV: master-key users log on invisible */
#define CF_AUDON   0x2        /* AUDMODE: channel audit on */
#define CF_LULON   0x4        /* LULMODE: logon user list on by default */
#define CF_LULDIS  0x8        /* LULMODE: logon user list disabled */
#define CF_LONON   0x10       /* LONMODE: logon messages on by default */
#define CF_LONDIS  0x20       /* LONMODE: logon messages disabled */
#define CF_LOFON   0x40       /* LOFMODE: logoff messages on by default */
#define CF_LOFDIS  0x80       /* LOFMODE: logoff messages disabled */
#define CF_NOCSLL  0x100      /* NOCSLL option */
#define CF_MHSMAIL 0x200      /* MHSMAIL: E-mail may go to an Internet address */
#define CF_BSYON   0x400      /* BSYMODE: auto-busy on by default */
#define CF_BSYDIS  0x800      /* BSYMODE: auto-busy disabled */
#define CF_INVON   0x1000     /* INVMODE: auto-invisible on by default */
#define CF_INVDIS  0x2000     /* INVMODE: auto-invisible disabled */
#define CF_ISIDPAG 0x4000     /* ISIDPAG: no FU-Gram offer when paging yourself */
#define CF_RCTMAST 0x8000     /* RCTMAST: list master-key users in recent callers */
#define CF_HIDEPSW 0x10000    /* PWDONLN: do not show passwords */
#define CF_EXTFUNP 0x20000    /* EXTFUNP option */
#define CF_EXTFUNS 0x40000    /* EXTFUNS option */
#define CF_CTPAID  0x80000    /* CTXFRTY: credit transfers move paid credits */
#define CF_CTCRD   0x100000   /* CTSCHTY: credit-transfer surcharge is in credits */
#define CF_DTDAYS  0x200000   /* DTSCHTY: day-transfer surcharge is in days */
#define CF_AFKLONG 0x400000   /* AFKDSCM: long AFK description (CSCHGTY shares the bit) */
#define CF_AFKLIM  0x800000   /* AFKTYPM: limit input while AFK */
#define CF_AFKUNDO 0x1000000  /* AFKTYPM: input ends AFK */
#define CF_CTSAMEC 0x2000000  /* CTSAMEC: credit transfers within a class only */
#define CF_DTSAMEC 0x4000000  /* DTSAMEC: day transfers within a class only */
#define CF_LOADED  0x80000000 /* first group of options has been read */

/* fucfg.flags2 */
#define CF2_FUATREC 0x1        /* FUATREC: keep the audit text file */
#define CF2_INVPRV  0x2        /* private-class channels are made invisible */
#define CF2_LOADED  0x80000000 /* second group of options has been read */

/* fuuser.flags */
#define UF_LOADED 0x1        /* user record is loaded */
#define UF_LONON  0x2        /* logon message on */
#define UF_LOFON  0x4        /* logoff message on */
#define UF_LONPRV 0x8        /* logon message is private */
#define UF_LOFPRV 0x10       /* logoff message is private */
#define UF_LUL    0x20       /* list users at logon */
#define UF_SPARE  0x40       /* kept in the user record, not used */
#define UF_AUTBSY 0x80       /* auto-busy on */
#define UF_BSYSET 0x100      /* auto-busy has made this user busy */
#define UF_ALTGO  0x200      /* alternate /GO on */
#define UF_NOAUD  0x400      /* channel audit off */
#define UF_NOFUGS 0x800      /* does not take FU-Grams */
#define UF_PFWASK 0x1000     /* waiting for a page-forward answer */
#define UF_PERKEY 0x2000     /* show the personal keyring */
#define UF_CLSKEY 0x4000     /* show the class keyring */
#define UF_NOPICS 0x8000     /* does not take pictures */
#define UF_XLTTXV 0x10000    /* translate text variables in the file shown */
#define UF_BSYFU  0x20000    /* made busy by a FU Globals screen */
#define UF_DIRWID 0x40000    /* wide directory list */
#define UF_LULDUN 0x80000    /* logon user list is done */
#define UF_REINP  0x100000   /* input was passed to the globals */
#define UF_FUGWAI 0x200000   /* a FU-Gram came in while busy */
#define UF_AUTINV 0x400000   /* auto-invisible on */
#define UF_INVSET 0x800000   /* auto-invisible has hidden this user */
#define UF_CMDLST 0x1000000  /* command list in progress */
#define UF_WASINV 0x2000000  /* was invisible */
#define UF_MASTER 0x4000000  /* has the master key */
#define UF_INPLCK 0x8000000  /* input is locked by the Sysop */
#define UF_INMAC  0x10000000 /* a macro is running */
#define UF_AFK    0x20000000 /* away from keyboard */
#define UF_INPAGE 0x40000000 /* page is being passed on */
#define UF_PAUSED 0x80000000 /* output paused by a text variable */

/* fuuser.flags2 */
#define UF2_ACTIVE 0x1 /* used a global since the last AFK check */
#define UF2_HANGUP 0x2 /* disconnect is pending */
#define UF2_KBLOCK 0x4 /* keyboard is locked */
#define UF2_PRUNE  0x8 /* account delete has been offered */

/* furec.flags */
#define UR_LONON  0x1    /* logon message on */
#define UR_LOFON  0x2    /* logoff message on */
#define UR_LONPRV 0x4    /* logon message is private */
#define UR_LOFPRV 0x8    /* logoff message is private */
#define UR_LUL    0x10   /* list users at logon */
#define UR_SPARE  0x20   /* kept as UF_SPARE */
#define UR_AUTBSY 0x40   /* auto-busy on */
#define UR_ALTGO  0x80   /* alternate /GO on */
#define UR_NOAUD  0x100  /* channel audit off */
#define UR_NOFUGS 0x200  /* does not take FU-Grams */
#define UR_PERKEY 0x800  /* show the personal keyring */
#define UR_CLSKEY 0x1000 /* show the class keyring */
#define UR_NOPICS 0x2000 /* does not take pictures */
#define UR_AUTINV 0x4000 /* auto-invisible on */

/* fuflags */
#define FF_SHUTDN 0x1        /* system is shutting down */
#define FF_INITED 0x4        /* first logon has set up the hooks */
#define FF_HMRUN  0x10       /* heartbeat monitor is running */
#define FF_HMSTOP 0x20       /* heartbeat monitor is to stop */
#define FF_GOEXIT 0x40       /* /GO is leaving the user's module */
#define FF_QUIET  0x80       /* credit or class change is being made here */
#define FF_INMAC  0x10000000 /* (sic) cleared where UF_INMAC was meant */

/* message flags (sndfug(), sndeml(), edtfug(), edteml()) */
#define PG_SEEINV 0x1  /* sender may see invisible users */
#define PG_SNDINV 0x2  /* sender is invisible */
#define PG_EDITED 0x4  /* came from the full-screen editor */
#define PG_REPLY  0x8  /* return to the reader when sent */
#define PG_NFUB   0x10 /* sender has NFUBKEY */

/* fucmd.flags and cmdent.disabled */
#define CM_DISABL 0x2  /* command is disabled */
#define CM_MENU1  0x10 /* shown on menu 1 */
#define CM_MENU2  0x20 /* shown on menu 2 */

struct fu_config {
    char userid[30];                      /* +0x00 */
    char module_name[25];                 /* +0x1E */
    char actcode[25];                     /* +0x37 */
    char demodays;                        /* +0x50 */
    char disflag;                         /* +0x51 */
    char disdate[7];                      /* +0x52 */
    char version[10];                     /* +0x59 */
    char master_key[16];                  /* +0x63 */
    char logon_invisible_key[16];         /* +0x73 */
    char see_invisible_key[16];           /* +0x83 */
    char audit_key[16];                   /* +0x93 */
    char adult_age_key[16];               /* +0xA3 */
    char minor_age_key[16];               /* +0xB3 */
    char postal_code_key[16];             /* +0xC3 */
    char sysop_flag_key[16];              /* +0xD3 */
    char go_ask_key[16];                  /* +0xE3 */
    char logon_user_list_key[16];         /* +0xF3 */
    char sysop_info_key[16];              /* +0x103 */
    char staff_info_key[16];              /* +0x113 */
    char page_override_key[16];           /* +0x123 */
    char force_message_key[16];           /* +0x133 */
    char toggle_globals_key[16];          /* +0x143 */
    char private_logon_key[16];           /* +0x153 */
    char private_logoff_key[16];          /* +0x163 */
    char no_broadcast_key[16];            /* +0x173 */
    char no_suspension_key[16];           /* +0x183 */
    char no_input_lock_key[16];           /* +0x193 */
    char copy_password_key[16];           /* +0x1A3 */
    char credit_surcharge_exempt_key[16]; /* +0x1B3 */
    char day_surcharge_exempt_key[16];    /* +0x1C3 */
    char afk_limit_exempt_key[16];        /* +0x1D3 */
    char spare1[416];                     /* +0x1E3 */
    char no_pull_modules[20][25];         /* +0x383 */
    char auto_busy_modules[20][25];       /* +0x577 */
    char auto_invisible_modules[20][25];  /* +0x76B */
    char no_go_modules[20][25];           /* +0x95F */
    char default_logon_message[75];       /* +0xB53 */
    char default_logoff_message[75];      /* +0xB9E */
    int  adult_age;                       /* +0xBEC */
    char refused_adult_class[9];          /* +0xBF0 */
    char refused_minor_class[9];          /* +0xBF9 */
    int  heartbeat_seconds;               /* +0xC04 */
    long flags;                           /* +0xC08 */
    char max_waiting_fugrams;             /* +0xC0C */
    int  fugram_expiry_days;              /* +0xC10 */
    int  max_recent_callers;              /* +0xC14 */
    int  max_file_edit_size;              /* +0xC18 */
    int  shared_editor_count;             /* +0xC1C */
    int  shared_editor_size;              /* +0xC20 */
    char registry_description[25];        /* +0xC24 */
    char email_subject[51];               /* +0xC3D */
    long min_credit_transfer;             /* +0xC70 */
    long credit_surcharge;                /* +0xC74 */
    long min_day_transfer;                /* +0xC78 */
    long day_surcharge;                   /* +0xC7C */
    char pause_seconds;                   /* +0xC80 */
    long flags2;                          /* +0xC84 */
    char spare2[16];                      /* +0xC88 */
    char master_male_foreground[8];       /* +0xC98 */
    char master_male_background[8];       /* +0xCA0 */
    char master_female_foreground[8];     /* +0xCA8 */
    char master_female_background[8];     /* +0xCB0 */
    char key_names[5][16];                /* +0xCB8 */
    char key_male_foreground[5][8];       /* +0xD08 */
    char key_male_background[5][8];       /* +0xD30 */
    char key_female_foreground[5][8];     /* +0xD58 */
    char key_female_background[5][8];     /* +0xD80 */
    char default_male_foreground[8];      /* +0xDA8 */
    char default_male_background[8];      /* +0xDB0 */
    char default_female_foreground[8];    /* +0xDB8 */
    char default_female_background[8];    /* +0xDC0 */
    struct {
        char cmd[20][10];            /* +0x00 */
        char ref[20][20];            /* +0xC8 */
    } swm[2];                        /* +0xDC8 */
    char long_away_description[25];  /* +0x1278 */
    char short_away_description[16]; /* +0x1291 */
    int  afk_minutes;                /* +0x12A4 */
    char spare3[3448];               /* +0x12A8 */
};
struct fu_user {
    char          userid[30];         /* +0x00 */
    int           last_used;          /* +0x20 */
    char          nickname[50];       /* +0x24 */
    char          tagline[50];        /* +0x56 */
    long          flags;              /* +0x88 */
    long          flags2;             /* +0x8C */
    char          audit_style;        /* +0x90 */
    char          sender_id[30];      /* +0x91 */
    char          last_page_user[30]; /* +0xAF */
    int           waiting_fugrams;    /* +0xD0 */
    char          page_forward_mode;  /* +0xD4 */
    int           suspension_date;    /* +0xD8 */
    int           suspension_time;    /* +0xDC */
    int           afk_minutes;        /* +0xE0 */
    int           logon_time;         /* +0xE4 */
    int           logon_date;         /* +0xE8 */
    char          last_input[256];    /* +0xEC */
    char          work[56];           /* +0x1EC */
    char          newpsw[12];         /* +0x224 */
    FILE         *fp;                 /* +0x230 */
    struct ffblk *fb;                 /* +0x234 */
    int           saved_state;        /* +0x238 */
    int           saved_substate;     /* +0x23C */
    int           module_state;       /* +0x240 */
    int           saved_message;      /* +0x244 */
    int           counter1;           /* +0x248 */
    int           counter2;           /* +0x24C */
    int           counter3;           /* +0x250 */
    int           total;              /* +0x254 */
    int           current_fugram;     /* +0x258 */
    int           ignore[16];         /* +0x25C */
    char          macro_names[24][5]; /* +0x29C */
    int           idle;               /* +0x314 */
};
struct fu_settings {
    char userid[30];            /* +0x00 */
    int  last_used;             /* +0x20 */
    char nickname[50];          /* +0x24 */
    char tagline[50];           /* +0x56 */
    char audit_style;           /* +0x88 */
    long flags;                 /* +0x8C */
    char last_page_user[30];    /* +0x90 */
    int  waiting_fugrams;       /* +0xB0 */
    char logon_message[75];     /* +0xB4 */
    char logoff_message[75];    /* +0xFF */
    char page_forward_mode;     /* +0x14A */
    int  suspension_date;       /* +0x14C */
    int  suspension_time;       /* +0x150 */
    char suspension_reason[50]; /* +0x154 */
    int  afk_minutes;           /* +0x188 */
    char spare[304];            /* +0x18C */
};
struct fu_macro {
    char userid[30];  /* +0x00 */
    char name[24][5]; /* +0x1E */
    char def[25][66]; /* +0x96 */
};
struct fu_gram_key {
    char userid[30]; /* +0x00 */
    long num;        /* +0x20 */
};
struct fu_gram {
    int         num;        /* +0x00 */
    char        from[30];   /* +0x04 */
    char        to[30];     /* +0x22 */
    char        status;     /* +0x40 */
    struct date date;       /* +0x41 */
    struct time time;       /* +0x47 */
    char        topic[71];  /* +0x4B */
    char        attach[71]; /* +0x92 */
    char        text[1027]; /* +0xD9 */
};
struct fu_command {
    short flags;                     /* +0x00 */
    char  num[5];                    /* +0x02 */
    char  permanent_description[30]; /* +0x07 */
    char  name1[9];                  /* +0x25 */
    char  name2[9];                  /* +0x2E */
    char  key[16];                   /* +0x37 */
    char  desc[30];                  /* +0x47 */
    char  syntax[75];                /* +0x65 */
    char  help[5][75];               /* +0xB0 */
    char  spare[95];                 /* +0x227 */
};
struct fu_picture {
    char prefix[3];       /* +0x00 */
    char name[9];         /* +0x03 */
    char desc[30];        /* +0x0C */
    char send_key[16];    /* +0x2A */
    char receive_key[16]; /* +0x3A */
    char path[61];        /* +0x4A */
    char spare[90];       /* +0x87 */
};
struct fu_recent_caller {
    int  num;        /* +0x00 */
    char userid[30]; /* +0x04 */
    char cls[16];    /* +0x22 */
    int  logon_time; /* +0x34 */
    int  logon_date; /* +0x38 */
    int  loftim;     /* +0x3C */
    int  lofdat;     /* +0x40 */
    char color[14];  /* +0x44 */
    char spare[46];  /* +0x52 */
};
struct fu_statistics {
    long calls[8];       /* +0x00 */
    long dwnlds;         /* +0x20 */
    long uplds;          /* +0x24 */
    long numact;         /* +0x28 */
    long totcalls;       /* +0x2C */
    long paidpst;        /* +0x30 */
    long freepst;        /* +0x34 */
    long secghr[16][24]; /* +0x38 */
    long crdghr[16][24]; /* +0x638 */
};
struct fu_command_entry {
    int  flags;    /* +0x00 */
    char name1[9]; /* +0x04 */
    char name2[9]; /* +0x0D */
    char key[16];  /* +0x16 */
    char desc[30]; /* +0x26 */
};
struct fu_file_copy {
    char  userid[30]; /* +0x00 */
    char  src[61];    /* +0x1E */
    char  dst[61];    /* +0x5B */
    FILE *in;         /* +0x98 */
    FILE *out;        /* +0x9C */
    long  done;       /* +0xA0 */
};
struct fu_email_edit {
    char owner[30];  /* +0x00 */
    char from[30];   /* +0x1E */
    char to[256];    /* +0x3C */
    char flags;      /* +0x13C */
    char topic[500]; /* +0x13D */
    char text[1];    /* +0x331 */
};
struct fu_gram_edit {
    char owner[30]; /* +0x00 */
    char from[30];  /* +0x1E */
    char to[30];    /* +0x3C */
    char topic[71]; /* +0x5A */
    char flags;     /* +0xA1 */
    char text[1];   /* +0xA2 */
};
struct fu_repeat_edit {
    char owner[30]; /* +0x00 */
    char text[1];   /* +0x1E */
};
struct fu_announcement_edit {
    char owner[30]; /* +0x00 */
    char to[30];    /* +0x1E */
    char text[1];   /* +0x3C */
};
struct fu_menu_option {
    short option_number; /* +0x00 */
    char  text[124];     /* +0x02 */
};
struct fu_menu_page {
    char                  spare[264];   /* +0x00 */
    int                   option_count; /* +0x108 */
    char                  spare2[74];   /* +0x10C */
    struct fu_menu_option options[25];  /* +0x156 */
};
#define rctrec ((struct fu_recent_caller *)recent_callers_db->data)
#define frmrec ((struct fu_gram *)fugrams_db->data)
/* ---- globals ---- */
extern struct module            module_descriptor;
extern char                    *module_label;  /* Display name for FU Globals */
extern char                    *text_on;  /* Shared option label for on */
extern char                    *text_off;  /* Shared option label for off */
extern char                    *text_ok;  /* Shared option label for ok */
extern char                    *text_disabled;  /* Shared option label for disabled */
extern char                    *text_list;  /* Shared option label for list */
extern char                    *text_public;  /* Shared option label for public */
extern char                    *text_private;  /* Shared option label for private */
extern char                    *text_view;  /* Shared option label for view */
extern char                    *text_ask;  /* Shared option label for ask */
extern char                    *text_always;  /* Shared option label for always */
extern char                    *text_free;  /* Shared option label for free */
extern char                    *text_paid;  /* Shared option label for paid */
extern char                    *text_days;  /* Shared option label for days */
extern char                    *text_credits;  /* Shared option label for credits */
extern char                    *text_creds;  /* Shared option label for creds */
extern char                    *text_long;  /* Shared option label for long */
extern char                    *text_short;  /* Shared option label for short */
extern char                    *text_unlimited;  /* Shared option label for unlimited */
extern char                    *text_no;  /* Shared option label for no */
extern char                    *text_yes;  /* Shared option label for yes */
extern char                    *text_credit_units;  /* Shared option label for credit units */
extern char                    *text_day_units;  /* Shared option label for day units */
extern char                    *text_exempt;  /* Shared option label for exempt */
extern char                    *message_filename;  /* Name of the compiled message catalog */
extern char                    *message_temp_filename;  /* Temporary catalog used during updates */
extern char                     version_text[36];  /* Printable module version */
extern char                     short_version[7];  /* Abbreviated version for display */
extern char                    *color_names[16];
extern char                    *binary_extensions[13];
extern char                    *file_attributes[8];  /* Attribute switches accepted by the file editor */
extern unsigned long            system_flags;  /* Host option bits */
extern long                     last_fugram_number;  /* Upper bound on FU-Gram record numbers */
extern long                     first_recent_number;  /* First retained recent caller */
extern long                     last_recent_number;  /* Last retained recent caller */
extern long                     highest_command;  /* Upper bound for command numbers */
extern char                     regstat;  /* Module registration status */
extern char                    *audit_file;  /* Destination for audit entries */
extern char                     command_template[240];  /* Field definitions for the command editor */
extern char                     command_answer_format[155];  /* Initial values for the command editor */
extern char                     color_template[4224];  /* Field definitions for the color editor */
extern char                     color_answer_format[519];  /* Initial values for the color editor */
extern char                     picture_template[97];  /* Field definitions for the picture editor */
extern char                     picture_answer_format[55];  /* Initial values for the picture editor */
extern char                     modules_template[156];  /* Field definitions for the modules editor */
extern char                     modules_answer_format[201];  /* Initial values for the modules editor */
extern char                     switches_template[482];  /* Field definitions for the switches editor */
extern char                     switches_answer_format[411];  /* Initial values for the switches editor */
extern char                     comment_template[48];  /* Field definitions for the comment editor */
extern char                     preferences_template[365];  /* Field definitions for the preferences editor */
extern char                     preferences_answer_format[156];  /* Initial values for the preferences editor */
extern char                     macros_template[319];  /* Field definitions for the macros editor */
extern char                     macros_answer_format[272];  /* Initial values for the macros editor */
extern char                     config_1_template[192];  /* Field definitions for the config 1 editor */
extern char                     config_1_answer_format[121];  /* Initial values for the config 1 editor */
extern char                     config_2_template[148];  /* Field definitions for the config 2 editor */
extern char                     config_2_answer_format[121];  /* Initial values for the config 2 editor */
extern char                     config_3_template[182];  /* Field definitions for the config 3 editor */
extern char                     config_3_answer_format[111];  /* Initial values for the config 3 editor */
extern char                     config_4_template[266];  /* Field definitions for the config 4 editor */
extern char                     config_4_answer_format[111];  /* Initial values for the config 4 editor */
extern char                     config_5_template[360];  /* Field definitions for the config 5 editor */
extern char                     config_5_answer_format[143];  /* Initial values for the config 5 editor */
extern char                     config_6_template[238];  /* Field definitions for the config 6 editor */
extern char                     config_6_answer_format[101];  /* Initial values for the config 6 editor */
extern char                    *fugram_status_names[3];
extern char                    *saved_editor_screen;  /* Screen to restore on leaving the editor */
extern char                    *month_names[12];  /* Month labels for date output */
extern char                    *day_names[7];
extern char                    *status_names[4];
extern struct fu_command       *command_record;  /* Command record being processed */
extern struct fu_command_entry *command_table;  /* Dispatch entries for global commands */
extern struct fu_command_entry *current_command;  /* Selected entry in the command table */
extern struct fu_picture       *picture_record;  /* Picture definition being processed */
extern struct fu_picture       *current_picture;  /* Selected picture record */
extern struct fu_macro         *macro_record;  /* Macro definition being processed */
extern struct fu_settings      *settings_record;  /* Saved preferences for the selected account */
extern struct fu_user          *current_user;  /* FU Globals state for the active user */
extern struct fu_user          *other_user;  /* FU Globals state for the second user */
extern struct fu_user          *temporary_user;  /* Temporary session state */
extern struct fu_file_copy     *file_copy_table;  /* Outstanding file copy operations */
extern struct fu_file_copy     *current_file_copy;  /* File copy operation in progress */
extern struct fu_statistics    *statistics;  /* Accumulated module usage counts */
extern char                    *file_editor_buffer;  /* Text being edited in the file editor */
extern struct fu_config        *system_config;  /* Active configuration record */
extern int                      module_state;  /* Host state assigned to the module */
extern int                      transfer_state;  /* State of the current transfer */
extern int                      module_number;  /* Module index assigned by the host */
extern int                      max_file_edit_size;  /* Largest file accepted by the editor */
extern int                      max_email_size;  /* Length limit for outgoing mail */
extern int                      max_fugram_size;  /* Length limit for a FU-Gram */
extern int                      max_announcement_size;  /* Length limit for announcement text */
extern int                      editor_count;  /* Number of editor instances */
extern int                      editor_size;  /* Storage required per editor */
extern char                    *editor_blocks;  /* State blocks used by the editors */
extern struct msgblk           *message_block;  /* Module message catalog */
extern struct dfablk           *master_commands_db;  /* DFA handle for master commands */
extern struct dfablk           *commands_db;  /* DFA handle for commands */
extern struct dfablk           *macros_db;  /* DFA handle for macros */
extern struct dfablk           *fugrams_db;  /* DFA handle for fugrams */
extern struct dfablk           *pictures_db;  /* DFA handle for pictures */
extern struct dfablk           *recent_callers_db;  /* DFA handle for recent callers */
extern struct dfablk           *settings_db;  /* DFA handle for settings */
extern char                     regmode;  /* Module registration mode */
extern char                     legacy_host;  /* Selects compatibility with earlier hosts */
extern char                    *scratch_buffer;  /* Shared text workspace */
extern char                    *large_buffer;  /* Working storage for long text */
extern char                    *audit_text;  /* Text prepared for the audit log */
extern char                    *notification_buffer;  /* Outgoing notification text */
extern char                     command_name[9];  /* Verb used to look up the command */
extern char                     previous_input[256];  /* Input retained across command processing */
extern char                     command_toggle;  /* Whether the command is enabled */
extern struct time              current_time;  /* Time used for this operation */
extern struct date              current_date;  /* Date used for this operation */
extern struct usracc           *temporary_account;  /* Account loaded for this operation */
extern void (*previous_console_handler)(void);  /* Console callback to restore at shutdown */
extern void (*previous_notify_handler)(char *);  /* Notification callback to restore */
extern char            message_scratch[500];  /* Working space for composing a message */
extern struct fu_user *channel_users;  /* Session state indexed by host channel */
extern void           *user_storage;  /* Per-channel session storage */
extern struct FILE    *listing_file;  /* Stream for the current listing */
extern char            actcode[25];  /* Module activation field */
extern char           *transfer_filename;  /* Name of the file being transferred */
extern char            edited_nickname[50];
extern char            edited_tagline[50];
extern char            edited_page_mode[7];
extern char            edited_password[10];
extern char            edited_logon_message[75];
extern char            edited_logoff_message[75];
extern char            address_buffer[256];  /* Working copy of the destination address */
/* (sic) The original 13-byte buffer is smaller than the formatted audit path. */
extern char audit_filename[13];  /* Path of the audit log */

/* ---- functions ---- */
void            load_statistics(void);
char            read_module_name(char *filename, char *dst);
void EXPORT     init__dialglo(void);
void            finish_console_setup(void);
void            read_config_options(char stopts);
void            chkreg(int inform);
void            save_config(void);
char           *read_color_option(int message_number, char keybrd);
void            reset_key_colors(void);
struct fu_user *channel_user(int user_number);
void            load_user_settings(char *uid, struct fu_user *ptr, char create);
void            clear_user_activity(struct fu_user *ptr);
void  save_user_settings(struct fu_user *ptr, char *logon_message, char *logoff_message, char *rsn,
                         char logoff);
int   select_user(char *uid, char see_invisible);
int   has_master_key(int user_number, const char *lock);
int   lacks_key(int user_number, const char *lock);
int   is_away_key(int user_number, const char *lock);
int   is_private_key(int user_number, const char *lock);
char *wrap_text_line(char *str);
void  trim_last_word(char *str, int ncut);
char *find_online_user(char *str, char *app, char see_invisible);
char *find_account(char *str);
char *parse_user_id(char *str, int *pos, char *app, char online, char see_invisible);
void  notify_sysops(char *str);
int   save_user_state(struct fu_user *ptr, struct user *usp, int message_number);
void  restore_user_state(struct fu_user *ptr, int message_number);
short handle_logon(void);
void  list_commands(void);
void  list_pictures(int tomenu, char showkey);
void  format_command_record(int command_number, char *buf);
void  reset_command(int command_number);
void  show_command(int command_number);
int   read_command_number(int lo, int hi);
int   read_picture_name(int prompt_message);
short handle_input(void);
void  handle_status(void);
int   find_command(char *str);
char *expand_command_name(char *str);
void  show_command_help(int command_number);
void  show_command_menu(int menu, int showkey);
void  set_audit_display(void);
void  show_large_digits(char *title, int message_number, int nopts);
void  show_user_keys(void);
void  show_user_password(char *uid);
char  list_keyring(char *keylst);
int   show_user_file(char *path, char *desc, char *uid, char conf, int ftype);
int   show_user_picture(char *picnam, char *uid);
char *format_byte_count(unsigned long byte_count);
char  start_directory_list(char *path);
char *format_directory_entry(struct fu_user *ptr);
void  suspend_user(char *uid, char *rsn, int days, char perm);
char  user_is_suspended(struct fu_user *ptr, long *days, long *mins);
char  start_recent_callers(char *arg);
int   dispatch_global_command(int command_number);
void  forward_page(char *uid, char *txt);
int   fuglob(void);
short handle_logoff(void);
void  handle_hangup(void);
void  handle_midnight(void);
void  handle_delete_account(char *uid);
void  handle_shutdown(void);
char  validate_number_range(int lo, int hi, char *answer);
void  edit_command(int message_number, int answer_mode);
int   validate_command(int field_number, char *answer);
void  finish_command(short save);
void  edit_key_colors(int message_number, int answer_mode);
int   validate_key_colors(int field_number, char *answer);
void  finish_key_colors(short save);
void  edit_picture(int message_number, int answer_mode);
int   validate_picture(int field_number, char *answer);
void  finish_picture(short save);
void  edit_no_pull_modules(int message_number, int answer_mode);
int   validate_no_pull_modules(int field_number, char *answer);
void  finish_no_pull_modules(short save);
void  edit_auto_busy_modules(int message_number, int answer_mode);
int   validate_auto_busy_modules(int field_number, char *answer);
void  finish_auto_busy_modules(short save);
void  edit_auto_invisible_modules(int message_number, int answer_mode);
int   validate_auto_invisible_modules(int field_number, char *answer);
void  finish_auto_invisible_modules(short save);
void  edit_no_go_modules(int message_number, int answer_mode);
int   validate_no_go_modules(int field_number, char *answer);
void  finish_no_go_modules(short save);
void  edit_module_switches(int message_number, int answer_mode);
int   validate_module_switches(int field_number, char *answer);
void  finish_module_switches(short save);
void  edit_audit_comment(int message_number, int answer_mode, char *txt);
int   validate_audit_comment(int field_number, char *answer);
void  finish_audit_comment(short save);
void  write_audit_comment(char *line1, char *line2);
char  edit_preferences(int message_number, char *uid, char answer_mode, char *psw);
int   validate_preferences(int field_number, char *answer);
void  finish_preferences(short save);
void  edit_macros(int message_number, int answer_mode, char *grp);
int   validate_macros(int field_number, char *answer);
void  finish_macros(short save);
void  edit_config_page_1(int message_number, int answer_mode);
int   validate_config_page_1(int field_number, char *answer);
void  finish_config_page_1(short save);
void  edit_config_page_2(int message_number, int answer_mode);
int   validate_config_page_2(int field_number, char *answer);
void  finish_config_page_2(short save);
void  edit_config_page_3(int message_number, int answer_mode);
int   validate_config_page_3(int field_number, char *answer);
void  finish_config_page_3(short save);
void  edit_config_page_4(int message_number, int answer_mode);
int   validate_config_page_4(int field_number, char *answer);
void  finish_config_page_4(short save);
void  edit_config_page_5(int message_number, int answer_mode);
int   validate_config_page_5(int field_number, char *answer);
void  finish_config_page_5(short save);
void  edit_config_page_6(int message_number, int answer_mode);
int   validate_config_page_6(int field_number, char *answer);
void  finish_config_page_6(short save);
short finish_file_edit(short save);
char  is_network_address(char *adr);
struct fu_repeat_edit *shared_editor_buffer(char *owner);
char                   can_start_editor(int user_number);
char                   edit_repeated_command(char *uid, char *txt);
short                  finish_repeated_command(short save);
struct fu_email_edit  *email_editor_buffer(char *owner);
char                   edit_email(char *from, char *to, char *txt, char *topic, char flags);
short                  finish_email(short save);
char                   send_email(char *from, char *to, char *txt, char flags);
char                   can_receive_fugram(char *uid, int sysop);
struct fu_gram_edit   *fugram_editor_buffer(char *owner);
char                   edit_fugram(char *from, char *to, char *txt, char *topic, char flags);
short                  finish_fugram(short save);
char                   send_fugram(char *from, char *to, char *txt, char *topic, char flags);
void                   list_fugrams(char *uid, char mode, char sent);
char                   first_fugram(char *uid, char sent);
char                   last_fugram(char *uid, char sent);
char                   first_new_fugram(char *uid);
char                   next_fugram(int num, char *uid, char sent);
char                   previous_fugram(int num, char *uid, char sent);
void                   toggle_permanent_fugram(long num, char *uid);
char                   delete_fugram(long num, char *uid);
char                   read_fugram(int num, char *uid, char sent);
char reply_fugram(long num, char *uid, char sent, char quote, char *from, char *topic,
                  int message_number);  /* Entry in the message catalog */
char reply_fugram_by_email(long num, char *uid, char sent, char quote, char *from, char *topic,
                           int message_number);  /* Entry in the message catalog */
char copy_fugram(int num, char *uid, char sent, char *to, char fwd);
char copy_fugram_to_email(int num, char *uid, char sent, char *to, char fwd);
int  received_fugram_menu(char *uid, char sent);
int  received_fugram_actions(char *uid, char sent);
int  sent_fugram_menu(char *uid, char sent);
int  sent_fugram_actions(char *uid, char sent);
int  quote_fugram_prompt(char *uid, char sent);
int  forward_fugram_prompt(char *uid, char sent, int stt);
struct fu_announcement_edit *announcement_editor_buffer(char *owner);
char                         edit_announcement(char *uid, char *txt);
short                        finish_announcement(short save);
void                         send_announcement(char *from, char *to, char *txt);
char                         begin_audit_comment(void);
char                         begin_preferences(char *uid, char psw);
char                         begin_macros(int grp);
void                         pass_global_input(void);
char                         user_in_modules(int user_number, char (*list)[25]);
void EXPORT                  FUrtkick_LoadUsers(void);
void EXPORT                  FUrtkick_SaveUsers(void);
void EXPORT                  FUrtkick_globalcmd(int (*rouptr)(void));
void EXPORT                  FUrtkick_FUnotify(void);
void EXPORT                  FUrtkick_AutoBusy(void);
void EXPORT                  FUrtkick_AutoInvis(void);
void EXPORT                  FUrtkick_AutoAFK(void);
void EXPORT                  FUrtkick_UnbsyNtfy(void);
void EXPORT                  FUrtkick_HeartMon(void);
void                         cycle_user_lists(int taskid);
void                         cycle_file_displays(int taskid);
void                         cycle_file_copies(int taskid);
void                         set_logon_message(char *txt, char is_logoff);
void         notify_logon_logoff(struct fu_user *ptr, int message_number, char online);
char         post_account_days(char *uid, int days);
char         check_transfer(struct usracc *acc, int amt, int days);
void         charge_surcharge(char *uid, char days);
void         refund_surcharge(char *uid, char amt);
char         transfer_credits(char *from, char *to, int amt);
char         transfer_days(char *from, char *to, int amt);
int          track_channel_activity(int user_number);
void         set_audit_filename(void);
int          free_disk_bytes(unsigned drive);
long         file_timestamp(int fd);
void         inject_command(void);
int          prepare_account_delete(char *uid);
void         delete_account_now(void);
void         hangup_user(int user_number);
char         chkact(char *code);
void         register_text_variables(void);
char        *format_time(struct time *tim);
char        *weekday_name(int day);
char        *format_long_date(struct date *dat);
char        *format_short_date(struct date *dat);
int          birthday_age(char *bday);
int          color_index(char *name);
char        *color_escape(char *fore, char *back);
char        *user_key_color(int user_number);
void         order_menu_options(struct fu_menu_page *buf);
char        *user_location(int user_number);
char *EXPORT tvar_fusi_hdfree(void);
char *EXPORT tvar_fusi_hdfreeb(void);
char *EXPORT tvar_fusi_upmem(void);
char *EXPORT tvar_fusi_upmemb(void);
char *EXPORT tvar_fusi_lowmem(void);
char *EXPORT tvar_fusi_lowmemb(void);
char *EXPORT tvar_fusi_totmem(void);
char *EXPORT tvar_fusi_totmemb(void);
char *EXPORT tvar_fusi_sysload(void);
char *EXPORT tvar_fusi_numchan(void);
char *EXPORT tvar_fusi_users(void);
char *EXPORT tvar_fusi_invis(void);
char *EXPORT tvar_fusi_busy(void);
char *EXPORT tvar_fusi_chngrps(void);
char *EXPORT tvar_fusi_tcredevr(void);
char *EXPORT tvar_fusi_tcredtdy(void);
char *EXPORT tvar_fusi_fcredevr(void);
char *EXPORT tvar_fusi_fcredtdy(void);
char *EXPORT tvar_fusi_pcredevr(void);
char *EXPORT tvar_fusi_pcredtdy(void);
char *EXPORT tvar_fusi_ucredtdy(void);
char *EXPORT tvar_fusi_hourstdy(void);
char *EXPORT tvar_fusi_crdperhr(void);
char *EXPORT tvar_fusi_callstdy(void);
char *EXPORT tvar_fusi_newtdy(void);
char *EXPORT tvar_fusi_callsmnth(void);
char *EXPORT tvar_fusi_uptdy(void);
char *EXPORT tvar_fusi_dltdy(void);
char *EXPORT tvar_fusi_x25kps(void);
char *EXPORT tvar_fusi_x25mbs(void);
char *EXPORT tvar_fusi_glohndlr(void);
char *EXPORT tvar_fusi_vnum(void);
char *EXPORT tvar_fusi_lastmcu(void);
char *EXPORT tvar_at_time(void);
char *EXPORT tvar_at_date(void);
char *EXPORT tvar_at_location(void);
char *EXPORT tvar_at_locshort(void);
char *EXPORT tvar_at_line1(void);
char *EXPORT tvar_at_line2(void);
char *EXPORT tvar_fu_fromuser(void);
char *EXPORT tvar_fu_time(void);
char *EXPORT tvar_fu_daytoday(void);
char *EXPORT tvar_fu_date(void);
char *EXPORT tvar_fu_lastcmd(void);
char *EXPORT tvar_fu_killansi(void);
char *EXPORT tvar_fu_avgage(void);
char *EXPORT tvar_fu_avgage2(void);
char *EXPORT tvar_fu_lastline(void);
char *EXPORT tvar_fu_dmsgwhsp(void);
char *EXPORT tvar_fu_invisible(void);
char *EXPORT tvar_fu_visible(void);
char *EXPORT tvar_fu_invtoggle(void);
char *EXPORT tvar_fu_cmd(void);
char *EXPORT tvar_fu_cmd37_1(void);
char *EXPORT tvar_fu_cmd37_2(void);
char *EXPORT tvar_fu_cmd38_1(void);
char *EXPORT tvar_fu_cmd38_2(void);
char *EXPORT tvar_fu_cmd60_1(void);
char *EXPORT tvar_fu_cmd60_2(void);
char *EXPORT tvar_fu_cmd62_1(void);
char *EXPORT tvar_fu_cmd62_2(void);
char *EXPORT tvar_fu_cmd99_1(void);
char *EXPORT tvar_fu_cmd99_2(void);
char *EXPORT tvar_fu_cmd107_1(void);
char *EXPORT tvar_fu_cmd107_2(void);
char *EXPORT tvar_pause_fu(void);
char *EXPORT tvar_unpause_fu(void);
char *EXPORT tvar_unpause_fuo(void);
char *EXPORT tvar_fuu_seeya(void);
char *EXPORT tvar_fuo_seeya(void);
char *EXPORT tvar_fuo_setfuo(void);
char *EXPORT tvar_fuo_uid(void);
char *EXPORT tvar_fuo_nickname(void);
char *EXPORT tvar_fuo_dullnick(void);
char *EXPORT tvar_fuo_tagline(void);
char *EXPORT tvar_fuo_dulltag(void);
char *EXPORT tvar_fuo_realname(void);
char *EXPORT tvar_fuo_password(void);
char *EXPORT tvar_fuo_phone(void);
char *EXPORT tvar_fuo_company(void);
char *EXPORT tvar_fuo_address2(void);
char *EXPORT tvar_fuo_address3(void);
char *EXPORT tvar_fuo_citystate(void);
char *EXPORT tvar_fuo_address4(void);
char *EXPORT tvar_fuo_class(void);
char *EXPORT tvar_fuo_classy(void);
char *EXPORT tvar_fuo_daysleft(void);
char *EXPORT tvar_fuo_age(void);
char *EXPORT tvar_fuo_dob(void);
char *EXPORT tvar_fuo_sex(void);
char *EXPORT tvar_fuo_lasttime(void);
char *EXPORT tvar_fuo_lastdate(void);
char *EXPORT tvar_fuo_credate(void);
char *EXPORT tvar_fuo_systype(void);
char *EXPORT tvar_fuo_credits(void);
char *EXPORT tvar_fuo_location(void);
char *EXPORT tvar_fuo_chanhex(void);
char *EXPORT tvar_fuo_chandec(void);
char *EXPORT tvar_fuo_flags(void);
char *EXPORT tvar_fuo_longflags(void);
char *EXPORT tvar_fuo_baud(void);
char *EXPORT tvar_fuo_time4call(void);
char *EXPORT tvar_fuo_time2day(void);
char *EXPORT tvar_fuo_tleft4call(void);
char *EXPORT tvar_fuo_tleft2day(void);
char *EXPORT tvar_fuo_fususp(void);
char *EXPORT tvar_fuo_haspmkey(void);
char *EXPORT tvar_fuo_hasomkey(void);
char *EXPORT tvar_fuo_protected(void);
char *EXPORT tvar_fuo_gcommsusp(void);
char *EXPORT tvar_fuo_tag4kill(void);
char *EXPORT tvar_fuo_repageid(void);
char *EXPORT tvar_fuo_afk(void);
char *EXPORT tvar_fuu_setfuu(void);
char *EXPORT tvar_fuu_nickname(void);
char *EXPORT tvar_fuu_dullnick(void);
char *EXPORT tvar_fuu_tagline(void);
char *EXPORT tvar_fuu_dulltag(void);
char *EXPORT tvar_fuu_password(void);
char *EXPORT tvar_fuu_citystate(void);
char *EXPORT tvar_fuu_address4(void);
char *EXPORT tvar_fuu_classy(void);
char *EXPORT tvar_fuu_age(void);
char *EXPORT tvar_fuu_dob(void);
char *EXPORT tvar_fuu_lasttime(void);
char *EXPORT tvar_fuu_location(void);
char *EXPORT tvar_fuu_chanhex(void);
char *EXPORT tvar_fuu_chandec(void);
char *EXPORT tvar_fuu_flags(void);
char *EXPORT tvar_fuu_longflags(void);
char *EXPORT tvar_fuu_tleft4call(void);
char *EXPORT tvar_fuu_tleft2day(void);
char *EXPORT tvar_fuu_fususp(void);
char *EXPORT tvar_fuu_haspmkey(void);
char *EXPORT tvar_fuu_hasomkey(void);
char *EXPORT tvar_fuu_protected(void);
char *EXPORT tvar_fuu_gcommsusp(void);
char *EXPORT tvar_fuu_tag4kill(void);
char *EXPORT tvar_fuu_repageid(void);
char *EXPORT tvar_fuu_afk(void);
char *EXPORT tvar_fuo_keycolor(void);
char *EXPORT tvar_fuu_keycolor(void);
char *EXPORT tvar_fur_usercolor(void);
char *EXPORT tvar_fur_uid(void);
char *EXPORT tvar_fur_class(void);
char *EXPORT tvar_fur_lon_time(void);
char *EXPORT tvar_fur_lon_date(void);
char *EXPORT tvar_fur_lof_time(void);
char *EXPORT tvar_fur_lof_date(void);
char *EXPORT tvar_fur_mins_on(void);
void         debug_log(char *msg, int val);
short        chkexp(void);
int          volser(char *drive);
void         append_audit_log(char *line1, char *line2);
#else
/***************************************************************************
 * FU Globals | v0.93 DOS | FUGLOB.H
 * Shared records, flags and interfaces; offsets follow the original compiler ABI.
 * Shared names follow both editions; storage and call order remain ABI-bound.
 ***************************************************************************/

/* FU Globals configuration record, one per system, stored in the generic
   database (BBSGEN.DAT) under userid/module key */
struct fu_config {
    char userid[25];                      /* +0x00; record key: product id */
    char spare1[5];                       /* +0x19 */
    char module_name[25];                 /* +0x1E; record key: module name */
    char actcod[25];                      /* +0x37; activation code */
    char demodays;                        /* +0x50; demo days remaining */
    char disflag;                         /* +0x51; '{' when product is disabled */
    char disdate[7];                      /* +0x52; date (or reason) it was disabled */
    char version[10];                     /* +0x59; last version that ran */
    char master_key[16];                  /* +0x63; lock & key names, see DIALGLO.MSG */
    char logon_invisible_key[16];         /* +0x73 */
    char see_invisible_key[16];           /* +0x83 */
    char audit_key[16];                   /* +0x93 */
    char adult_age_key[16];               /* +0xA3 */
    char minor_age_key[16];               /* +0xB3 */
    char postal_code_key[16];             /* +0xC3 */
    char sysop_flag_key[16];              /* +0xD3 */
    char go_ask_key[16];                  /* +0xE3 */
    char logon_user_list_key[16];         /* +0xF3 */
    char sysop_info_key[16];              /* +0x103 */
    char staff_info_key[16];              /* +0x113 */
    char page_override_key[16];           /* +0x123 */
    char force_message_key[16];           /* +0x133 */
    char toggle_globals_key[16];          /* +0x143 */
    char private_logon_key[16];           /* +0x153 */
    char private_logoff_key[16];          /* +0x163 */
    char no_broadcast_key[16];            /* +0x173 */
    char no_suspension_key[16];           /* +0x183 */
    char no_input_lock_key[16];           /* +0x193 */
    char copy_password_key[16];           /* +0x1A3 */
    char credit_surcharge_exempt_key[16]; /* +0x1B3 */
    char day_surcharge_exempt_key[16];    /* +0x1C3 */
    char afk_limit_exempt_key[16];        /* +0x1D3 */
    char no_injection_key[16];            /* +0x1E3 */
    char spare2[400];                     /* +0x1F3 */
    char no_pull_modules[20][25];         /* +0x383; modules users can't be pulled from */
    char auto_busy_modules[20][25];       /* +0x577; auto-busy modules */
    char auto_invisible_modules[20][25];  /* +0x76B; auto-invisible modules */
    char no_go_modules[20][25];           /* +0x95F; modules where our /GO is disabled */
    char default_logon_message[75];       /* +0xB53; default logon message */
    char default_logoff_message[75];      /* +0xB9E; default logoff message */
    int  adult_age;                       /* +0xBE9; minimum age of an adult */
    char refused_adult_class[9];          /* +0xBEB; class for refused adults */
    char refused_minor_class[9];          /* +0xBF4; class for refused minors */
    int  heartbeat_seconds;               /* +0xBFD; heartbeat interval, 0=off */
    long flags;                           /* +0xBFF; option flags (CFxxxxx) */
    char max_waiting_fugrams;             /* +0xC03; max FUgrams per user */
    int  fugram_expiry_days;              /* +0xC04; days until a FUgram expires */
    int  max_recent_callers;              /* +0xC06; max recent-caller records */
    int  max_file_edit_size;              /* +0xC08; max size of file editor text */
    int  shared_editor_count;             /* +0xC0A; number of shared editor buffers */
    int  shared_editor_size;              /* +0xC0C; size of each shared editor buffer */
    char registry_description[25];        /* +0xC0E; registry description */
    char email_subject[51];               /* +0xC27; subject of FUmail messages */
    long min_credit_transfer;             /* +0xC5A; credit transfer: minimum */
    long credit_surcharge;                /* +0xC5E; credit transfer: surcharge */
    long min_day_transfer;                /* +0xC62; day transfer: minimum */
    long day_surcharge;                   /* +0xC66; day transfer: surcharge */
    char pause_seconds;                   /* +0xC6A; seconds PAUSE_FU waits */
    long flags2;                          /* +0xC6B; more option flags (C2xxxxx) */
    char byetim;                          /* +0xC6F; seconds until SEEYA hangs up */
    char spare3[15];                      /* +0xC70 */
    char master_male_foreground[8];       /* +0xC7F; master key colors, male fore/back */
    char master_male_background[8];       /* +0xC87 */
    char master_female_foreground[8];     /* +0xC8F; ...female fore/back */
    char master_female_background[8];     /* +0xC97 */
    char key_names[5][16];                /* +0xC9F; keys 2-6: name and colors */
    char key_male_foreground[5][8];       /* +0xCEF */
    char key_male_background[5][8];       /* +0xD17 */
    char key_female_foreground[5][8];     /* +0xD3F */
    char key_female_background[5][8];     /* +0xD67 */
    char default_male_foreground[8];      /* +0xD8F; default colors */
    char default_male_background[8];      /* +0xD97 */
    char default_female_foreground[8];    /* +0xD9F */
    char default_female_background[8];    /* +0xDA7 */
    char swmc[20][10];                    /* +0xDAF; switch-module group 1: commands */
    char swmd[20][20];                    /* +0xE77; ...module references */
    char swmc21[20][10];                  /* +0x1007; switch-module group 2 */
    char swmd21[20][20];                  /* +0x10CF */
    char long_away_description[25];       /* +0x125F; AFK description, long */
    char short_away_description[16];      /* +0x1278; AFK description, short */
    int  afk_minutes;                     /* +0x1288; default auto-AFK minutes */
    char spare4[3446];                    /* +0x128A */
};

/* volatile per-channel user info */
struct fu_user {
    char          userid[30];         /* +0x00; User-ID, "" until logged on */
    int           last_used;          /* +0x1E; last-used time stamp */
    char          nickname[50];       /* +0x20; nickname */
    char          tagline[50];        /* +0x52; tag line */
    long          flags;              /* +0x84; runtime flags (UFxxxxx) */
    long          flags2;             /* +0x88; more runtime flags (U2xxxxx) */
    char          audit_style;        /* +0x8C; audit trail display style, 0-2 */
    char          sender_id[30];      /* +0x8D; who sent the file being viewed */
    char          last_page_user[30]; /* +0xAB; User-ID last paged */
    int           waiting_fugrams;    /* +0xC9; number of FUgrams waiting */
    char          page_forward_mode;  /* +0xCB; page forwarding mode */
    int           suspension_date;    /* +0xCC; global suspension ends: date */
    int           suspension_time;    /* +0xCE; global suspension ends: time */
    int           afk_minutes;        /* +0xD0; idle minutes until auto-AFK */
    int           logon_time;         /* +0xD2; log-on time */
    int           logon_date;         /* +0xD4; log-on date */
    char          last_input[256];    /* +0xD6; last line typed */
    char          work[66];           /* +0x1D6; multi-step command work area */
    FILE         *fp;                 /* +0x218; file being viewed or edited */
    struct ffblk *fb;                 /* +0x21C; directory search in progress */
    int           saved_state;        /* +0x220; saved state, -1 if none */
    int           saved_substate;     /* +0x222; saved substate */
    int           module_state;       /* +0x224; FU substate in effect */
    int           saved_message;      /* +0x226; saved message number */
    int           counter1;           /* +0x228; general purpose counters */
    int           counter2;           /* +0x22A */
    int           counter3;           /* +0x22C */
    long          total;              /* +0x22E; general purpose total */
    long          current_fugram;     /* +0x232; current FUgram number */
    int           ignore[16];         /* +0x236; bitmap of ignored channels */
    char          macro_names[24][5]; /* +0x256; macro names */
    int           idle;               /* +0x2CE; minutes idle */
};

/* FUgram record (DIALGLOF.DAT) */
struct fu_gram {
    long        num;        /* +0x00; message number */
    char        from[30];   /* +0x04 */
    char        to[30];     /* +0x22 */
    char        status;     /* +0x40; 'N'ew, 'O'ld (read) or 'P'ermanent */
    struct date date;       /* +0x41 */
    struct time time;       /* +0x45 */
    char        topic[71];  /* +0x49 */
    char        spare[71];  /* +0x90 */
    char        text[1577]; /* +0xD7 */
};

/* FUgram keys: by recipient (or sender), and by recipient and status */
struct fu_gram_key {
    char userid[30]; /* +0x00 */
    long num;        /* +0x1E */
};

struct fu_unread_key {
    char userid[30]; /* +0x00 */
    char status;     /* +0x1E */
    long num;        /* +0x1F */
};

/* macro record (DIALGLOM.DAT) */
struct fu_macro {
    char userid[30];   /* +0x00 */
    char name[24][5];  /* +0x1E */
    char text[25][66]; /* +0x96 */
};

/* picture record (DIALGLOP.DAT) */
struct fu_picture {
    char num[3];          /* +0x00 */
    char name[9];         /* +0x03 */
    char desc[30];        /* +0x0C */
    char send_key[16];    /* +0x2A; key required to send it */
    char receive_key[16]; /* +0x3A; key required to receive it */
    char path[61];        /* +0x4A */
    char spare[90];       /* +0x87 */
};

/* recent caller record (DIALGLOR.DAT) */
struct fu_recent_caller {
    long num;            /* +0x00 */
    char userid[30];     /* +0x04 */
    char class[16];      /* +0x22 */
    unsigned logon_time; /* +0x32 */
    int      logon_date; /* +0x34 */
    unsigned loftim;     /* +0x36 */
    int      lofdat;     /* +0x38 */
    char     color[14];  /* +0x3A; ANSI color of the User-ID */
    char     spare[44];  /* +0x48 */
};

/* user settings record (DIALGLOU.DAT) */
struct fu_settings {
    char userid[30];            /* +0x00 */
    int  last_used;             /* +0x1E */
    char nickname[50];          /* +0x20 */
    char tagline[50];           /* +0x52 */
    char audit_style;           /* +0x84 */
    long flags;                 /* +0x85; settings flags (SFxxxxx) */
    char last_page_user[30];    /* +0x89 */
    int  waiting_fugrams;       /* +0xA7 */
    char logon_message[75];     /* +0xA9 */
    char logoff_message[75];    /* +0xF4 */
    char page_forward_mode;     /* +0x13F */
    int  suspension_date;       /* +0x140 */
    int  suspension_time;       /* +0x142 */
    char suspension_reason[50]; /* +0x144; reason for suspension */
    int  afk_minutes;           /* +0x176 */
    char spare[302];            /* +0x178 */
};

/* command record (DIALGLOC.DAT and .MST) */
struct fu_command {
    char num[5];                    /* +0x00 */
    char permanent_description[30]; /* +0x05; permanent description */
    char name1[9];                  /* +0x23 */
    char name2[9];                  /* +0x2C */
    char key[16];                   /* +0x35 */
    char desc[30];                  /* +0x45; short description */
    char syntax[75];                /* +0x63 */
    char help[5][75];               /* +0xAE */
    int  flags;                     /* +0x225; command flags (CMxxxxx) */
    char spare[94];                 /* +0x227 */
};

/* command as shown, or edited, in the volatile data area */
struct fu_command_answers {
    char num[5];                    /* +0x00 */
    char permanent_description[30]; /* +0x05 */
    char disabled[4];               /* +0x23; "YES" or "NO" */
    char name1[9];                  /* +0x27 */
    char name2[9];                  /* +0x30 */
    char key[16];                   /* +0x39 */
    char desc[30];                  /* +0x49 */
    char menus[6];                  /* +0x67; "NONE", "MENU1", "MENU2" or "BOTH" */
    char syntax[75];                /* +0x6D */
    char help[5][75];               /* +0xB8 */
};

/* in-memory command table entry */
struct fu_command_entry {
    char name1[9]; /* +0x00 */
    char name2[9]; /* +0x09 */
    char key[16];  /* +0x12 */
    char desc[30]; /* +0x22 */
    int  flags;    /* +0x40; command flags (CMxxxxx) */
};

/* snapshot of system statistics as of last midnight cleanup */
struct fu_statistics {
    long     calls[8];       /* +0x00 */
    long     dwnlds;         /* +0x20 */
    long     uplds;          /* +0x24 */
    unsigned numact;         /* +0x28 */
    long     totcalls;       /* +0x2A */
    long     paidpst;        /* +0x2E */
    long     freepst;        /* +0x32 */
    long     secghr[16][24]; /* +0x36 */
    long     crdghr[16][24]; /* +0x636 */
};

/* background file copy */
struct fu_file_copy {
    char  userid[30]; /* +0x00 */
    char  from[61];   /* +0x1E */
    char  to[61];     /* +0x5B */
    FILE *fin;        /* +0x98 */
    FILE *fout;       /* +0x9C */
    long  done;       /* +0xA0; bytes copied so far */
};

/* Worldgroup menu page option, and menu page record */
struct fu_menu_option {
    int  option_number; /* +0x00 */
    char spare[10];     /* +0x02 */
    char page[33];      /* +0x0C */
    char desc[81];      /* +0x2D */
};

struct fu_menu_page {
    char                  spare1[259];  /* +0x00 */
    int                   option_count; /* +0x103 */
    char                  spare2[74];   /* +0x105 */
    struct fu_menu_option options[25];  /* +0x14F */
};

/* text file being edited, one user at a time */
struct fu_file_edit {
    char userid[30]; /* +0x00 */
    char text[994];  /* +0x1E */
};

/* audit trail record, as in the host's audit trail file */
struct fu_audit_record {
    char time[6];    /* +0x00 */
    char date[8];    /* +0x06 */
    char line1[33];  /* +0x0E */
    char locatn[20]; /* +0x2F; where it happened, "Chan xx" */
    char line2[1];   /* +0x43 */
};

/* extra user info of Worldgroup, which adds the line speed */
struct fu_extended_user {
    struct extusr ext;  /* +0x00 */
    long          baud; /* +0x05 */
};

/* what the shared editor buffers hold, by kind of edit */
struct fu_repeat_edit { /* repeated command, or FSD answers     */
    char owner[30];     /* +0x00 */
    char text[1];       /* +0x1E */
};

struct fu_email_edit { /* e-mail message                       */
    char owner[30];    /* +0x00 */
    char from[30];     /* +0x1E */
    char to[256];      /* +0x3C */
    char flags;        /* +0x13C; send flags (SNxxxxx) */
    char topic[57];    /* +0x13D */
    char text[1];      /* +0x176 */
};

struct fu_gram_edit { /* FUgram                               */
    char owner[30];   /* +0x00 */
    char from[30];    /* +0x1E */
    char to[30];      /* +0x3C */
    char flags;       /* +0x5A; send flags (SNxxxxx) */
    char topic[71];   /* +0x5B */
    char text[1];     /* +0xA2 */
};

struct fu_announcement_edit { /* announcement                         */
    char owner[30];           /* +0x00 */
    char to[30];              /* +0x1E */
    char text[1];             /* +0x3C */
};

/* jump patched over the start of a host routine */
struct fu_host_thunk {
    char *alias;    /* +0x00; writeable alias of the routine */
    char  saved[5]; /* +0x04; original first five bytes */
    void (*real)(); /* +0x09 */
    char jmp[5];    /* +0x0D; far jump to replacement */
};

/* fucfg->flags: configuration options */
#define CF_MKEYINV 0x00000001L /*    master key holders log on invisible*/
#define CF_AUDON   0x00000002L /*    audit trail display defaults to on*/
#define CF_LULON   0x00000004L /*    logon user list defaults to on    */
#define CF_LULDIS  0x00000008L /*    logon user list disabled          */
#define CF_LONON   0x00000010L /*    see logon messages by default     */
#define CF_LONDIS  0x00000020L /*    logon messages disabled           */
#define CF_LOFON   0x00000040L /*    see logoff messages by default    */
#define CF_LOFDIS  0x00000080L /*    logoff messages disabled          */
#define CF_NOCSLL  0x00000100L /*    no logon/off messages in C/S mode */
#define CF_MHSMAIL 0x00000200L /*    allow MHS/Internet mail           */
#define CF_BSYON   0x00000400L /*    auto-busy defaults to on          */
#define CF_BSYDIS  0x00000800L /*    auto-busy disabled                */
#define CF_INVON   0x00001000L /*    auto-invisible defaults to on     */
#define CF_INVDIS  0x00002000L /*    auto-invisible disabled           */
#define CF_ISIDPAG 0x00004000L /*    ignore own User-ID as last /p     */
#define CF_RCTMAST 0x00008000L /*    record MASTER users' calls        */
#define CF_HIDEPSW 0x00010000L /*    hide passwords                    */
#define CF_EXTFUNP 0x00020000L /*    NO PREVIOUS ends FUgram reading   */
#define CF_EXTFUNS 0x00040000L /*    NO SUBSEQUENT ends FUgram reading */
#define CF_CTPAID  0x00080000L /*    transfer credits as paid          */
#define CF_CTCRD   0x00100000L /*    transfer surcharge is in credits  */
#define CF_DTDAYS  0x00200000L /*    day surcharge is in days          */
#define CF_AFKLONG 0x00400000L /*    long AFK text; surcharges are paid*/
#define CF_AFKLIM  0x00800000L /*    AFK users' input is limited       */
#define CF_AFKUNDO 0x01000000L /*    input by an AFK user ends AFK     */
#define CF_CTSAMEC 0x02000000L /*    credits only within the same class*/
#define CF_DTSAMEC 0x04000000L /*    days only within the same class   */
#define CFOPTS3    0x40000000L /*    option group 3 loaded             */
#define CF_LOADED  0x80000000L /*    option group 1 loaded             */

/* fucfg->flags2: more configuration options */
#define CF2_FUATREC 0x00000001L /*    record audit trails in FU_AUDIT   */
#define CF2_INVPRV  0x00000002L /*    private channels are invisible    */
#define C2RLSAN     0x00000004L /*    sanity checks before relogs       */
#define C2CMD104    0x40000000L /*    command 104 has been reset        */
#define CF2_LOADED  0x80000000L /*    option group 2 loaded             */

/* fuuser->flags: runtime user flags */
#define UF_LOADED 0x00000001L /*    record is loaded                  */
#define UF_LONON  0x00000002L /*    sees logon messages               */
#define UF_LOFON  0x00000004L /*    sees logoff messages              */
#define UF_LONPRV 0x00000008L /*    own logon message is private      */
#define UF_LOFPRV 0x00000010L /*    own logoff message is private     */
#define UF_LUL    0x00000020L /*    shown user list at logon          */
#define UF_SPARE  0x00000040L /*    copy of SFSFLAG                   */
#define UF_AUTBSY 0x00000080L /*    auto-busy wanted                  */
#define UF_BSYSET 0x00000100L /*    is auto-busied                    */
#define UF_ALTGO  0x00000200L /*    alternate /GO command in use      */
#define UF_NOAUD  0x00000400L /*    audit trail display is off        */
#define UF_NOFUGS 0x00000800L /*    refuses FUgrams                   */
#define UF_PFWASK 0x00001000L /*    page forwarding to be asked       */
#define UF_PERKEY 0x00002000L /*    show personal keys                */
#define UF_CLSKEY 0x00004000L /*    show class keys                   */
#define UF_NOPICS 0x00008000L /*    refuses pictures                  */
#define UF_XLTTXV 0x00010000L /*    translate text variables          */
#define UF_BSYFU  0x00020000L /*    FU Globals made user busy         */
#define UF_DIRWID 0x00040000L /*    wide directory listing            */
#define UF_LULDUN 0x00080000L /*    logon user list was shown         */
#define UF_REINP  0x00100000L /*    re-entering from an editor        */
#define UF_FUGWAI 0x00200000L /*    FUgram notice pending             */
#define UF_AUTINV 0x00400000L /*    auto-invisible wanted             */
#define UF_INVSET 0x00800000L /*    is auto-invisible                 */
#define UF_CMDLST 0x01000000L /*    command list in progress          */
#define UF_WASINV 0x02000000L /*    was invisible before              */
#define UF_MASTER 0x04000000L /*    had live master key before        */
#define UF_INPLCK 0x08000000L /*    input is locked                   */
#define UF_INMAC  0x10000000L /*    running a macro                   */
#define UF_AFK    0x20000000L /*    is AFK                            */
#define UF_INPAGE 0x40000000L /*    paging an AFK user                */
#define UF_PAUSED 0x80000000L /*    paused by PAUSE_FU                */

/* fuuser->flags2: more runtime user flags */
#define UF2_ACTIVE 0x00000001L /*    has typed since last check        */
#define UF2_HANGUP 0x00000002L /*    is being hung up                  */
#define UF2_KBLOCK 0x00000004L /*    locked own keyboard               */
#define UF2_PRUNE  0x00000008L /*    to be deleted                     */

/* fuset->flags: saved user settings */
#define UR_LONON  0x00000001L /*    see logon messages                */
#define UR_LOFON  0x00000002L /*    see logoff messages               */
#define UR_LONPRV 0x00000004L /*    own logon message is private      */
#define UR_LOFPRV 0x00000008L /*    own logoff message is private     */
#define UR_LUL    0x00000010L /*    show user list at logon           */
#define UR_SPARE  0x00000020L /*    always set, not otherwise used    */
#define UR_AUTBSY 0x00000040L /*    auto-busy                         */
#define UR_ALTGO  0x00000080L /*    alternate /GO command in use      */
#define UR_NOAUD  0x00000100L /*    audit trail display is off        */
#define UR_NOFUGS 0x00000200L /*    refuse FUgrams                    */
#define UR_PERKEY 0x00000800L /*    show personal keys                */
#define UR_CLSKEY 0x00001000L /*    show class keys                   */
#define UR_NOPICS 0x00002000L /*    refuse pictures                   */
#define UR_AUTINV 0x00004000L /*    auto-invisible                    */

/* command flags */
#define CM_DISABL 0x02 /*    command is disabled               */
#define CM_MENU1  0x10 /*    on the user menu                  */
#define CM_MENU2  0x20 /*    on the sysop menu                 */

/* fustfl: system status flags */
#define FF_SHUTDN 0x00000001L /*    system is shutting down           */
#define FF_INITED 0x00000004L /*    late initialisation is done       */
#define FF_HMRUN  0x00000010L /*    heartbeat is running              */
#define FF_HMSTOP 0x00000020L /*    heartbeat is to stop              */
#define FF_GOEXIT 0x00000040L /*    running a switch-module macro     */
#define FF_QUIET  0x00000080L /*    writing our own audit entry       */

/* FUgram send flags */
#define PG_SEEINV 0x01 /*    sender can see invisible users    */
#define PG_SNDINV 0x02 /*    sender is invisible               */
#define PG_EDITED 0x04 /*    sent from the editor              */
#define PG_REPLY  0x08 /*    reply: go back to reading         */
#define PG_NFUB   0x10 /*    send even if refused              */

#define WGSUSR 0x00800000L /*    user->flags: Client/Server user   */

#define AT_SYS 0x01 /*    FUO_FLAGS: is a sysop             */
#define AT_BSY 0x02 /*    ...busy                           */
#define AT_INV 0x04 /*    ...invisible                      */
#define AT_AFK 0x08 /*    ...away from keyboard             */

#define PICPFX "\001\002\001" /*    prefix of picture record keys     */

#define DISABLED '{' /*    fucfg->disflag: product disabled  */

#define ACEXPD 0x01 /*    chkact(): activation has expired  */
#define ACUSRS 0x02 /*    ...licensed for fewer users       */
#define ACGOOD 0x04 /*    ...activation is valid            */

#define MAXFNO 2147483647L /*    highest possible FUgram number    */
#define FKFROM 3           /*    DIALGLOF.DAT key: by sender       */
#define FKTO   4           /*    DIALGLOF.DAT key: by recipient    */

/* command numbers the program refers to by name */
#define FCREPT 31  /*    repeat last command               */
#define FCKEYS 36  /*    show keys held                    */
#define FCOFF1 37  /*    instant logoff #1                 */
#define FCOFF2 38  /*    instant logoff #2                 */
#define FCRLGU 40  /*    relog another user                */
#define FCCOPY 54  /*    list or abort file copies         */
#define FCSNDF 59  /*    send an FUgram                    */
#define FCRDFG 60  /*    read FUgrams to you               */
#define FCACCF 62  /*    toggle accepting FUgrams          */
#define FCANNC 77  /*    system announcement               */
#define FCAFK  99  /*    toggle AFK mode                   */
#define FCKBLK 107 /*    lock/unlock keyboard              */

#define PUSHF() __emit__(0x9C) /* (sic) One original flag-save instruction; retain the intrinsic. */
#define POPF()  __emit__(0x9D) /* (sic) Matching original flag-restore instruction. */
#define CLI()   disable()

#define FUGREC ((struct fu_gram *)fugrams_db->data)
#define RCTREC ((struct fu_recent_caller *)recent_callers_db->data)

char                 *ul2as(unsigned long l);
extern struct btvblk *mnubb, *audbb;
int                   sendmsg();

/* DIALGLO.C */
#ifndef DIALGLO_C
extern struct module            module_descriptor;
extern char                    *module_label;  /* Display name for FU Globals */
extern char                    *text_on;  /* Shared option label for on */
extern char                    *text_off;  /* Shared option label for off */
extern char                    *text_ok;  /* Shared option label for ok */
extern char                    *text_disabled;  /* Shared option label for disabled */
extern char                    *text_list;  /* Shared option label for list */
extern char                    *text_public;  /* Shared option label for public */
extern char                    *text_private;  /* Shared option label for private */
extern char                    *text_view;  /* Shared option label for view */
extern char                    *text_ask;  /* Shared option label for ask */
extern char                    *text_always;  /* Shared option label for always */
extern char                    *text_free;  /* Shared option label for free */
extern char                    *text_paid;  /* Shared option label for paid */
extern char                    *text_days;  /* Shared option label for days */
extern char                    *text_credits;  /* Shared option label for credits */
extern char                    *text_creds;  /* Shared option label for creds */
extern char                    *text_long;  /* Shared option label for long */
extern char                    *text_short;  /* Shared option label for short */
extern char                    *text_unlimited;  /* Shared option label for unlimited */
extern char                    *text_no;  /* Shared option label for no */
extern char                    *text_yes;  /* Shared option label for yes */
extern char                    *text_credit_units;  /* Shared option label for credit units */
extern char                    *text_day_units;  /* Shared option label for day units */
extern char                    *text_exempt;  /* Shared option label for exempt */
extern char                    *message_filename;  /* Name of the compiled message catalog */
extern char                    *message_temp_filename;  /* Temporary catalog used during updates */
extern char                    *version_text;  /* Printable module version */
extern char                    *color_names[16];
extern char                    *binary_extensions[13];
extern char                    *file_attributes[8];  /* Attribute switches accepted by the file editor */
extern FILE                    *listing_file;  /* Stream for the current listing */
extern long                     system_flags;  /* Host option bits */
extern long                     last_fugram_number;  /* Upper bound on FU-Gram record numbers */
extern long                     first_recent_number;  /* First retained recent caller */
extern long                     last_recent_number;  /* Last retained recent caller */
extern int                      highest_command;  /* Upper bound for command numbers */
extern char                     regchk;  /* Registration check status */
extern char                    *audit_file;  /* Destination for audit entries */
extern struct fu_command       *command_record;  /* Command record being processed */
extern struct fu_command_entry *command_table;  /* Dispatch entries for global commands */
extern struct fu_command_entry *current_command;  /* Selected entry in the command table */
extern struct fu_picture       *picture_record;  /* Picture definition being processed */
extern char                    *selected_picture_number;  /* Picture number entered by the user */
extern struct fu_macro         *macro_record;  /* Macro definition being processed */
extern struct fu_settings      *settings_record;  /* Saved preferences for the selected account */
extern struct fu_user          *current_user;  /* FU Globals state for the active user */
extern struct fu_user          *other_user;  /* FU Globals state for the second user */
extern struct fu_user          *temporary_user;  /* Temporary session state */
extern struct fu_file_copy     *file_copy_table;  /* Outstanding file copy operations */
extern struct fu_file_copy     *current_file_copy;  /* File copy operation in progress */
extern struct fu_statistics    *statistics;  /* Accumulated module usage counts */
extern struct fu_file_edit     *file_editor_buffer;  /* Text being edited in the file editor */
extern struct fu_config        *system_config;  /* Active configuration record */
extern struct fu_host_thunk     thunk2;  /* Second host callback adapter */
extern struct fu_host_thunk     thunk1;  /* First host callback adapter */
extern int                      module_state;  /* Host state assigned to the module */
extern int                      transfer_state;  /* State of the current transfer */
extern int                      module_number;  /* Module index assigned by the host */
extern int                      max_file_edit_size;  /* Largest file accepted by the editor */
extern int                      max_email_size;  /* Length limit for outgoing mail */
extern int                      max_fugram_size;  /* Length limit for a FU-Gram */
extern int                      max_announcement_size;  /* Length limit for announcement text */
extern int                      editor_count;  /* Number of editor instances */
extern int                      editor_size;  /* Storage required per editor */
extern char                    *editor_blocks;  /* State blocks used by the editors */
extern FILE                    *message_block;  /* Module message catalog */
extern struct btvblk           *master_commands_db;  /* Btrieve handle for master commands */
extern struct btvblk           *commands_db;  /* Btrieve handle for commands */
extern struct btvblk           *macros_db;  /* Btrieve handle for macros */
extern struct btvblk           *fugrams_db;  /* Btrieve handle for fugrams */
extern struct btvblk           *pictures_db;  /* Btrieve handle for pictures */
extern struct btvblk           *recent_callers_db;  /* Btrieve handle for recent callers */
extern struct btvblk           *settings_db;  /* Btrieve handle for settings */
extern char                     regstt;  /* Module registration status */
extern char                     legacy_host;  /* Selects compatibility with earlier hosts */
extern char                    *scratch_buffer;  /* Shared text workspace */
extern char                    *large_buffer;  /* Working storage for long text */
extern char                    *audit_text;  /* Text prepared for the audit log */
extern char                    *notification_buffer;  /* Outgoing notification text */
extern char                     command_name[9];  /* Verb used to look up the command */
extern char                     previous_input[256];  /* Input retained across command processing */
extern char                     command_toggle;  /* Whether the command is enabled */
extern struct time              current_time;  /* Time used for this operation */
extern struct date              current_date;  /* Date used for this operation */
extern struct usracc           *temporary_account;  /* Account loaded for this operation */
extern void (*previous_console_handler)();  /* Console callback to restore at shutdown */
extern void (*previous_notify_handler)(char *);  /* Notification callback to restore */
extern struct fu_user *channel_users;  /* Session state indexed by host channel */
extern char           *user_storage;  /* Per-channel session storage */
extern char            actcod[25];  /* Module activation field */
extern char           *transfer_filename;  /* Name of the file being transferred */
#endif
void            load_statistics(void);
char            read_module_name(char *filename, char *dst);
void EXPORT     init__fu_globals(void);
void            finish_console_setup(void);
void            read_config_options(char stopts);
void            chkreg(char inform);
void            save_config(void);
char           *read_color_option(int message_number, char keybrd);
void            reset_key_colors(void);
struct fu_user *channel_user(int user_number);
void            load_user_settings(char *userid, struct fu_user *ptr, char create);
void            clear_user_activity(struct fu_user *ptr);
void  save_user_settings(struct fu_user *ptr, char *logon_message, char *logoff_message, char *rsn,
                         char logoff);
int   select_user(char *userid, char create);
int   has_master_key(int user_number, char *lock);
int   lacks_key(int user_number, char *lock);
int   is_away_key(int user_number, char *lock);
int   is_private_key(int user_number, char *lock);
char *wrap_text_line(char *str);
void  trim_last_word(char *str, int ncut);
char *find_online_user(char *str, char *app, char see_invisible);
char *find_account(char *str);
char *parse_user_id(char *str, int *pos, char *app, char see_invisible, char online);
void  notify_sysops(char *str);
int   save_user_state(struct fu_user *ptr, struct user *usp, int message_number);
void  restore_user_state(struct fu_user *ptr, int message_number);
int   handle_logon(void);
void  list_commands(void);
void  list_pictures(int tomenu, char showkey);
void  format_command_record(int command_number, char *buf);
void  reset_command(int command_number);
void  show_command(int command_number);
int   read_command_number(int lo, int hi);
int   read_picture_name(int prompt_message);
int   handle_input(void);
void  handle_status(void);
int   find_command(char *str);
char *expand_command_name(char *str);
void  show_command_help(int command_number);
void  show_command_menu(int menu, int showkey);
void  set_audit_display(void);
void  show_large_digits(char *digits, int message_number, int ndigs);
void  show_user_keys(void);
void  show_user_password(char *userid);
char  list_keyring(char *keylst);
int   show_user_file(char *path, char *desc, char *userid, char conf, int ftype);
int   show_user_picture(char *userid, char *picnam);
char *format_byte_count(long byte_count);
char  start_directory_list(char *path);
char *format_directory_entry(struct fu_user *ptr);
void  suspend_user(char *userid, char *rsn, int days, char perm);
char  user_is_suspended(struct fu_user *ptr, int *datp, int *timp);
char  start_recent_callers(char *arg);
int   dispatch_global_command(int command_number);
void  forward_page(char *userid, char *txt);
int   fuglob(void);
int   handle_logoff(void);
void  handle_hangup(void);
void  handle_midnight(void);
void  handle_delete_account(char *userid);
void  handle_shutdown(void);

/* FUEDIT.C */
#ifndef FUEDIT_C
extern char command_template[240];  /* Field definitions for the command editor */
extern char command_answer_format[155];  /* Initial values for the command editor */
extern char color_template[4224];  /* Field definitions for the color editor */
extern char color_answer_format[519];  /* Initial values for the color editor */
extern char picture_template[97];  /* Field definitions for the picture editor */
extern char picture_answer_format[55];  /* Initial values for the picture editor */
extern char modules_template[156];  /* Field definitions for the modules editor */
extern char modules_answer_format[201];  /* Initial values for the modules editor */
extern char switches_template[482];  /* Field definitions for the switches editor */
extern char switches_answer_format[411];  /* Initial values for the switches editor */
extern char comment_template[48];  /* Field definitions for the comment editor */
extern char preferences_template[365];  /* Field definitions for the preferences editor */
extern char preferences_answer_format[156];  /* Initial values for the preferences editor */
extern char macros_template[319];  /* Field definitions for the macros editor */
extern char macros_answer_format[272];  /* Initial values for the macros editor */
extern char config_1_template[192];  /* Field definitions for the config 1 editor */
extern char config_1_answer_format[121];  /* Initial values for the config 1 editor */
extern char config_2_template[148];  /* Field definitions for the config 2 editor */
extern char config_2_answer_format[121];  /* Initial values for the config 2 editor */
extern char config_3_template[182];  /* Field definitions for the config 3 editor */
extern char config_3_answer_format[111];  /* Initial values for the config 3 editor */
extern char config_4_template[266];  /* Field definitions for the config 4 editor */
extern char config_4_answer_format[111];  /* Initial values for the config 4 editor */
extern char config_5_template[360];  /* Field definitions for the config 5 editor */
extern char config_5_answer_format[143];  /* Initial values for the config 5 editor */
extern char config_6_template[278];  /* Field definitions for the config 6 editor */
extern char config_6_answer_format[121];  /* Initial values for the config 6 editor */
extern char edited_nickname[50];
extern char edited_tagline[50];
extern char edited_page_mode[7];
extern char edited_password[10];
extern char edited_logon_message[75];
extern char edited_logoff_message[75];
#endif
char validate_number_range(long lo, long hi, char *answer);
void edit_command(int message_number, int answer_mode);
int  validate_command(int field_number, char *answer);
void finish_command(int save);
void edit_key_colors(int message_number, int answer_mode);
int  validate_key_colors(int field_number, char *answer);
void finish_key_colors(int save);
void edit_picture(int message_number, int answer_mode);
int  validate_picture(int field_number, char *answer);
void finish_picture(int save);
void edit_no_pull_modules(int message_number, int answer_mode);
int  validate_no_pull_modules(int field_number, char *answer);
void finish_no_pull_modules(int save);
void edit_auto_busy_modules(int message_number, int answer_mode);
int  validate_auto_busy_modules(int field_number, char *answer);
void finish_auto_busy_modules(int save);
void edit_auto_invisible_modules(int message_number, int answer_mode);
int  validate_auto_invisible_modules(int field_number, char *answer);
void finish_auto_invisible_modules(int save);
void edit_no_go_modules(int message_number, int answer_mode);
int  validate_no_go_modules(int field_number, char *answer);
void finish_no_go_modules(int save);
void edit_module_switches(int message_number, int answer_mode);
int  validate_module_switches(int field_number, char *answer);
void finish_module_switches(int save);
void edit_audit_comment(int message_number, int answer_mode, char *ansbuf);
int  validate_audit_comment(int field_number, char *answer);
void finish_audit_comment(int save);
void write_audit_comment(char *line1, char *line2);
char edit_preferences(int message_number, char *userid, char set_password, char *ansbuf);
int  validate_preferences(int field_number, char *answer);
void finish_preferences(int save);
void edit_macros(int message_number, int answer_mode, char *ansbuf);
int  validate_macros(int field_number, char *answer);
void finish_macros(int save);
void edit_config_page_1(int message_number, int answer_mode);
int  validate_config_page_1(int field_number, char *answer);
void finish_config_page_1(int save);
void edit_config_page_2(int message_number, int answer_mode);
int  validate_config_page_2(int field_number, char *answer);
void finish_config_page_2(int save);
void edit_config_page_3(int message_number, int answer_mode);
int  validate_config_page_3(int field_number, char *answer);
void finish_config_page_3(int save);
void edit_config_page_4(int message_number, int answer_mode);
int  validate_config_page_4(int field_number, char *answer);
void finish_config_page_4(int save);
void edit_config_page_5(int message_number, int answer_mode);
int  validate_config_page_5(int field_number, char *answer);
void finish_config_page_5(int save);
void edit_config_page_6(int message_number, int answer_mode);
int  validate_config_page_6(int field_number, char *answer);
void finish_config_page_6(int save);
int  finish_file_edit(int save);

/* FUGRAM.C */
#ifndef FUGRAM_C
extern char *fugram_status_names[3];
extern int (*address_fixer)(char *, char *);
extern char address_buffer[256];  /* Working copy of the destination address */
extern char address_fix_status;
#endif
char  is_network_address(char *adr);
void  find_address_fixer(void);
char *shared_editor_buffer(char *owner);
char  can_start_editor(int user_number);
char  edit_repeated_command(char *userid, char *txt);
int   finish_repeated_command(int save);
char *email_editor_buffer(char *owner);
char  edit_email(char *from, char *to, char *txt, char *topic, char flags);
int   finish_email(int save);
char  send_email(char *from, char *to, char *txt, char *topic, char flags);
char  can_receive_fugram(char *userid, int flags);
char *fugram_editor_buffer(char *owner);
char  edit_fugram(char *from, char *to, char *txt, char *topic, char flags);
int   finish_fugram(int save);
char  send_fugram(char *from, char *to, char *txt, char *topic, char flags);
void  list_fugrams(char *userid, char key_number, char ascend);
char  first_fugram(char *userid, char key_number);
char  last_fugram(char *userid, char key_number);
char  first_new_fugram(char *userid);
char  next_fugram(long num, char *userid, char key_number);
char  previous_fugram(long num, char *userid, char key_number);
void  toggle_permanent_fugram(long num, char *userid);
char  delete_fugram(long num, char *userid);
char  read_fugram(long num, char *userid, char key_number);
char  reply_fugram(long num, char *userid, char key_number, char quote, char *from, char *topic,
                   int message_number);  /* Entry in the message catalog */
char  reply_fugram_by_email(long num, char *userid, char key_number, char quote, char *from,
                            char *topic, int message_number);
char  copy_fugram(long num, char *userid, char key_number, char *to, char fwd);
char  copy_fugram_to_email(long num, char *userid, char key_number, char *to, char fwd);
int   received_fugram_menu(char *userid, char key_number);
int   received_fugram_actions(char *userid, char key_number);
int   sent_fugram_menu(char *userid, char key_number);
int   sent_fugram_actions(char *userid, char key_number);
int   quote_fugram_prompt(char *userid, char key_number);
int   forward_fugram_prompt(char *userid, char key_number, int stt);
char *announcement_editor_buffer(char *owner);
char  edit_announcement(char *from, char *to);
int   finish_announcement(int save);
void  send_announcement(char *from, char *to, char *txt);
char  begin_audit_comment(void);
char  begin_preferences(char *userid, char set_password);
char  begin_macros(int message_number);

/* FURTKS.C */
#ifndef FURTKS_C
extern char *seed;
extern char  audit_filename[20];  /* Path of the audit log */
extern char *saved_editor_screen;  /* Screen to restore on leaving the editor */
#endif
void        pass_global_input(void);
char        user_in_modules(int user_number, char (*list)[25]);
void EXPORT furtkick_loadusers(void);
void EXPORT furtkick_saveusers(void);
void EXPORT furtkick_globalcmd(void);
void EXPORT furtkick_funotify(void);
void EXPORT furtkick_autobusy(void);
void EXPORT furtkick_autoinvis(void);
void EXPORT furtkick_autoafk(void);
void EXPORT furtkick_unbsyntfy(void);
void EXPORT furtkick_heartmon(void);
void        cycle_user_lists(int taskid);
void        cycle_file_displays(int taskid);
void        cycle_file_copies(int taskid);
void        set_logon_message(char *txt, char is_logoff);
void        notify_logon_logoff(struct fu_user *ptr, int message_number, char invis);
char        post_account_days(char *userid, int days);
char        check_transfer(struct usracc *acc, long amt, int days);
void        charge_surcharge(char *userid, char isdays);
void        refund_surcharge(char *userid, char isdays);
char        transfer_credits(char *from, char *to, long amt);
char        transfer_days(char *from, char *to, int amt);
int EXPORT  fu_thunk_setup(struct fu_host_thunk *thk, void *from, void *to, char *desc);
int         track_channel_activity(int chan);
void        capture_audit_entry(char *summry, char *detail, char *p1, char *p2, char *p3);
void        fulog();
void        set_audit_filename(void);
void        inject_command(void);
void        relog_user(int user_number);
void        hangup_user(int user_number);
int         prepare_account_delete(char *userid);
void        delete_account_now(void);
char        chkact(char *regno, char *code);

/* FUTVAR.C */
#ifndef FUTVAR_C
extern char *month_names[12];  /* Month labels for date output */
extern char *day_names[7];
extern char *tsys;
extern char *tbsy;
extern char *tinv;
extern char *tafk;
#endif
void  register_text_variables(void);
char *format_time(struct time *tim);
char *weekday_name(int day);
char *format_long_date(struct date *dat);
char *format_short_date(struct date *dat);
int   birthday_age(char *bday);
int   color_index(char *name);
char *color_escape(char *fore, char *back);
char *user_key_color(int user_number);
void  order_menu_options(struct fu_menu_page *mnu);
char *user_location(int user_number);
char *tvar_fusi_hdfree(void);
char *tvar_fusi_hdfreeb(void);
char *tvar_fusi_upmem(void);
char *tvar_fusi_upmemb(void);
char *tvar_fusi_lowmem(void);
char *tvar_fusi_lowmemb(void);
char *tvar_fusi_totmem(void);
char *tvar_fusi_totmemb(void);
char *tvar_fusi_sysload(void);
char *tvar_fusi_numchan(void);
char *tvar_fusi_users(void);
char *tvar_fusi_invis(void);
char *tvar_fusi_busy(void);
char *tvar_fusi_chngrps(void);
char *tvar_fusi_tcredevr(void);
char *tvar_fusi_tcredtdy(void);
char *tvar_fusi_fcredevr(void);
char *tvar_fusi_fcredtdy(void);
char *tvar_fusi_pcredevr(void);
char *tvar_fusi_pcredtdy(void);
char *tvar_fusi_ucredtdy(void);
char *tvar_fusi_hourstdy(void);
char *tvar_fusi_crdperhr(void);
char *tvar_fusi_callstdy(void);
char *tvar_fusi_newtdy(void);
char *tvar_fusi_callsmnth(void);
char *tvar_fusi_uptdy(void);
char *tvar_fusi_dltdy(void);
char *tvar_fusi_x25kps(void);
char *tvar_fusi_x25mbs(void);
char *tvar_fusi_glohndlr(void);
char *tvar_fusi_vnum(void);
char *tvar_fusi_lastmcu(void);
char *tvar_at_time(void);
char *tvar_at_date(void);
char *tvar_at_location(void);
char *tvar_at_locshort(void);
char *tvar_at_line1(void);
char *tvar_at_line2(void);
char *tvar_fu_fromuser(void);
char *tvar_fu_time(void);
char *tvar_fu_daytoday(void);
char *tvar_fu_date(void);
char *tvar_fu_lastcmd(void);
char *tvar_fu_killansi(void);
char *tvar_fu_avgage(void);
char *tvar_fu_avgage2(void);
char *tvar_fu_lastline(void);
char *tvar_fu_dmsgwhsp(void);
char *tvar_fu_invisible(void);
char *tvar_fu_visible(void);
char *tvar_fu_invtoggle(void);
char *tvar_fu_cmd(void);
char *tvar_fu_cmd37_1(void);
char *tvar_fu_cmd37_2(void);
char *tvar_fu_cmd38_1(void);
char *tvar_fu_cmd38_2(void);
char *tvar_fu_cmd60_1(void);
char *tvar_fu_cmd60_2(void);
char *tvar_fu_cmd62_1(void);
char *tvar_fu_cmd62_2(void);
char *tvar_fu_cmd99_1(void);
char *tvar_fu_cmd99_2(void);
char *tvar_fu_cmd107_1(void);
char *tvar_fu_cmd107_2(void);
char *tvar_pause_fu(void);
char *tvar_unpause_fu(void);
char *tvar_unpause_fuo(void);
char *tvar_fuu_seeya(void);
char *tvar_fuo_seeya(void);
char *tvar_fuo_setfuo(void);
char *tvar_fuo_uid(void);
char *tvar_fuo_nickname(void);
char *tvar_fuo_dullnick(void);
char *tvar_fuo_tagline(void);
char *tvar_fuo_dulltag(void);
char *tvar_fuo_realname(void);
char *tvar_fuo_password(void);
char *tvar_fuo_phone(void);
char *tvar_fuo_company(void);
char *tvar_fuo_address2(void);
char *tvar_fuo_address3(void);
char *tvar_fuo_citystate(void);
char *tvar_fuo_address4(void);
char *tvar_fuo_class(void);
char *tvar_fuo_classy(void);
char *tvar_fuo_daysleft(void);
char *tvar_fuo_age(void);
char *tvar_fuo_dob(void);
char *tvar_fuo_sex(void);
char *tvar_fuo_lasttime(void);
char *tvar_fuo_lastdate(void);
char *tvar_fuo_credate(void);
char *tvar_fuo_systype(void);
char *tvar_fuo_credits(void);
char *tvar_fuo_location(void);
char *tvar_fuo_chanhex(void);
char *tvar_fuo_chandec(void);
char *tvar_fuo_flags(void);
char *tvar_fuo_longflags(void);
char *tvar_fuo_baud(void);
char *tvar_fuo_time4call(void);
char *tvar_fuo_time2day(void);
char *tvar_fuo_tleft4call(void);
char *tvar_fuo_tleft2day(void);
char *tvar_fuo_fususp(void);
char *tvar_fuo_haspmkey(void);
char *tvar_fuo_hasomkey(void);
char *tvar_fuo_protected(void);
char *tvar_fuo_gcommsusp(void);
char *tvar_fuo_tag4kill(void);
char *tvar_fuo_repageid(void);
char *tvar_fuo_afk(void);
char *tvar_fuu_setfuu(void);
char *tvar_fuu_nickname(void);
char *tvar_fuu_dullnick(void);
char *tvar_fuu_tagline(void);
char *tvar_fuu_dulltag(void);
char *tvar_fuu_password(void);
char *tvar_fuu_citystate(void);
char *tvar_fuu_address4(void);
char *tvar_fuu_classy(void);
char *tvar_fuu_age(void);
char *tvar_fuu_dob(void);
char *tvar_fuu_lasttime(void);
char *tvar_fuu_location(void);
char *tvar_fuu_chanhex(void);
char *tvar_fuu_chandec(void);
char *tvar_fuu_flags(void);
char *tvar_fuu_longflags(void);
char *tvar_fuu_tleft4call(void);
char *tvar_fuu_tleft2day(void);
char *tvar_fuu_fususp(void);
char *tvar_fuu_haspmkey(void);
char *tvar_fuu_hasomkey(void);
char *tvar_fuu_protected(void);
char *tvar_fuu_gcommsusp(void);
char *tvar_fuu_tag4kill(void);
char *tvar_fuu_repageid(void);
char *tvar_fuu_afk(void);
char *tvar_fuo_keycolor(void);
char *tvar_fuu_keycolor(void);
char *tvar_fur_usercolor(void);
char *tvar_fur_uid(void);
char *tvar_fur_class(void);
char *tvar_fur_lon_time(void);
char *tvar_fur_lon_date(void);
char *tvar_fur_lof_time(void);
char *tvar_fur_lof_date(void);
char *tvar_fur_mins_on(void);
#endif
