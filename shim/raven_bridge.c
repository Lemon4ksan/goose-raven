// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// shim/raven_bridge.c - C11 dynamic bridge between goose-raven (Goose)
// and oscar-soirey/Raven v0.3.0 (Vulkan/Metal/Null shared library).
//
// Compiles cleanly with `-std=c11 -Wall -Wextra -Werror` without requiring
// Raven headers or link libraries. Pass `-DGOOSE_RAVEN_ABI_CHECK -I<include>`
// via `tools/fetch_raven.py --verify-abi` to statically verify all 82 symbol
// signatures, struct layouts, and enum constants against `Raven.h`.

#ifndef _WIN32
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef COBJMACROS
#define COBJMACROS
#endif
#include <windows.h>
#include <wincodec.h>
#else
#include <dlfcn.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

#ifdef GOOSE_RAVEN_ABI_CHECK
#include <Raven.h>
#endif

#include "raven_shaders_spv.h"

// ============================================================================
// Goose <-> C ABI types (zero-padding layouts verified by _Static_assert)
// ============================================================================

typedef struct {
    const uint8_t *data;
    int64_t        len;
} GrBytesRo;

typedef struct {
    uint8_t *data;
    int64_t  len;
} GrBytesRw;

typedef struct {
    uint32_t kind;
    uint32_t flags;
    float    x;
    float    y;
    float    w;
    float    h;
    float    p0;
    float    p1;
    uint32_t rgba;
    uint32_t resource_id;
    uint32_t text_start;
    uint32_t text_len;
} GrDisplayCmd;

_Static_assert(sizeof(GrDisplayCmd) == 48, "GrDisplayCmd must match 48-byte Goose layout");
_Static_assert(offsetof(GrDisplayCmd, kind) == 0, "GrDisplayCmd.kind offset");
_Static_assert(offsetof(GrDisplayCmd, flags) == 4, "GrDisplayCmd.flags offset");
_Static_assert(offsetof(GrDisplayCmd, x) == 8, "GrDisplayCmd.x offset");
_Static_assert(offsetof(GrDisplayCmd, y) == 12, "GrDisplayCmd.y offset");
_Static_assert(offsetof(GrDisplayCmd, w) == 16, "GrDisplayCmd.w offset");
_Static_assert(offsetof(GrDisplayCmd, h) == 20, "GrDisplayCmd.h offset");
_Static_assert(offsetof(GrDisplayCmd, p0) == 24, "GrDisplayCmd.p0 offset");
_Static_assert(offsetof(GrDisplayCmd, p1) == 28, "GrDisplayCmd.p1 offset");
_Static_assert(offsetof(GrDisplayCmd, rgba) == 32, "GrDisplayCmd.rgba offset");
_Static_assert(offsetof(GrDisplayCmd, resource_id) == 36, "GrDisplayCmd.resource_id offset");
_Static_assert(offsetof(GrDisplayCmd, text_start) == 40, "GrDisplayCmd.text_start offset");
_Static_assert(offsetof(GrDisplayCmd, text_len) == 44, "GrDisplayCmd.text_len offset");

typedef struct {
    const GrDisplayCmd *data;
    int64_t                len;
} GrCmdsRo;

typedef struct {
    uint32_t kind;
    uint32_t window_handle;
    float    x;
    float    y;
    float    dx;
    float    dy;
    uint32_t key_or_button;
    uint32_t modifiers;
    uint32_t codepoint;
    int32_t  clicks_or_flags;
} GrGfxEvent;

_Static_assert(sizeof(GrGfxEvent) == 40, "GrGfxEvent must match 40-byte Goose layout");
_Static_assert(offsetof(GrGfxEvent, kind) == 0, "GrGfxEvent.kind offset");
_Static_assert(offsetof(GrGfxEvent, window_handle) == 4, "GrGfxEvent.window_handle offset");
_Static_assert(offsetof(GrGfxEvent, clicks_or_flags) == 36, "GrGfxEvent.clicks_or_flags offset");

typedef struct {
    uint32_t phase;
    uint32_t window_handle;
    int32_t  finger_id;
    float    x;
    float    y;
    float    pressure;
    float    width;
    float    height;
    int32_t  count;
    uint32_t modifiers;
} GrGfxTouchEvent;

_Static_assert(sizeof(GrGfxTouchEvent) == 40, "GrGfxTouchEvent must match 40-byte Goose layout");
_Static_assert(offsetof(GrGfxTouchEvent, finger_id) == 8, "GrGfxTouchEvent.finger_id offset");
_Static_assert(offsetof(GrGfxTouchEvent, modifiers) == 36, "GrGfxTouchEvent.modifiers offset");

typedef struct {
    uint32_t phase;
    uint32_t kind;
    uint32_t device;
    uint32_t window_handle;
    float    x;
    float    y;
    float    scale;
    float    scale_delta;
    float    pan_x;
    float    pan_y;
    float    total_x;
    float    total_y;
    float    rotation;
    float    rotation_delta;
    int32_t  fingers;
    int32_t  cancelled;
} GrGfxGestureEvent;

_Static_assert(sizeof(GrGfxGestureEvent) == 64, "GrGfxGestureEvent must match 64-byte Goose layout");
_Static_assert(offsetof(GrGfxGestureEvent, scale) == 24, "GrGfxGestureEvent.scale offset");
_Static_assert(offsetof(GrGfxGestureEvent, cancelled) == 60, "GrGfxGestureEvent.cancelled offset");

// DisplayCmd kinds matching display_list.goose.
enum {
    GR_CMD_RECT           = 1,
    GR_CMD_RECT_OUTLINE   = 2,
    GR_CMD_SHADOW         = 3,
    GR_CMD_LINE           = 4,
    GR_CMD_CIRCLE         = 5,
    GR_CMD_TEXT           = 6,
    GR_CMD_IMAGE          = 7,
    GR_CMD_GLASS          = 8,
    GR_CMD_PUSH_CLIP      = 9,
    GR_CMD_POP_CLIP       = 10,
    GR_CMD_PUSH_TRANSFORM = 11,
    GR_CMD_POP_TRANSFORM  = 12,
    GR_CMD_PUSH_LAYER     = 13,
    GR_CMD_POP_LAYER      = 14,
    GR_CMD_GRADIENT           = 15,
    GR_CMD_INSET_SHADOW       = 16,
    GR_CMD_IMAGE_SUBRECT      = 17,
    GR_CMD_PUSH_CLIP_PATH     = 18,
    GR_CMD_MASK_CONTENT_SPLIT = 19
};

enum {
    GR_DL_FLAG_FIXED            = 1u,
    GR_DL_FLAG_RADII4           = 2u,
    GR_DL_FLAG_GRAD_RADIAL      = 4u,
    GR_DL_FLAG_GRAD_REPEATING   = 8u,
    GR_DL_FLAG_GRAD_RADIAL_GEOM = 16u,
    GR_DL_FLAG_SHADOW_CUTOUT    = 4u,
    GR_DL_FLAG_RADII8           = 32u,
    GR_DL_FLAG_GRAD_CONIC       = 64u,
    GR_DL_FLAG_LAYER_MODE_MASK  = 0xFF00u
};

enum {
    GR_LAYER_MODE_OPACITY      = 0u,
    GR_LAYER_MODE_BLUR         = 1u,
    GR_LAYER_MODE_COLOR_MATRIX = 2u,
    GR_LAYER_MODE_BACKDROP     = 3u,
    GR_LAYER_MODE_FILTER_CHAIN = 4u,
    GR_LAYER_MODE_BLEND        = 5u,
    GR_LAYER_MODE_ALPHA_MASK   = 6u
};

enum {
    GR_CLIP_PATH_INSET        = 1u,
    GR_CLIP_PATH_CIRCLE       = 2u,
    GR_CLIP_PATH_ELLIPSE      = 3u,
    GR_CLIP_PATH_POLYGON      = 4u,
    GR_CLIP_FILL_NONZERO      = 0u,
    GR_CLIP_FILL_EVENODD      = 1u,
    GR_MAX_CLIP_POLYGON_VERTS = 32
};

enum {
    GR_BLEND_NORMAL      = 0,
    GR_BLEND_MULTIPLY    = 1,
    GR_BLEND_SCREEN      = 2,
    GR_BLEND_OVERLAY     = 3,
    GR_BLEND_DARKEN      = 4,
    GR_BLEND_LIGHTEN     = 5,
    GR_BLEND_COLOR_DODGE = 6,
    GR_BLEND_COLOR_BURN  = 7,
    GR_BLEND_HARD_LIGHT  = 8,
    GR_BLEND_SOFT_LIGHT  = 9,
    GR_BLEND_DIFFERENCE  = 10,
    GR_BLEND_EXCLUSION   = 11,
    GR_BLEND_HUE         = 12,
    GR_BLEND_SATURATION  = 13,
    GR_BLEND_COLOR       = 14,
    GR_BLEND_LUMINOSITY  = 15
};

enum {
    GR_FILTER_OP_BLUR        = 1u,
    GR_FILTER_OP_GRAYSCALE   = 2u,
    GR_FILTER_OP_BRIGHTNESS  = 3u,
    GR_FILTER_OP_CONTRAST    = 4u,
    GR_FILTER_OP_INVERT      = 5u,
    GR_FILTER_OP_SEPIA       = 6u,
    GR_FILTER_OP_SATURATE    = 7u,
    GR_FILTER_OP_HUE_ROTATE  = 8u,
    GR_FILTER_OP_OPACITY     = 9u,
    GR_FILTER_OP_DROP_SHADOW = 10u
};

// GfxError codes matching raven.goose.
enum {
    GR_GFX_OK                  = 0,
    GR_GFX_ERR_LIB_NOT_FOUND   = 1,
    GR_GFX_ERR_SYMBOL_MISSING  = 2,
    GR_GFX_ERR_ALREADY_INIT    = 3,
    GR_GFX_ERR_NOT_INIT        = 4,
    GR_GFX_ERR_INIT_FAILED     = 5,
    GR_GFX_ERR_WINDOW_FAILED   = 6,
    GR_GFX_ERR_LIMIT_EXCEEDED  = 7,
    GR_GFX_ERR_INVALID_ARG     = 8,
    GR_GFX_ERR_CAPTURE_FAILED  = 9
};

// GfxEventKind matching shell.goose.
enum {
    GR_EV_NONE        = 0,
    GR_EV_CLOSE       = 1,
    GR_EV_RESIZE      = 2,
    GR_EV_MOUSE_MOVE  = 3,
    GR_EV_MOUSE_DOWN  = 4,
    GR_EV_MOUSE_UP    = 5,
    GR_EV_MOUSE_WHEEL = 6,
    GR_EV_KEY_DOWN    = 7,
    GR_EV_KEY_UP      = 8,
    GR_EV_TEXT_INPUT   = 9,
    GR_EV_MOUSE_ENTER  = 10,
    GR_EV_MOUSE_LEAVE  = 11,
    GR_EV_FOCUS_GAINED = 12,
    GR_EV_FOCUS_LOST   = 13
};

enum {
    GR_TOUCH_EV_NONE   = 0,
    GR_TOUCH_EV_DOWN   = 1,
    GR_TOUCH_EV_MOVE   = 2,
    GR_TOUCH_EV_UP     = 3,
    GR_TOUCH_EV_CANCEL = 4
};

enum {
    GR_GESTURE_EV_NONE   = 0,
    GR_GESTURE_EV_BEGIN  = 1,
    GR_GESTURE_EV_UPDATE = 2,
    GR_GESTURE_EV_END    = 3
};

enum {
    GR_GESTURE_EV_KIND_NONE  = 0,
    GR_GESTURE_EV_KIND_PINCH = 1,
    GR_GESTURE_EV_KIND_SWIPE = 2
};

enum {
    GR_GESTURE_EV_DEV_NONE        = 0,
    GR_GESTURE_EV_DEV_TOUCHSCREEN = 1,
    GR_GESTURE_EV_DEV_TRACKPAD    = 2
};

// ============================================================================
// Pinned Raven v0.3.0 ABI mirror (verified by -DGOOSE_RAVEN_ABI_CHECK)
// ============================================================================

typedef uint32_t GrRid;
typedef uint32_t GrRuint;
typedef struct RPainter GrRPainter;

#define GR_R_FALSE      0
#define GR_R_TRUE       1
#define GR_R_INVALID_ID ((GrRid)-1)

enum {
    GR_R_BACKEND_DEFAULT = 0,
    GR_R_BACKEND_VULKAN  = 0x0001,
    GR_R_BACKEND_NULL    = 0x0002,
    GR_R_BACKEND_METAL   = 0x0005
};

enum {
    GR_R_WINDOW_SYSTEM_NONE  = 0x0090,
    GR_R_WINDOW_SYSTEM_WIN32 = 0x0091
};

enum {
    GR_R_WINDOW_DEFAULT       = 0,
    GR_R_WINDOW_HIDDEN        = (1 << 1),
    GR_R_WINDOW_CUSTOM_HEADER = (1 << 4)
};

enum {
    GR_R_CURSOR_ARROW       = 0x00B0,
    GR_R_CURSOR_IBEAM       = 0x00B1,
    GR_R_CURSOR_HAND        = 0x00B2,
    GR_R_CURSOR_CROSSHAIR   = 0x00B3,
    GR_R_CURSOR_RESIZE_H    = 0x00B4,
    GR_R_CURSOR_RESIZE_V    = 0x00B5,
    GR_R_CURSOR_RESIZE_NWSE = 0x00B6,
    GR_R_CURSOR_RESIZE_NESW = 0x00B7,
    GR_R_CURSOR_MOVE        = 0x00B8,
    GR_R_CURSOR_NOT_ALLOWED = 0x00B9,
    GR_R_CURSOR_NONE        = 0x00BA
};

enum {
    GR_R_TOUCH_DOWN   = 0x0490,
    GR_R_TOUCH_MOVE   = 0x0491,
    GR_R_TOUCH_UP     = 0x0492,
    GR_R_TOUCH_CANCEL = 0x0493
};

enum {
    GR_R_GESTURE_BEGIN  = 0x04B0,
    GR_R_GESTURE_UPDATE = 0x04B1,
    GR_R_GESTURE_END    = 0x04B2
};

enum {
    GR_R_GESTURE_PINCH = 0x04C0,
    GR_R_GESTURE_SWIPE = 0x04C1
};

enum {
    GR_R_GESTURE_DEVICE_TOUCHSCREEN = 0x04D0,
    GR_R_GESTURE_DEVICE_TRACKPAD    = 0x04D1
};

enum {
    GR_R_MOD_SHIFT = (1 << 0),
    GR_R_MOD_CTRL  = (1 << 1),
    GR_R_MOD_ALT   = (1 << 2),
    GR_R_MOD_SUPER = (1 << 3)
};

enum {
    GR_R_WIDGET_VBOX       = 0x0200,
    GR_R_WIDGET_HBOX       = 0x0201,
    GR_R_WIDGET_TEXT_INPUT = 0x0215,
    GR_R_WIDGET_CUSTOM     = 0x021F
};

enum {
    GR_R_FONT_REGULAR     = 0x0420,
    GR_R_FONT_BOLD        = 0x0421,
    GR_R_FONT_ITALIC      = 0x0422,
    GR_R_FONT_BOLD_ITALIC = 0x0423
};

enum {
    GR_R_EVENT_NONE          = 0x00C0,
    GR_R_EVENT_MOUSE_MOVE    = 0x00C1,
    GR_R_EVENT_MOUSE_DOWN    = 0x00C2,
    GR_R_EVENT_MOUSE_UP      = 0x00C3,
    GR_R_EVENT_MOUSE_WHEEL   = 0x00C4,
    GR_R_EVENT_MOUSE_ENTER   = 0x00C5,
    GR_R_EVENT_MOUSE_LEAVE   = 0x00C6,
    GR_R_EVENT_KEY_DOWN      = 0x00C7,
    GR_R_EVENT_KEY_UP        = 0x00C8,
    GR_R_EVENT_TEXT          = 0x00C9,
    GR_R_EVENT_FOCUS_GAINED  = 0x00CA,
    GR_R_EVENT_FOCUS_LOST    = 0x00CB
};

typedef struct {
    int         backend;
    const char *app_name;
    int         worker_threads;
    int         disable_render_thread;
    int         disable_vsync;
    int         enable_validation;
    int         headless;
    float       ui_scale;
} GrRInitDesc;

typedef struct {
    int        type;
    GrRid   window;
    GrRid   target;
    float      x, y;
    float      local_x, local_y;
    float      delta_x, delta_y;
    float      wheel_x, wheel_y;
    int        button;
    int        clicks;
    int        key;
    GrRuint modifiers;
    int        repeat;
    GrRuint codepoint;
    int        wheel_precise;
} GrREvent;

typedef struct {
    int       system;
    void     *display;
    uintptr_t window;
    uintptr_t visual;
    int       transparent;
} GrRNativeWindow;

typedef struct {
    float color[4];
    float color2[4];
    float params[4];
    float radius;
    GrRid texture;
    int   animate;
    int   pointer;
    float hover;
    float press;
} GrRShaderLook;

typedef struct {
    int     phase;
    GrRid   window;
    GrRid   target;
    int     id;
    float   x, y;
    float   local_x, local_y;
    float   pressure;
    float   width, height;
    int     count;
    GrRuint modifiers;
} GrRTouchEvent;

typedef struct {
    int   phase;
    GrRid window;
    GrRid target;
    float x, y;
    float local_x, local_y;
    float scale;
    float scale_delta;
    float pan_x, pan_y;
    float rotation;
    int   kind;
    int   device;
    int   fingers;
    float total_x, total_y;
    float rotation_delta;
    int   cancelled;
} GrRGestureEvent;

#ifdef GOOSE_RAVEN_ABI_CHECK
typedef RInitDesc             RavenInitDescArg;
typedef REvent                RavenEventArg;
typedef RTouchEvent           RavenTouchEventArg;
typedef RGestureEvent         RavenGestureEventArg;
typedef RNativeWindow         RavenNativeWindowArg;
typedef RShaderLook           RavenShaderLookArg;
typedef RBackend              RavenBackendArg;
typedef RWidgetType           RavenWidgetTypeArg;
typedef RFontStyle            RavenFontStyleArg;
typedef RMouseButton          RavenMouseBtnArg;
typedef RKey                  RavenKeyArg;
typedef RCursor               RavenCursorArg;
typedef RWindowCloseCallback  RavenCloseCb;
typedef RWindowResizeCallback RavenResizeCb;
typedef RWidgetEventCallback  RavenWidgetEventCb;
typedef RTouchCallback        RavenTouchCb;
typedef RGestureCallback      RavenGestureCb;
typedef RWidgetDestroyCallback RavenWidgetDestroyCb;
typedef RActionCallback        RavenActionCb;
typedef RTimerCallback         RavenTimerCb;
typedef RErrorCallback         RavenErrorCb;
typedef RError                 RavenErrorArg;
typedef RSeverity              RavenSeverityArg;
typedef RPaintCallback        RavenPaintCb;
typedef RMeasureCallback      RavenMeasureCb;
#else
typedef GrRInitDesc        RavenInitDescArg;
typedef GrREvent           RavenEventArg;
typedef GrRTouchEvent      RavenTouchEventArg;
typedef GrRGestureEvent    RavenGestureEventArg;
typedef GrRNativeWindow    RavenNativeWindowArg;
typedef GrRShaderLook      RavenShaderLookArg;
typedef int                   RavenBackendArg;
typedef int                   RavenWidgetTypeArg;
typedef int                   RavenFontStyleArg;
typedef int                   RavenMouseBtnArg;
typedef int                   RavenKeyArg;
typedef int                   RavenCursorArg;
typedef int  (*RavenCloseCb)(GrRid window, void *user_data);
typedef void (*RavenResizeCb)(GrRid window, int width, int height, void *user_data);
typedef int  (*RavenWidgetEventCb)(GrRid widget, const RavenEventArg *event, void *user_data);
typedef int  (*RavenTouchCb)(GrRid widget, const RavenTouchEventArg *event, void *user_data);
typedef int  (*RavenGestureCb)(GrRid widget, const RavenGestureEventArg *event, void *user_data);
typedef void (*RavenWidgetDestroyCb)(GrRid widget, void *user_data);
typedef void (*RavenActionCb)(GrRid sender, const char *action, void *user_data);
typedef void (*RavenTimerCb)(GrRid timer, void *user_data);
typedef int                    RavenErrorArg;
typedef int                    RavenSeverityArg;
typedef void (*RavenErrorCb)(RavenErrorArg code, RavenSeverityArg severity, const char *detail);
typedef void (*RavenPaintCb)(GrRid widget, GrRPainter *painter, float width, float height, void *user_data);
typedef void (*RavenMeasureCb)(GrRid widget, float *width, float *height, void *user_data);
#endif

