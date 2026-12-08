/* dwl config.h - Hyprland Aesthetic & Monocraft Font Setup */
#include <X11/XF86keysym.h>

#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }

/* Appearance */
static const int sloppyfocus               = 0;  /* 0 means click to focus */
static const int bypass_surface_visibility = 0;
static const unsigned int borderpx         = 1;  /* 1px subtle borders */
static const unsigned int gappx            = 8;  /* 8px Swiss-Terminal grid window gaps */
static const int showbar                   = 1;
static const int topbar                    = 1;
static const char *fonts[]                 = {"Terminess Nerd Font:size=10", "Terminess Nerd Font Mono:size=10", "Noto Sans Mono CJK SC:size=10", "monospace:size=10"};

static const float rootcolor[]             = COLOR(0x000000ff);
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f};

static uint32_t colors[][3]                = {
	/*               fg          bg          border    */
	[SchemeNorm] = { 0xccccccff, 0x000000ff, 0x333333ff }, /* Inactive: #333333 */
	[SchemeSel]  = { 0xffffffff, 0x111111ff, 0x666666ff }, /* Active:   #666666 */
	[SchemeUrg]  = { 0xffffffff, 0x000000ff, 0xff0000ff },
};

/* Tagging - 9 Workspaces */
static char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static int log_level = WLR_ERROR;

static const Rule rules[] = {
	{ "Gimp",          NULL,       0,            1,           -1 },
	{ "foot-keybinds", NULL,       0,            1,           -1 },
};

static const Layout layouts[] = {
	{ "[]=",      tile },
	{ "><>",      NULL },
	{ "[M]",      monocle },
};

