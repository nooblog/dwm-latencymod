#include <X11/XF86keysym.h>
/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 0;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]          = { "JetBrainsMono Nerd Font:size=12" };
static const char col_bg_hard[]     = "#1d2021"; /* Основной фон (bg0_h) */
static const char col_bg_alt[]      = "#3c3836"; /* Фон активного тега/окна (bg1) */
static const char col_fg_norm[]     = "#ebdbb2"; /* Светлый шрифт (fg1) */
static const char col_fg_sel[]      = "#f9f5d7"; /* Более яркий шрифт для акцента (fg0) */
static const char col_border_norm[] = "#282828"; /* Граница неактивного окна */
static const char col_border_sel[]  = "#504945"; /* Граница активного окна (мягкий серый) */

static const char *colors[][3]      = {
    /* fg            bg            border      */
    [SchemeNorm] = { col_fg_norm,  col_bg_hard,  col_border_norm },
    [SchemeSel]  = { col_fg_sel,   col_bg_alt,   col_border_sel  },
};

/* tagging */
static const char *tags[] = { "term", "www", "icq", "steam", "etc" };

static const Rule rules[] = {
	/* xprop monitor window class      instance    title       tags mask     isfloating   monitor */
	{ "Chromium",          NULL,       NULL,       1 << 1,       0,           -1 },
	{ "TelegramDesktop",   NULL,       NULL,       1 << 2,       0,           -1 },
	{ "discord",           NULL,       NULL,       1 << 2,       0,           -1 },
	{ "steam",             NULL,       NULL,       1 << 3,       0,           -1 },
	{ "dev.zed.Zed",       NULL,       NULL,       1 << 4,       0,           -1 },
	{ "Pcmanfm",           NULL,       NULL,       1 << 4,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 360;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *rofiwin[] = { "rofi", "-show", "window", "-show-icons", NULL };
static const char *roficmd[] = { "rofi", "-show", "drun", "-show-icons", NULL };
static const char *screenshotcmd[] = { "sh", "-c", "maim -s | xclip -selection clipboard -t image/png", NULL };
static const char *termcmd[]  = { "st", NULL };
static const char *upvol[]   = { "/usr/bin/wpctl", "set-volume", "@DEFAULT_AUDIO_SINK@", "5%+",      NULL };
static const char *downvol[] = { "/usr/bin/wpctl", "set-volume", "@DEFAULT_AUDIO_SINK@", "5%-",      NULL };

static const Key keys[] = {
/* modifier                     key              function        argument */
    // Запуск программ
    { MODKEY,                       XK_d,            spawn,          {.v = roficmd } },
    { MODKEY,                       XK_Return,       spawn,          {.v = termcmd } },
    { Mod1Mask,                     XK_Tab,          spawn,          {.v = rofiwin } },
    { 0,                            XK_Print,        spawn,          {.v = screenshotcmd } },

    // Управление окнами
    { MODKEY,                       XK_q,            killclient,     {0} }, // Намного удобнее, чем Shift+C
    { MODKEY,                       XK_b,            togglebar,      {0} },
    { MODKEY,                       XK_j,            focusstack,     {.i = +1 } },
    { MODKEY,                       XK_k,            focusstack,     {.i = -1 } },
    { MODKEY,                       XK_i,            incnmaster,     {.i = +1 } },
    { MODKEY,                       XK_h,            setmfact,       {.f = -0.05} },
    { MODKEY,                       XK_l,            setmfact,       {.f = +0.05} },
    { MODKEY|ShiftMask,             XK_Return,       zoom,           {0} }, // Перенес zoom на Shift+Enter

    // Теги и навигация
    // { MODKEY,                    XK_Tab,          view,           {0} }, // Закомментировал, чтобы не мешать Alt+Tab
    { MODKEY,                       XK_space,        setlayout,      {0} },
    { MODKEY|ShiftMask,             XK_space,        togglefloating, {0} },
    { MODKEY,                       XK_f,            setlayout,      {.v = &layouts[1]} }, // Fullscreen режим

    // Управление мониторами
    { MODKEY,                       XK_comma,        focusmon,       {.i = -1 } },
    { MODKEY,                       XK_period,       focusmon,       {.i = +1 } },
    { MODKEY|ShiftMask,             XK_comma,        tagmon,         {.i = -1 } },
    { MODKEY|ShiftMask,             XK_period,       tagmon,         {.i = +1 } },

    // Громкость
    { 0, XF86XK_AudioLowerVolume,                    spawn,          {.v = downvol } },
    { 0, XF86XK_AudioRaiseVolume,                    spawn,          {.v = upvol   } },

    // Выход (теперь на Shift + Alt + Q, чтобы не нажать случайно)
    { MODKEY|ControlMask|ShiftMask, XK_q,            quit,           {0} },

    TAGKEYS(                        XK_1,                            0)
    TAGKEYS(                        XK_2,                            1)
    TAGKEYS(                        XK_3,                            2)
    TAGKEYS(                        XK_4,                            3)
    TAGKEYS(                        XK_5,                            4)
    TAGKEYS(                        XK_6,                            5)
    TAGKEYS(                        XK_7,                            6)
    TAGKEYS(                        XK_8,                            7)
    TAGKEYS(                        XK_9,                            8)
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button1,        spawn,          {.v = roficmd } }, /* ЛКМ по заголовку — запуск Rofi */
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },             /* СКМ по заголовку — перенос в мастер-стек */
	{ ClkWinTitle,          0,              Button3,        killclient,     {0} },             /* ПКМ по заголовку — ЗАКРЫТЬ ОКНО */
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },             /* Mod+ЛКМ — перемещение окна мышью */
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },             /* Mod+СКМ — переключить плавающий режим */
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },             /* Mod+ПКМ — изменение размера окна мышью */
	{ ClkTagBar,            0,              Button1,        view,           {0} },             /* ЛКМ по тегу — перейти на него */
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },             /* ПКМ по тегу — добавить его к просмотру */
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },             /* Mod+ЛКМ по тегу — отправить окно на этот тег */
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },             /* Mod+ПКМ по тегу — отобразить окно на нескольких тегах */
};