// Pinned core Raven v0.3.0 bridge symbols.
typedef struct {
    // Core / loop / clipboard / actions / timers / errors (17)
    int         (*Rinit_ex)(const RavenInitDescArg *desc);
    void        (*Rshutdown)(void);
    const char *(*Rget_version)(void);
    int         (*Rdraw_frame)(void);
    int         (*Rwait_frame)(double timeout_seconds);
    void        (*Rpoll_events)(void);
    void        (*Rquit)(int exit_code);
    int         (*Ris_running)(void);
    void        (*Rset_vsync)(int enabled);
    float       (*Rget_ui_scale)(void);
    void        (*Rclipboard_set_text)(const char *text);
    const char *(*Rclipboard_get_text)(void);
    void        (*Raction_bind)(const char *name, RavenActionCb cb, void *user_data);
    GrRid       (*Rtimer_create)(double seconds, int repeat, RavenTimerCb cb, void *user_data);
    void        (*Rtimer_destroy)(GrRid timer);
    int         (*Rtimer_is_valid)(GrRid timer);
    void        (*Rerror_set_callback)(RavenErrorCb cb);

    // Windows (19)
    GrRid    (*Rwindow_create)(const char *title, int width, int height, GrRuint flags);
    void        (*Rwindow_destroy)(GrRid window);
    void        (*Rwindow_set_content)(GrRid window, GrRid widget);
    void        (*Rwindow_set_title)(GrRid window, const char *title);
    void        (*Rwindow_get_size)(GrRid window, int *width, int *height);
    float       (*Rwindow_get_scale)(GrRid window);
    void        (*Rwindow_set_min_size)(GrRid window, int width, int height);
    void        (*Rwindow_minimize)(GrRid window);
    void        (*Rwindow_maximize)(GrRid window);
    void        (*Rwindow_restore)(GrRid window);
    int         (*Rwindow_is_maximized)(GrRid window);
    void        (*Rwindow_begin_move)(GrRid window);
    void        (*Rwindow_set_tab_navigation)(GrRid window, int enabled);
    void        (*Rwindow_set_clear_color)(GrRid window, float r, float g, float b, float a);
    void        (*Rwindow_request_redraw)(GrRid window);
    void        (*Rwindow_set_close_callback)(GrRid window, RavenCloseCb cb, void *user_data);
    void        (*Rwindow_set_resize_callback)(GrRid window, RavenResizeCb cb, void *user_data);
    int         (*Rwindow_get_native_handle)(GrRid window, RavenNativeWindowArg *native);
    uint8_t    *(*Rwindow_capture)(GrRid window, int *width, int *height);

    // Widgets (10)
    GrRid    (*Rwidget_create)(RavenWidgetTypeArg type);
    void        (*Rwidget_destroy)(GrRid widget);
    GrRid    (*Rwidget_add_child)(GrRid parent, GrRid child);
    void        (*Rwidget_invalidate)(GrRid widget);
    void        (*Rwidget_get_rect)(GrRid widget, float *x, float *y, float *w, float *h);
    void        (*Rwidget_set_focusable)(GrRid widget, int focusable);
    void        (*Rwidget_focus)(GrRid widget);
    void        (*Rwidget_set_cursor)(GrRid widget, RavenCursorArg cursor);
    void        (*Rwidget_set_event_callback)(GrRid widget, RavenWidgetEventCb cb, void *user_data);
    void        (*Rwidget_set_touch_callback)(GrRid widget, RavenTouchCb cb, void *user_data);
    void        (*Rwidget_set_gesture_callback)(GrRid widget, RavenGestureCb cb, void *user_data);
    void        (*Rwidget_set_destroy_callback)(GrRid widget, RavenWidgetDestroyCb cb, void *user_data);

    // Custom Draw & Shaders (19)
    void        (*Rcustom_set_paint_callback)(GrRid widget, RavenPaintCb cb, void *user_data);
    void        (*Rcustom_set_measure_callback)(GrRid widget, RavenMeasureCb cb, void *user_data);
    void        (*Rdraw_rect)(GrRPainter *p, float x, float y, float w, float h, float r_rad, float r, float g, float b, float a);
    void        (*Rdraw_rect_outline)(GrRPainter *p, float x, float y, float w, float h, float r_rad, float thick, float r, float g, float b, float a);
    void        (*Rdraw_shadow)(GrRPainter *p, float x, float y, float w, float h, float r_rad, float blur, float r, float g, float b, float a);
    void        (*Rdraw_circle)(GrRPainter *p, float cx, float cy, float radius, float r, float g, float b, float a);
    void        (*Rdraw_line)(GrRPainter *p, float x0, float y0, float x1, float y1, float thick, float r, float g, float b, float a);
    void        (*Rdraw_curve)(GrRPainter *p, float x0, float y0, float cx0, float cy0, float cx1, float cy1, float x1, float y1, float thick, float r, float g, float b, float a);
    void        (*Rdraw_triangle)(GrRPainter *p, float x0, float y0, float x1, float y1, float x2, float y2, float r, float g, float b, float a);
    void        (*Rdraw_image)(GrRPainter *p, GrRid tex, float x, float y, float w, float h, float r, float g, float b, float a);
    void        (*Rdraw_text)(GrRPainter *p, GrRid font, float size, float x, float y, const char *text, float r, float g, float b, float a);
    void        (*Rdraw_glass)(GrRPainter *p, float x, float y, float w, float h, float r_rad, float r, float g, float b, float a);
    void        (*Rdraw_push_clip_rect)(GrRPainter *p, float x, float y, float w, float h);
    void        (*Rdraw_pop_clip_rect)(GrRPainter *p);
    GrRid       (*Rshader_create)(const void *spirv, size_t size, GrRuint flags);
    void        (*Rshader_destroy)(GrRid shader);
    int         (*Rshader_is_valid)(GrRid shader);
    void        (*Rshader_look_init)(RavenShaderLookArg *look);
    void        (*Rdraw_shader)(GrRPainter *p, GrRid shader, float x, float y, float w, float h, const RavenShaderLookArg *look);

    // Fonts & Textures (16)
    GrRid    (*Rfont_create)(const char *data, size_t data_size);
    GrRid    (*Rfont_create_from_file)(const char *path);
    void        (*Rfont_destroy)(GrRid font);
    GrRid    (*Rfont_get_default)(void);
    GrRid    (*Rfont_get_monospace)(void);
    GrRid    (*Rfont_get_variant)(GrRid font, RavenFontStyleArg style);
    void        (*Rfont_set_fallback)(GrRid font, GrRid fallback);
    void        (*Rfont_measure_text)(GrRid font, float size, const char *text, float *w, float *h);
    GrRid    (*Rtexture_create)(const char *data, size_t data_size);
    GrRid    (*Rtexture_create_from_svg)(const char *svg, size_t svg_size, float scale);
    GrRid    (*Rtexture_create_from_pixels)(const uint8_t *rgba, int w, int h);
    void        (*Rtexture_update)(GrRid tex, const uint8_t *rgba, int w, int h);
    void        (*Rtexture_destroy)(GrRid tex);
    void        (*Rtexture_get_size)(GrRid tex, int *w, int *h);
    uint8_t    *(*Rimage_decode)(const void *data, size_t data_size, int *width, int *height);
    void        (*Rpixels_free)(uint8_t *pixels);

    // Input Injection (5)
    void        (*Rwindow_inject_mouse_move)(GrRid window, float x, float y);
    void        (*Rwindow_inject_mouse_button)(GrRid window, RavenMouseBtnArg button, int pressed);
    void        (*Rwindow_inject_mouse_wheel)(GrRid window, float wx, float wy);
    void        (*Rwindow_inject_key)(GrRid window, RavenKeyArg key, int pressed, GrRuint mods);
    void        (*Rwindow_inject_text)(GrRid window, const char *text);
} GrRavenApi;

#ifdef GOOSE_RAVEN_ABI_CHECK
_Static_assert(GR_R_FALSE == R_FALSE, "R_FALSE mismatch");
_Static_assert(GR_R_TRUE == R_TRUE, "R_TRUE mismatch");
_Static_assert(GR_R_INVALID_ID == R_INVALID_ID, "R_INVALID_ID mismatch");
_Static_assert((int)GR_R_BACKEND_DEFAULT == (int)R_BACKEND_DEFAULT, "R_BACKEND_DEFAULT mismatch");
_Static_assert((int)GR_R_BACKEND_VULKAN == (int)R_BACKEND_VULKAN, "R_BACKEND_VULKAN mismatch");
_Static_assert((int)GR_R_BACKEND_NULL == (int)R_BACKEND_NULL, "R_BACKEND_NULL mismatch");
_Static_assert((int)GR_R_BACKEND_METAL == (int)R_BACKEND_METAL, "R_BACKEND_METAL mismatch");
_Static_assert((int)GR_R_WINDOW_SYSTEM_NONE == (int)R_WINDOW_SYSTEM_NONE, "R_WINDOW_SYSTEM_NONE mismatch");
_Static_assert((int)GR_R_WINDOW_SYSTEM_WIN32 == (int)R_WINDOW_SYSTEM_WIN32, "R_WINDOW_SYSTEM_WIN32 mismatch");
_Static_assert(sizeof(GrRNativeWindow) == sizeof(RNativeWindow), "RNativeWindow size mismatch");
_Static_assert(offsetof(GrRNativeWindow, window) == offsetof(RNativeWindow, window), "RNativeWindow.window offset");
_Static_assert((int)GR_R_WINDOW_DEFAULT == (int)R_WINDOW_DEFAULT, "R_WINDOW_DEFAULT mismatch");
_Static_assert((int)GR_R_WINDOW_HIDDEN == (int)R_WINDOW_HIDDEN, "R_WINDOW_HIDDEN mismatch");
_Static_assert((int)GR_R_WINDOW_CUSTOM_HEADER == (int)R_WINDOW_CUSTOM_HEADER, "R_WINDOW_CUSTOM_HEADER mismatch");
_Static_assert((int)GR_R_CURSOR_ARROW == (int)R_CURSOR_ARROW, "R_CURSOR_ARROW mismatch");
_Static_assert((int)GR_R_CURSOR_IBEAM == (int)R_CURSOR_IBEAM, "R_CURSOR_IBEAM mismatch");
_Static_assert((int)GR_R_CURSOR_HAND == (int)R_CURSOR_HAND, "R_CURSOR_HAND mismatch");
_Static_assert((int)GR_R_CURSOR_CROSSHAIR == (int)R_CURSOR_CROSSHAIR, "R_CURSOR_CROSSHAIR mismatch");
_Static_assert((int)GR_R_CURSOR_RESIZE_H == (int)R_CURSOR_RESIZE_H, "R_CURSOR_RESIZE_H mismatch");
_Static_assert((int)GR_R_CURSOR_RESIZE_V == (int)R_CURSOR_RESIZE_V, "R_CURSOR_RESIZE_V mismatch");
_Static_assert((int)GR_R_CURSOR_RESIZE_NWSE == (int)R_CURSOR_RESIZE_NWSE, "R_CURSOR_RESIZE_NWSE mismatch");
_Static_assert((int)GR_R_CURSOR_RESIZE_NESW == (int)R_CURSOR_RESIZE_NESW, "R_CURSOR_RESIZE_NESW mismatch");
_Static_assert((int)GR_R_CURSOR_MOVE == (int)R_CURSOR_MOVE, "R_CURSOR_MOVE mismatch");
_Static_assert((int)GR_R_CURSOR_NOT_ALLOWED == (int)R_CURSOR_NOT_ALLOWED, "R_CURSOR_NOT_ALLOWED mismatch");
_Static_assert((int)GR_R_CURSOR_NONE == (int)R_CURSOR_NONE, "R_CURSOR_NONE mismatch");
_Static_assert((int)GR_R_TOUCH_DOWN == (int)R_TOUCH_DOWN, "R_TOUCH_DOWN mismatch");
_Static_assert((int)GR_R_TOUCH_MOVE == (int)R_TOUCH_MOVE, "R_TOUCH_MOVE mismatch");
_Static_assert((int)GR_R_TOUCH_UP == (int)R_TOUCH_UP, "R_TOUCH_UP mismatch");
_Static_assert((int)GR_R_TOUCH_CANCEL == (int)R_TOUCH_CANCEL, "R_TOUCH_CANCEL mismatch");
_Static_assert((int)GR_R_GESTURE_BEGIN == (int)R_GESTURE_BEGIN, "R_GESTURE_BEGIN mismatch");
_Static_assert((int)GR_R_GESTURE_UPDATE == (int)R_GESTURE_UPDATE, "R_GESTURE_UPDATE mismatch");
_Static_assert((int)GR_R_GESTURE_END == (int)R_GESTURE_END, "R_GESTURE_END mismatch");
_Static_assert((int)GR_R_GESTURE_PINCH == (int)R_GESTURE_PINCH, "R_GESTURE_PINCH mismatch");
_Static_assert((int)GR_R_GESTURE_SWIPE == (int)R_GESTURE_SWIPE, "R_GESTURE_SWIPE mismatch");
_Static_assert((int)GR_R_GESTURE_DEVICE_TOUCHSCREEN == (int)R_GESTURE_DEVICE_TOUCHSCREEN, "R_GESTURE_DEVICE_TOUCHSCREEN mismatch");
_Static_assert((int)GR_R_GESTURE_DEVICE_TRACKPAD == (int)R_GESTURE_DEVICE_TRACKPAD, "R_GESTURE_DEVICE_TRACKPAD mismatch");
_Static_assert(sizeof(GrRTouchEvent) == sizeof(RTouchEvent), "RTouchEvent size mismatch");
_Static_assert(offsetof(GrRTouchEvent, pressure) == offsetof(RTouchEvent, pressure), "RTouchEvent.pressure offset");
_Static_assert(offsetof(GrRTouchEvent, modifiers) == offsetof(RTouchEvent, modifiers), "RTouchEvent.modifiers offset");
_Static_assert(sizeof(GrRGestureEvent) == sizeof(RGestureEvent), "RGestureEvent size mismatch");
_Static_assert(offsetof(GrRGestureEvent, scale) == offsetof(RGestureEvent, scale), "RGestureEvent.scale offset");
_Static_assert(offsetof(GrRGestureEvent, cancelled) == offsetof(RGestureEvent, cancelled), "RGestureEvent.cancelled offset");
_Static_assert((int)GR_R_MOD_SHIFT == (int)R_MOD_SHIFT, "R_MOD_SHIFT mismatch");
_Static_assert((int)GR_R_MOD_CTRL == (int)R_MOD_CTRL, "R_MOD_CTRL mismatch");
_Static_assert((int)GR_R_MOD_ALT == (int)R_MOD_ALT, "R_MOD_ALT mismatch");
_Static_assert((int)GR_R_MOD_SUPER == (int)R_MOD_SUPER, "R_MOD_SUPER mismatch");
_Static_assert((int)GR_R_WIDGET_VBOX == (int)R_WIDGET_VBOX, "R_WIDGET_VBOX mismatch");
_Static_assert((int)GR_R_WIDGET_HBOX == (int)R_WIDGET_HBOX, "R_WIDGET_HBOX mismatch");
_Static_assert((int)GR_R_WIDGET_TEXT_INPUT == (int)R_WIDGET_TEXT_INPUT, "R_WIDGET_TEXT_INPUT mismatch");
_Static_assert((int)GR_R_WIDGET_CUSTOM == (int)R_WIDGET_CUSTOM, "R_WIDGET_CUSTOM mismatch");
_Static_assert((int)GR_R_FONT_REGULAR == (int)R_FONT_REGULAR, "R_FONT_REGULAR mismatch");
_Static_assert((int)GR_R_FONT_BOLD == (int)R_FONT_BOLD, "R_FONT_BOLD mismatch");
_Static_assert((int)GR_R_FONT_ITALIC == (int)R_FONT_ITALIC, "R_FONT_ITALIC mismatch");
_Static_assert((int)GR_R_FONT_BOLD_ITALIC == (int)R_FONT_BOLD_ITALIC, "R_FONT_BOLD_ITALIC mismatch");
_Static_assert((int)GR_R_EVENT_NONE == (int)R_EVENT_NONE, "R_EVENT_NONE mismatch");
_Static_assert((int)GR_R_EVENT_MOUSE_MOVE == (int)R_EVENT_MOUSE_MOVE, "R_EVENT_MOUSE_MOVE mismatch");
_Static_assert((int)GR_R_EVENT_MOUSE_DOWN == (int)R_EVENT_MOUSE_DOWN, "R_EVENT_MOUSE_DOWN mismatch");
_Static_assert((int)GR_R_EVENT_MOUSE_UP == (int)R_EVENT_MOUSE_UP, "R_EVENT_MOUSE_UP mismatch");
_Static_assert((int)GR_R_EVENT_MOUSE_WHEEL == (int)R_EVENT_MOUSE_WHEEL, "R_EVENT_MOUSE_WHEEL mismatch");
_Static_assert((int)GR_R_EVENT_MOUSE_ENTER == (int)R_EVENT_MOUSE_ENTER, "R_EVENT_MOUSE_ENTER mismatch");
_Static_assert((int)GR_R_EVENT_MOUSE_LEAVE == (int)R_EVENT_MOUSE_LEAVE, "R_EVENT_MOUSE_LEAVE mismatch");
_Static_assert((int)GR_R_EVENT_KEY_DOWN == (int)R_EVENT_KEY_DOWN, "R_EVENT_KEY_DOWN mismatch");
_Static_assert((int)GR_R_EVENT_KEY_UP == (int)R_EVENT_KEY_UP, "R_EVENT_KEY_UP mismatch");
_Static_assert((int)GR_R_EVENT_TEXT == (int)R_EVENT_TEXT, "R_EVENT_TEXT mismatch");
_Static_assert((int)GR_R_EVENT_FOCUS_GAINED == (int)R_EVENT_FOCUS_GAINED, "R_EVENT_FOCUS_GAINED mismatch");
_Static_assert((int)GR_R_EVENT_FOCUS_LOST == (int)R_EVENT_FOCUS_LOST, "R_EVENT_FOCUS_LOST mismatch");
_Static_assert(sizeof(GrRInitDesc) == sizeof(RInitDesc), "RInitDesc size mismatch");
_Static_assert(offsetof(GrRInitDesc, headless) == offsetof(RInitDesc, headless), "RInitDesc.headless offset");
_Static_assert(offsetof(GrRInitDesc, ui_scale) == offsetof(RInitDesc, ui_scale), "RInitDesc.ui_scale offset");
_Static_assert(sizeof(GrREvent) == sizeof(REvent), "REvent size mismatch");
_Static_assert(offsetof(GrREvent, local_x) == offsetof(REvent, local_x), "REvent.local_x offset");
_Static_assert(offsetof(GrREvent, wheel_x) == offsetof(REvent, wheel_x), "REvent.wheel_x offset");
_Static_assert(offsetof(GrREvent, codepoint) == offsetof(REvent, codepoint), "REvent.codepoint offset");
_Static_assert(sizeof(GrRShaderLook) == sizeof(RShaderLook), "RShaderLook size mismatch");
_Static_assert(offsetof(GrRShaderLook, params) == offsetof(RShaderLook, params), "RShaderLook.params offset");
_Static_assert(offsetof(GrRShaderLook, radius) == offsetof(RShaderLook, radius), "RShaderLook.radius offset");
_Static_assert(offsetof(GrRShaderLook, texture) == offsetof(RShaderLook, texture), "RShaderLook.texture offset");
_Static_assert(offsetof(GrRShaderLook, press) == offsetof(RShaderLook, press), "RShaderLook.press offset");

static void gr_verify_raven_abi_signatures(GrRavenApi *a) {
    a->Rinit_ex = Rinit_ex;
    a->Rshutdown = Rshutdown;
    a->Rget_version = Rget_version;
    a->Rdraw_frame = Rdraw_frame;
    a->Rwait_frame = Rwait_frame;
    a->Rpoll_events = Rpoll_events;
    a->Rquit = Rquit;
    a->Ris_running = Ris_running;
    a->Rset_vsync = Rset_vsync;
    a->Rget_ui_scale = Rget_ui_scale;
    a->Rclipboard_set_text = Rclipboard_set_text;
    a->Rclipboard_get_text = Rclipboard_get_text;
    a->Rwindow_create = Rwindow_create;
    a->Rwindow_destroy = Rwindow_destroy;
    a->Rwindow_set_content = Rwindow_set_content;
    a->Rwindow_set_title = Rwindow_set_title;
    a->Rwindow_get_size = Rwindow_get_size;
    a->Rwindow_get_scale = Rwindow_get_scale;
    a->Rwindow_set_min_size = Rwindow_set_min_size;
    a->Rwindow_minimize = Rwindow_minimize;
    a->Rwindow_maximize = Rwindow_maximize;
    a->Rwindow_restore = Rwindow_restore;
    a->Rwindow_is_maximized = Rwindow_is_maximized;
    a->Rwindow_begin_move = Rwindow_begin_move;
    a->Rwindow_set_tab_navigation = Rwindow_set_tab_navigation;
    a->Rwindow_set_clear_color = Rwindow_set_clear_color;
    a->Rwindow_request_redraw = Rwindow_request_redraw;
    a->Rwindow_set_close_callback = Rwindow_set_close_callback;
    a->Rwindow_set_resize_callback = Rwindow_set_resize_callback;
    a->Rwindow_get_native_handle = Rwindow_get_native_handle;
    a->Rwindow_capture = Rwindow_capture;
    a->Rwidget_create = Rwidget_create;
    a->Rwidget_destroy = Rwidget_destroy;
    a->Rwidget_add_child = Rwidget_add_child;
    a->Rwidget_invalidate = Rwidget_invalidate;
    a->Rwidget_get_rect = Rwidget_get_rect;
    a->Rwidget_set_focusable = Rwidget_set_focusable;
    a->Rwidget_focus = Rwidget_focus;
    a->Rwidget_set_cursor = Rwidget_set_cursor;
    a->Rwidget_set_event_callback = Rwidget_set_event_callback;
    a->Rwidget_set_touch_callback = Rwidget_set_touch_callback;
    a->Rwidget_set_gesture_callback = Rwidget_set_gesture_callback;
    a->Rwidget_set_destroy_callback = Rwidget_set_destroy_callback;
    a->Raction_bind = Raction_bind;
    a->Rtimer_create = Rtimer_create;
    a->Rtimer_destroy = Rtimer_destroy;
    a->Rtimer_is_valid = Rtimer_is_valid;
    a->Rerror_set_callback = Rerror_set_callback;
    a->Rcustom_set_paint_callback = Rcustom_set_paint_callback;
    a->Rcustom_set_measure_callback = Rcustom_set_measure_callback;
    a->Rdraw_rect = Rdraw_rect;
    a->Rdraw_rect_outline = Rdraw_rect_outline;
    a->Rdraw_shadow = Rdraw_shadow;
    a->Rdraw_circle = Rdraw_circle;
    a->Rdraw_line = Rdraw_line;
    a->Rdraw_curve = Rdraw_curve;
    a->Rdraw_triangle = Rdraw_triangle;
    a->Rdraw_image = Rdraw_image;
    a->Rdraw_text = Rdraw_text;
    a->Rdraw_glass = Rdraw_glass;
    a->Rdraw_push_clip_rect = Rdraw_push_clip_rect;
    a->Rdraw_pop_clip_rect = Rdraw_pop_clip_rect;
    a->Rshader_create = Rshader_create;
    a->Rshader_destroy = Rshader_destroy;
    a->Rshader_is_valid = Rshader_is_valid;
    a->Rshader_look_init = Rshader_look_init;
    a->Rdraw_shader = Rdraw_shader;
    a->Rfont_create = Rfont_create;
    a->Rfont_create_from_file = Rfont_create_from_file;
    a->Rfont_destroy = Rfont_destroy;
    a->Rfont_get_default = Rfont_get_default;
    a->Rfont_get_monospace = Rfont_get_monospace;
    a->Rfont_get_variant = Rfont_get_variant;
    a->Rfont_set_fallback = Rfont_set_fallback;
    a->Rfont_measure_text = Rfont_measure_text;
    a->Rtexture_create = Rtexture_create;
    a->Rtexture_create_from_svg = Rtexture_create_from_svg;
    a->Rtexture_create_from_pixels = Rtexture_create_from_pixels;
    a->Rtexture_update = Rtexture_update;
    a->Rtexture_destroy = Rtexture_destroy;
    a->Rtexture_get_size = Rtexture_get_size;
    a->Rimage_decode = Rimage_decode;
    a->Rpixels_free = Rpixels_free;
    a->Rwindow_inject_mouse_move = Rwindow_inject_mouse_move;
    a->Rwindow_inject_mouse_button = Rwindow_inject_mouse_button;
    a->Rwindow_inject_mouse_wheel = Rwindow_inject_mouse_wheel;
    a->Rwindow_inject_key = Rwindow_inject_key;
    a->Rwindow_inject_text = Rwindow_inject_text;
}
#endif