static const MonitorRule monrules[] = {
	{ NULL,       0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
};

static const struct xkb_rule_names xkb_rules = {
	.options = NULL,
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;

static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 0;
static const int left_handed = 0;
static const int middle_button_emulation = 0;

static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;
static const enum libinput_config_tap_button_map tap_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,SKEY,TAG) \
	{ MODKEY,                    KEY,  view,       {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,  toggleview, {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,  tagandview, {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, KEY, toggletag, {.ui = 1 << TAG} }

#define CHVT(n) { WLR_MODIFIER_CTRL | WLR_MODIFIER_ALT,XKB_KEY_XF86Switch_VT_##n, chvt, {.ui = (n)} }

static const Key keys[] = {
	/* App Launchers & Utilities */
	{ MODKEY,                    XKB_KEY_d,          spawn,          {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "toggle", "launcher", NULL}} },
	{ MODKEY,                    XKB_KEY_Return,     spawn,          {.v = (const char*[]){"foot", NULL}} },
	{ MODKEY,                    XKB_KEY_t,          spawn,          {.v = (const char*[]){"foot", NULL}} },
	{ MODKEY,                    XKB_KEY_b,          spawn,          {.v = (const char*[]){"zen-browser", NULL}} },
	{ MODKEY,                    XKB_KEY_q,          killclient,     {0} },
	{ MODKEY,                    XKB_KEY_l,          spawn,          {.v = (const char*[]){"hyprlock", NULL}} },
	{ MODKEY,                    XKB_KEY_space,      spawn,          {.v = (const char*[]){"toggle-im", NULL}} },
	{ MODKEY,                    XKB_KEY_v,          spawn,          {.v = (const char*[]){"bash", "-c", "cliphist list | /home/truonglangquan/.local/bin/idk-shellctl dmenu --prompt 'clip> ' | cliphist decode | wl-copy", NULL}} },
	{ 0,                         XKB_KEY_Print,      spawn,          {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "screenshot", "--region", NULL}} },
	{ MODKEY,                    XKB_KEY_F1,         spawn,          {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "toggle", "help", NULL}} },

	/* idk-shell Control Center */
	{ MODKEY,                    XKB_KEY_n,          spawn,          {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "toggle", "drawer", NULL}} },
	{ MODKEY,                    XKB_KEY_m,          spawn,          {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "toggle", "tools", NULL}} },

	/* Hardware Audio & Brightness Controls with idk-shell OSD */
	{ MODKEY,                    XKB_KEY_F5,              spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "brightness", "down", "5", NULL}} },
	{ MODKEY,                    XKB_KEY_F6,              spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "brightness", "up", "5", NULL}} },
	{ 0,                         XF86XK_AudioMute,        spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "volume", "mute", NULL}} },
	{ 0,                         XF86XK_AudioLowerVolume, spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "volume", "down", "5", NULL}} },
	{ 0,                         XF86XK_AudioRaiseVolume, spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "volume", "up", "5", NULL}} },
	{ 0,                         XF86XK_MonBrightnessDown,spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "brightness", "down", "5", NULL}} },
	{ 0,                         XF86XK_MonBrightnessUp,  spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "brightness", "up", "5", NULL}} },
	{ 0,                         XF86XK_AudioMicMute,     spawn,     {.v = (const char*[]){"wpctl", "set-mute", "@DEFAULT_AUDIO_SOURCE@", "toggle", NULL}} },
	{ 0,                         XF86XK_Display,          spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/project-display", NULL}} },
	{ MODKEY,                    XKB_KEY_Escape,          spawn,     {.v = (const char*[]){"/home/truonglangquan/.local/bin/idk-shellctl", "toggle", "power", NULL}} },

	/* Top Bar Toggle */
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_B,          togglebar,      {0} },

	/* Master Area Ratio & Count Adjustment */
	{ MODKEY,                    XKB_KEY_h,          setmfact,       {.f = -0.05f} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_L,          setmfact,       {.f = +0.05f} },
	{ MODKEY,                    XKB_KEY_i,          incnmaster,     {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_I,          incnmaster,     {.i = -1} },

	/* Focus Navigation */
	{ MODKEY,                    XKB_KEY_j,          focusstack,     {.i = +1} },
	{ MODKEY,                    XKB_KEY_k,          focusstack,     {.i = -1} },
	{ MODKEY,                    XKB_KEY_Down,       focusstack,     {.i = +1} },
	{ MODKEY,                    XKB_KEY_Up,         focusstack,     {.i = -1} },

	/* Window Tiling & Floating Toggles */
	{ MODKEY,                    XKB_KEY_s,          tileall,        {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_space,      togglefloating, {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_T,          setlayout,      {.v = &layouts[0]} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_F,          setlayout,      {.v = &layouts[1]} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_M,          setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                    XKB_KEY_f,          togglefullscreen, {0} },

	/* Change Application Position (Tiling Stack Swap) */
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_j,          movestack,      {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_k,          movestack,      {.i = -1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Down,       movestack,      {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Up,         movestack,      {.i = -1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Return,     zoom,           {0} },

	/* Move Application to Next / Prev Workspace & Follow Focus (Super + Ctrl + Shift + l/h & Arrows) */
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_Right,    shifttag, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_Left,     shifttag, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_KP_Right, shifttag, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_KP_Left,  shifttag, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_l,        shifttag, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_h,        shifttag, {.i = -1} },

	/* Move Application to Next / Prev Workspace & Follow Focus (Super + Shift + l/h & Arrows) */
	{ MODKEY|WLR_MODIFIER_SHIFT,                   XKB_KEY_Right,    shifttag, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                   XKB_KEY_Left,     shifttag, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                   XKB_KEY_KP_Right, shifttag, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                   XKB_KEY_KP_Left,  shifttag, {.i = -1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                   XKB_KEY_l,        shifttag, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                   XKB_KEY_h,        shifttag, {.i = -1} },

	/* Workspace View Cycling (Super + Ctrl + Arrows) */
	{ MODKEY|WLR_MODIFIER_CTRL,                    XKB_KEY_Right,    shiftview, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL,                    XKB_KEY_Left,     shiftview, {.i = -1} },

	/* Change Window Size via Keyboard (Arrow Keys + Vim h/j/k/l) */
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_Left,       resizekeyboard, {.i = 1} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_Right,      resizekeyboard, {.i = 2} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_Up,         resizekeyboard, {.i = 3} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_Down,       resizekeyboard, {.i = 4} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_h,          resizekeyboard, {.i = 1} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_l,          resizekeyboard, {.i = 2} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_k,          resizekeyboard, {.i = 3} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_j,          resizekeyboard, {.i = 4} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_r,          resetcfact,     {0} },
	{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_0,          resetcfact,     {0} },

	/* Tiling Window Height Adjustment (Super + Ctrl + Up/Down/k/j/r/0) */
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_Up,         setcfact,       {.f = -0.1f} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_Down,       setcfact,       {.f = +0.1f} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_k,          setcfact,       {.f = -0.1f} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_j,          setcfact,       {.f = +0.1f} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_r,          resetcfact,     {0} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_0,          resetcfact,     {0} },

	/* Workspace Tag Cycling & Tag Views */
	{ MODKEY,                    XKB_KEY_Tab,        view,           {0} },
	{ MODKEY,                    XKB_KEY_0,          view,           {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_parenright, tag,            {.ui = ~0} },

	/* Monitor Navigation & Window Moving Across Monitors */
	{ MODKEY,                    XKB_KEY_comma,      focusmon,       {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    XKB_KEY_period,     focusmon,       {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_less,       tagmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_greater,    tagmon,         {.i = WLR_DIRECTION_RIGHT} },

	TAGKEYS(          XKB_KEY_1, XKB_KEY_exclam,       0),
	TAGKEYS(          XKB_KEY_2, XKB_KEY_at,           1),
	TAGKEYS(          XKB_KEY_3, XKB_KEY_numbersign,   2),
	TAGKEYS(          XKB_KEY_4, XKB_KEY_dollar,       3),
	TAGKEYS(          XKB_KEY_5, XKB_KEY_percent,      4),
	TAGKEYS(          XKB_KEY_6, XKB_KEY_asciicircum,  5),
	TAGKEYS(          XKB_KEY_7, XKB_KEY_ampersand,    6),
	TAGKEYS(          XKB_KEY_8, XKB_KEY_asterisk,     7),
	TAGKEYS(          XKB_KEY_9, XKB_KEY_parenleft,    8),

	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),

	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Q,          quit,           {0} },
};

static const Button buttons[] = {
	{ ClkTagBar,   0,       BTN_LEFT,   view,           {0} },
	{ ClkTagBar,   0,       BTN_RIGHT,  toggleview,     {0} },
	{ ClkTagBar,   MODKEY,  BTN_LEFT,   tag,            {0} },
	{ ClkTagBar,   MODKEY,  BTN_RIGHT,  toggletag,      {0} },
	{ ClkStatus,   0,       BTN_LEFT,   spawn,          {.v = (const char*[]){"toggle-wlogout", NULL}} },
	{ ClkClient,   MODKEY,  BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY,  BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY,  BTN_RIGHT,  moveresize,     {.ui = CurResize} },
};