// ============================================================================
// Bridge global state (16 windows, 1024-event Sans-IO ring, capture buffer)
// ============================================================================

#define GR_MAX_WINDOWS        16
#define GR_EVENT_RING_CAP     1024
#define GR_TOUCH_RING_CAP     256
#define GR_GESTURE_RING_CAP   256
#define GR_ACTION_RING_CAP    256
#define GR_ACTION_NAME_MAX    128
#define GR_TIMER_RING_CAP     256
#define GR_ERROR_RING_CAP     64
#define GR_ERROR_DETAIL_MAX   256
#define GR_MAX_CLIP_DEPTH       64
#define GR_MAX_TRANSFORM_DEPTH  32
#define GR_MAX_LAYER_DEPTH      16
#define GR_MAX_GRADIENT_STOPS   32
#define GR_MAX_CSTR_BYTES       65536
#define GR_MAX_PATH_BYTES       4096
#define GR_MAX_RGBA_BYTES       (64u * 1024u * 1024u)
#define GR_HANDLE_NONE          0xFFFFFFFFu
#define GR_SRC_TEX_SLOTS        256
#define GR_SRC_TEX_MAX_SINGLE   (16u * 1024u * 1024u)
#define GR_SRC_TEX_MAX_TOTAL    (64u * 1024u * 1024u)
#define GR_MASK_CACHE_SLOTS     256
#define GR_SHADOW_CACHE_SLOTS   64
#define GR_SHADOW_MAX_DIM       384
#define GR_GRAD_CACHE_SLOTS     64
#define GR_GRAD_MAX_DIM         1024
#define GR_GRAD_MAX_PIXELS      (512u * 512u)
#define GR_LAYER_CACHE_SLOTS    32
#define GR_LAYER_MAX_DIM        4096
#define GR_LAYER_MAX_PIXELS     (4096u * 2048u)
#define GR_DEFERRED_TEX_CAP     512
#define GR_MAX_AFFECT_CLIPS     4

typedef struct {
    float rx[4];
    float ry[4];
} GrRadii8;

typedef struct {
    GrRid tex_id;
    int32_t  w;
    int32_t  h;
    uint32_t gen;
    uint8_t *rgba;
    size_t   bytes;
    uint64_t last_use;
} GrTexSource;

typedef struct {
    int      active;
    GrRid src_tex;
    uint32_t src_gen;
    int32_t  q_iw;
    int32_t  q_ih;
    int32_t  q_uv[4];
    int      clip_count;
    int32_t  q_clips[GR_MAX_AFFECT_CLIPS][12];
    GrRid masked_tex;
    uint64_t last_use;
    uint64_t last_frame;
} GrMaskEntry;

typedef struct {
    int      active;
    int32_t  q_w;
    int32_t  q_h;
    int32_t  q_rx[4];
    int32_t  q_ry[4];
    int32_t  q_blur;
    int32_t  pad_px;
    int      is_inset;
    int      cutout;
    uint64_t cut_hash;
    int32_t  q_ox;
    int32_t  q_oy;
    int32_t  q_spread;
    GrRid    tex;
    uint64_t last_use;
    uint64_t last_frame;
} GrShadowEntry;

typedef struct {
    int      active;
    uint64_t hash;
    GrRid    tex;
    uint64_t last_use;
    uint64_t last_frame;
} GrGradEntry;

typedef struct {
    int      active;
    uint64_t hash;
    GrRid    tex;
    uint64_t last_use;
    uint64_t last_frame;
} GrLayerEntry;

typedef struct {
    GrRid tex_id;
    uint64_t retire_frame;
} GrDeferredTex;

typedef struct {
    float a;
    float b;
    float c;
    float d;
    float tx;
    float ty;
} GrMat2D;

typedef struct {
    float    x;
    float    y;
    float    w;
    float    h;
    GrRadii8 radii;
    int      has_radius;
    uint32_t path_kind;
    uint32_t fill_rule;
    uint32_t poly_count;
    uint32_t poly_text_start;
    float    local_x;
    float    local_y;
    float    local_w;
    float    local_h;
    GrMat2D  inv_xform;
    float    px_scale;
} GrClipEntry;

typedef struct {
    uint32_t sender;
    uint32_t name_len;
    char     name[GR_ACTION_NAME_MAX];
} GrQueuedAction;

typedef struct {
    int32_t  code;
    int32_t  severity;
    uint32_t detail_len;
    char     detail[GR_ERROR_DETAIL_MAX];
} GrQueuedError;

typedef struct {
    int              active;
    uint32_t         slot_index;
    uint32_t         generation;
    uint32_t         handle;
    GrRid         window_id;
    GrRid         canvas_id;
    GrDisplayCmd *cmds;
    size_t           cmd_count;
    size_t           cmd_cap;
    uint8_t         *text_buf;
    size_t           text_len;
    size_t           text_cap;
    float            last_canvas_w;
    float            last_canvas_h;
    float            last_canvas_scale;
    float            scroll_x;
    float            scroll_y;
    uint32_t         clear_rgba;
    int              touch_events_enabled;
    int              touch_consume;
    int              gesture_events_enabled;
    int              gesture_consume;
} GrWindowSlot;

// Quirk(single_thread_global): g_gfx, g_lib_gen, and g_slot_gen have no mutex
// locks; callers must serialize init, callbacks, and DisplayList submission on
// one thread rather than invoking bridge functions concurrently.
// Cost: multi-threaded calls race on window slots, caches, and event rings.
static struct {
    int              initialized;
#ifdef _WIN32
    HMODULE          lib_handle;
#else
    void            *lib_handle;
#endif
    GrRavenApi    api;
    GrWindowSlot  windows[GR_MAX_WINDOWS];
    GrGfxEvent        ev_ring[GR_EVENT_RING_CAP];
    uint32_t          ev_head;
    uint32_t          ev_count;
    uint32_t          ev_dropped;
    GrGfxTouchEvent   touch_ring[GR_TOUCH_RING_CAP];
    uint32_t          touch_head;
    uint32_t          touch_count;
    GrGfxGestureEvent gesture_ring[GR_GESTURE_RING_CAP];
    uint32_t          gesture_head;
    uint32_t          gesture_count;
    GrQueuedAction   act_ring[GR_ACTION_RING_CAP];
    uint32_t         act_head;
    uint32_t         act_count;
    uint32_t         timer_ring[GR_TIMER_RING_CAP];
    uint32_t         timer_head;
    uint32_t         timer_count;
    GrQueuedError    err_ring[GR_ERROR_RING_CAP];
    uint32_t         err_head;
    uint32_t         err_count;
    uint8_t         *pending_capture;
    size_t           pending_capture_bytes;
    GrTexSource   src_tex[GR_SRC_TEX_SLOTS];
    size_t           src_tex_bytes;
    GrMaskEntry   mask_cache[GR_MASK_CACHE_SLOTS];
    GrShadowEntry shadow_cache[GR_SHADOW_CACHE_SLOTS];
    GrGradEntry   grad_cache[GR_GRAD_CACHE_SLOTS];
    GrLayerEntry  layer_cache[GR_LAYER_CACHE_SLOTS];
    GrDeferredTex deferred_tex[GR_DEFERRED_TEX_CAP];
    int              deferred_tex_count;
    uint64_t         cache_tick;
    uint64_t         paint_frame_seq;
    int              use_vulkan_shaders;
    int              shader_image_uv_tried;
    GrRid            shader_image_uv;
    int              shader_round_rect_tried;
    GrRid            shader_round_rect;
    int              shader_grad_linear_tried;
    GrRid            shader_grad_linear;
    int              shader_grad_radial_tried;
    GrRid            shader_grad_radial;
    int              shader_shadow_tried;
    GrRid            shader_shadow;
} g_gfx;

// Monotonic library generation counter for shim/raven_raw_gen.c symbol caching.
static uint64_t g_lib_gen = 0;

// Monotonic per-slot generation counters preserved across shutdown/init cycles
// so stale window handles never collide with newly allocated windows.
static uint32_t g_slot_gen[GR_MAX_WINDOWS];

// ============================================================================
// Safe string, color, path, and dynamic library helpers
// ============================================================================

static void write_i32(int32_t *dst, int32_t v) {
    if (dst) {
        memcpy(dst, &v, sizeof(v));
    }
}

static void write_u32(uint32_t *dst, uint32_t v) {
    if (dst) {
        memcpy(dst, &v, sizeof(v));
    }
}

static void write_f32(float *dst, float v) {
    if (dst) {
        memcpy(dst, &v, sizeof(v));
    }
}

static int rid_valid(GrRid id) {
    return id != GR_R_INVALID_ID && id != 0;
}

static int copy_strict_path(GrBytesRo s, char *dst, size_t cap) {
    if (!s.data || s.len <= 0 || (size_t)s.len >= cap) {
        return 0;
    }
    size_t n = (size_t)s.len;
    if (memchr(s.data, 0, n) != NULL) {
        return 0;
    }
    memcpy(dst, s.data, n);
    dst[n] = '\0';
    return 1;
}

#ifdef _WIN32
static int utf8_to_wide(const char *utf8, wchar_t *dst, int dst_cap) {
    if (!utf8 || !dst || dst_cap <= 0) {
        return 0;
    }
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8, -1, dst, dst_cap);
    return (n > 0 && n <= dst_cap) ? 1 : 0;
}
#endif

static void unpack_rgba(uint32_t rgba, float *r, float *g, float *b, float *a) {
    *r = (float)((rgba >> 24) & 0xFFu) / 255.0f;
    *g = (float)((rgba >> 16) & 0xFFu) / 255.0f;
    *b = (float)((rgba >> 8) & 0xFFu) / 255.0f;
    *a = (float)(rgba & 0xFFu) / 255.0f;
}

// Copies a Goose byte slice into a NUL-terminated C buffer (stack if < 1024,
// heap up to GR_MAX_CSTR_BYTES otherwise). Replaces embedded NUL bytes with
// spaces so C APIs never see truncated garbage or read out of bounds.
static char *alloc_cstr_from_slice(
    const uint8_t *data,
    int64_t        len,
    char          *stack_buf,
    size_t         stack_cap,
    int           *out_heap
) {
    *out_heap = 0;
    if (!data || len <= 0) {
        stack_buf[0] = '\0';
        return stack_buf;
    }
    size_t n = (size_t)len;
    if (n > GR_MAX_CSTR_BYTES) {
        n = GR_MAX_CSTR_BYTES;
    }
    char *dst = stack_buf;
    if (n + 1 > stack_cap) {
        dst = (char *)malloc(n + 1);
        if (!dst) {
            n = stack_cap - 1;
            dst = stack_buf;
        } else {
            *out_heap = 1;
        }
    }
    for (size_t i = 0; i < n; i++) {
        uint8_t c = data[i];
        dst[i] = (c == 0) ? ' ' : (char)c;
    }
    dst[n] = '\0';
    return dst;
}

static int join_path2(char *dst, size_t cap, const char *a, const char *b) {
    size_t la = strlen(a);
    size_t lb = strlen(b);
    int need_sep = (la > 0 && a[la - 1] != '/' && a[la - 1] != '\\') ? 1 : 0;
    if (la + (size_t)need_sep + lb + 1 > cap) {
        return 0;
    }
    if (la > 0) {
        memcpy(dst, a, la);
    }
    if (need_sep) {
#ifdef _WIN32
        dst[la] = '\\';
#else
        dst[la] = '/';
#endif
    }
    if (lb > 0) {
        memcpy(dst + la + (size_t)need_sep, b, lb);
    }
    dst[la + (size_t)need_sep + lb] = '\0';
    return 1;
}

static int get_exe_dir(char *dst, size_t cap) {
    if (cap < 2) {
        return 0;
    }
#ifdef _WIN32
    wchar_t wbuf[GR_MAX_PATH_BYTES];
    DWORD n = GetModuleFileNameW(NULL, wbuf, GR_MAX_PATH_BYTES);
    if (n == 0 || n >= GR_MAX_PATH_BYTES) {
        return 0;
    }
    while (n > 0 && wbuf[n - 1] != L'\\' && wbuf[n - 1] != L'/') {
        n--;
    }
    if (n == 0) {
        return 0;
    }
    int u8_len = WideCharToMultiByte(CP_UTF8, 0, wbuf, (int)n, dst, (int)(cap - 1), NULL, NULL);
    if (u8_len <= 0 || (size_t)u8_len >= cap) {
        return 0;
    }
    dst[u8_len] = '\0';
    return 1;
#elif defined(__APPLE__)
    uint32_t sz = (uint32_t)cap;
    if (_NSGetExecutablePath(dst, &sz) != 0) {
        return 0;
    }
    size_t n = strlen(dst);
    while (n > 0 && dst[n - 1] != '/') {
        n--;
    }
    if (n == 0) {
        return 0;
    }
    dst[n] = '\0';
    return 1;
#else
    ssize_t n = readlink("/proc/self/exe", dst, cap - 1);
    if (n <= 0 || (size_t)n >= cap - 1) {
        return 0;
    }
    while (n > 0 && dst[n - 1] != '/') {
        n--;
    }
    if (n == 0) {
        return 0;
    }
    dst[n] = '\0';
    return 1;
#endif
}

static int try_open_lib(const char *path) {
    if (!path || path[0] == '\0') {
        return 0;
    }
#ifdef _WIN32
    wchar_t wpath[GR_MAX_PATH_BYTES];
    if (!utf8_to_wide(path, wpath, GR_MAX_PATH_BYTES)) {
        return 0;
    }
    HMODULE h = LoadLibraryW(wpath);
    if (!h) {
        return 0;
    }
    g_gfx.lib_handle = h;
    g_lib_gen++;
    return 1;
#else
    void *h = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!h) {
        return 0;
    }
    g_gfx.lib_handle = h;
    g_lib_gen++;
    return 1;
#endif
}

static void close_lib(void) {
    if (!g_gfx.lib_handle) {
        return;
    }
#ifdef _WIN32
    FreeLibrary(g_gfx.lib_handle);
#else
    dlclose(g_gfx.lib_handle);
#endif
    g_gfx.lib_handle = NULL;
    g_lib_gen++;
}

static int load_sym_raw(void *fn_ptr_out, const char *name) {
    if (!g_gfx.lib_handle || !fn_ptr_out || !name) {
        return 0;
    }
#ifdef _WIN32
    FARPROC raw = GetProcAddress(g_gfx.lib_handle, name);
    if (!raw) {
        return 0;
    }
    _Static_assert(sizeof(FARPROC) == sizeof(void *), "function pointer size mismatch");
    memcpy(fn_ptr_out, &raw, sizeof(raw));
    return 1;
#else
    void *raw = dlsym(g_gfx.lib_handle, name);
    if (!raw) {
        return 0;
    }
    memcpy(fn_ptr_out, &raw, sizeof(raw));
    return 1;
#endif
}

static int discover_and_open_raven(const char *explicit_path);

int goose_raven_internal_load_sym(void *fn_ptr_out, const char *name) {
    return load_sym_raw(fn_ptr_out, name);
}

uint64_t goose_raven_internal_generation(void) {
    return g_lib_gen;
}

int goose_raven_internal_ensure_lib(void) {
    if (g_gfx.lib_handle) {
        return 1;
    }
    return discover_and_open_raven("");
}

#define LOAD_SYM(field)                                  \
    do {                                                 \
        if (!load_sym_raw(&g_gfx.api.field, #field)) {   \
            return 0;                                    \
        }                                                \
    } while (0)

static int resolve_all_symbols(void) {
    memset(&g_gfx.api, 0, sizeof(g_gfx.api));

    LOAD_SYM(Rinit_ex);
    LOAD_SYM(Rshutdown);
    LOAD_SYM(Rget_version);
    LOAD_SYM(Rdraw_frame);
    LOAD_SYM(Rwait_frame);
    LOAD_SYM(Rpoll_events);
    LOAD_SYM(Rquit);
    LOAD_SYM(Ris_running);
    LOAD_SYM(Rset_vsync);
    LOAD_SYM(Rget_ui_scale);
    LOAD_SYM(Rclipboard_set_text);
    LOAD_SYM(Rclipboard_get_text);
    LOAD_SYM(Raction_bind);
    LOAD_SYM(Rtimer_create);
    LOAD_SYM(Rtimer_destroy);
    LOAD_SYM(Rtimer_is_valid);
    LOAD_SYM(Rerror_set_callback);

    LOAD_SYM(Rwindow_create);
    LOAD_SYM(Rwindow_destroy);
    LOAD_SYM(Rwindow_set_content);
    LOAD_SYM(Rwindow_set_title);
    LOAD_SYM(Rwindow_get_size);
    LOAD_SYM(Rwindow_get_scale);
    LOAD_SYM(Rwindow_set_min_size);
    LOAD_SYM(Rwindow_minimize);
    LOAD_SYM(Rwindow_maximize);
    LOAD_SYM(Rwindow_restore);
    LOAD_SYM(Rwindow_is_maximized);
    LOAD_SYM(Rwindow_begin_move);
    LOAD_SYM(Rwindow_set_tab_navigation);
    LOAD_SYM(Rwindow_set_clear_color);
    LOAD_SYM(Rwindow_request_redraw);
    LOAD_SYM(Rwindow_set_close_callback);
    LOAD_SYM(Rwindow_set_resize_callback);
    LOAD_SYM(Rwindow_get_native_handle);
    LOAD_SYM(Rwindow_capture);

    LOAD_SYM(Rwidget_create);
    LOAD_SYM(Rwidget_destroy);
    LOAD_SYM(Rwidget_add_child);
    LOAD_SYM(Rwidget_invalidate);
    LOAD_SYM(Rwidget_get_rect);
    LOAD_SYM(Rwidget_set_focusable);
    LOAD_SYM(Rwidget_focus);
    LOAD_SYM(Rwidget_set_cursor);
    LOAD_SYM(Rwidget_set_event_callback);
    LOAD_SYM(Rwidget_set_touch_callback);
    LOAD_SYM(Rwidget_set_gesture_callback);
    LOAD_SYM(Rwidget_set_destroy_callback);

    LOAD_SYM(Rcustom_set_paint_callback);
    LOAD_SYM(Rcustom_set_measure_callback);
    LOAD_SYM(Rdraw_rect);
    LOAD_SYM(Rdraw_rect_outline);
    LOAD_SYM(Rdraw_shadow);
    LOAD_SYM(Rdraw_circle);
    LOAD_SYM(Rdraw_line);
    LOAD_SYM(Rdraw_curve);
    LOAD_SYM(Rdraw_triangle);
    LOAD_SYM(Rdraw_image);
    LOAD_SYM(Rdraw_text);
    LOAD_SYM(Rdraw_glass);
    LOAD_SYM(Rdraw_push_clip_rect);
    LOAD_SYM(Rdraw_pop_clip_rect);
    LOAD_SYM(Rshader_create);
    LOAD_SYM(Rshader_destroy);
    LOAD_SYM(Rshader_is_valid);
    LOAD_SYM(Rshader_look_init);
    LOAD_SYM(Rdraw_shader);

    LOAD_SYM(Rfont_create);
    LOAD_SYM(Rfont_create_from_file);
    LOAD_SYM(Rfont_destroy);
    LOAD_SYM(Rfont_get_default);
    LOAD_SYM(Rfont_get_monospace);
    LOAD_SYM(Rfont_get_variant);
    LOAD_SYM(Rfont_set_fallback);
    LOAD_SYM(Rfont_measure_text);
    LOAD_SYM(Rtexture_create);
    LOAD_SYM(Rtexture_create_from_svg);
    LOAD_SYM(Rtexture_create_from_pixels);
    LOAD_SYM(Rtexture_update);
    LOAD_SYM(Rtexture_destroy);
    LOAD_SYM(Rtexture_get_size);
    LOAD_SYM(Rimage_decode);
    LOAD_SYM(Rpixels_free);

    LOAD_SYM(Rwindow_inject_mouse_move);
    LOAD_SYM(Rwindow_inject_mouse_button);
    LOAD_SYM(Rwindow_inject_mouse_wheel);
    LOAD_SYM(Rwindow_inject_key);
    LOAD_SYM(Rwindow_inject_text);

    return 1;
}

#undef LOAD_SYM

static int discover_and_open_raven(const char *explicit_path) {
    // 1. Explicit path if provided. If explicit_path is non-empty, do not silently fall back.
    if (explicit_path && explicit_path[0] != '\0') {
        return try_open_lib(explicit_path);
    }

    // 2. Environment variable override.
#ifdef _WIN32
    {
        wchar_t wenv[GR_MAX_PATH_BYTES];
        DWORD elen = GetEnvironmentVariableW(L"RAVEN_LIB_PATH", wenv, GR_MAX_PATH_BYTES);
        if (elen > 0 && elen < GR_MAX_PATH_BYTES) {
            HMODULE h = LoadLibraryW(wenv);
            if (h) {
                g_gfx.lib_handle = h;
                g_lib_gen++;
                return 1;
            }
        }
    }
#else
    const char *env_path = getenv("RAVEN_LIB_PATH");
    if (env_path && env_path[0] != '\0' && try_open_lib(env_path)) {
        return 1;
    }
#endif

#ifdef _WIN32
    const char *lib_names[] = { "raven.dll", "libraven.dll" };
    const size_t lib_name_count = 2;
#elif defined(__APPLE__)
    const char *lib_names[] = { "libraven.dylib" };
    const size_t lib_name_count = 1;
#else
    const char *lib_names[] = { "libraven.so" };
    const size_t lib_name_count = 1;
#endif

    // 3. Executable directory.
    char exe_dir[GR_MAX_PATH_BYTES];
    char cand[GR_MAX_PATH_BYTES];
    if (get_exe_dir(exe_dir, sizeof(exe_dir))) {
        for (size_t i = 0; i < lib_name_count; i++) {
            if (join_path2(cand, sizeof(cand), exe_dir, lib_names[i]) && try_open_lib(cand)) {
                return 1;
            }
        }
    }

    // 4. Relative dev paths in vendor/raven/.
    const char *dev_dirs[] = { "vendor/raven/bin", "vendor/raven/lib", "vendor/raven" };
    for (size_t d = 0; d < 3; d++) {
        for (size_t i = 0; i < lib_name_count; i++) {
            if (join_path2(cand, sizeof(cand), dev_dirs[d], lib_names[i]) && try_open_lib(cand)) {
                return 1;
            }
        }
    }

    // 5. Default OS shared library search path.
    for (size_t i = 0; i < lib_name_count; i++) {
        if (try_open_lib(lib_names[i])) {
            return 1;
        }
    }
    return 0;
}

// ============================================================================
// Event ring buffer and window slot management
// ============================================================================

static void push_event(GrGfxEvent ev) {
    if (g_gfx.ev_count == GR_EVENT_RING_CAP) {
        g_gfx.ev_head = (g_gfx.ev_head + 1u) % GR_EVENT_RING_CAP;
        g_gfx.ev_dropped++;
    } else {
        g_gfx.ev_count++;
    }
    uint32_t tail = (g_gfx.ev_head + g_gfx.ev_count - 1u) % GR_EVENT_RING_CAP;
    g_gfx.ev_ring[tail] = ev;
}

static void push_touch_event(GrGfxTouchEvent ev) {
    if (g_gfx.touch_count == GR_TOUCH_RING_CAP) {
        g_gfx.touch_head = (g_gfx.touch_head + 1u) % GR_TOUCH_RING_CAP;
    } else {
        g_gfx.touch_count++;
    }
    uint32_t tail = (g_gfx.touch_head + g_gfx.touch_count - 1u) % GR_TOUCH_RING_CAP;
    g_gfx.touch_ring[tail] = ev;
}

static void push_gesture_event(GrGfxGestureEvent ev) {
    if (g_gfx.gesture_count == GR_GESTURE_RING_CAP) {
        g_gfx.gesture_head = (g_gfx.gesture_head + 1u) % GR_GESTURE_RING_CAP;
    } else {
        g_gfx.gesture_count++;
    }
    uint32_t tail = (g_gfx.gesture_head + g_gfx.gesture_count - 1u) % GR_GESTURE_RING_CAP;
    g_gfx.gesture_ring[tail] = ev;
}

static void free_slot_buffers(GrWindowSlot *slot) {
    free(slot->cmds);
    free(slot->text_buf);
    slot->cmds = NULL;
    slot->cmd_count = 0;
    slot->cmd_cap = 0;
    slot->text_buf = NULL;
    slot->text_len = 0;
    slot->text_cap = 0;
}

static void reset_slot(GrWindowSlot *slot) {
    free_slot_buffers(slot);
    slot->active = 0;
    slot->handle = GR_HANDLE_NONE;
    slot->window_id = GR_R_INVALID_ID;
    slot->canvas_id = GR_R_INVALID_ID;
    slot->last_canvas_w = 0.0f;
    slot->last_canvas_h = 0.0f;
    slot->last_canvas_scale = 1.0f;
    slot->scroll_x = 0.0f;
    slot->scroll_y = 0.0f;
    slot->clear_rgba = 0x000000FFu;
    slot->touch_events_enabled = 0;
    slot->touch_consume = 0;
    slot->gesture_events_enabled = 0;
    slot->gesture_consume = 0;
}

static GrWindowSlot *get_slot(uint32_t handle) {
    if (handle == GR_HANDLE_NONE) {
        return NULL;
    }
    uint32_t idx = handle & 0xFFu;
    uint32_t gen = handle >> 8;
    if (idx >= GR_MAX_WINDOWS || gen == 0u) {
        return NULL;
    }
    GrWindowSlot *slot = &g_gfx.windows[idx];
    if (!slot->active || slot->generation != gen || slot->handle != handle) {
        return NULL;
    }
    return slot;
}

// Invariant(window_handle_gen): g_slot_gen persists across shutdown and init,
// wraps 16-bit counters past 0 to 1, and packs (next_gen << 8) | slot_index.
// Cost: resetting generations lets stale handles alias newly created windows.
static GrWindowSlot *alloc_slot(uint32_t *out_handle) {
    for (uint32_t i = 0; i < GR_MAX_WINDOWS; i++) {
        if (!g_gfx.windows[i].active) {
            GrWindowSlot *s = &g_gfx.windows[i];
            uint32_t next_gen = (g_slot_gen[i] + 1u) & 0xFFFFu;
            if (next_gen == 0u) {
                next_gen = 1u;
            }
            g_slot_gen[i] = next_gen;
            reset_slot(s);
            s->active = 1;
            s->slot_index = i;
            s->generation = next_gen;
            s->handle = (next_gen << 8) | i;
            *out_handle = s->handle;
            return s;
        }
    }
    return NULL;
}

// ============================================================================
// Raven callbacks -> Sans-IO ring buffer and DisplayList replay
// ============================================================================

static int on_window_close(GrRid window, void *user_data) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (slot && slot->active && slot->window_id == window) {
        GrGfxEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.kind = GR_EV_CLOSE;
        ev.window_handle = slot->handle;
        push_event(ev);
    }
    // Always return R_FALSE so Goose owns window destruction after reading Close.
    return GR_R_FALSE;
}

static void on_window_resize(GrRid window, int width, int height, void *user_data) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (!slot || !slot->active || slot->window_id != window) {
        return;
    }
    GrGfxEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.kind = GR_EV_RESIZE;
    ev.window_handle = slot->handle;
    ev.x = (float)width;
    ev.y = (float)height;
    push_event(ev);
}

static void on_canvas_destroy(GrRid widget, void *user_data) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (slot && slot->active && slot->canvas_id == widget) {
        reset_slot(slot);
    }
}

static void on_canvas_measure(GrRid widget, float *w, float *h, void *user_data) {
    (void)widget;
    (void)user_data;
    if (w) {
        *w = 100.0f;
    }
    if (h) {
        *h = 100.0f;
    }
}

static int on_canvas_event(GrRid widget, const RavenEventArg *event, void *user_data) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (!slot || !slot->active || !event || slot->canvas_id != widget) {
        return GR_R_FALSE;
    }
    GrGfxEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.window_handle = slot->handle;
    ev.modifiers = (uint32_t)event->modifiers;

    switch ((int)event->type) {
        case GR_R_EVENT_MOUSE_MOVE:
            ev.kind = GR_EV_MOUSE_MOVE;
            ev.x = event->local_x;
            ev.y = event->local_y;
            ev.dx = event->delta_x;
            ev.dy = event->delta_y;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_MOUSE_DOWN:
            g_gfx.api.Rwidget_focus(widget);
            ev.kind = GR_EV_MOUSE_DOWN;
            ev.x = event->local_x;
            ev.y = event->local_y;
            ev.key_or_button = (uint32_t)event->button;
            ev.clicks_or_flags = (int32_t)event->clicks;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_MOUSE_UP:
            ev.kind = GR_EV_MOUSE_UP;
            ev.x = event->local_x;
            ev.y = event->local_y;
            ev.key_or_button = (uint32_t)event->button;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_MOUSE_WHEEL:
            ev.kind = GR_EV_MOUSE_WHEEL;
            ev.x = event->local_x;
            ev.y = event->local_y;
            ev.dx = event->wheel_x;
            ev.dy = event->wheel_y;
            ev.clicks_or_flags = (int32_t)event->wheel_precise;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_KEY_DOWN:
            ev.kind = GR_EV_KEY_DOWN;
            ev.key_or_button = (uint32_t)event->key;
            ev.clicks_or_flags = (int32_t)event->repeat;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_KEY_UP:
            ev.kind = GR_EV_KEY_UP;
            ev.key_or_button = (uint32_t)event->key;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_TEXT:
            ev.kind = GR_EV_TEXT_INPUT;
            ev.codepoint = (uint32_t)event->codepoint;
            push_event(ev);
            return GR_R_TRUE;

        case GR_R_EVENT_MOUSE_ENTER:
            ev.kind = GR_EV_MOUSE_ENTER;
            ev.x = event->local_x;
            ev.y = event->local_y;
            push_event(ev);
            return GR_R_FALSE;

        case GR_R_EVENT_MOUSE_LEAVE:
            ev.kind = GR_EV_MOUSE_LEAVE;
            ev.x = event->local_x;
            ev.y = event->local_y;
            push_event(ev);
            return GR_R_FALSE;

        case GR_R_EVENT_FOCUS_GAINED:
            ev.kind = GR_EV_FOCUS_GAINED;
            push_event(ev);
            return GR_R_FALSE;

        case GR_R_EVENT_FOCUS_LOST:
            ev.kind = GR_EV_FOCUS_LOST;
            push_event(ev);
            return GR_R_FALSE;

        default:
            return GR_R_FALSE;
    }
}

static uint32_t map_touch_phase(int p) {
    if (p == GR_R_TOUCH_DOWN) { return GR_TOUCH_EV_DOWN; }
    if (p == GR_R_TOUCH_MOVE) { return GR_TOUCH_EV_MOVE; }
    if (p == GR_R_TOUCH_UP) { return GR_TOUCH_EV_UP; }
    if (p == GR_R_TOUCH_CANCEL) { return GR_TOUCH_EV_CANCEL; }
    return GR_TOUCH_EV_NONE;
}

static int on_canvas_touch(GrRid widget, const RavenTouchEventArg *event, void *user_data) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (!slot || !slot->active || !event || slot->canvas_id != widget || !slot->touch_events_enabled) {
        return GR_R_FALSE;
    }
    GrGfxTouchEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.phase = map_touch_phase((int)event->phase);
    ev.window_handle = slot->handle;
    ev.finger_id = (int32_t)event->id;
    ev.x = event->local_x;
    ev.y = event->local_y;
    ev.pressure = event->pressure;
    ev.width = event->width;
    ev.height = event->height;
    ev.count = (int32_t)event->count;
    ev.modifiers = (uint32_t)event->modifiers;
    push_touch_event(ev);
    return slot->touch_consume ? GR_R_TRUE : GR_R_FALSE;
}

static uint32_t map_gesture_phase(int p) {
    if (p == GR_R_GESTURE_BEGIN) { return GR_GESTURE_EV_BEGIN; }
    if (p == GR_R_GESTURE_UPDATE) { return GR_GESTURE_EV_UPDATE; }
    if (p == GR_R_GESTURE_END) { return GR_GESTURE_EV_END; }
    return GR_GESTURE_EV_NONE;
}

static uint32_t map_gesture_kind(int k) {
    if (k == GR_R_GESTURE_PINCH) { return GR_GESTURE_EV_KIND_PINCH; }
    if (k == GR_R_GESTURE_SWIPE) { return GR_GESTURE_EV_KIND_SWIPE; }
    return GR_GESTURE_EV_KIND_NONE;
}

static uint32_t map_gesture_device(int d) {
    if (d == GR_R_GESTURE_DEVICE_TOUCHSCREEN) { return GR_GESTURE_EV_DEV_TOUCHSCREEN; }
    if (d == GR_R_GESTURE_DEVICE_TRACKPAD) { return GR_GESTURE_EV_DEV_TRACKPAD; }
    return GR_GESTURE_EV_DEV_NONE;
}

static int on_canvas_gesture(GrRid widget, const RavenGestureEventArg *event, void *user_data) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (!slot || !slot->active || !event || slot->canvas_id != widget || !slot->gesture_events_enabled) {
        return GR_R_FALSE;
    }
    GrGfxGestureEvent ev;
    memset(&ev, 0, sizeof(ev));
    ev.phase = map_gesture_phase((int)event->phase);
    ev.kind = map_gesture_kind((int)event->kind);
    ev.device = map_gesture_device((int)event->device);
    ev.window_handle = slot->handle;
    ev.x = event->local_x;
    ev.y = event->local_y;
    ev.scale = event->scale;
    ev.scale_delta = event->scale_delta;
    ev.pan_x = event->pan_x;
    ev.pan_y = event->pan_y;
    ev.total_x = event->total_x;
    ev.total_y = event->total_y;
    ev.rotation = event->rotation;
    ev.rotation_delta = event->rotation_delta;
    ev.fingers = (int32_t)event->fingers;
    ev.cancelled = event->cancelled ? 1 : 0;
    push_gesture_event(ev);
    return slot->gesture_consume ? GR_R_TRUE : GR_R_FALSE;
}

static void on_raven_action(GrRid sender, const char *action, void *user_data) {
    (void)user_data;
    if (!action) {
        return;
    }
    if (g_gfx.act_count >= GR_ACTION_RING_CAP) {
        g_gfx.act_head = (g_gfx.act_head + 1u) % GR_ACTION_RING_CAP;
        g_gfx.act_count--;
    }
    uint32_t tail = (g_gfx.act_head + g_gfx.act_count) % GR_ACTION_RING_CAP;
    GrQueuedAction *qa = &g_gfx.act_ring[tail];
    qa->sender = sender;
    size_t n = strlen(action);
    if (n >= GR_ACTION_NAME_MAX) {
        n = GR_ACTION_NAME_MAX - 1;
    }
    memcpy(qa->name, action, n);
    qa->name[n] = '\0';
    qa->name_len = (uint32_t)n;
    g_gfx.act_count++;
}

static void on_raven_timer(GrRid timer, void *user_data) {
    (void)user_data;
    if (g_gfx.timer_count >= GR_TIMER_RING_CAP) {
        g_gfx.timer_head = (g_gfx.timer_head + 1u) % GR_TIMER_RING_CAP;
        g_gfx.timer_count--;
    }
    uint32_t tail = (g_gfx.timer_head + g_gfx.timer_count) % GR_TIMER_RING_CAP;
    g_gfx.timer_ring[tail] = timer;
    g_gfx.timer_count++;
}

static void on_raven_error(RavenErrorArg code, RavenSeverityArg severity, const char *detail) {
    if (g_gfx.err_count >= GR_ERROR_RING_CAP) {
        g_gfx.err_head = (g_gfx.err_head + 1u) % GR_ERROR_RING_CAP;
        g_gfx.err_count--;
    }
    uint32_t tail = (g_gfx.err_head + g_gfx.err_count) % GR_ERROR_RING_CAP;
    GrQueuedError *qe = &g_gfx.err_ring[tail];
    qe->code = (int32_t)code;
    qe->severity = (int32_t)severity;
    size_t n = detail ? strlen(detail) : 0u;
    if (n >= GR_ERROR_DETAIL_MAX) {
        n = GR_ERROR_DETAIL_MAX - 1;
    }
    if (n > 0u) {
        memcpy(qe->detail, detail, n);
    }
    qe->detail[n] = '\0';
    qe->detail_len = (uint32_t)n;
    g_gfx.err_count++;
}

// ============================================================================
// Rounded-corner clip masking cache (bounded RGBA retention + LRU SDF textures)
// ============================================================================

static float gr_fabsf(float x) {
    return (x < 0.0f) ? -x : x;
}

static float gr_sqrtf(float x) {
    if (!(x > 0.0f)) {
        return 0.0f;
    }
    uint32_t bits = 0;
    memcpy(&bits, &x, sizeof(bits));
    if ((bits & 0x7F800000u) == 0x7F800000u) {
        return 0.0f;
    }
    bits = 0x1fbd1df5u + (bits >> 1);
    float y = 0.0f;
    memcpy(&y, &bits, sizeof(y));
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    y = 0.5f * (y + x / y);
    return y;
}

static int32_t gr_q_halfpx(float v) {
    if (v != v) { return 0; }
    float s = v * 2.0f;
    if (s > 1000000.0f) { return 1000000; }
    if (s < -1000000.0f) { return -1000000; }
    return (int32_t)((s >= 0.0f) ? (s + 0.5f) : (s - 0.5f));
}

static void deferred_tex_flush(int force_all) {
    int dst = 0;
    for (int i = 0; i < g_gfx.deferred_tex_count; i++) {
        GrDeferredTex dt = g_gfx.deferred_tex[i];
        int ready = force_all || (g_gfx.paint_frame_seq >= dt.retire_frame + 2u);
        if (ready) {
            if (rid_valid(dt.tex_id)) {
                g_gfx.api.Rtexture_destroy(dt.tex_id);
            }
        } else {
            g_gfx.deferred_tex[dst++] = dt;
        }
    }
    g_gfx.deferred_tex_count = dst;
}

static int deferred_tex_has_capacity(void) {
    if (g_gfx.deferred_tex_count < GR_DEFERRED_TEX_CAP) {
        return 1;
    }
    for (int i = 0; i < g_gfx.deferred_tex_count; i++) {
        if (g_gfx.deferred_tex[i].retire_frame < g_gfx.paint_frame_seq) {
            return 1;
        }
    }
    return 0;
}

// Defense(deferred_tex_retire): keeps retired GPU textures alive for 2 paint
// frames; when all GR_DEFERRED_TEX_CAP slots are full, reclaims a >=1-frame-old
// slot or destroys tex_id immediately so queued deletions remain bounded.
// Cost: immediate free risks GPU use-after-free; unbounded queue leaks VRAM.
static int deferred_tex_enqueue(GrRid tex_id) {
    if (!rid_valid(tex_id)) {
        return 0;
    }
    if (g_gfx.deferred_tex_count >= GR_DEFERRED_TEX_CAP) {
        deferred_tex_flush(0);
    }
    if (g_gfx.deferred_tex_count >= GR_DEFERRED_TEX_CAP) {
        // Queue saturated with recent-frame textures: reclaim oldest entry that
        // is at least 1 frame old before failing closed.
        int victim = -1;
        for (int i = 0; i < g_gfx.deferred_tex_count; i++) {
            if (g_gfx.deferred_tex[i].retire_frame < g_gfx.paint_frame_seq) {
                victim = i;
                break;
            }
        }
        if (victim >= 0) {
            g_gfx.api.Rtexture_destroy(g_gfx.deferred_tex[victim].tex_id);
            g_gfx.deferred_tex[victim] = g_gfx.deferred_tex[g_gfx.deferred_tex_count - 1];
            g_gfx.deferred_tex_count--;
        } else {
            g_gfx.api.Rtexture_destroy(tex_id);
            return 0;
        }
    }
    g_gfx.deferred_tex[g_gfx.deferred_tex_count].tex_id = tex_id;
    g_gfx.deferred_tex[g_gfx.deferred_tex_count].retire_frame = g_gfx.paint_frame_seq;
    g_gfx.deferred_tex_count++;
    return 1;
}

static void mask_cache_invalidate_tex(GrRid tex_id) {
    for (int i = 0; i < GR_MASK_CACHE_SLOTS; i++) {
        if (g_gfx.mask_cache[i].active && g_gfx.mask_cache[i].src_tex == tex_id) {
            if (rid_valid(g_gfx.mask_cache[i].masked_tex)) {
                deferred_tex_enqueue(g_gfx.mask_cache[i].masked_tex);
            }
            memset(&g_gfx.mask_cache[i], 0, sizeof(g_gfx.mask_cache[i]));
        }
    }
}

static void tex_src_free_slot(GrTexSource *slot) {
    if (!slot || !slot->rgba) {
        return;
    }
    if (rid_valid(slot->tex_id)) {
        mask_cache_invalidate_tex(slot->tex_id);
    }
    free(slot->rgba);
    if (g_gfx.src_tex_bytes >= slot->bytes) {
        g_gfx.src_tex_bytes -= slot->bytes;
    } else {
        g_gfx.src_tex_bytes = 0;
    }
    memset(slot, 0, sizeof(*slot));
}

static GrTexSource *tex_src_find(GrRid tex_id) {
    if (!rid_valid(tex_id)) {
        return NULL;
    }
    for (int i = 0; i < GR_SRC_TEX_SLOTS; i++) {
        if (g_gfx.src_tex[i].rgba && g_gfx.src_tex[i].tex_id == tex_id) {
            g_gfx.src_tex[i].last_use = ++g_gfx.cache_tick;
            return &g_gfx.src_tex[i];
        }
    }
    return NULL;
}

static void tex_src_evict_lru(void) {
    int victim = -1;
    uint64_t oldest = UINT64_MAX;
    for (int i = 0; i < GR_SRC_TEX_SLOTS; i++) {
        if (g_gfx.src_tex[i].rgba && g_gfx.src_tex[i].last_use < oldest) {
            oldest = g_gfx.src_tex[i].last_use;
            victim = i;
        }
    }
    if (victim >= 0) {
        tex_src_free_slot(&g_gfx.src_tex[victim]);
    }
}

static void tex_src_store(GrRid tex_id, const uint8_t *rgba, int32_t w, int32_t h) {
    if (!rid_valid(tex_id) || !rgba || w <= 0 || h <= 0) {
        return;
    }
    uint64_t bytes = (uint64_t)(uint32_t)w * (uint64_t)(uint32_t)h * 4u;
    if (bytes == 0 || bytes > GR_SRC_TEX_MAX_SINGLE) {
        return;
    }

    GrTexSource *existing = tex_src_find(tex_id);
    uint32_t next_gen = 1u;
    if (existing) {
        next_gen = existing->gen + 1u;
        if (next_gen == 0u) { next_gen = 1u; }
        tex_src_free_slot(existing);
    }

    while (g_gfx.src_tex_bytes + (size_t)bytes > GR_SRC_TEX_MAX_TOTAL) {
        size_t before = g_gfx.src_tex_bytes;
        tex_src_evict_lru();
        if (g_gfx.src_tex_bytes >= before) {
            return;
        }
    }

    GrTexSource *dst = NULL;
    for (int i = 0; i < GR_SRC_TEX_SLOTS; i++) {
        if (!g_gfx.src_tex[i].rgba) {
            dst = &g_gfx.src_tex[i];
            break;
        }
    }
    if (!dst) {
        tex_src_evict_lru();
        for (int i = 0; i < GR_SRC_TEX_SLOTS; i++) {
            if (!g_gfx.src_tex[i].rgba) {
                dst = &g_gfx.src_tex[i];
                break;
            }
        }
    }
    if (!dst) {
        return;
    }

    uint8_t *copy = (uint8_t *)malloc((size_t)bytes);
    if (!copy) {
        return;
    }
    memcpy(copy, rgba, (size_t)bytes);
    dst->tex_id = tex_id;
    dst->w = w;
    dst->h = h;
    dst->gen = next_gen;
    dst->rgba = copy;
    dst->bytes = (size_t)bytes;
    dst->last_use = ++g_gfx.cache_tick;
    g_gfx.src_tex_bytes += (size_t)bytes;
}

static void tex_src_remove(GrRid tex_id) {
    if (!rid_valid(tex_id)) {
        return;
    }
    mask_cache_invalidate_tex(tex_id);
    for (int i = 0; i < GR_SRC_TEX_SLOTS; i++) {
        if (g_gfx.src_tex[i].rgba && g_gfx.src_tex[i].tex_id == tex_id) {
            tex_src_free_slot(&g_gfx.src_tex[i]);
            return;
        }
    }
}

static void tex_cache_shutdown(void) {
    deferred_tex_flush(1);
    for (int i = 0; i < GR_MASK_CACHE_SLOTS; i++) {
        if (g_gfx.mask_cache[i].active && rid_valid(g_gfx.mask_cache[i].masked_tex)) {
            g_gfx.api.Rtexture_destroy(g_gfx.mask_cache[i].masked_tex);
        }
        memset(&g_gfx.mask_cache[i], 0, sizeof(g_gfx.mask_cache[i]));
    }
    for (int i = 0; i < GR_SHADOW_CACHE_SLOTS; i++) {
        if (g_gfx.shadow_cache[i].active && rid_valid(g_gfx.shadow_cache[i].tex)) {
            g_gfx.api.Rtexture_destroy(g_gfx.shadow_cache[i].tex);
        }
        memset(&g_gfx.shadow_cache[i], 0, sizeof(g_gfx.shadow_cache[i]));
    }
    for (int i = 0; i < GR_GRAD_CACHE_SLOTS; i++) {
        if (g_gfx.grad_cache[i].active && rid_valid(g_gfx.grad_cache[i].tex)) {
            g_gfx.api.Rtexture_destroy(g_gfx.grad_cache[i].tex);
        }
        memset(&g_gfx.grad_cache[i], 0, sizeof(g_gfx.grad_cache[i]));
    }
    for (int i = 0; i < GR_LAYER_CACHE_SLOTS; i++) {
        if (g_gfx.layer_cache[i].active && rid_valid(g_gfx.layer_cache[i].tex)) {
            g_gfx.api.Rtexture_destroy(g_gfx.layer_cache[i].tex);
        }
        memset(&g_gfx.layer_cache[i], 0, sizeof(g_gfx.layer_cache[i]));
    }
    if (rid_valid(g_gfx.shader_image_uv)) {
        g_gfx.api.Rshader_destroy(g_gfx.shader_image_uv);
        g_gfx.shader_image_uv = GR_R_INVALID_ID;
    }
    if (rid_valid(g_gfx.shader_round_rect)) {
        g_gfx.api.Rshader_destroy(g_gfx.shader_round_rect);
        g_gfx.shader_round_rect = GR_R_INVALID_ID;
    }
    if (rid_valid(g_gfx.shader_grad_linear)) {
        g_gfx.api.Rshader_destroy(g_gfx.shader_grad_linear);
        g_gfx.shader_grad_linear = GR_R_INVALID_ID;
    }
    if (rid_valid(g_gfx.shader_grad_radial)) {
        g_gfx.api.Rshader_destroy(g_gfx.shader_grad_radial);
        g_gfx.shader_grad_radial = GR_R_INVALID_ID;
    }
    if (rid_valid(g_gfx.shader_shadow)) {
        g_gfx.api.Rshader_destroy(g_gfx.shader_shadow);
        g_gfx.shader_shadow = GR_R_INVALID_ID;
    }
    g_gfx.shader_image_uv_tried = 0;
    g_gfx.shader_round_rect_tried = 0;
    g_gfx.shader_grad_linear_tried = 0;
    g_gfx.shader_grad_radial_tried = 0;
    g_gfx.shader_shadow_tried = 0;
    for (int i = 0; i < GR_SRC_TEX_SLOTS; i++) {
        if (g_gfx.src_tex[i].rgba) {
            free(g_gfx.src_tex[i].rgba);
        }
        memset(&g_gfx.src_tex[i], 0, sizeof(g_gfx.src_tex[i]));
    }
    g_gfx.src_tex_bytes = 0;
}

static void sample_rgba_bilinear(
    const uint8_t *src,
    int            sw,
    int            sh,
    float          u,
    float          v,
    uint8_t        out[4]
) {
    float fx = u * (float)sw - 0.5f;
    float fy = v * (float)sh - 0.5f;
    int x0 = (int)(fx >= 0.0f ? fx : (fx - 1.0f));
    int y0 = (int)(fy >= 0.0f ? fy : (fy - 1.0f));
    float tx = fx - (float)x0;
    float ty = fy - (float)y0;
    if (tx < 0.0f) { tx = 0.0f; }
    if (tx > 1.0f) { tx = 1.0f; }
    if (ty < 0.0f) { ty = 0.0f; }
    if (ty > 1.0f) { ty = 1.0f; }
    int x1 = x0 + 1;
    int y1 = y0 + 1;
    if (x0 < 0) { x0 = 0; }
    if (x0 >= sw) { x0 = sw - 1; }
    if (x1 < 0) { x1 = 0; }
    if (x1 >= sw) { x1 = sw - 1; }
    if (y0 < 0) { y0 = 0; }
    if (y0 >= sh) { y0 = sh - 1; }
    if (y1 < 0) { y1 = 0; }
    if (y1 >= sh) { y1 = sh - 1; }

    const uint8_t *p00 = src + ((size_t)y0 * (size_t)sw + (size_t)x0) * 4u;
    const uint8_t *p10 = src + ((size_t)y0 * (size_t)sw + (size_t)x1) * 4u;
    const uint8_t *p01 = src + ((size_t)y1 * (size_t)sw + (size_t)x0) * 4u;
    const uint8_t *p11 = src + ((size_t)y1 * (size_t)sw + (size_t)x1) * 4u;

    float w00 = (1.0f - tx) * (1.0f - ty);
    float w10 = tx * (1.0f - ty);
    float w01 = (1.0f - tx) * ty;
    float w11 = tx * ty;
    float a00 = (float)p00[3] * w00;
    float a10 = (float)p10[3] * w10;
    float a01 = (float)p01[3] * w01;
    float a11 = (float)p11[3] * w11;
    float sum_a = a00 + a10 + a01 + a11;
    if (sum_a > 0.001f) {
        float inv_a = 1.0f / sum_a;
        for (int ch = 0; ch < 3; ch++) {
            float val = (p00[ch] * a00 + p10[ch] * a10 + p01[ch] * a01 + p11[ch] * a11) * inv_a + 0.5f;
            if (val < 0.0f) { val = 0.0f; }
            if (val > 255.0f) { val = 255.0f; }
            out[ch] = (uint8_t)val;
        }
    } else {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    }
    float aval = sum_a + 0.5f;
    if (aval < 0.0f) { aval = 0.0f; }
    if (aval > 255.0f) { aval = 255.0f; }
    out[3] = (uint8_t)aval;
}

static float gr_erf_approx(float x) {
    float s = (x < 0.0f) ? -1.0f : 1.0f;
    float t = gr_fabsf(x);
    if (t > 6.0f) {
        return s;
    }
    float p = 1.0f + t * (0.278393f + t * (0.230389f + t * (0.000972f + t * 0.078108f)));
    float p2 = p * p;
    float p4 = p2 * p2;
    return s * (1.0f - 1.0f / p4);
}

#include "raven_compositor.h"

static void on_canvas_paint(
    GrRid       widget,
    GrRPainter *painter,
    float       width,
    float       height,
    void       *user_data
) {
    GrWindowSlot *slot = (GrWindowSlot *)user_data;
    if (!slot || !slot->active || !painter || slot->canvas_id != widget) {
        return;
    }
    slot->last_canvas_w = width;
    slot->last_canvas_h = height;
    float win_scale = (rid_valid(slot->window_id) && g_gfx.api.Rwindow_get_scale)
        ? g_gfx.api.Rwindow_get_scale(slot->window_id)
        : 1.0f;
    if (!gr_is_finite(win_scale) || win_scale <= 0.0f || win_scale > 64.0f) {
        win_scale = 1.0f;
    }
    slot->last_canvas_scale = win_scale;
    g_gfx.paint_frame_seq++;
    deferred_tex_flush(0);

    GrClipEntry clip_stack[GR_MAX_CLIP_DEPTH];
    int clip_depth = 0;
    int clip_overflow = 0;
    int rounded_clip_count = 0;

    GrMat2D xform_stack[GR_MAX_TRANSFORM_DEPTH];
    int xform_depth = 0;
    int xform_overflow = 0;
    GrMat2D cur_xform = gr_mat_identity();

    char text_stack[1024];
    int has_scroll = (slot->scroll_x != 0.0f || slot->scroll_y != 0.0f)
        && gr_is_finite(slot->scroll_x) && gr_is_finite(slot->scroll_y);

    for (size_t i = 0; i < slot->cmd_count; i++) {
        const GrDisplayCmd *c = &slot->cmds[i];
        float r, g, b, a;
        unpack_rgba(c->rgba, &r, &g, &b, &a);
        // Defense(retained_scroll_shift): shifts non-fixed commands at root translation
        // without mutating cur_xform or copying slot->cmds; skips non-finite results.
        // Cost: nested transforms or fixed chrome drift when scroll modifies cur_xform.
        GrMat2D eff_xform = cur_xform;
        if (has_scroll && (c->flags & GR_DL_FLAG_FIXED) == 0u) {
            float stx = eff_xform.tx + slot->scroll_x;
            float sty = eff_xform.ty + slot->scroll_y;
            if (gr_is_finite(stx) && gr_is_finite(sty)) {
                eff_xform.tx = stx;
                eff_xform.ty = sty;
            }
        }
        int aa_xform = gr_mat_is_axis_aligned(eff_xform);
        int pos_aa_xform = aa_xform && eff_xform.a > 0.0f && eff_xform.d > 0.0f;

        switch (c->kind) {
            case GR_CMD_RECT: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                GrRadii8 radii;
                size_t off = 0u;
                if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
                    break;
                }
                if (aa_xform) {
                    float nx, ny, nw, nh;
                    GrRadii8 nr;
                    if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &radii, &nx, &ny, &nw, &nh, &nr)) {
                        break;
                    }
                    if (rounded_clip_count > 0) {
                        draw_rect8_with_rounded_clips(painter, nx, ny, nw, nh, &nr, r, g, b, a, clip_stack, clip_depth);
                    } else {
                        draw_rect8_raw(painter, nx, ny, nw, nh, &nr, r, g, b, a);
                    }
                } else if (gr_radii8_max(&radii) < 0.25f && rounded_clip_count == 0) {
                    float x0, y0, x1, y1, x2, y2, x3, y3;
                    gr_mat_apply(eff_xform, c->x, c->y, &x0, &y0);
                    gr_mat_apply(eff_xform, c->x + c->w, c->y, &x1, &y1);
                    gr_mat_apply(eff_xform, c->x + c->w, c->y + c->h, &x2, &y2);
                    gr_mat_apply(eff_xform, c->x, c->y + c->h, &x3, &y3);
                    if (!gr_is_finite(x0) || !gr_is_finite(y0) || !gr_is_finite(x1) || !gr_is_finite(y1)
                        || !gr_is_finite(x2) || !gr_is_finite(y2) || !gr_is_finite(x3) || !gr_is_finite(y3))
                    {
                        break;
                    }
                    g_gfx.api.Rdraw_triangle(painter, x0, y0, x1, y1, x2, y2, r, g, b, a);
                    g_gfx.api.Rdraw_triangle(painter, x0, y0, x2, y2, x3, y3, r, g, b, a);
                } else {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                }
                break;
            }

            case GR_CMD_RECT_OUTLINE: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || !gr_is_finite(c->p1) || c->w <= 0.0f || c->h <= 0.0f
                    || c->p1 <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                GrRadii8 radii;
                size_t off = 0u;
                if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
                    break;
                }
                if (aa_xform) {
                    float nx, ny, nw, nh;
                    GrRadii8 nr;
                    if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &radii, &nx, &ny, &nw, &nh, &nr)) {
                        break;
                    }
                    float sc = gr_sqrtf(gr_fabsf(eff_xform.a * eff_xform.d));
                    float thick = c->p1 * (sc > 0.01f ? sc : 1.0f);
                    if (!gr_is_finite(thick)) { break; }
                    draw_rect_outline8_raw(painter, nx, ny, nw, nh, &nr, thick, r, g, b, a);
                } else {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                }
                break;
            }

            case GR_CMD_SHADOW: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || !gr_is_finite(c->p1) || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                GrRadii8 radii;
                size_t off = 0u;
                if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
                    break;
                }
                int cutout = 0;
                float cut_x = 0.0f, cut_y = 0.0f, cut_w = 0.0f, cut_h = 0.0f;
                GrRadii8 cut_r = gr_radii8_zero();
                if (!gr_decode_shadow_cutout(slot, c, off, &radii, &cutout, &cut_x, &cut_y, &cut_w, &cut_h, &cut_r)) {
                    break;
                }
                if (aa_xform) {
                    float nx, ny, nw, nh;
                    GrRadii8 nr;
                    if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &radii, &nx, &ny, &nw, &nh, &nr)) {
                        break;
                    }
                    float ncx = nx, ncy = ny, ncw = nw, nch = nh;
                    GrRadii8 ncr = nr;
                    if (cutout) {
                        if (!gr_mat_transform_rect_aa8(eff_xform, cut_x, cut_y, cut_w, cut_h, &cut_r, &ncx, &ncy, &ncw, &nch, &ncr)) {
                            break;
                        }
                    }
                    float sc = gr_sqrtf(gr_fabsf(eff_xform.a * eff_xform.d));
                    float blur = (c->p1 > 0.0f ? c->p1 : 0.0f) * (sc > 0.01f ? sc : 1.0f);
                    draw_outer_shadow8(
                        painter, nx, ny, nw, nh, &nr, blur, cutout,
                        ncx - nx, ncy - ny, ncw, nch, &ncr,
                        r, g, b, a
                    );
                } else {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                }
                break;
            }

            case GR_CMD_INSET_SHADOW: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || !gr_is_finite(c->p1) || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                GrRadii8 radii;
                size_t off = 0u;
                if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
                    break;
                }
                float ox = 0.0f, oy = 0.0f, spread = 0.0f;
                const uint8_t *sb = NULL;
                size_t sb_len = 0u;
                if (!gr_sideband_slice(slot, c, &sb, &sb_len)) {
                    break;
                }
                if (sb_len > off) {
                    if (sb_len - off < 12u) {
                        break;
                    }
                    ox = gr_read_f32_le(sb + off);
                    oy = gr_read_f32_le(sb + off + 4u);
                    spread = gr_read_f32_le(sb + off + 8u);
                    if (!gr_is_finite(ox) || !gr_is_finite(oy) || !gr_is_finite(spread)) {
                        break;
                    }
                }
                if (aa_xform) {
                    float nx, ny, nw, nh;
                    GrRadii8 nr;
                    if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &radii, &nx, &ny, &nw, &nh, &nr)) {
                        break;
                    }
                    float sc = gr_sqrtf(gr_fabsf(eff_xform.a * eff_xform.d));
                    float eff_sc = (sc > 0.01f) ? sc : 1.0f;
                    draw_inset_shadow8(
                        painter, nx, ny, nw, nh, &nr,
                        ox * eff_xform.a, oy * eff_xform.d,
                        (c->p1 > 0.0f ? c->p1 : 0.0f) * eff_sc,
                        spread * eff_sc,
                        r, g, b, a
                    );
                } else {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                }
                break;
            }

            case GR_CMD_GRADIENT: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || c->w <= 0.0f || c->h <= 0.0f)
                {
                    break;
                }
                if (pos_aa_xform) {
                    GrRadii8 radii;
                    GrGradientSpec gs;
                    if (!gr_decode_gradient(slot, c, c->w, c->h, &radii, &gs)) {
                        break;
                    }
                    float nx, ny, nw, nh;
                    GrRadii8 nr;
                    if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &radii, &nx, &ny, &nw, &nh, &nr)
                        || nw <= 0.0f || nh <= 0.0f)
                    {
                        break;
                    }
                    if (try_draw_gradient_gpu(painter, nx, ny, nw, nh, &nr, &gs, clip_stack, clip_depth)) {
                        break;
                    }
                    GrRid tex = resolve_gradient_tex(nx, ny, nw, nh, &nr, &gs, clip_stack, clip_depth);
                    if (rid_valid(tex)) {
                        g_gfx.api.Rdraw_image(painter, tex, nx, ny, nw, nh, 1.0f, 1.0f, 1.0f, 1.0f);
                    }
                } else {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                }
                break;
            }

            case GR_CMD_LINE: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || !gr_is_finite(c->p1) || c->p1 <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                float x0, y0, x1, y1;
                gr_mat_apply(eff_xform, c->x, c->y, &x0, &y0);
                gr_mat_apply(eff_xform, c->w, c->h, &x1, &y1);
                float sc = gr_sqrtf(gr_fabsf(eff_xform.a * eff_xform.d - eff_xform.b * eff_xform.c));
                g_gfx.api.Rdraw_line(painter, x0, y0, x1, y1, c->p1 * (sc > 0.01f ? sc : 1.0f), r, g, b, a);
                break;
            }

            case GR_CMD_CIRCLE: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->p0) || c->p0 <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                if (aa_xform && gr_fabsf(gr_fabsf(eff_xform.a) - gr_fabsf(eff_xform.d)) < 1e-3f) {
                    float cx, cy;
                    gr_mat_apply(eff_xform, c->x, c->y, &cx, &cy);
                    g_gfx.api.Rdraw_circle(painter, cx, cy, c->p0 * gr_fabsf(eff_xform.a), r, g, b, a);
                } else {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                }
                break;
            }

            case GR_CMD_TEXT: {
                if (c->text_len == 0u) {
                    break;
                }
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->p1)) {
                    break;
                }
                size_t ts = (size_t)c->text_start;
                size_t tl = (size_t)c->text_len;
                if (!slot->text_buf || ts > slot->text_len || tl > slot->text_len - ts) {
                    break;
                }
                int heap_used = 0;
                char *str = alloc_cstr_from_slice(
                    slot->text_buf + ts,
                    (int64_t)tl,
                    text_stack,
                    sizeof(text_stack),
                    &heap_used
                );
                GrRid font = (c->resource_id == 0u) ? GR_R_INVALID_ID : (GrRid)c->resource_id;
                float tx, ty;
                gr_mat_apply(eff_xform, c->x, c->y, &tx, &ty);
                float sc = gr_sqrtf(gr_fabsf(eff_xform.a * eff_xform.d - eff_xform.b * eff_xform.c));
                g_gfx.api.Rdraw_text(painter, font, c->p1 * (sc > 0.01f ? sc : 1.0f), tx, ty, str, r, g, b, a);
                if (heap_used) {
                    free(str);
                }
                break;
            }

            case GR_CMD_IMAGE:
            case GR_CMD_IMAGE_SUBRECT: {
                if (c->resource_id == 0u || c->resource_id == GR_R_INVALID_ID) {
                    break;
                }
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
                {
                    break;
                }
                float uv[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
                int is_subrect = (c->kind == GR_CMD_IMAGE_SUBRECT);
                if (is_subrect) {
                    const uint8_t *sb = NULL;
                    size_t sb_len = 0u;
                    if (!gr_sideband_slice(slot, c, &sb, &sb_len) || sb_len < 16u) {
                        break;
                    }
                    int uv_ok = 1;
                    for (int k = 0; k < 4; k++) {
                        uv[k] = gr_read_f32_le(sb + (size_t)k * 4u);
                        if (!gr_is_finite(uv[k])) { uv_ok = 0; break; }
                    }
                    if (!uv_ok || uv[0] < 0.0f || uv[2] > 1.0f || uv[0] >= uv[2]
                        || uv[1] < 0.0f || uv[3] > 1.0f || uv[1] >= uv[3])
                    {
                        break;
                    }
                }
                if (!aa_xform) {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                    break;
                }
                int flip_x = (eff_xform.a < 0.0f);
                int flip_y = (eff_xform.d < 0.0f);
                int is_flipped = flip_x || flip_y;
                GrRadii8 zr = gr_radii8_zero();
                float nx, ny, nw, nh;
                GrRadii8 nr;
                if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &zr, &nx, &ny, &nw, &nh, &nr)
                    || nw <= 0.0f || nh <= 0.0f)
                {
                    break;
                }
                float eff_uv[4] = {
                    flip_x ? uv[2] : uv[0],
                    flip_y ? uv[3] : uv[1],
                    flip_x ? uv[0] : uv[2],
                    flip_y ? uv[1] : uv[3]
                };
                GrRid src_tex = (GrRid)c->resource_id;
                if ((is_subrect || is_flipped || rounded_clip_count > 0)
                    && try_draw_image_uv_gpu(
                        painter, src_tex, nx, ny, nw, nh, eff_uv, r, g, b, a, clip_stack, clip_depth
                    ))
                {
                    break;
                }
                if (is_flipped) {
                    draw_rotated_cmd_cached(painter, slot, i, eff_xform, clip_stack, clip_depth);
                    break;
                }
                GrRid draw_tex = src_tex;
                if (is_subrect || rounded_clip_count > 0) {
                    draw_tex = resolve_clipped_subrect_image(
                        src_tex, nx, ny, nw, nh, uv, clip_stack, clip_depth
                    );
                }
                if (rid_valid(draw_tex)) {
                    g_gfx.api.Rdraw_image(painter, draw_tex, nx, ny, nw, nh, r, g, b, a);
                }
                break;
            }

            case GR_CMD_GLASS: {
                if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                    || !gr_is_finite(c->w) || !gr_is_finite(c->h)
                    || c->w <= 0.0f || c->h <= 0.0f)
                {
                    break;
                }
                GrRadii8 radii;
                size_t off = 0u;
                if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
                    break;
                }
                if (aa_xform) {
                    float nx, ny, nw, nh;
                    GrRadii8 nr;
                    if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, c->w, c->h, &radii, &nx, &ny, &nw, &nh, &nr)) {
                        break;
                    }
                    draw_glass8_raw(painter, nx, ny, nw, nh, &nr, r, g, b, a);
                } else {
                    float ax0, ay0, ax1, ay1;
                    gr_mat_transform_aabb(eff_xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
                    if (!gr_is_finite(ax0) || !gr_is_finite(ay0) || !gr_is_finite(ax1) || !gr_is_finite(ay1)
                        || !gr_is_finite(ax1 - ax0) || !gr_is_finite(ay1 - ay0))
                    {
                        break;
                    }
                    g_gfx.api.Rdraw_glass(painter, ax0, ay0, ax1 - ax0, ay1 - ay0, 0.0f, r, g, b, a);
                }
                break;
            }

            case GR_CMD_PUSH_CLIP: {
                if (clip_depth < GR_MAX_CLIP_DEPTH) {
                    GrRadii8 radii;
                    size_t off = 0u;
                    if (!gr_is_finite(c->x) || !gr_is_finite(c->y)
                        || !gr_is_finite(c->w) || !gr_is_finite(c->h))
                    {
                        clip_overflow++;
                        break;
                    }
                    float cw = (c->w > 0.0f) ? c->w : 0.0f;
                    float ch = (c->h > 0.0f) ? c->h : 0.0f;
                    if (!gr_extract_radii8(slot, c, cw, ch, &radii, &off)) {
                        clip_overflow++;
                        break;
                    }
                    float nx, ny, nw, nh;
                    GrRadii8 nr = gr_radii8_zero();
                    if (aa_xform) {
                        if (!gr_mat_transform_rect_aa8(eff_xform, c->x, c->y, cw, ch, &radii, &nx, &ny, &nw, &nh, &nr)) {
                            clip_overflow++;
                            break;
                        }
                    } else {
                        float ax0, ay0, ax1, ay1;
                        gr_mat_transform_aabb(eff_xform, c->x, c->y, cw, ch, &ax0, &ay0, &ax1, &ay1);
                        nx = ax0; ny = ay0; nw = ax1 - ax0; nh = ay1 - ay0;
                        if (!gr_is_finite(nx) || !gr_is_finite(ny) || !gr_is_finite(nw) || !gr_is_finite(nh)) {
                            clip_overflow++;
                            break;
                        }
                    }
                    int has_r = (gr_radii8_max(&nr) > 0.25f) ? 1 : 0;
                    memset(&clip_stack[clip_depth], 0, sizeof(clip_stack[clip_depth]));
                    clip_stack[clip_depth].x = nx;
                    clip_stack[clip_depth].y = ny;
                    clip_stack[clip_depth].w = nw;
                    clip_stack[clip_depth].h = nh;
                    clip_stack[clip_depth].radii = nr;
                    clip_stack[clip_depth].has_radius = has_r;
                    if (has_r) {
                        rounded_clip_count++;
                    }
                    g_gfx.api.Rdraw_push_clip_rect(painter, nx, ny, nw, nh);
                    clip_depth++;
                } else {
                    clip_overflow++;
                }
                break;
            }

            case GR_CMD_PUSH_CLIP_PATH:
                if (clip_depth < GR_MAX_CLIP_DEPTH) {
                    i = execute_clip_path_block(painter, slot, i, eff_xform, clip_stack, clip_depth);
                } else {
                    clip_overflow++;
                }
                break;

            case GR_CMD_MASK_CONTENT_SPLIT:
                break;

            case GR_CMD_POP_CLIP:
                if (clip_overflow > 0) {
                    clip_overflow--;
                } else if (clip_depth > 0) {
                    clip_depth--;
                    if (clip_stack[clip_depth].has_radius && rounded_clip_count > 0) {
                        rounded_clip_count--;
                    }
                    g_gfx.api.Rdraw_pop_clip_rect(painter);
                }
                break;

            case GR_CMD_PUSH_TRANSFORM:
                if (xform_depth < GR_MAX_TRANSFORM_DEPTH) {
                    xform_stack[xform_depth++] = cur_xform;
                    GrMat2D m = { c->x, c->y, c->w, c->h, c->p0, c->p1 };
                    if (gr_mat_is_finite(m)) {
                        GrMat2D next = gr_mat_mul(cur_xform, m);
                        if (gr_mat_is_finite(next)) {
                            cur_xform = next;
                        }
                    }
                } else {
                    xform_overflow++;
                }
                break;

            case GR_CMD_POP_TRANSFORM:
                if (xform_overflow > 0) {
                    xform_overflow--;
                } else if (xform_depth > 0) {
                    cur_xform = xform_stack[--xform_depth];
                }
                break;

            case GR_CMD_PUSH_LAYER:
                i = execute_layer_block(painter, slot, i, eff_xform, clip_stack, clip_depth);
                break;

            case GR_CMD_POP_LAYER:
                break;

            default:
                break;
        }
    }

    while (clip_depth > 0) {
        g_gfx.api.Rdraw_pop_clip_rect(painter);
        clip_depth--;
    }
}

// ============================================================================
// Exported C ABI for Goose (`raven.goose` and `shell.goose`)
// ============================================================================

static RavenBackendArg map_backend(int32_t b) {
    switch (b) {
        case 1: return (RavenBackendArg)GR_R_BACKEND_VULKAN;
        case 2: return (RavenBackendArg)GR_R_BACKEND_NULL;
        case 3: return (RavenBackendArg)GR_R_BACKEND_METAL;
        default: return (RavenBackendArg)GR_R_BACKEND_DEFAULT;
    }
}

int32_t goose_raven_init(
    int32_t      backend,
    int32_t      headless,
    int32_t      disable_vsync,
    int32_t      disable_render_thread,
    float        ui_scale,
    GrBytesRo lib_path
) {
    if (g_gfx.initialized) {
        return GR_GFX_ERR_ALREADY_INIT;
    }
    if (lib_path.len < 0 || (lib_path.len > 0 && !lib_path.data)) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    char path_buf[GR_MAX_PATH_BYTES];
    const char *explicit_path = "";
    if (lib_path.len > 0) {
        if (!copy_strict_path(lib_path, path_buf, sizeof(path_buf))) {
            return GR_GFX_ERR_INVALID_ARG;
        }
        explicit_path = path_buf;
    }
    if (!discover_and_open_raven(explicit_path)) {
        return GR_GFX_ERR_LIB_NOT_FOUND;
    }

    if (!resolve_all_symbols()) {
        close_lib();
        memset(&g_gfx.api, 0, sizeof(g_gfx.api));
        return GR_GFX_ERR_SYMBOL_MISSING;
    }

    RavenInitDescArg desc;
    memset(&desc, 0, sizeof(desc));
    desc.backend = map_backend(backend);
    desc.app_name = "goose-raven";
    desc.headless = headless ? GR_R_TRUE : GR_R_FALSE;
    desc.disable_vsync = disable_vsync ? GR_R_TRUE : GR_R_FALSE;
    desc.disable_render_thread = disable_render_thread ? GR_R_TRUE : GR_R_FALSE;
    desc.ui_scale = ui_scale;

    if (!g_gfx.api.Rinit_ex(&desc)) {
        close_lib();
        memset(&g_gfx.api, 0, sizeof(g_gfx.api));
        return GR_GFX_ERR_INIT_FAILED;
    }

    for (uint32_t i = 0; i < GR_MAX_WINDOWS; i++) {
        g_gfx.windows[i].active = 0;
        g_gfx.windows[i].handle = GR_HANDLE_NONE;
        g_gfx.windows[i].cmds = NULL;
        g_gfx.windows[i].text_buf = NULL;
    }
    g_gfx.ev_head = 0;
    g_gfx.ev_count = 0;
    g_gfx.ev_dropped = 0;
    g_gfx.touch_head = 0;
    g_gfx.touch_count = 0;
    g_gfx.gesture_head = 0;
    g_gfx.gesture_count = 0;
    g_gfx.act_head = 0;
    g_gfx.act_count = 0;
    g_gfx.timer_head = 0;
    g_gfx.timer_count = 0;
    g_gfx.err_head = 0;
    g_gfx.err_count = 0;
    g_gfx.pending_capture = NULL;
    g_gfx.pending_capture_bytes = 0;
    g_gfx.shader_image_uv = GR_R_INVALID_ID;
    g_gfx.shader_image_uv_tried = 0;
    g_gfx.shader_round_rect = GR_R_INVALID_ID;
    g_gfx.shader_round_rect_tried = 0;
    g_gfx.shader_grad_linear = GR_R_INVALID_ID;
    g_gfx.shader_grad_linear_tried = 0;
    g_gfx.shader_grad_radial = GR_R_INVALID_ID;
    g_gfx.shader_grad_radial_tried = 0;
    g_gfx.shader_shadow = GR_R_INVALID_ID;
    g_gfx.shader_shadow_tried = 0;
#ifdef __APPLE__
    g_gfx.use_vulkan_shaders = (desc.backend == (RavenBackendArg)GR_R_BACKEND_VULKAN) ? 1 : 0;
#else
    g_gfx.use_vulkan_shaders = (desc.backend == (RavenBackendArg)GR_R_BACKEND_VULKAN
        || desc.backend == (RavenBackendArg)GR_R_BACKEND_DEFAULT) ? 1 : 0;
#endif
    g_gfx.initialized = 1;

#ifdef GOOSE_RAVEN_ABI_CHECK
    (void)gr_verify_raven_abi_signatures;
#endif
    return GR_GFX_OK;
}

void goose_raven_capture_discard(void) {
    if (g_gfx.pending_capture && g_gfx.initialized) {
        g_gfx.api.Rpixels_free(g_gfx.pending_capture);
    }
    g_gfx.pending_capture = NULL;
    g_gfx.pending_capture_bytes = 0;
}

void goose_raven_shutdown(void) {
    if (!g_gfx.initialized) {
        return;
    }
    goose_raven_capture_discard();
    tex_cache_shutdown();
    for (uint32_t i = 0; i < GR_MAX_WINDOWS; i++) {
        if (g_gfx.windows[i].active) {
            free_slot_buffers(&g_gfx.windows[i]);
            g_gfx.windows[i].active = 0;
        }
    }
    g_gfx.api.Rshutdown();
    close_lib();
    memset(&g_gfx, 0, sizeof(g_gfx));
}

int32_t goose_raven_is_initialized(void) {
    return g_gfx.initialized ? 1 : 0;
}

int32_t goose_raven_version(GrBytesRw dst) {
    if (!g_gfx.initialized || !dst.data || dst.len <= 0) {
        return 0;
    }
    const char *v = g_gfx.api.Rget_version();
    if (!v) {
        return 0;
    }
    size_t n = strlen(v);
    if ((int64_t)n > dst.len) {
        n = (size_t)dst.len;
    }
    memcpy(dst.data, v, n);
    return (int32_t)n;
}

int32_t goose_raven_draw_frame(void) {
    if (!g_gfx.initialized) {
        return 0;
    }
    return g_gfx.api.Rdraw_frame() ? 1 : 0;
}

int32_t goose_raven_wait_frame(double timeout_s) {
    if (!g_gfx.initialized) {
        return 0;
    }
    return g_gfx.api.Rwait_frame(timeout_s) ? 1 : 0;
}

void goose_raven_poll_os_events(void) {
    if (!g_gfx.initialized) {
        return;
    }
    g_gfx.api.Rpoll_events();
}

void goose_raven_quit(int32_t exit_code) {
    if (!g_gfx.initialized) {
        return;
    }
    g_gfx.api.Rquit((int)exit_code);
}

// ============================================================================
// Fonts & text metrics
// ============================================================================

uint32_t goose_raven_font_default(void) {
    if (!g_gfx.initialized) {
        return 0;
    }
    GrRid id = g_gfx.api.Rfont_get_default();
    return (id == GR_R_INVALID_ID) ? 0u : (uint32_t)id;
}

uint32_t goose_raven_font_monospace(void) {
    if (!g_gfx.initialized) {
        return 0;
    }
    GrRid id = g_gfx.api.Rfont_get_monospace();
    return (id == GR_R_INVALID_ID) ? 0u : (uint32_t)id;
}

uint32_t goose_raven_font_variant(uint32_t font_id, int32_t variant) {
    if (!g_gfx.initialized || font_id == 0 || font_id == GR_R_INVALID_ID) {
        return 0;
    }
    int style = GR_R_FONT_REGULAR;
    if (variant == 1) {
        style = GR_R_FONT_BOLD;
    } else if (variant == 2) {
        style = GR_R_FONT_ITALIC;
    } else if (variant == 3) {
        style = GR_R_FONT_BOLD_ITALIC;
    }
    GrRid id = g_gfx.api.Rfont_get_variant((GrRid)font_id, (RavenFontStyleArg)style);
    return (id == GR_R_INVALID_ID) ? 0u : (uint32_t)id;
}

uint32_t goose_raven_font_load_bytes(GrBytesRo ttf) {
    if (!g_gfx.initialized || !ttf.data || ttf.len <= 0) {
        return 0;
    }
    GrRid id = g_gfx.api.Rfont_create((const char *)ttf.data, (size_t)ttf.len);
    return (id == GR_R_INVALID_ID) ? 0u : (uint32_t)id;
}

uint32_t goose_raven_font_load_file(GrBytesRo path) {
    if (!g_gfx.initialized) {
        return 0;
    }
    char path_buf[GR_MAX_PATH_BYTES];
    if (!copy_strict_path(path, path_buf, sizeof(path_buf))) {
        return 0;
    }
    GrRid id = g_gfx.api.Rfont_create_from_file(path_buf);
    return (id == GR_R_INVALID_ID) ? 0u : (uint32_t)id;
}

void goose_raven_font_set_fallback(uint32_t font_id, uint32_t fallback_id) {
    if (!g_gfx.initialized || font_id == 0 || font_id == GR_R_INVALID_ID) {
        return;
    }
    GrRid fb = (fallback_id == 0) ? GR_R_INVALID_ID : (GrRid)fallback_id;
    g_gfx.api.Rfont_set_fallback((GrRid)font_id, fb);
}

void goose_raven_font_destroy(uint32_t font_id) {
    if (!g_gfx.initialized || font_id == 0 || font_id == GR_R_INVALID_ID) {
        return;
    }
    g_gfx.api.Rfont_destroy((GrRid)font_id);
}

int32_t goose_raven_measure_text(
    uint32_t     font_id,
    float        size_px,
    GrBytesRo text,
    float       *out_w,
    float       *out_h
) {
    write_f32(out_w, 0.0f);
    write_f32(out_h, 0.0f);
    if (!g_gfx.initialized || text.len < 0 || (text.len > 0 && !text.data)) {
        return 0;
    }
    char stack_buf[1024];
    int heap_used = 0;
    char *ctext = alloc_cstr_from_slice(text.data, text.len, stack_buf, sizeof(stack_buf), &heap_used);
    GrRid fid = (font_id == 0) ? GR_R_INVALID_ID : (GrRid)font_id;
    float w = 0.0f;
    float h = 0.0f;
    g_gfx.api.Rfont_measure_text(fid, size_px, ctext, &w, &h);
    if (heap_used) {
        free(ctext);
    }
    write_f32(out_w, w);
    write_f32(out_h, h);
    return 1;
}

// ============================================================================
// Textures
// ============================================================================

#ifdef _WIN32
typedef HRESULT (WINAPI *GrFnCoInitEx)(void *, DWORD);
typedef HRESULT (WINAPI *GrFnCoCreateInst)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID *);

static GrRid decode_image_via_wic(const uint8_t *data, size_t len) {
    if (!data || len == 0 || len > 0x7FFFFFFFu) {
        return GR_R_INVALID_ID;
    }
    static const GUID kClsidWicFactory = {
        0xcacaf262u, 0x9370u, 0x4615u, {0xa1u, 0x3bu, 0x9fu, 0x55u, 0x39u, 0xdau, 0x4cu, 0x0au}
    };
    static const GUID kIidWicFactory = {
        0xec5ec8a9u, 0xc395u, 0x4314u, {0x9cu, 0x77u, 0x54u, 0xd7u, 0xa9u, 0x35u, 0xffu, 0x70u}
    };
    static const GUID kFmtRgba32 = {
        0xf5c7ad2du, 0x6a8du, 0x43ddu, {0xa7u, 0xa8u, 0xa2u, 0x99u, 0x35u, 0x26u, 0x1au, 0xe9u}
    };

    // Quirk(win32_com_cache): caches ole32.dll entry points in function-static
    // variables and calls CoInitializeEx(NULL, 0) once without CoUninitialize.
    // Cost: concurrent first calls or mismatched apartment modes fail WIC load.
    static HMODULE s_ole32 = NULL;
    static GrFnCoInitEx s_co_init = NULL;
    static GrFnCoCreateInst s_co_create = NULL;
    static int s_com_inited = 0;

    if (!s_ole32) {
        s_ole32 = LoadLibraryA("ole32.dll");
        if (s_ole32) {
            s_co_init = (GrFnCoInitEx)(void *)GetProcAddress(s_ole32, "CoInitializeEx");
            s_co_create = (GrFnCoCreateInst)(void *)GetProcAddress(s_ole32, "CoCreateInstance");
        }
    }
    if (!s_co_create) {
        return GR_R_INVALID_ID;
    }
    if (!s_com_inited && s_co_init) {
        (void)s_co_init(NULL, 0);
        s_com_inited = 1;
    }

    IWICImagingFactory *fac = NULL;
    IWICStream *stream = NULL;
    IWICBitmapDecoder *dec = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *conv = NULL;
    uint8_t *rgba = NULL;
    GrRid out_id = GR_R_INVALID_ID;

    HRESULT hr = s_co_create(
        &kClsidWicFactory,
        NULL,
        CLSCTX_INPROC_SERVER,
        &kIidWicFactory,
        (void **)&fac
    );
    if (FAILED(hr) || !fac) {
        goto cleanup;
    }
    hr = IWICImagingFactory_CreateStream(fac, &stream);
    if (FAILED(hr) || !stream) {
        goto cleanup;
    }
    hr = IWICStream_InitializeFromMemory(stream, (BYTE *)(uintptr_t)data, (DWORD)len);
    if (FAILED(hr)) {
        goto cleanup;
    }
    hr = IWICImagingFactory_CreateDecoderFromStream(
        fac,
        (IStream *)stream,
        NULL,
        WICDecodeMetadataCacheOnLoad,
        &dec
    );
    if (FAILED(hr) || !dec) {
        goto cleanup;
    }
    hr = IWICBitmapDecoder_GetFrame(dec, 0, &frame);
    if (FAILED(hr) || !frame) {
        goto cleanup;
    }

    UINT w = 0;
    UINT h = 0;
    hr = IWICBitmapFrameDecode_GetSize(frame, &w, &h);
    if (FAILED(hr) || w == 0 || h == 0 || w > 8192u || h > 8192u) {
        goto cleanup;
    }
    uint64_t pixels = (uint64_t)w * (uint64_t)h;
    if (pixels > (uint64_t)(GR_MAX_RGBA_BYTES / 4u)) {
        goto cleanup;
    }
    uint64_t stride = (uint64_t)w * 4u;
    uint64_t total = pixels * 4u;
    if (stride > 0x7FFFFFFFu || total > 0x7FFFFFFFu) {
        goto cleanup;
    }

    hr = IWICImagingFactory_CreateFormatConverter(fac, &conv);
    if (FAILED(hr) || !conv) {
        goto cleanup;
    }
    hr = IWICFormatConverter_Initialize(
        conv,
        (IWICBitmapSource *)frame,
        &kFmtRgba32,
        WICBitmapDitherTypeNone,
        NULL,
        0.0,
        WICBitmapPaletteTypeCustom
    );
    if (FAILED(hr)) {
        goto cleanup;
    }

    rgba = (uint8_t *)malloc((size_t)total);
    if (!rgba) {
        goto cleanup;
    }
    hr = IWICFormatConverter_CopyPixels(conv, NULL, (UINT)stride, (UINT)total, rgba);
    if (SUCCEEDED(hr)) {
        out_id = g_gfx.api.Rtexture_create_from_pixels(rgba, (int)w, (int)h);
        if (rid_valid(out_id)) {
            tex_src_store(out_id, rgba, (int32_t)w, (int32_t)h);
        }
    }

cleanup:
    if (rgba) { free(rgba); }
    if (conv) { IWICFormatConverter_Release(conv); }
    if (frame) { IWICBitmapFrameDecode_Release(frame); }
    if (dec) { IWICBitmapDecoder_Release(dec); }
    if (stream) { IWICStream_Release(stream); }
    if (fac) { IWICImagingFactory_Release(fac); }
    return out_id;
}
#endif

uint32_t goose_raven_texture_create_image(GrBytesRo encoded) {
    if (!g_gfx.initialized || !encoded.data || encoded.len <= 0) {
        return 0;
    }
    GrRid id = GR_R_INVALID_ID;
    int dec_w = 0;
    int dec_h = 0;
    uint8_t *px = g_gfx.api.Rimage_decode(encoded.data, (size_t)encoded.len, &dec_w, &dec_h);
    if (px) {
        if (dec_w > 0 && dec_h > 0) {
            id = g_gfx.api.Rtexture_create_from_pixels(px, dec_w, dec_h);
            if (rid_valid(id)) {
                tex_src_store(id, px, (int32_t)dec_w, (int32_t)dec_h);
            }
        }
        g_gfx.api.Rpixels_free(px);
    }
    if (!rid_valid(id)) {
        id = g_gfx.api.Rtexture_create((const char *)encoded.data, (size_t)encoded.len);
    }
#ifdef _WIN32
    if (!rid_valid(id)) {
        id = decode_image_via_wic(encoded.data, (size_t)encoded.len);
    }
#endif
    return rid_valid(id) ? (uint32_t)id : 0u;
}

static int gr_svg_ascii_eq_icase(const uint8_t *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        uint8_t ca = a[i];
        uint8_t cb = (uint8_t)b[i];
        if (ca >= 'A' && ca <= 'Z') { ca = (uint8_t)(ca + 32u); }
        if (cb >= 'A' && cb <= 'Z') { cb = (uint8_t)(cb + 32u); }
        if (ca != cb) { return 0; }
    }
    return 1;
}

static int gr_svg_tag_boundary(uint8_t b) {
    return b == '>' || b == '/' || b == ' ' || b == '\t' || b == '\r' || b == '\n';
}

static size_t gr_svg_skip_tag(const uint8_t *xml, size_t n, size_t pos, int *self_close) {
    size_t i = pos + 1u;
    uint8_t quote = 0u;
    *self_close = 1;
    while (i < n) {
        uint8_t b = xml[i];
        if (quote != 0u) {
            if (b == quote) { quote = 0u; }
        } else if (b == '"' || b == '\'') {
            quote = b;
        } else if (b == '>') {
            *self_close = (i > pos + 1u && xml[i - 1u] == '/');
            return i + 1u;
        }
        i++;
    }
    return n;
}

// Removes `<tag>...</tag>` blocks before calling `Rimage_decode` so unsupported
// `<clipPath>` and `<mask>` definitions do not rasterize as solid white shapes
// when sampling the CPU texture cache for rotated/clipped software fallbacks.
static int gr_svg_strip_tag_blocks(
    const uint8_t *xml,
    size_t         n,
    const char    *tag,
    size_t         tag_len,
    uint8_t      **out_buf,
    size_t        *out_len
) {
    int found = 0;
    for (size_t s = 0; s + tag_len + 1u < n; s++) {
        if (xml[s] == '<' && gr_svg_ascii_eq_icase(xml + s + 1u, tag, tag_len)
            && gr_svg_tag_boundary(xml[s + 1u + tag_len]))
        {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    uint8_t *dst = (uint8_t *)malloc(n);
    if (!dst) {
        return -1;
    }
    size_t o = 0u;
    size_t p = 0u;
    size_t depth = 0u;
    int stripped = 0;
    while (p < n) {
        if (p + 4u <= n && memcmp(xml + p, "<!--", 4u) == 0) {
            size_t ce = p + 4u;
            while (ce + 2u < n && !(xml[ce] == '-' && xml[ce + 1u] == '-' && xml[ce + 2u] == '>')) {
                ce++;
            }
            size_t end = (ce + 2u < n) ? (ce + 3u) : n;
            if (depth == 0u) {
                memcpy(dst + o, xml + p, end - p);
                o += end - p;
            }
            p = end;
            continue;
        }
        if (xml[p] == '<' && p + tag_len + 2u <= n && xml[p + 1u] == '/'
            && gr_svg_ascii_eq_icase(xml + p + 2u, tag, tag_len)
            && (p + tag_len + 2u == n || gr_svg_tag_boundary(xml[p + tag_len + 2u])))
        {
            int sc = 0;
            size_t end = gr_svg_skip_tag(xml, n, p, &sc);
            if (depth > 0u) {
                depth--;
            } else {
                memcpy(dst + o, xml + p, end - p);
                o += end - p;
            }
            p = end;
            continue;
        }
        if (xml[p] == '<' && p + tag_len + 1u < n
            && gr_svg_ascii_eq_icase(xml + p + 1u, tag, tag_len)
            && gr_svg_tag_boundary(xml[p + 1u + tag_len]))
        {
            int sc = 0;
            size_t end = gr_svg_skip_tag(xml, n, p, &sc);
            if (!sc) {
                depth++;
            }
            stripped = 1;
            p = end;
            continue;
        }
        if (depth == 0u) {
            dst[o++] = xml[p];
        }
        p++;
    }
    if (!stripped) {
        free(dst);
        return 0;
    }
    *out_buf = dst;
    *out_len = o;
    return 1;
}

static void svg_cache_cpu_pixels(GrRid id, const uint8_t *svg_data, size_t svg_len) {
    if (svg_len == 0u || svg_len > 16u * 1024u * 1024u) {
        return;
    }
    const uint8_t *cur = svg_data;
    size_t cur_len = svg_len;
    uint8_t *tmp1 = NULL;
    size_t tmp1_len = 0u;
    uint8_t *tmp2 = NULL;
    size_t tmp2_len = 0u;

    int r1 = gr_svg_strip_tag_blocks(cur, cur_len, "clipPath", 8u, &tmp1, &tmp1_len);
    if (r1 < 0) {
        return;
    }
    if (r1 > 0) {
        cur = tmp1;
        cur_len = tmp1_len;
    }
    int r2 = gr_svg_strip_tag_blocks(cur, cur_len, "mask", 4u, &tmp2, &tmp2_len);
    if (r2 > 0) {
        cur = tmp2;
        cur_len = tmp2_len;
    }
    if (r2 >= 0 && cur_len > 0u) {
        int dec_w = 0;
        int dec_h = 0;
        uint8_t *px = g_gfx.api.Rimage_decode(cur, cur_len, &dec_w, &dec_h);
        if (px) {
            if (dec_w > 0 && dec_h > 0) {
                tex_src_store(id, px, (int32_t)dec_w, (int32_t)dec_h);
            }
            g_gfx.api.Rpixels_free(px);
        }
    }
    free(tmp2);
    free(tmp1);
}

uint32_t goose_raven_texture_create_svg(GrBytesRo svg, float scale) {
    if (!g_gfx.initialized || !svg.data || svg.len <= 0) {
        return 0;
    }
    GrRid id = g_gfx.api.Rtexture_create_from_svg((const char *)svg.data, (size_t)svg.len, scale);
    if (rid_valid(id)) {
        // Populate CPU pixel cache so software paths (rotated transforms, rounded
        // clips, masks, and blended layers) can sample SVG textures.
        svg_cache_cpu_pixels(id, svg.data, (size_t)svg.len);
    }
    return rid_valid(id) ? (uint32_t)id : 0u;
}

static int validate_rgba_dims(GrBytesRo rgba, int32_t w, int32_t h) {
    if (!rgba.data || rgba.len <= 0 || w <= 0 || h <= 0) {
        return 0;
    }
    uint64_t pixels = (uint64_t)(uint32_t)w * (uint64_t)(uint32_t)h;
    if (pixels > (uint64_t)(GR_MAX_RGBA_BYTES / 4u)) {
        return 0;
    }
    uint64_t needed = pixels * 4u;
    if ((uint64_t)rgba.len < needed) {
        return 0;
    }
    return 1;
}

uint32_t goose_raven_texture_create_rgba(GrBytesRo rgba, int32_t w, int32_t h) {
    if (!g_gfx.initialized || !validate_rgba_dims(rgba, w, h)) {
        return 0;
    }
    GrRid id = g_gfx.api.Rtexture_create_from_pixels(rgba.data, (int)w, (int)h);
    if (rid_valid(id)) {
        tex_src_store(id, rgba.data, w, h);
    }
    return rid_valid(id) ? (uint32_t)id : 0u;
}

int32_t goose_raven_texture_update_rgba(uint32_t tex_id, GrBytesRo rgba, int32_t w, int32_t h) {
    if (!g_gfx.initialized || tex_id == 0 || tex_id == GR_R_INVALID_ID) {
        return 0;
    }
    if (!validate_rgba_dims(rgba, w, h)) {
        return 0;
    }
    g_gfx.api.Rtexture_update((GrRid)tex_id, rgba.data, (int)w, (int)h);
    tex_src_store((GrRid)tex_id, rgba.data, w, h);
    return 1;
}

int32_t goose_raven_texture_size(uint32_t tex_id, int32_t *out_w, int32_t *out_h) {
    write_i32(out_w, 0);
    write_i32(out_h, 0);
    if (!g_gfx.initialized || tex_id == 0 || tex_id == GR_R_INVALID_ID) {
        return 0;
    }
    int w = 0;
    int h = 0;
    g_gfx.api.Rtexture_get_size((GrRid)tex_id, &w, &h);
    write_i32(out_w, (int32_t)w);
    write_i32(out_h, (int32_t)h);
    return (w > 0 && h > 0) ? 1 : 0;
}

void goose_raven_texture_destroy(uint32_t tex_id) {
    if (!g_gfx.initialized || tex_id == 0 || tex_id == GR_R_INVALID_ID) {
        return;
    }
    tex_src_remove((GrRid)tex_id);
    g_gfx.api.Rtexture_destroy((GrRid)tex_id);
}

// ============================================================================
// Windows, Chrome, DisplayList submit, Capture, Events, Injection
// ============================================================================

static GrRuint map_window_flags(uint32_t raven_flags) {
    GrRuint out = GR_R_WINDOW_DEFAULT;
    if ((raven_flags & 1u) != 0u) {
        out |= (GrRuint)GR_R_WINDOW_CUSTOM_HEADER;
    }
    if ((raven_flags & 2u) != 0u) {
        out |= (GrRuint)GR_R_WINDOW_HIDDEN;
    }
    return out;
}

static int32_t create_window_common(
    GrBytesRo title,
    int32_t   width,
    int32_t   height,
    uint32_t  win_flags,
    uint32_t *out_handle
) {
    write_u32(out_handle, GR_HANDLE_NONE);
    if (!g_gfx.initialized) {
        return GR_GFX_ERR_NOT_INIT;
    }
    if (width <= 0 || height <= 0 || !out_handle) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    uint32_t handle = GR_HANDLE_NONE;
    GrWindowSlot *slot = alloc_slot(&handle);
    if (!slot) {
        return GR_GFX_ERR_LIMIT_EXCEEDED;
    }

    char title_stack[1024];
    int title_heap = 0;
    char *ctitle = alloc_cstr_from_slice(
        title.data,
        title.len,
        title_stack,
        sizeof(title_stack),
        &title_heap
    );
    GrRid win = g_gfx.api.Rwindow_create(
        ctitle,
        (int)width,
        (int)height,
        map_window_flags(win_flags)
    );
    if (title_heap) {
        free(ctitle);
    }
    if (!rid_valid(win)) {
        reset_slot(slot);
        return GR_GFX_ERR_WINDOW_FAILED;
    }

    GrRid canvas = g_gfx.api.Rwidget_create((RavenWidgetTypeArg)GR_R_WIDGET_CUSTOM);
    if (!rid_valid(canvas)) {
        g_gfx.api.Rwindow_destroy(win);
        reset_slot(slot);
        return GR_GFX_ERR_WINDOW_FAILED;
    }

    slot->window_id = win;
    slot->canvas_id = canvas;

    g_gfx.api.Rcustom_set_paint_callback(canvas, on_canvas_paint, slot);
    g_gfx.api.Rcustom_set_measure_callback(canvas, on_canvas_measure, slot);
    g_gfx.api.Rwidget_set_focusable(canvas, GR_R_TRUE);
    g_gfx.api.Rwidget_set_event_callback(canvas, on_canvas_event, slot);
    g_gfx.api.Rwidget_set_destroy_callback(canvas, on_canvas_destroy, slot);

    g_gfx.api.Rwindow_set_content(win, canvas);
    g_gfx.api.Rwindow_set_close_callback(win, on_window_close, slot);
    g_gfx.api.Rwindow_set_resize_callback(win, on_window_resize, slot);
    g_gfx.api.Rwidget_focus(canvas);

    write_u32(out_handle, handle);
    return GR_GFX_OK;
}

int32_t goose_raven_create_canvas_window(
    GrBytesRo title,
    int32_t   width,
    int32_t   height,
    uint32_t *out_handle
) {
    return create_window_common(title, width, height, 0u, out_handle);
}

int32_t goose_raven_create_canvas_window_ex(
    GrBytesRo title,
    int32_t   width,
    int32_t   height,
    uint32_t  win_flags,
    uint32_t *out_handle
) {
    return create_window_common(title, width, height, win_flags, out_handle);
}

uint32_t goose_raven_window_raw_id(uint32_t handle) {
    if (!g_gfx.initialized) { return GR_R_INVALID_ID; }
    GrWindowSlot *slot = get_slot(handle);
    return slot ? slot->window_id : GR_R_INVALID_ID;
}

uint32_t goose_raven_canvas_raw_id(uint32_t handle) {
    if (!g_gfx.initialized) { return GR_R_INVALID_ID; }
    GrWindowSlot *slot = get_slot(handle);
    return slot ? slot->canvas_id : GR_R_INVALID_ID;
}

void goose_raven_window_minimize(uint32_t handle) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_minimize(slot->window_id);
}

void goose_raven_window_maximize(uint32_t handle) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_maximize(slot->window_id);
}

void goose_raven_window_restore(uint32_t handle) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_restore(slot->window_id);
}

int32_t goose_raven_window_is_maximized(uint32_t handle) {
    if (!g_gfx.initialized) { return 0; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return 0; }
    return g_gfx.api.Rwindow_is_maximized(slot->window_id) ? 1 : 0;
}

#ifdef _WIN32
typedef HWND     (WINAPI *GrSetCaptureFn)(HWND);
typedef HWND     (WINAPI *GrGetCaptureFn)(void);
typedef BOOL     (WINAPI *GrReleaseCaptureFn)(void);
typedef BOOL     (WINAPI *GrGetCursorPosFn)(LPPOINT);
typedef BOOL     (WINAPI *GrScreenToClientFn)(HWND, LPPOINT);
typedef SHORT    (WINAPI *GrGetAsyncKeyStateFn)(int);
typedef int      (WINAPI *GrGetSystemMetricsFn)(int);
typedef HMONITOR (WINAPI *GrMonitorFromWindowFn)(HWND, DWORD);
typedef BOOL     (WINAPI *GrGetMonitorInfoWFn)(HMONITOR, LPMONITORINFO);
typedef BOOL     (WINAPI *GrEnumDisplaySettingsWFn)(LPCWSTR, DWORD, DEVMODEW *);

static struct {
    int                      resolved;
    GrSetCaptureFn           set_capture;
    GrGetCaptureFn           get_capture;
    GrReleaseCaptureFn       release_capture;
    GrGetCursorPosFn         get_cursor_pos;
    GrScreenToClientFn       screen_to_client;
    GrGetAsyncKeyStateFn     get_async_key_state;
    GrGetSystemMetricsFn     get_system_metrics;
    GrMonitorFromWindowFn    monitor_from_window;
    GrGetMonitorInfoWFn      get_monitor_info_w;
    GrEnumDisplaySettingsWFn enum_display_settings_w;
} g_win32_user = {0};

static int load_u32_sym(HMODULE mod, void *out_fn, const char *name) {
    FARPROC p = GetProcAddress(mod, name);
    if (!p) { return 0; }
    memcpy(out_fn, &p, sizeof(p));
    return 1;
}

static void ensure_win32_user(void) {
    if (g_win32_user.resolved) { return; }
    g_win32_user.resolved = 1;
    HMODULE u32 = GetModuleHandleA("user32.dll");
    if (!u32) { u32 = LoadLibraryA("user32.dll"); }
    if (!u32) { return; }
    (void)load_u32_sym(u32, &g_win32_user.set_capture, "SetCapture");
    (void)load_u32_sym(u32, &g_win32_user.get_capture, "GetCapture");
    (void)load_u32_sym(u32, &g_win32_user.release_capture, "ReleaseCapture");
    (void)load_u32_sym(u32, &g_win32_user.get_cursor_pos, "GetCursorPos");
    (void)load_u32_sym(u32, &g_win32_user.screen_to_client, "ScreenToClient");
    (void)load_u32_sym(u32, &g_win32_user.get_async_key_state, "GetAsyncKeyState");
    (void)load_u32_sym(u32, &g_win32_user.get_system_metrics, "GetSystemMetrics");
    (void)load_u32_sym(u32, &g_win32_user.monitor_from_window, "MonitorFromWindow");
    (void)load_u32_sym(u32, &g_win32_user.get_monitor_info_w, "GetMonitorInfoW");
    (void)load_u32_sym(u32, &g_win32_user.enum_display_settings_w, "EnumDisplaySettingsW");
}

static HWND get_slot_hwnd(GrWindowSlot *slot) {
    if (!slot || !g_gfx.api.Rwindow_get_native_handle) { return NULL; }
    RavenNativeWindowArg nw;
    memset(&nw, 0, sizeof(nw));
    if (!g_gfx.api.Rwindow_get_native_handle(slot->window_id, &nw)) { return NULL; }
    if ((int)nw.system != GR_R_WINDOW_SYSTEM_WIN32 || nw.window == 0) { return NULL; }
    return (HWND)nw.window;
}

static void release_slot_capture(GrWindowSlot *slot) {
    ensure_win32_user();
    if (!g_win32_user.get_capture || !g_win32_user.release_capture) { return; }
    HWND hwnd = get_slot_hwnd(slot);
    if (hwnd && g_win32_user.get_capture() == hwnd) {
        (void)g_win32_user.release_capture();
    }
}
#endif

void goose_raven_window_begin_move(uint32_t handle) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
#ifdef _WIN32
    release_slot_capture(slot);
#endif
    g_gfx.api.Rwindow_begin_move(slot->window_id);
}

void goose_raven_window_set_capture(uint32_t handle, int32_t capture) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
#ifdef _WIN32
    ensure_win32_user();
    if (capture) {
        HWND hwnd = get_slot_hwnd(slot);
        if (hwnd && g_win32_user.set_capture) {
            (void)g_win32_user.set_capture(hwnd);
        }
    } else {
        release_slot_capture(slot);
    }
#else
    (void)capture;
#endif
}

int32_t goose_raven_window_get_pointer(
    uint32_t handle,
    float   *out_x,
    float   *out_y,
    int32_t *out_lmb
) {
    if (out_x) { *out_x = 0.0f; }
    if (out_y) { *out_y = 0.0f; }
    if (out_lmb) { *out_lmb = 0; }
    if (!g_gfx.initialized) { return 0; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return 0; }
#ifdef _WIN32
    ensure_win32_user();
    if (!g_win32_user.get_cursor_pos || !g_win32_user.screen_to_client
        || !g_win32_user.get_async_key_state)
    {
        return 0;
    }
    HWND hwnd = get_slot_hwnd(slot);
    if (!hwnd) { return 0; }
    POINT pt;
    if (!g_win32_user.get_cursor_pos(&pt) || !g_win32_user.screen_to_client(hwnd, &pt)) {
        return 0;
    }
    float scale = g_gfx.api.Rwindow_get_scale(slot->window_id);
    if (scale <= 0.0f) { scale = 1.0f; }
    if (out_x) { *out_x = (float)pt.x / scale; }
    if (out_y) { *out_y = (float)pt.y / scale; }
    int primary_vk = VK_LBUTTON;
    if (g_win32_user.get_system_metrics && g_win32_user.get_system_metrics(SM_SWAPBUTTON) != 0) {
        primary_vk = VK_RBUTTON;
    }
    if (out_lmb) {
        *out_lmb = (g_win32_user.get_async_key_state(primary_vk) & 0x8000) ? 1 : 0;
    }
    return 1;
#else
    return 0;
#endif
}

void goose_raven_window_set_min_size(uint32_t handle, int32_t width, int32_t height) {
    if (!g_gfx.initialized || width <= 0 || height <= 0) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_set_min_size(slot->window_id, (int)width, (int)height);
}

void goose_raven_window_set_tab_navigation(uint32_t handle, int32_t enabled) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_set_tab_navigation(slot->window_id, enabled ? GR_R_TRUE : GR_R_FALSE);
}

void goose_raven_set_cursor(uint32_t handle, int32_t cursor_kind) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    int rc = GR_R_CURSOR_ARROW;
    switch (cursor_kind) {
        case 1: rc = GR_R_CURSOR_IBEAM; break;
        case 2: rc = GR_R_CURSOR_HAND; break;
        case 3: rc = GR_R_CURSOR_RESIZE_H; break;
        case 4: rc = GR_R_CURSOR_RESIZE_V; break;
        case 5: rc = GR_R_CURSOR_CROSSHAIR; break;
        case 6: rc = GR_R_CURSOR_RESIZE_NWSE; break;
        case 7: rc = GR_R_CURSOR_RESIZE_NESW; break;
        case 8: rc = GR_R_CURSOR_MOVE; break;
        case 9: rc = GR_R_CURSOR_NOT_ALLOWED; break;
        case 10: rc = GR_R_CURSOR_NONE; break;
        default: rc = GR_R_CURSOR_ARROW; break;
    }
    g_gfx.api.Rwidget_set_cursor(slot->canvas_id, (RavenCursorArg)rc);
}

float goose_raven_window_refresh_hz(uint32_t handle) {
    if (!g_gfx.initialized) { return 0.0f; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return 0.0f; }
#ifdef _WIN32
    ensure_win32_user();
    if (!g_win32_user.monitor_from_window || !g_win32_user.get_monitor_info_w
        || !g_win32_user.enum_display_settings_w)
    {
        return 0.0f;
    }
    HWND hwnd = get_slot_hwnd(slot);
    if (!hwnd) { return 0.0f; }
    HMONITOR mon = g_win32_user.monitor_from_window(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!mon) { return 0.0f; }
    MONITORINFOEXW mi;
    memset(&mi, 0, sizeof(mi));
    mi.cbSize = (DWORD)sizeof(mi);
    if (!g_win32_user.get_monitor_info_w(mon, (LPMONITORINFO)&mi)) {
        return 0.0f;
    }
    DEVMODEW dm;
    memset(&dm, 0, sizeof(dm));
    dm.dmSize = (WORD)sizeof(dm);
    if (!g_win32_user.enum_display_settings_w(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
        return 0.0f;
    }
    // Windows reports 0 or 1 for "hardware default" rather than a real refresh rate.
    if (dm.dmDisplayFrequency >= 2u && dm.dmDisplayFrequency <= 1000u) {
        return (float)dm.dmDisplayFrequency;
    }
#endif
    return 0.0f;
}

int32_t goose_raven_set_scroll_offset(uint32_t handle, float dx, float dy) {
    if (!g_gfx.initialized) {
        return GR_GFX_ERR_NOT_INIT;
    }
    if (!gr_is_finite(dx) || !gr_is_finite(dy)) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    if (slot->scroll_x == dx && slot->scroll_y == dy) {
        return GR_GFX_OK;
    }
    slot->scroll_x = dx;
    slot->scroll_y = dy;
    g_gfx.api.Rwidget_invalidate(slot->canvas_id);
    g_gfx.api.Rwindow_request_redraw(slot->window_id);
    return GR_GFX_OK;
}

void goose_raven_set_touch_events(uint32_t handle, int32_t enabled, int32_t consume) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    slot->touch_events_enabled = enabled ? 1 : 0;
    slot->touch_consume = (enabled && consume) ? 1 : 0;
    g_gfx.api.Rwidget_set_touch_callback(
        slot->canvas_id,
        enabled ? on_canvas_touch : NULL,
        enabled ? slot : NULL
    );
}

void goose_raven_set_gesture_events(uint32_t handle, int32_t enabled, int32_t consume) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    slot->gesture_events_enabled = enabled ? 1 : 0;
    slot->gesture_consume = (enabled && consume) ? 1 : 0;
    g_gfx.api.Rwidget_set_gesture_callback(
        slot->canvas_id,
        enabled ? on_canvas_gesture : NULL,
        enabled ? slot : NULL
    );
}

void goose_raven_clipboard_set(GrBytesRo text) {
    if (!g_gfx.initialized) { return; }
    if (text.len < 0 || (text.len > 0 && !text.data)) { return; }
    char stack_buf[1024];
    int heap_used = 0;
    char *ctext = alloc_cstr_from_slice(text.data, text.len, stack_buf, sizeof(stack_buf), &heap_used);
    g_gfx.api.Rclipboard_set_text(ctext);
    if (heap_used) {
        free(ctext);
    }
}

int32_t goose_raven_clipboard_get(GrBytesRw dst) {
    if (!g_gfx.initialized || !dst.data || dst.len <= 0) {
        return 0;
    }
    const char *s = g_gfx.api.Rclipboard_get_text();
    if (!s) {
        return 0;
    }
    size_t max_out = (dst.len > (int64_t)INT32_MAX) ? (size_t)INT32_MAX : (size_t)dst.len;
    size_t full_len = strlen(s);
    size_t n = full_len;
    if (n > max_out) {
        n = max_out;
        while (n > 0 && (((uint8_t)s[n]) & 0xC0u) == 0x80u) {
            n--;
        }
    }
    if (n > 0) {
        memcpy(dst.data, s, n);
    }
    return (int32_t)n;
}

void goose_raven_destroy_window(uint32_t handle) {
    if (!g_gfx.initialized) {
        return;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return;
    }
#ifdef _WIN32
    release_slot_capture(slot);
#endif
    GrRid win = slot->window_id;
    reset_slot(slot);
    if (win != GR_R_INVALID_ID && win != 0) {
        g_gfx.api.Rwindow_destroy(win);
    }
}

void goose_raven_set_window_title(uint32_t handle, GrBytesRo title) {
    if (!g_gfx.initialized) {
        return;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return;
    }
    char stack_buf[1024];
    int heap_used = 0;
    char *ctitle = alloc_cstr_from_slice(title.data, title.len, stack_buf, sizeof(stack_buf), &heap_used);
    g_gfx.api.Rwindow_set_title(slot->window_id, ctitle);
    if (heap_used) {
        free(ctitle);
    }
}

void goose_raven_set_window_clear_color(uint32_t handle, uint32_t rgba) {
    if (!g_gfx.initialized) {
        return;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return;
    }
    slot->clear_rgba = rgba;
    float r, g, b, a;
    unpack_rgba(rgba, &r, &g, &b, &a);
    g_gfx.api.Rwindow_set_clear_color(slot->window_id, r, g, b, a);
}

int32_t goose_raven_window_size(uint32_t handle, int32_t *out_w, int32_t *out_h) {
    write_i32(out_w, 0);
    write_i32(out_h, 0);
    if (!g_gfx.initialized) {
        return 0;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return 0;
    }
    int w = 0;
    int h = 0;
    g_gfx.api.Rwindow_get_size(slot->window_id, &w, &h);
    write_i32(out_w, (int32_t)w);
    write_i32(out_h, (int32_t)h);
    return 1;
}

float goose_raven_window_scale(uint32_t handle) {
    if (!g_gfx.initialized) {
        return 1.0f;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return 1.0f;
    }
    float s = g_gfx.api.Rwindow_get_scale(slot->window_id);
    if (!gr_is_finite(s) || s <= 0.0f || s > 64.0f) {
        return 1.0f;
    }
    return s;
}

int32_t goose_raven_canvas_rect(
    uint32_t handle,
    float   *out_x,
    float   *out_y,
    float   *out_w,
    float   *out_h
) {
    write_f32(out_x, 0.0f);
    write_f32(out_y, 0.0f);
    write_f32(out_w, 0.0f);
    write_f32(out_h, 0.0f);
    if (!g_gfx.initialized) {
        return 0;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return 0;
    }
    float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
    g_gfx.api.Rwidget_get_rect(slot->canvas_id, &x, &y, &w, &h);
    write_f32(out_x, x);
    write_f32(out_y, y);
    write_f32(out_w, w);
    write_f32(out_h, h);
    return 1;
}

static int32_t submit_display_list_raw(
    uint32_t    handle,
    const void *cmds_data,
    size_t      n_cmds,
    GrBytesRo   text_buf,
    uint32_t    max_cmds,
    uint32_t    max_text_bytes
) {
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    if (text_buf.len < 0) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    if ((uint64_t)n_cmds > (uint64_t)max_cmds || (uint64_t)text_buf.len > (uint64_t)max_text_bytes) {
        return GR_GFX_ERR_LIMIT_EXCEEDED;
    }
    if (n_cmds > 0 && !cmds_data) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    if (text_buf.len > 0 && !text_buf.data) {
        return GR_GFX_ERR_INVALID_ARG;
    }

    // Grow both buffers before mutating frame counts or copying payloads so
    // an allocation failure leaves the previously committed frame intact.
    size_t n_text = (size_t)text_buf.len;
    if (n_cmds > slot->cmd_cap) {
        if (n_cmds > (SIZE_MAX / sizeof(GrDisplayCmd))) {
            return GR_GFX_ERR_LIMIT_EXCEEDED;
        }
        GrDisplayCmd *grown = (GrDisplayCmd *)realloc(slot->cmds, n_cmds * sizeof(GrDisplayCmd));
        if (!grown) {
            return GR_GFX_ERR_LIMIT_EXCEEDED;
        }
        slot->cmds = grown;
        slot->cmd_cap = n_cmds;
    }
    if (n_text > slot->text_cap) {
        uint8_t *grown = (uint8_t *)realloc(slot->text_buf, n_text);
        if (!grown) {
            return GR_GFX_ERR_LIMIT_EXCEEDED;
        }
        slot->text_buf = grown;
        slot->text_cap = n_text;
    }
    if (n_cmds > 0) {
        memcpy(slot->cmds, cmds_data, n_cmds * sizeof(GrDisplayCmd));
    }
    if (n_text > 0) {
        memcpy(slot->text_buf, text_buf.data, n_text);
    }
    slot->cmd_count = n_cmds;
    slot->text_len = n_text;
    slot->scroll_x = 0.0f;
    slot->scroll_y = 0.0f;

    g_gfx.api.Rwidget_invalidate(slot->canvas_id);
    g_gfx.api.Rwindow_request_redraw(slot->window_id);
    return GR_GFX_OK;
}

int32_t goose_raven_submit_display_list(
    uint32_t     handle,
    GrCmdsRo  cmds,
    GrBytesRo text_buf,
    uint32_t     max_cmds,
    uint32_t     max_text_bytes
) {
    if (!g_gfx.initialized) {
        return GR_GFX_ERR_NOT_INIT;
    }
    if (cmds.len < 0 || (cmds.len > 0 && !cmds.data)) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    return submit_display_list_raw(
        handle,
        cmds.data,
        (size_t)cmds.len,
        text_buf,
        max_cmds,
        max_text_bytes
    );
}

int32_t goose_raven_submit_display_list_bytes(
    uint32_t  handle,
    GrBytesRo cmd_bytes,
    GrBytesRo text_buf,
    uint32_t  max_cmds,
    uint32_t  max_text_bytes
) {
    if (!g_gfx.initialized) {
        return GR_GFX_ERR_NOT_INIT;
    }
    if (cmd_bytes.len < 0 || (cmd_bytes.len > 0 && !cmd_bytes.data)) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    if ((cmd_bytes.len % (int64_t)sizeof(GrDisplayCmd)) != 0) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    size_t n_cmds = (size_t)cmd_bytes.len / sizeof(GrDisplayCmd);
    return submit_display_list_raw(
        handle,
        cmd_bytes.data,
        n_cmds,
        text_buf,
        max_cmds,
        max_text_bytes
    );
}

int32_t goose_raven_capture_begin(uint32_t handle, int32_t *out_w, int32_t *out_h) {
    write_i32(out_w, 0);
    write_i32(out_h, 0);
    if (!g_gfx.initialized) {
        return GR_GFX_ERR_NOT_INIT;
    }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) {
        return GR_GFX_ERR_INVALID_ARG;
    }
    goose_raven_capture_discard();

    int w = 0;
    int h = 0;
    uint8_t *px = g_gfx.api.Rwindow_capture(slot->window_id, &w, &h);
    if (!px || w <= 0 || h <= 0) {
        if (px) {
            g_gfx.api.Rpixels_free(px);
        }
        return GR_GFX_ERR_CAPTURE_FAILED;
    }
    uint64_t pixels = (uint64_t)(uint32_t)w * (uint64_t)(uint32_t)h;
    if (pixels > (uint64_t)(GR_MAX_RGBA_BYTES / 4u)) {
        g_gfx.api.Rpixels_free(px);
        return GR_GFX_ERR_LIMIT_EXCEEDED;
    }
    g_gfx.pending_capture = px;
    g_gfx.pending_capture_bytes = (size_t)(pixels * 4u);
    write_i32(out_w, (int32_t)w);
    write_i32(out_h, (int32_t)h);
    return GR_GFX_OK;
}

int32_t goose_raven_capture_finish(GrBytesRw dst) {
    if (!g_gfx.initialized || !g_gfx.pending_capture) {
        return GR_GFX_ERR_CAPTURE_FAILED;
    }
    int32_t status = GR_GFX_OK;
    if (!dst.data || dst.len < (int64_t)g_gfx.pending_capture_bytes) {
        status = GR_GFX_ERR_INVALID_ARG;
    } else {
        memcpy(dst.data, g_gfx.pending_capture, g_gfx.pending_capture_bytes);
    }
    goose_raven_capture_discard();
    return status;
}

int32_t goose_raven_poll_event(GrGfxEvent *ev_out) {
    if (!g_gfx.initialized || !ev_out || g_gfx.ev_count == 0) {
        return 0;
    }
    GrGfxEvent ev = g_gfx.ev_ring[g_gfx.ev_head];
    g_gfx.ev_head = (g_gfx.ev_head + 1u) % GR_EVENT_RING_CAP;
    g_gfx.ev_count--;

    memcpy(ev_out, &ev, sizeof(ev));
    return 1;
}

int32_t goose_raven_poll_touch_event(GrGfxTouchEvent *ev_out) {
    if (!g_gfx.initialized || !ev_out || g_gfx.touch_count == 0) {
        return 0;
    }
    GrGfxTouchEvent ev = g_gfx.touch_ring[g_gfx.touch_head];
    g_gfx.touch_head = (g_gfx.touch_head + 1u) % GR_TOUCH_RING_CAP;
    g_gfx.touch_count--;

    memcpy(ev_out, &ev, sizeof(ev));
    return 1;
}

int32_t goose_raven_poll_gesture_event(GrGfxGestureEvent *ev_out) {
    if (!g_gfx.initialized || !ev_out || g_gfx.gesture_count == 0) {
        return 0;
    }
    GrGfxGestureEvent ev = g_gfx.gesture_ring[g_gfx.gesture_head];
    g_gfx.gesture_head = (g_gfx.gesture_head + 1u) % GR_GESTURE_RING_CAP;
    g_gfx.gesture_count--;

    memcpy(ev_out, &ev, sizeof(ev));
    return 1;
}

int32_t goose_raven_action_bind(GrBytesRo name) {
    if (!g_gfx.initialized || !name.data || name.len <= 0) {
        return 0;
    }
    char stack_buf[256];
    int heap_used = 0;
    char *cname = alloc_cstr_from_slice(name.data, name.len, stack_buf, sizeof(stack_buf), &heap_used);
    g_gfx.api.Raction_bind(cname, on_raven_action, NULL);
    if (heap_used) {
        free(cname);
    }
    return 1;
}

int32_t goose_raven_poll_action(
    uint32_t *out_sender,
    GrBytesRw out_name,
    int64_t  *out_name_len
) {
    write_u32(out_sender, GR_R_INVALID_ID);
    if (out_name_len) {
        *out_name_len = 0;
    }
    if (!g_gfx.initialized || g_gfx.act_count == 0) {
        return 0;
    }
    GrQueuedAction qa = g_gfx.act_ring[g_gfx.act_head];
    g_gfx.act_head = (g_gfx.act_head + 1u) % GR_ACTION_RING_CAP;
    g_gfx.act_count--;

    write_u32(out_sender, qa.sender);
    int64_t n = 0;
    if (out_name.data && out_name.len > 0 && qa.name_len > 0) {
        n = (int64_t)qa.name_len < out_name.len ? (int64_t)qa.name_len : out_name.len;
        memcpy(out_name.data, qa.name, (size_t)n);
    }
    if (out_name_len) {
        *out_name_len = n;
    }
    return 1;
}

uint32_t goose_raven_timer_create(double seconds, int32_t repeat) {
    if (!g_gfx.initialized || seconds < 0.0) {
        return GR_R_INVALID_ID;
    }
    return g_gfx.api.Rtimer_create(seconds, repeat ? GR_R_TRUE : GR_R_FALSE, on_raven_timer, NULL);
}

void goose_raven_timer_destroy(uint32_t timer_id) {
    if (!g_gfx.initialized || timer_id == GR_R_INVALID_ID) {
        return;
    }
    if (g_gfx.api.Rtimer_is_valid(timer_id)) {
        g_gfx.api.Rtimer_destroy(timer_id);
    }
}

int32_t goose_raven_poll_timer(uint32_t *out_timer) {
    write_u32(out_timer, GR_R_INVALID_ID);
    if (!g_gfx.initialized || g_gfx.timer_count == 0) {
        return 0;
    }
    uint32_t tid = g_gfx.timer_ring[g_gfx.timer_head];
    g_gfx.timer_head = (g_gfx.timer_head + 1u) % GR_TIMER_RING_CAP;
    g_gfx.timer_count--;
    write_u32(out_timer, tid);
    return 1;
}

void goose_raven_error_capture_enable(int32_t enabled) {
    if (!g_gfx.initialized) {
        return;
    }
    g_gfx.api.Rerror_set_callback(enabled ? on_raven_error : NULL);
}

int32_t goose_raven_poll_error(
    int32_t  *out_code,
    int32_t  *out_severity,
    GrBytesRw out_detail,
    int64_t  *out_detail_len
) {
    write_i32(out_code, 0);
    write_i32(out_severity, 0);
    if (out_detail_len) {
        *out_detail_len = 0;
    }
    if (!g_gfx.initialized || g_gfx.err_count == 0) {
        return 0;
    }
    GrQueuedError qe = g_gfx.err_ring[g_gfx.err_head];
    g_gfx.err_head = (g_gfx.err_head + 1u) % GR_ERROR_RING_CAP;
    g_gfx.err_count--;

    write_i32(out_code, qe.code);
    write_i32(out_severity, qe.severity);
    int64_t n = 0;
    if (out_detail.data && out_detail.len > 0 && qe.detail_len > 0) {
        n = (int64_t)qe.detail_len < out_detail.len ? (int64_t)qe.detail_len : out_detail.len;
        memcpy(out_detail.data, qe.detail, (size_t)n);
    }
    if (out_detail_len) {
        *out_detail_len = n;
    }
    return 1;
}

void goose_raven_inject_mouse_move(uint32_t handle, float x, float y) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_inject_mouse_move(slot->window_id, x, y);
}

void goose_raven_inject_mouse_button(uint32_t handle, int32_t button, int32_t pressed) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_inject_mouse_button(
        slot->window_id,
        (RavenMouseBtnArg)button,
        pressed ? GR_R_TRUE : GR_R_FALSE
    );
}

void goose_raven_inject_mouse_wheel(uint32_t handle, float wx, float wy) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_inject_mouse_wheel(slot->window_id, wx, wy);
}

void goose_raven_inject_key(uint32_t handle, int32_t key, int32_t pressed, uint32_t modifiers) {
    if (!g_gfx.initialized) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    g_gfx.api.Rwindow_inject_key(
        slot->window_id,
        (RavenKeyArg)key,
        pressed ? GR_R_TRUE : GR_R_FALSE,
        (GrRuint)modifiers
    );
}

void goose_raven_inject_text(uint32_t handle, GrBytesRo text) {
    if (!g_gfx.initialized || !text.data || text.len <= 0) { return; }
    GrWindowSlot *slot = get_slot(handle);
    if (!slot) { return; }
    char stack_buf[1024];
    int heap_used = 0;
    char *ctext = alloc_cstr_from_slice(text.data, text.len, stack_buf, sizeof(stack_buf), &heap_used);
    g_gfx.api.Rwindow_inject_text(slot->window_id, ctext);
    if (heap_used) {
        free(ctext);
    }
}
