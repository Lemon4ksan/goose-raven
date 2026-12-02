// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Auto-generated C11 dynamic loader trampoline for Raven v0.3.
// Covers 1206 functions with zero link-time Raven SDK headers.
// Compile with `-DGOOSE_RAVEN_ABI_CHECK -I<include>` to statically verify
// every struct layout and function signature against `Raven.h`.
// Do not edit manually; regenerate with `python tools/gen_bindings.py`.

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef GOOSE_RAVEN_ABI_CHECK
#include <Raven.h>
#endif

extern int      goose_raven_internal_load_sym(void *fn_ptr_out, const char *name);
extern uint64_t goose_raven_internal_generation(void);
extern int      goose_raven_internal_ensure_lib(void);

typedef struct {
    const uint8_t *data;
    int64_t        len;
} GrRawBytesRo;

typedef struct {
    uint8_t *data;
    int64_t  len;
} GrRawBytesRw;

typedef struct {
    const float *data;
    int64_t      len;
} GrRawF32sRo;

typedef struct {
    const double *data;
    int64_t       len;
} GrRawF64sRo;

static char *gr_raw_cstr(GrRawBytesRo s, char *stack_buf, size_t stack_cap, int *heap_out) {
    *heap_out = 0;
    if (s.len <= 0 || !s.data) {
        stack_buf[0] = '\0';
        return stack_buf;
    }
    size_t n = (size_t)s.len;
    for (size_t i = 0; i < n; i++) {
        if (s.data[i] == 0u) {
            n = i;
            break;
        }
    }
    char *dst = stack_buf;
    if (n + 1u > stack_cap) {
        dst = (char *)malloc(n + 1u);
        if (!dst) {
            stack_buf[0] = '\0';
            return stack_buf;
        }
        *heap_out = 1;
    }
    memcpy(dst, s.data, n);
    dst[n] = '\0';
    return dst;
}

static int64_t gr_raw_copy_cstr(const char *src, GrRawBytesRw dst) {
    if (!src || !dst.data || dst.len <= 0) {
        return 0;
    }
    size_t n = strlen(src);
    if (n > (size_t)dst.len) {
        n = (size_t)dst.len;
    }
    if (n > 0u) {
        memcpy(dst.data, src, n);
    }
    return (int64_t)n;
}

static int64_t gr_raw_copy_owned(char *src, size_t total_len, GrRawBytesRw dst) {
    if (!src) {
        return 0;
    }
    int64_t copied = 0;
    if (dst.data && dst.len > 0 && total_len > 0u) {
        size_t n = total_len < (size_t)dst.len ? total_len : (size_t)dst.len;
        memcpy(dst.data, src, n);
        copied = (int64_t)n;
    }
    typedef void (*FnFree)(void *);
    static FnFree   s_free = NULL;
    static uint64_t s_gen  = 0;
    uint64_t        gen    = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_free = NULL;
        s_gen  = gen;
        (void)goose_raven_internal_load_sym(&s_free, "Rmemory_free");
    }
    if (s_free) {
        s_free(src);
    }
    return copied;
}

typedef struct {
    size_t used_bytes;
    size_t peak_bytes;
    size_t reserved_bytes;
    size_t allocation_count;
    uint64_t total_allocations;
} GrRaw_RMemoryStats;

typedef struct {
    double layout_ms;
    double paint_ms;
    double render_ms;
    uint32_t widget_count;
    uint32_t instance_count;
    uint32_t draw_call_count;
    uint32_t backdrop_count;
    uint32_t paint_job_count;
    uint64_t frame_index;
} GrRaw_RFrameStats;

typedef struct {
    float top;
    float right;
    float bottom;
    float left;
} GrRaw_RInsets;

typedef struct {
    int type;
    int return_key;
    int password;
    int read_only;
    int max_length;
} GrRaw_RTextInputInfo;

typedef struct {
    int type;
    uint32_t window;
    uint32_t target;
    float x;
    float y;
    float local_x;
    float local_y;
    float delta_x;
    float delta_y;
    float wheel_x;
    float wheel_y;
    int button;
    int clicks;
    int key;
    uint32_t modifiers;
    int repeat;
    uint32_t codepoint;
    int wheel_precise;
} GrRaw_REvent;

typedef struct {
    int mouse_emulation;
    float slop;
    float long_press;
    int inertia;
    float deceleration;
    int gestures;
    int pen_mouse_emulation;
    float pressure_curve;
    float pressure_threshold;
    int palm_rejection;
    int trackpad_gestures;
    int swipe_navigation;
    float swipe_distance;
    float min_touch_size;
} GrRaw_RTouchSettings;

typedef struct {
    int phase;
    uint32_t window;
    uint32_t target;
    int id;
    float x;
    float y;
    float local_x;
    float local_y;
    float pressure;
    float width;
    float height;
    int count;
    uint32_t modifiers;
} GrRaw_RTouchEvent;

typedef struct {
    int phase;
    uint32_t window;
    uint32_t target;
    float x;
    float y;
    float local_x;
    float local_y;
    float pressure;
    float raw_pressure;
    float tilt_x;
    float tilt_y;
    float rotation;
    int eraser;
    uint32_t buttons;
    uint32_t modifiers;
} GrRaw_RPenEvent;

typedef struct {
    int phase;
    uint32_t window;
    uint32_t target;
    float x;
    float y;
    float local_x;
    float local_y;
    float scale;
    float scale_delta;
    float pan_x;
    float pan_y;
    float rotation;
    int kind;
    int device;
    int fingers;
    float total_x;
    float total_y;
    float rotation_delta;
    int cancelled;
} GrRaw_RGestureEvent;

typedef struct {
    float value;
    float velocity;
    int started;
} GrRaw_RSpring;

typedef struct {
    float color[4];
    float color2[4];
    float params[4];
    float radius;
    uint32_t texture;
    int animate;
    int pointer;
    float hover;
    float press;
} GrRaw_RShaderLook;

typedef struct {
    int line;
    int column;
    char message[160];
} GrRaw_RXmlError;

typedef struct {
    float text_scale;
    int high_contrast;
    int reduce_motion;
    int screen_reader;
} GrRaw_RAccessibilitySettings;

#ifdef GOOSE_RAVEN_ABI_CHECK
typedef RBackend GrRawEnum_RBackend;
_Static_assert(sizeof(RBackend) == sizeof(int), "RBackend enum size");
typedef RError GrRawEnum_RError;
_Static_assert(sizeof(RError) == sizeof(int), "RError enum size");
typedef RSeverity GrRawEnum_RSeverity;
_Static_assert(sizeof(RSeverity) == sizeof(int), "RSeverity enum size");
typedef RAppEvent GrRawEnum_RAppEvent;
_Static_assert(sizeof(RAppEvent) == sizeof(int), "RAppEvent enum size");
typedef RWindowFlags GrRawEnum_RWindowFlags;
_Static_assert(sizeof(RWindowFlags) == sizeof(int), "RWindowFlags enum size");
typedef RPictureInPictureCorner GrRawEnum_RPictureInPictureCorner;
_Static_assert(sizeof(RPictureInPictureCorner) == sizeof(int), "RPictureInPictureCorner enum size");
typedef RBackdrop GrRawEnum_RBackdrop;
_Static_assert(sizeof(RBackdrop) == sizeof(int), "RBackdrop enum size");
typedef RWindowSystem GrRawEnum_RWindowSystem;
_Static_assert(sizeof(RWindowSystem) == sizeof(int), "RWindowSystem enum size");
typedef RTextInputType GrRawEnum_RTextInputType;
_Static_assert(sizeof(RTextInputType) == sizeof(int), "RTextInputType enum size");
typedef RReturnKey GrRawEnum_RReturnKey;
_Static_assert(sizeof(RReturnKey) == sizeof(int), "RReturnKey enum size");
typedef RWindowEdge GrRawEnum_RWindowEdge;
_Static_assert(sizeof(RWindowEdge) == sizeof(int), "RWindowEdge enum size");
typedef RMouseButton GrRawEnum_RMouseButton;
_Static_assert(sizeof(RMouseButton) == sizeof(int), "RMouseButton enum size");
typedef RModifier GrRawEnum_RModifier;
_Static_assert(sizeof(RModifier) == sizeof(int), "RModifier enum size");
typedef RCursor GrRawEnum_RCursor;
_Static_assert(sizeof(RCursor) == sizeof(int), "RCursor enum size");
typedef RKey GrRawEnum_RKey;
_Static_assert(sizeof(RKey) == sizeof(int), "RKey enum size");
typedef REventType GrRawEnum_REventType;
_Static_assert(sizeof(REventType) == sizeof(int), "REventType enum size");
typedef RDropPhase GrRawEnum_RDropPhase;
_Static_assert(sizeof(RDropPhase) == sizeof(int), "RDropPhase enum size");
typedef RTouchMode GrRawEnum_RTouchMode;
_Static_assert(sizeof(RTouchMode) == sizeof(int), "RTouchMode enum size");
typedef RTouchPhase GrRawEnum_RTouchPhase;
_Static_assert(sizeof(RTouchPhase) == sizeof(int), "RTouchPhase enum size");
typedef RPenPhase GrRawEnum_RPenPhase;
_Static_assert(sizeof(RPenPhase) == sizeof(int), "RPenPhase enum size");
typedef RPenButton GrRawEnum_RPenButton;
_Static_assert(sizeof(RPenButton) == sizeof(int), "RPenButton enum size");
typedef RGesturePhase GrRawEnum_RGesturePhase;
_Static_assert(sizeof(RGesturePhase) == sizeof(int), "RGesturePhase enum size");
typedef RGestureKind GrRawEnum_RGestureKind;
_Static_assert(sizeof(RGestureKind) == sizeof(int), "RGestureKind enum size");
typedef RGestureDevice GrRawEnum_RGestureDevice;
_Static_assert(sizeof(RGestureDevice) == sizeof(int), "RGestureDevice enum size");
typedef RLook GrRawEnum_RLook;
_Static_assert(sizeof(RLook) == sizeof(int), "RLook enum size");
typedef RTheme GrRawEnum_RTheme;
_Static_assert(sizeof(RTheme) == sizeof(int), "RTheme enum size");
typedef RMaterial GrRawEnum_RMaterial;
_Static_assert(sizeof(RMaterial) == sizeof(int), "RMaterial enum size");
typedef RColorRole GrRawEnum_RColorRole;
_Static_assert(sizeof(RColorRole) == sizeof(int), "RColorRole enum size");
typedef RMetric GrRawEnum_RMetric;
_Static_assert(sizeof(RMetric) == sizeof(int), "RMetric enum size");
typedef RFontStyle GrRawEnum_RFontStyle;
_Static_assert(sizeof(RFontStyle) == sizeof(int), "RFontStyle enum size");
typedef RFilterType GrRawEnum_RFilterType;
_Static_assert(sizeof(RFilterType) == sizeof(int), "RFilterType enum size");
typedef RWidgetType GrRawEnum_RWidgetType;
_Static_assert(sizeof(RWidgetType) == sizeof(int), "RWidgetType enum size");
typedef RHAlign GrRawEnum_RHAlign;
_Static_assert(sizeof(RHAlign) == sizeof(int), "RHAlign enum size");
typedef RVAlign GrRawEnum_RVAlign;
_Static_assert(sizeof(RVAlign) == sizeof(int), "RVAlign enum size");
typedef RVisibility GrRawEnum_RVisibility;
_Static_assert(sizeof(RVisibility) == sizeof(int), "RVisibility enum size");
typedef RTransition GrRawEnum_RTransition;
_Static_assert(sizeof(RTransition) == sizeof(int), "RTransition enum size");
typedef ROrientation GrRawEnum_ROrientation;
_Static_assert(sizeof(ROrientation) == sizeof(int), "ROrientation enum size");
typedef RBlurStyle GrRawEnum_RBlurStyle;
_Static_assert(sizeof(RBlurStyle) == sizeof(int), "RBlurStyle enum size");
typedef RDirection GrRawEnum_RDirection;
_Static_assert(sizeof(RDirection) == sizeof(int), "RDirection enum size");
typedef RTextAlign GrRawEnum_RTextAlign;
_Static_assert(sizeof(RTextAlign) == sizeof(int), "RTextAlign enum size");
typedef RToastKind GrRawEnum_RToastKind;
_Static_assert(sizeof(RToastKind) == sizeof(int), "RToastKind enum size");
typedef RToastQueue GrRawEnum_RToastQueue;
_Static_assert(sizeof(RToastQueue) == sizeof(int), "RToastQueue enum size");
typedef RButtonStyle GrRawEnum_RButtonStyle;
_Static_assert(sizeof(RButtonStyle) == sizeof(int), "RButtonStyle enum size");
typedef RCheckboxStyle GrRawEnum_RCheckboxStyle;
_Static_assert(sizeof(RCheckboxStyle) == sizeof(int), "RCheckboxStyle enum size");
typedef RStretch GrRawEnum_RStretch;
_Static_assert(sizeof(RStretch) == sizeof(int), "RStretch enum size");
typedef RPlotAxis GrRawEnum_RPlotAxis;
_Static_assert(sizeof(RPlotAxis) == sizeof(int), "RPlotAxis enum size");
typedef RPdfFit GrRawEnum_RPdfFit;
_Static_assert(sizeof(RPdfFit) == sizeof(int), "RPdfFit enum size");
typedef RPdfStatus GrRawEnum_RPdfStatus;
_Static_assert(sizeof(RPdfStatus) == sizeof(int), "RPdfStatus enum size");
typedef RPdfFont GrRawEnum_RPdfFont;
_Static_assert(sizeof(RPdfFont) == sizeof(int), "RPdfFont enum size");
typedef RPdfPaint GrRawEnum_RPdfPaint;
_Static_assert(sizeof(RPdfPaint) == sizeof(int), "RPdfPaint enum size");
typedef RPdfTextStyle GrRawEnum_RPdfTextStyle;
_Static_assert(sizeof(RPdfTextStyle) == sizeof(int), "RPdfTextStyle enum size");
typedef RPdfPrintFlags GrRawEnum_RPdfPrintFlags;
_Static_assert(sizeof(RPdfPrintFlags) == sizeof(int), "RPdfPrintFlags enum size");
typedef RMapTileState GrRawEnum_RMapTileState;
_Static_assert(sizeof(RMapTileState) == sizeof(int), "RMapTileState enum size");
typedef RPlotScale GrRawEnum_RPlotScale;
_Static_assert(sizeof(RPlotScale) == sizeof(int), "RPlotScale enum size");
typedef RPlotLine GrRawEnum_RPlotLine;
_Static_assert(sizeof(RPlotLine) == sizeof(int), "RPlotLine enum size");
typedef RPlotMarker GrRawEnum_RPlotMarker;
_Static_assert(sizeof(RPlotMarker) == sizeof(int), "RPlotMarker enum size");
typedef RPlotLegend GrRawEnum_RPlotLegend;
_Static_assert(sizeof(RPlotLegend) == sizeof(int), "RPlotLegend enum size");
typedef RChartKind GrRawEnum_RChartKind;
_Static_assert(sizeof(RChartKind) == sizeof(int), "RChartKind enum size");
typedef RSyntax GrRawEnum_RSyntax;
_Static_assert(sizeof(RSyntax) == sizeof(int), "RSyntax enum size");
typedef RLanguageFlags GrRawEnum_RLanguageFlags;
_Static_assert(sizeof(RLanguageFlags) == sizeof(int), "RLanguageFlags enum size");
typedef RToken GrRawEnum_RToken;
_Static_assert(sizeof(RToken) == sizeof(int), "RToken enum size");
typedef RMarkerKind GrRawEnum_RMarkerKind;
_Static_assert(sizeof(RMarkerKind) == sizeof(int), "RMarkerKind enum size");
typedef RHeaderButtons GrRawEnum_RHeaderButtons;
_Static_assert(sizeof(RHeaderButtons) == sizeof(int), "RHeaderButtons enum size");
typedef RTaskbarProgress GrRawEnum_RTaskbarProgress;
_Static_assert(sizeof(RTaskbarProgress) == sizeof(int), "RTaskbarProgress enum size");
typedef RDockSide GrRawEnum_RDockSide;
_Static_assert(sizeof(RDockSide) == sizeof(int), "RDockSide enum size");
typedef RDockFloatMode GrRawEnum_RDockFloatMode;
_Static_assert(sizeof(RDockFloatMode) == sizeof(int), "RDockFloatMode enum size");
typedef RVisualPreset GrRawEnum_RVisualPreset;
_Static_assert(sizeof(RVisualPreset) == sizeof(int), "RVisualPreset enum size");
typedef RTimelineItem GrRawEnum_RTimelineItem;
_Static_assert(sizeof(RTimelineItem) == sizeof(int), "RTimelineItem enum size");
typedef RBlockShape GrRawEnum_RBlockShape;
_Static_assert(sizeof(RBlockShape) == sizeof(int), "RBlockShape enum size");
typedef RBlockPlace GrRawEnum_RBlockPlace;
_Static_assert(sizeof(RBlockPlace) == sizeof(int), "RBlockPlace enum size");
typedef RNotificationUrgency GrRawEnum_RNotificationUrgency;
_Static_assert(sizeof(RNotificationUrgency) == sizeof(int), "RNotificationUrgency enum size");
typedef RFileDialogFlags GrRawEnum_RFileDialogFlags;
_Static_assert(sizeof(RFileDialogFlags) == sizeof(int), "RFileDialogFlags enum size");
typedef RFileBrowserMode GrRawEnum_RFileBrowserMode;
_Static_assert(sizeof(RFileBrowserMode) == sizeof(int), "RFileBrowserMode enum size");
typedef RMessageButtons GrRawEnum_RMessageButtons;
_Static_assert(sizeof(RMessageButtons) == sizeof(int), "RMessageButtons enum size");
typedef RMessageResult GrRawEnum_RMessageResult;
_Static_assert(sizeof(RMessageResult) == sizeof(int), "RMessageResult enum size");
typedef RMotion GrRawEnum_RMotion;
_Static_assert(sizeof(RMotion) == sizeof(int), "RMotion enum size");
typedef REffect GrRawEnum_REffect;
_Static_assert(sizeof(REffect) == sizeof(int), "REffect enum size");
typedef RShaderFlags GrRawEnum_RShaderFlags;
_Static_assert(sizeof(RShaderFlags) == sizeof(int), "RShaderFlags enum size");
typedef RXmlValueType GrRawEnum_RXmlValueType;
_Static_assert(sizeof(RXmlValueType) == sizeof(int), "RXmlValueType enum size");
typedef RColorFilter GrRawEnum_RColorFilter;
_Static_assert(sizeof(RColorFilter) == sizeof(int), "RColorFilter enum size");
typedef RAccessibleRole GrRawEnum_RAccessibleRole;
_Static_assert(sizeof(RAccessibleRole) == sizeof(int), "RAccessibleRole enum size");
typedef RActionContext GrRawOpaque_RActionContext;
typedef RPainter GrRawOpaque_RPainter;
typedef RMemoryStats GrRawAbi_RMemoryStats;
_Static_assert(sizeof(GrRaw_RMemoryStats) == sizeof(RMemoryStats), "RMemoryStats size");
_Static_assert(offsetof(GrRaw_RMemoryStats, used_bytes) == offsetof(RMemoryStats, used_bytes), "RMemoryStats.used_bytes offset");
_Static_assert(offsetof(GrRaw_RMemoryStats, peak_bytes) == offsetof(RMemoryStats, peak_bytes), "RMemoryStats.peak_bytes offset");
_Static_assert(offsetof(GrRaw_RMemoryStats, reserved_bytes) == offsetof(RMemoryStats, reserved_bytes), "RMemoryStats.reserved_bytes offset");
_Static_assert(offsetof(GrRaw_RMemoryStats, allocation_count) == offsetof(RMemoryStats, allocation_count), "RMemoryStats.allocation_count offset");
_Static_assert(offsetof(GrRaw_RMemoryStats, total_allocations) == offsetof(RMemoryStats, total_allocations), "RMemoryStats.total_allocations offset");
typedef RFrameStats GrRawAbi_RFrameStats;
_Static_assert(sizeof(GrRaw_RFrameStats) == sizeof(RFrameStats), "RFrameStats size");
_Static_assert(offsetof(GrRaw_RFrameStats, layout_ms) == offsetof(RFrameStats, layout_ms), "RFrameStats.layout_ms offset");
_Static_assert(offsetof(GrRaw_RFrameStats, paint_ms) == offsetof(RFrameStats, paint_ms), "RFrameStats.paint_ms offset");
_Static_assert(offsetof(GrRaw_RFrameStats, render_ms) == offsetof(RFrameStats, render_ms), "RFrameStats.render_ms offset");
_Static_assert(offsetof(GrRaw_RFrameStats, widget_count) == offsetof(RFrameStats, widget_count), "RFrameStats.widget_count offset");
_Static_assert(offsetof(GrRaw_RFrameStats, instance_count) == offsetof(RFrameStats, instance_count), "RFrameStats.instance_count offset");
_Static_assert(offsetof(GrRaw_RFrameStats, draw_call_count) == offsetof(RFrameStats, draw_call_count), "RFrameStats.draw_call_count offset");
_Static_assert(offsetof(GrRaw_RFrameStats, backdrop_count) == offsetof(RFrameStats, backdrop_count), "RFrameStats.backdrop_count offset");
_Static_assert(offsetof(GrRaw_RFrameStats, paint_job_count) == offsetof(RFrameStats, paint_job_count), "RFrameStats.paint_job_count offset");
_Static_assert(offsetof(GrRaw_RFrameStats, frame_index) == offsetof(RFrameStats, frame_index), "RFrameStats.frame_index offset");
typedef RInsets GrRawAbi_RInsets;
_Static_assert(sizeof(GrRaw_RInsets) == sizeof(RInsets), "RInsets size");
_Static_assert(offsetof(GrRaw_RInsets, top) == offsetof(RInsets, top), "RInsets.top offset");
_Static_assert(offsetof(GrRaw_RInsets, right) == offsetof(RInsets, right), "RInsets.right offset");
_Static_assert(offsetof(GrRaw_RInsets, bottom) == offsetof(RInsets, bottom), "RInsets.bottom offset");
_Static_assert(offsetof(GrRaw_RInsets, left) == offsetof(RInsets, left), "RInsets.left offset");
typedef RTextInputInfo GrRawAbi_RTextInputInfo;
_Static_assert(sizeof(GrRaw_RTextInputInfo) == sizeof(RTextInputInfo), "RTextInputInfo size");
_Static_assert(offsetof(GrRaw_RTextInputInfo, type) == offsetof(RTextInputInfo, type), "RTextInputInfo.type offset");
_Static_assert(offsetof(GrRaw_RTextInputInfo, return_key) == offsetof(RTextInputInfo, return_key), "RTextInputInfo.return_key offset");
_Static_assert(offsetof(GrRaw_RTextInputInfo, password) == offsetof(RTextInputInfo, password), "RTextInputInfo.password offset");
_Static_assert(offsetof(GrRaw_RTextInputInfo, read_only) == offsetof(RTextInputInfo, read_only), "RTextInputInfo.read_only offset");
_Static_assert(offsetof(GrRaw_RTextInputInfo, max_length) == offsetof(RTextInputInfo, max_length), "RTextInputInfo.max_length offset");
typedef REvent GrRawAbi_REvent;
_Static_assert(sizeof(GrRaw_REvent) == sizeof(REvent), "REvent size");
_Static_assert(offsetof(GrRaw_REvent, type) == offsetof(REvent, type), "REvent.type offset");
_Static_assert(offsetof(GrRaw_REvent, window) == offsetof(REvent, window), "REvent.window offset");
_Static_assert(offsetof(GrRaw_REvent, target) == offsetof(REvent, target), "REvent.target offset");
_Static_assert(offsetof(GrRaw_REvent, x) == offsetof(REvent, x), "REvent.x offset");
_Static_assert(offsetof(GrRaw_REvent, y) == offsetof(REvent, y), "REvent.y offset");
_Static_assert(offsetof(GrRaw_REvent, local_x) == offsetof(REvent, local_x), "REvent.local_x offset");
_Static_assert(offsetof(GrRaw_REvent, local_y) == offsetof(REvent, local_y), "REvent.local_y offset");
_Static_assert(offsetof(GrRaw_REvent, delta_x) == offsetof(REvent, delta_x), "REvent.delta_x offset");
_Static_assert(offsetof(GrRaw_REvent, delta_y) == offsetof(REvent, delta_y), "REvent.delta_y offset");
_Static_assert(offsetof(GrRaw_REvent, wheel_x) == offsetof(REvent, wheel_x), "REvent.wheel_x offset");
_Static_assert(offsetof(GrRaw_REvent, wheel_y) == offsetof(REvent, wheel_y), "REvent.wheel_y offset");
_Static_assert(offsetof(GrRaw_REvent, button) == offsetof(REvent, button), "REvent.button offset");
_Static_assert(offsetof(GrRaw_REvent, clicks) == offsetof(REvent, clicks), "REvent.clicks offset");
_Static_assert(offsetof(GrRaw_REvent, key) == offsetof(REvent, key), "REvent.key offset");
_Static_assert(offsetof(GrRaw_REvent, modifiers) == offsetof(REvent, modifiers), "REvent.modifiers offset");
_Static_assert(offsetof(GrRaw_REvent, repeat) == offsetof(REvent, repeat), "REvent.repeat offset");
_Static_assert(offsetof(GrRaw_REvent, codepoint) == offsetof(REvent, codepoint), "REvent.codepoint offset");
_Static_assert(offsetof(GrRaw_REvent, wheel_precise) == offsetof(REvent, wheel_precise), "REvent.wheel_precise offset");
typedef RTouchSettings GrRawAbi_RTouchSettings;
_Static_assert(sizeof(GrRaw_RTouchSettings) == sizeof(RTouchSettings), "RTouchSettings size");
_Static_assert(offsetof(GrRaw_RTouchSettings, mouse_emulation) == offsetof(RTouchSettings, mouse_emulation), "RTouchSettings.mouse_emulation offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, slop) == offsetof(RTouchSettings, slop), "RTouchSettings.slop offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, long_press) == offsetof(RTouchSettings, long_press), "RTouchSettings.long_press offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, inertia) == offsetof(RTouchSettings, inertia), "RTouchSettings.inertia offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, deceleration) == offsetof(RTouchSettings, deceleration), "RTouchSettings.deceleration offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, gestures) == offsetof(RTouchSettings, gestures), "RTouchSettings.gestures offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, pen_mouse_emulation) == offsetof(RTouchSettings, pen_mouse_emulation), "RTouchSettings.pen_mouse_emulation offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, pressure_curve) == offsetof(RTouchSettings, pressure_curve), "RTouchSettings.pressure_curve offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, pressure_threshold) == offsetof(RTouchSettings, pressure_threshold), "RTouchSettings.pressure_threshold offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, palm_rejection) == offsetof(RTouchSettings, palm_rejection), "RTouchSettings.palm_rejection offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, trackpad_gestures) == offsetof(RTouchSettings, trackpad_gestures), "RTouchSettings.trackpad_gestures offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, swipe_navigation) == offsetof(RTouchSettings, swipe_navigation), "RTouchSettings.swipe_navigation offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, swipe_distance) == offsetof(RTouchSettings, swipe_distance), "RTouchSettings.swipe_distance offset");
_Static_assert(offsetof(GrRaw_RTouchSettings, min_touch_size) == offsetof(RTouchSettings, min_touch_size), "RTouchSettings.min_touch_size offset");
typedef RTouchEvent GrRawAbi_RTouchEvent;
_Static_assert(sizeof(GrRaw_RTouchEvent) == sizeof(RTouchEvent), "RTouchEvent size");
_Static_assert(offsetof(GrRaw_RTouchEvent, phase) == offsetof(RTouchEvent, phase), "RTouchEvent.phase offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, window) == offsetof(RTouchEvent, window), "RTouchEvent.window offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, target) == offsetof(RTouchEvent, target), "RTouchEvent.target offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, id) == offsetof(RTouchEvent, id), "RTouchEvent.id offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, x) == offsetof(RTouchEvent, x), "RTouchEvent.x offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, y) == offsetof(RTouchEvent, y), "RTouchEvent.y offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, local_x) == offsetof(RTouchEvent, local_x), "RTouchEvent.local_x offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, local_y) == offsetof(RTouchEvent, local_y), "RTouchEvent.local_y offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, pressure) == offsetof(RTouchEvent, pressure), "RTouchEvent.pressure offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, width) == offsetof(RTouchEvent, width), "RTouchEvent.width offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, height) == offsetof(RTouchEvent, height), "RTouchEvent.height offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, count) == offsetof(RTouchEvent, count), "RTouchEvent.count offset");
_Static_assert(offsetof(GrRaw_RTouchEvent, modifiers) == offsetof(RTouchEvent, modifiers), "RTouchEvent.modifiers offset");
typedef RPenEvent GrRawAbi_RPenEvent;
_Static_assert(sizeof(GrRaw_RPenEvent) == sizeof(RPenEvent), "RPenEvent size");
_Static_assert(offsetof(GrRaw_RPenEvent, phase) == offsetof(RPenEvent, phase), "RPenEvent.phase offset");
_Static_assert(offsetof(GrRaw_RPenEvent, window) == offsetof(RPenEvent, window), "RPenEvent.window offset");
_Static_assert(offsetof(GrRaw_RPenEvent, target) == offsetof(RPenEvent, target), "RPenEvent.target offset");
_Static_assert(offsetof(GrRaw_RPenEvent, x) == offsetof(RPenEvent, x), "RPenEvent.x offset");
_Static_assert(offsetof(GrRaw_RPenEvent, y) == offsetof(RPenEvent, y), "RPenEvent.y offset");
_Static_assert(offsetof(GrRaw_RPenEvent, local_x) == offsetof(RPenEvent, local_x), "RPenEvent.local_x offset");
_Static_assert(offsetof(GrRaw_RPenEvent, local_y) == offsetof(RPenEvent, local_y), "RPenEvent.local_y offset");
_Static_assert(offsetof(GrRaw_RPenEvent, pressure) == offsetof(RPenEvent, pressure), "RPenEvent.pressure offset");
_Static_assert(offsetof(GrRaw_RPenEvent, raw_pressure) == offsetof(RPenEvent, raw_pressure), "RPenEvent.raw_pressure offset");
_Static_assert(offsetof(GrRaw_RPenEvent, tilt_x) == offsetof(RPenEvent, tilt_x), "RPenEvent.tilt_x offset");
_Static_assert(offsetof(GrRaw_RPenEvent, tilt_y) == offsetof(RPenEvent, tilt_y), "RPenEvent.tilt_y offset");
_Static_assert(offsetof(GrRaw_RPenEvent, rotation) == offsetof(RPenEvent, rotation), "RPenEvent.rotation offset");
_Static_assert(offsetof(GrRaw_RPenEvent, eraser) == offsetof(RPenEvent, eraser), "RPenEvent.eraser offset");
_Static_assert(offsetof(GrRaw_RPenEvent, buttons) == offsetof(RPenEvent, buttons), "RPenEvent.buttons offset");
_Static_assert(offsetof(GrRaw_RPenEvent, modifiers) == offsetof(RPenEvent, modifiers), "RPenEvent.modifiers offset");
typedef RGestureEvent GrRawAbi_RGestureEvent;
_Static_assert(sizeof(GrRaw_RGestureEvent) == sizeof(RGestureEvent), "RGestureEvent size");
_Static_assert(offsetof(GrRaw_RGestureEvent, phase) == offsetof(RGestureEvent, phase), "RGestureEvent.phase offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, window) == offsetof(RGestureEvent, window), "RGestureEvent.window offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, target) == offsetof(RGestureEvent, target), "RGestureEvent.target offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, x) == offsetof(RGestureEvent, x), "RGestureEvent.x offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, y) == offsetof(RGestureEvent, y), "RGestureEvent.y offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, local_x) == offsetof(RGestureEvent, local_x), "RGestureEvent.local_x offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, local_y) == offsetof(RGestureEvent, local_y), "RGestureEvent.local_y offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, scale) == offsetof(RGestureEvent, scale), "RGestureEvent.scale offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, scale_delta) == offsetof(RGestureEvent, scale_delta), "RGestureEvent.scale_delta offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, pan_x) == offsetof(RGestureEvent, pan_x), "RGestureEvent.pan_x offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, pan_y) == offsetof(RGestureEvent, pan_y), "RGestureEvent.pan_y offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, rotation) == offsetof(RGestureEvent, rotation), "RGestureEvent.rotation offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, kind) == offsetof(RGestureEvent, kind), "RGestureEvent.kind offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, device) == offsetof(RGestureEvent, device), "RGestureEvent.device offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, fingers) == offsetof(RGestureEvent, fingers), "RGestureEvent.fingers offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, total_x) == offsetof(RGestureEvent, total_x), "RGestureEvent.total_x offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, total_y) == offsetof(RGestureEvent, total_y), "RGestureEvent.total_y offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, rotation_delta) == offsetof(RGestureEvent, rotation_delta), "RGestureEvent.rotation_delta offset");
_Static_assert(offsetof(GrRaw_RGestureEvent, cancelled) == offsetof(RGestureEvent, cancelled), "RGestureEvent.cancelled offset");
typedef RSpring GrRawAbi_RSpring;
_Static_assert(sizeof(GrRaw_RSpring) == sizeof(RSpring), "RSpring size");
_Static_assert(offsetof(GrRaw_RSpring, value) == offsetof(RSpring, value), "RSpring.value offset");
_Static_assert(offsetof(GrRaw_RSpring, velocity) == offsetof(RSpring, velocity), "RSpring.velocity offset");
_Static_assert(offsetof(GrRaw_RSpring, started) == offsetof(RSpring, started), "RSpring.started offset");
typedef RShaderLook GrRawAbi_RShaderLook;
_Static_assert(sizeof(GrRaw_RShaderLook) == sizeof(RShaderLook), "RShaderLook size");
_Static_assert(offsetof(GrRaw_RShaderLook, color) == offsetof(RShaderLook, color), "RShaderLook.color offset");
_Static_assert(offsetof(GrRaw_RShaderLook, color2) == offsetof(RShaderLook, color2), "RShaderLook.color2 offset");
_Static_assert(offsetof(GrRaw_RShaderLook, params) == offsetof(RShaderLook, params), "RShaderLook.params offset");
_Static_assert(offsetof(GrRaw_RShaderLook, radius) == offsetof(RShaderLook, radius), "RShaderLook.radius offset");
_Static_assert(offsetof(GrRaw_RShaderLook, texture) == offsetof(RShaderLook, texture), "RShaderLook.texture offset");
_Static_assert(offsetof(GrRaw_RShaderLook, animate) == offsetof(RShaderLook, animate), "RShaderLook.animate offset");
_Static_assert(offsetof(GrRaw_RShaderLook, pointer) == offsetof(RShaderLook, pointer), "RShaderLook.pointer offset");
_Static_assert(offsetof(GrRaw_RShaderLook, hover) == offsetof(RShaderLook, hover), "RShaderLook.hover offset");
_Static_assert(offsetof(GrRaw_RShaderLook, press) == offsetof(RShaderLook, press), "RShaderLook.press offset");
typedef RXmlError GrRawAbi_RXmlError;
_Static_assert(sizeof(GrRaw_RXmlError) == sizeof(RXmlError), "RXmlError size");
_Static_assert(offsetof(GrRaw_RXmlError, line) == offsetof(RXmlError, line), "RXmlError.line offset");
_Static_assert(offsetof(GrRaw_RXmlError, column) == offsetof(RXmlError, column), "RXmlError.column offset");
_Static_assert(offsetof(GrRaw_RXmlError, message) == offsetof(RXmlError, message), "RXmlError.message offset");
typedef RAccessibilitySettings GrRawAbi_RAccessibilitySettings;
_Static_assert(sizeof(GrRaw_RAccessibilitySettings) == sizeof(RAccessibilitySettings), "RAccessibilitySettings size");
_Static_assert(offsetof(GrRaw_RAccessibilitySettings, text_scale) == offsetof(RAccessibilitySettings, text_scale), "RAccessibilitySettings.text_scale offset");
_Static_assert(offsetof(GrRaw_RAccessibilitySettings, high_contrast) == offsetof(RAccessibilitySettings, high_contrast), "RAccessibilitySettings.high_contrast offset");
_Static_assert(offsetof(GrRaw_RAccessibilitySettings, reduce_motion) == offsetof(RAccessibilitySettings, reduce_motion), "RAccessibilitySettings.reduce_motion offset");
_Static_assert(offsetof(GrRaw_RAccessibilitySettings, screen_reader) == offsetof(RAccessibilitySettings, screen_reader), "RAccessibilitySettings.screen_reader offset");
#else
typedef int GrRawEnum_RBackend;
typedef int GrRawEnum_RError;
typedef int GrRawEnum_RSeverity;
typedef int GrRawEnum_RAppEvent;
typedef int GrRawEnum_RWindowFlags;
typedef int GrRawEnum_RPictureInPictureCorner;
typedef int GrRawEnum_RBackdrop;
typedef int GrRawEnum_RWindowSystem;
typedef int GrRawEnum_RTextInputType;
typedef int GrRawEnum_RReturnKey;
typedef int GrRawEnum_RWindowEdge;
typedef int GrRawEnum_RMouseButton;
typedef int GrRawEnum_RModifier;
typedef int GrRawEnum_RCursor;
typedef int GrRawEnum_RKey;
typedef int GrRawEnum_REventType;
typedef int GrRawEnum_RDropPhase;
typedef int GrRawEnum_RTouchMode;
typedef int GrRawEnum_RTouchPhase;
typedef int GrRawEnum_RPenPhase;
typedef int GrRawEnum_RPenButton;
typedef int GrRawEnum_RGesturePhase;
typedef int GrRawEnum_RGestureKind;
typedef int GrRawEnum_RGestureDevice;
typedef int GrRawEnum_RLook;
typedef int GrRawEnum_RTheme;
typedef int GrRawEnum_RMaterial;
typedef int GrRawEnum_RColorRole;
typedef int GrRawEnum_RMetric;
typedef int GrRawEnum_RFontStyle;
typedef int GrRawEnum_RFilterType;
typedef int GrRawEnum_RWidgetType;
typedef int GrRawEnum_RHAlign;
typedef int GrRawEnum_RVAlign;
typedef int GrRawEnum_RVisibility;
typedef int GrRawEnum_RTransition;
typedef int GrRawEnum_ROrientation;
typedef int GrRawEnum_RBlurStyle;
typedef int GrRawEnum_RDirection;
typedef int GrRawEnum_RTextAlign;
typedef int GrRawEnum_RToastKind;
typedef int GrRawEnum_RToastQueue;
typedef int GrRawEnum_RButtonStyle;
typedef int GrRawEnum_RCheckboxStyle;
typedef int GrRawEnum_RStretch;
typedef int GrRawEnum_RPlotAxis;
typedef int GrRawEnum_RPdfFit;
typedef int GrRawEnum_RPdfStatus;
typedef int GrRawEnum_RPdfFont;
typedef int GrRawEnum_RPdfPaint;
typedef int GrRawEnum_RPdfTextStyle;
typedef int GrRawEnum_RPdfPrintFlags;
typedef int GrRawEnum_RMapTileState;
typedef int GrRawEnum_RPlotScale;
typedef int GrRawEnum_RPlotLine;
typedef int GrRawEnum_RPlotMarker;
typedef int GrRawEnum_RPlotLegend;
typedef int GrRawEnum_RChartKind;
typedef int GrRawEnum_RSyntax;
typedef int GrRawEnum_RLanguageFlags;
typedef int GrRawEnum_RToken;
typedef int GrRawEnum_RMarkerKind;
typedef int GrRawEnum_RHeaderButtons;
typedef int GrRawEnum_RTaskbarProgress;
typedef int GrRawEnum_RDockSide;
typedef int GrRawEnum_RDockFloatMode;
typedef int GrRawEnum_RVisualPreset;
typedef int GrRawEnum_RTimelineItem;
typedef int GrRawEnum_RBlockShape;
typedef int GrRawEnum_RBlockPlace;
typedef int GrRawEnum_RNotificationUrgency;
typedef int GrRawEnum_RFileDialogFlags;
typedef int GrRawEnum_RFileBrowserMode;
typedef int GrRawEnum_RMessageButtons;
typedef int GrRawEnum_RMessageResult;
typedef int GrRawEnum_RMotion;
typedef int GrRawEnum_REffect;
typedef int GrRawEnum_RShaderFlags;
typedef int GrRawEnum_RXmlValueType;
typedef int GrRawEnum_RColorFilter;
typedef int GrRawEnum_RAccessibleRole;
typedef struct GrRawOpaqueTag_RActionContext GrRawOpaque_RActionContext;
typedef struct GrRawOpaqueTag_RPainter GrRawOpaque_RPainter;
typedef GrRaw_RMemoryStats GrRawAbi_RMemoryStats;
typedef GrRaw_RFrameStats GrRawAbi_RFrameStats;
typedef GrRaw_RInsets GrRawAbi_RInsets;
typedef GrRaw_RTextInputInfo GrRawAbi_RTextInputInfo;
typedef GrRaw_REvent GrRawAbi_REvent;
typedef GrRaw_RTouchSettings GrRawAbi_RTouchSettings;
typedef GrRaw_RTouchEvent GrRawAbi_RTouchEvent;
typedef GrRaw_RPenEvent GrRawAbi_RPenEvent;
typedef GrRaw_RGestureEvent GrRawAbi_RGestureEvent;
typedef GrRaw_RSpring GrRawAbi_RSpring;
typedef GrRaw_RShaderLook GrRawAbi_RShaderLook;
typedef GrRaw_RXmlError GrRawAbi_RXmlError;
typedef GrRaw_RAccessibilitySettings GrRawAbi_RAccessibilitySettings;
#endif

typedef int (*GrRawFn_Rinit)(GrRawEnum_RBackend);
typedef void (*GrRawFn_Rshutdown)(void);
typedef int (*GrRawFn_Ris_initialized)(void);
typedef const char * (*GrRawFn_Rget_version)(void);
typedef void (*GrRawFn_Rmemory_get_stats)(GrRawAbi_RMemoryStats *);
typedef int (*GrRawFn_Rmemory_check)(void);
typedef void (*GrRawFn_Rmemory_trim)(void);
typedef int (*GrRawFn_Rdraw_frame)(void);
typedef int (*GrRawFn_Rwait_frame)(double);
typedef void (*GrRawFn_Rquit)(int);
typedef int (*GrRawFn_Rget_exit_code)(void);
typedef int (*GrRawFn_Ris_running)(void);
typedef void (*GrRawFn_Rpoll_events)(void);
typedef void (*GrRawFn_Rwait_events)(double);
typedef double (*GrRawFn_Rget_delta_time)(void);
typedef double (*GrRawFn_Rget_time)(void);
typedef int (*GrRawFn_Ris_app_paused)(void);
typedef void (*GrRawFn_Rinject_app_event)(GrRawEnum_RAppEvent);
typedef void (*GrRawFn_Rset_ui_scale)(float);
typedef void (*GrRawFn_Rset_vsync)(int);
typedef int (*GrRawFn_Rget_vsync)(void);
typedef float (*GrRawFn_Rget_ui_scale)(void);
typedef void (*GrRawFn_Rset_animations_enabled)(int);
typedef int (*GrRawFn_Rget_animations_enabled)(void);
typedef void (*GrRawFn_Rset_animation_speed)(float);
typedef float (*GrRawFn_Rget_animation_speed)(void);
typedef void (*GrRawFn_Rset_animation_time_step)(double);
typedef void (*GrRawFn_Rwake_up)(void);
typedef int (*GrRawFn_Rget_worker_thread_count)(void);
typedef int (*GrRawFn_Ris_ui_thread)(void);
typedef void (*GrRawFn_Rtimer_destroy)(uint32_t);
typedef int (*GrRawFn_Rtimer_is_valid)(uint32_t);
typedef void (*GrRawFn_Raction_unbind)(const char *);
typedef void (*GrRawFn_Raction_fire)(const char *, uint32_t);
typedef uint32_t (*GrRawFn_Raction_get_sender)(const GrRawOpaque_RActionContext *);
typedef const char * (*GrRawFn_Raction_get_name)(const GrRawOpaque_RActionContext *);
typedef int (*GrRawFn_Raction_get_argument_count)(const GrRawOpaque_RActionContext *);
typedef double (*GrRawFn_Raction_get_number)(const GrRawOpaque_RActionContext *, int);
typedef const char * (*GrRawFn_Raction_get_string)(const GrRawOpaque_RActionContext *, int);
typedef int (*GrRawFn_Raction_get_bool)(const GrRawOpaque_RActionContext *, int);
typedef void (*GrRawFn_Raction_return_number)(GrRawOpaque_RActionContext *, double);
typedef void (*GrRawFn_Raction_return_string)(GrRawOpaque_RActionContext *, const char *);
typedef void (*GrRawFn_Raction_return_bool)(GrRawOpaque_RActionContext *, int);
typedef void (*GrRawFn_Raction_fail)(GrRawOpaque_RActionContext *, const char *);
typedef void (*GrRawFn_Raction_set_builtins)(int);
typedef int (*GrRawFn_Raction_is_builtin)(const char *);
typedef int (*GrRawFn_Ropen_url)(const char *);
typedef void (*GrRawFn_Rclipboard_set_text)(const char *);
typedef void (*GrRawFn_Rclipboard_set_html)(const char *, const char *);
typedef const char * (*GrRawFn_Rclipboard_get_text)(void);
typedef const char * (*GrRawFn_Rerror_to_string)(GrRawEnum_RError);
typedef const char * (*GrRawFn_Rseverity_to_string)(GrRawEnum_RSeverity);
typedef void (*GrRawFn_Rwindow_get_frame_stats)(uint32_t, GrRawAbi_RFrameStats *);
typedef uint32_t (*GrRawFn_Rwindow_create)(const char *, int, int, uint32_t);
typedef void (*GrRawFn_Rwindow_destroy)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_valid)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_content)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_get_content)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_title)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwindow_get_title)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_size)(uint32_t, int, int);
typedef void (*GrRawFn_Rwindow_get_size)(uint32_t, int *, int *);
typedef void (*GrRawFn_Rwindow_get_safe_area)(uint32_t, GrRawAbi_RInsets *);
typedef void (*GrRawFn_Rwindow_get_keyboard_area)(uint32_t, GrRawAbi_RInsets *);
typedef void (*GrRawFn_Rwindow_clear_focus)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_back_enabled)(uint32_t, int);
typedef int (*GrRawFn_Rwindow_wants_back)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_min_size)(uint32_t, int, int);
typedef void (*GrRawFn_Rwindow_set_position)(uint32_t, int, int);
typedef void (*GrRawFn_Rwindow_get_position)(uint32_t, int *, int *);
typedef void (*GrRawFn_Rwindow_get_framebuffer_size)(uint32_t, int *, int *);
typedef float (*GrRawFn_Rwindow_get_scale)(uint32_t);
typedef void (*GrRawFn_Rwindow_show)(uint32_t);
typedef void (*GrRawFn_Rwindow_hide)(uint32_t);
typedef void (*GrRawFn_Rwindow_focus)(uint32_t);
typedef void (*GrRawFn_Rwindow_maximize)(uint32_t);
typedef void (*GrRawFn_Rwindow_minimize)(uint32_t);
typedef void (*GrRawFn_Rwindow_restore)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_maximized)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_minimized)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_active)(uint32_t);
typedef void (*GrRawFn_Rwindow_close)(uint32_t);
typedef void (*GrRawFn_Rwindow_begin_move)(uint32_t);
typedef void (*GrRawFn_Rwindow_begin_resize)(uint32_t, GrRawEnum_RWindowEdge);
typedef void (*GrRawFn_Rwindow_set_icon)(uint32_t, const uint8_t *, int, int);
typedef void (*GrRawFn_Rwindow_set_clear_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rwindow_set_background)(uint32_t, uint32_t);
typedef int (*GrRawFn_Rwindow_set_backdrop)(uint32_t, GrRawEnum_RBackdrop);
typedef GrRawEnum_RBackdrop (*GrRawFn_Rwindow_get_backdrop)(uint32_t);
typedef int (*GrRawFn_Rwindow_set_theme)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwindow_get_theme)(uint32_t);
typedef int (*GrRawFn_Rwindow_has_own_theme)(uint32_t);
typedef int (*GrRawFn_Rwindow_set_opacity)(uint32_t, float);
typedef float (*GrRawFn_Rwindow_get_opacity)(uint32_t);
typedef int (*GrRawFn_Rwindow_set_topmost)(uint32_t, int);
typedef int (*GrRawFn_Rwindow_set_owner)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_get_owner)(uint32_t);
typedef int (*GrRawFn_Rwindow_set_picture_in_picture)(uint32_t, int);
typedef int (*GrRawFn_Rwindow_is_picture_in_picture)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_picture_in_picture_layout)(uint32_t, int, int, GrRawEnum_RPictureInPictureCorner);
typedef void (*GrRawFn_Rwindow_center)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_inspector)(uint32_t, int);
typedef int (*GrRawFn_Rwindow_is_inspector_shown)(uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_get_inspector)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_splash_screen)(uint32_t);
typedef void (*GrRawFn_Rwindow_request_redraw)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_continuous_redraw)(uint32_t, int);
typedef void (*GrRawFn_Rdrop_set_highlight_rect)(float, float, float, float);
typedef uint32_t (*GrRawFn_Rwindow_get_focused_widget)(uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_get_hovered_widget)(uint32_t);
typedef void (*GrRawFn_Rwindow_get_mouse_position)(uint32_t, float *, float *);
typedef void (*GrRawFn_Rwindow_inject_mouse_move)(uint32_t, float, float);
typedef void (*GrRawFn_Rwindow_inject_mouse_button)(uint32_t, GrRawEnum_RMouseButton, int);
typedef void (*GrRawFn_Rwindow_inject_mouse_wheel)(uint32_t, float, float);
typedef void (*GrRawFn_Rwindow_inject_key)(uint32_t, GrRawEnum_RKey, int, uint32_t);
typedef void (*GrRawFn_Rwindow_inject_text)(uint32_t, const char *);
typedef int (*GrRawFn_Rwindow_inject_drag)(uint32_t, float, float, int);
typedef int (*GrRawFn_Rwindow_inject_back)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_key_down)(uint32_t, GrRawEnum_RKey);
typedef int (*GrRawFn_Rwindow_is_mouse_button_down)(uint32_t, GrRawEnum_RMouseButton);
typedef uint32_t (*GrRawFn_Rwindow_get_modifiers)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_mouse_inside)(uint32_t);
typedef int (*GrRawFn_Rwindow_wants_text_input)(uint32_t);
typedef int (*GrRawFn_Rwindow_get_text_input_info)(uint32_t, GrRawAbi_RTextInputInfo *);
typedef const char * (*GrRawFn_Rwindow_get_text_input_text)(uint32_t);
typedef int (*GrRawFn_Rwindow_get_text_input_selection)(uint32_t, int *, int *);
typedef int (*GrRawFn_Rwindow_set_text_input_selection)(uint32_t, int, int);
typedef int (*GrRawFn_Rwindow_replace_text_input)(uint32_t, int, int, const char *);
typedef int (*GrRawFn_Rwindow_has_popup)(uint32_t);
typedef int (*GrRawFn_Rwindow_get_text_input_rect)(uint32_t, int *, int *, int *, int *);
typedef int (*GrRawFn_Rwindow_get_popup_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_get_popup)(uint32_t, int);
typedef void (*GrRawFn_Rwindow_set_tab_navigation)(uint32_t, int);
typedef int (*GrRawFn_Rdrag_begin)(uint32_t, const char *, const char *, const char *);
typedef int (*GrRawFn_Rdrag_is_active)(uint32_t);
typedef const char * (*GrRawFn_Rdrag_get_type)(uint32_t);
typedef const char * (*GrRawFn_Rdrag_get_data)(uint32_t);
typedef void (*GrRawFn_Rdrag_cancel)(uint32_t);
typedef void (*GrRawFn_Rwindow_register_shortcut)(uint32_t, GrRawEnum_RKey, uint32_t, const char *);
typedef void (*GrRawFn_Rwindow_unregister_shortcut)(uint32_t, GrRawEnum_RKey, uint32_t);
typedef void (*GrRawFn_Rtouch_get_settings)(GrRawAbi_RTouchSettings *);
typedef void (*GrRawFn_Rtouch_set_settings)(const GrRawAbi_RTouchSettings *);
typedef void (*GrRawFn_Rtouch_get_default_settings)(GrRawAbi_RTouchSettings *);
typedef void (*GrRawFn_Rwindow_set_touch_settings)(uint32_t, const GrRawAbi_RTouchSettings *);
typedef void (*GrRawFn_Rwindow_get_touch_settings)(uint32_t, GrRawAbi_RTouchSettings *);
typedef void (*GrRawFn_Rwidget_set_touch_mode)(uint32_t, GrRawEnum_RTouchMode);
typedef GrRawEnum_RTouchMode (*GrRawFn_Rwidget_get_touch_mode)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_touch_gestures)(uint32_t, int);
typedef int (*GrRawFn_Rwidget_get_touch_gestures)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_pen_mouse)(uint32_t, int);
typedef int (*GrRawFn_Rwidget_get_pen_mouse)(uint32_t);
typedef int (*GrRawFn_Rwindow_get_touch_count)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_pen_in_range)(uint32_t);
typedef int (*GrRawFn_Rwindow_is_touch_active)(uint32_t);
typedef void (*GrRawFn_Rwindow_inject_touch)(uint32_t, int, GrRawEnum_RTouchPhase, float, float);
typedef void (*GrRawFn_Rwindow_inject_pen)(uint32_t, GrRawEnum_RPenPhase, float, float, float, float, float, uint32_t, int);
typedef void (*GrRawFn_Rwindow_inject_trackpad_gesture)(uint32_t, GrRawEnum_RGestureKind, GrRawEnum_RGesturePhase, float, float, float, float, float, float, int);
typedef void (*GrRawFn_Rwindow_inject_trackpad_scroll)(uint32_t, float, float);
typedef void (*GrRawFn_Rwindow_inject_trackpad_scroll_end)(uint32_t);
typedef void (*GrRawFn_Rwindow_advance_touch)(uint32_t, double);
typedef void (*GrRawFn_Rlook_set)(GrRawEnum_RLook);
typedef GrRawEnum_RLook (*GrRawFn_Rlook_get)(void);
typedef void (*GrRawFn_Rtheme_apply)(GrRawEnum_RTheme);
typedef void (*GrRawFn_Rtheme_set_color)(GrRawEnum_RColorRole, float, float, float, float);
typedef void (*GrRawFn_Rtheme_get_color)(GrRawEnum_RColorRole, float *, float *, float *, float *);
typedef void (*GrRawFn_Rtheme_set_metric)(GrRawEnum_RMetric, float);
typedef float (*GrRawFn_Rtheme_get_metric)(GrRawEnum_RMetric);
typedef void (*GrRawFn_Rtheme_set_material)(GrRawEnum_RMaterial);
typedef GrRawEnum_RMaterial (*GrRawFn_Rtheme_get_material)(void);
typedef void (*GrRawFn_Rtheme_set_font)(uint32_t);
typedef uint32_t (*GrRawFn_Rtheme_get_font)(void);
typedef void (*GrRawFn_Rtheme_set_accent)(float, float, float);
typedef void (*GrRawFn_Rtheme_set_dark)(int);
typedef int (*GrRawFn_Rtheme_get_system_dark)(void);
typedef void (*GrRawFn_Rtheme_follow_system)(int);
typedef int (*GrRawFn_Rtheme_is_dark)(void);
typedef void (*GrRawFn_Rtheme_set_wallpaper)(uint32_t);
typedef uint32_t (*GrRawFn_Rtheme_get_wallpaper)(void);
typedef void (*GrRawFn_Rtheme_set_style_color)(const char *, const char *, GrRawEnum_RColorRole, float, float, float, float);
typedef void (*GrRawFn_Rtheme_set_style_metric)(const char *, const char *, GrRawEnum_RMetric, float);
typedef void (*GrRawFn_Rtheme_set_style_material)(const char *, const char *, GrRawEnum_RMaterial);
typedef void (*GrRawFn_Rtheme_clear_styles)(void);
typedef const char * (*GrRawFn_Rtheme_load)(const char *);
typedef const char * (*GrRawFn_Rtheme_load_from_memory)(const char *, size_t);
typedef int (*GrRawFn_Rtheme_use)(const char *);
typedef const char * (*GrRawFn_Rtheme_get_name)(void);
typedef int (*GrRawFn_Rtheme_get_count)(void);
typedef const char * (*GrRawFn_Rtheme_get_name_at)(int);
typedef int (*GrRawFn_Rtheme_save)(const char *, const char *);
typedef uint32_t (*GrRawFn_Rfont_create)(const char *, size_t);
typedef uint32_t (*GrRawFn_Rfont_create_from_file)(const char *);
typedef void (*GrRawFn_Rfont_destroy)(uint32_t);
typedef int (*GrRawFn_Rfont_is_valid)(uint32_t);
typedef uint32_t (*GrRawFn_Rfont_get_default)(void);
typedef uint32_t (*GrRawFn_Rfont_get_monospace)(void);
typedef void (*GrRawFn_Rfont_set_fallback)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rfont_set_variant)(uint32_t, GrRawEnum_RFontStyle, uint32_t);
typedef uint32_t (*GrRawFn_Rfont_get_variant)(uint32_t, GrRawEnum_RFontStyle);
typedef void (*GrRawFn_Rfont_measure_text)(uint32_t, float, const char *, float *, float *);
typedef uint32_t (*GrRawFn_Rtexture_create)(const char *, size_t);
typedef uint32_t (*GrRawFn_Rtexture_create_async)(const char *, size_t);
typedef uint32_t (*GrRawFn_Rtexture_create_from_svg)(const char *, size_t, float);
typedef float (*GrRawFn_Rtexture_get_density)(uint32_t);
typedef uint32_t (*GrRawFn_Rtexture_create_from_file)(const char *);
typedef uint32_t (*GrRawFn_Rtexture_create_from_file_async)(const char *);
typedef uint32_t (*GrRawFn_Rtexture_create_from_pixels)(const uint8_t *, int, int);
typedef void (*GrRawFn_Rtexture_update)(uint32_t, const uint8_t *, int, int);
typedef int (*GrRawFn_Rtexture_is_ready)(uint32_t);
typedef void (*GrRawFn_Rtexture_wait)(uint32_t);
typedef void (*GrRawFn_Rtexture_destroy)(uint32_t);
typedef int (*GrRawFn_Rtexture_is_valid)(uint32_t);
typedef void (*GrRawFn_Rtexture_get_size)(uint32_t, int *, int *);
typedef void (*GrRawFn_Rtexture_set_filter)(uint32_t, GrRawEnum_RFilterType);
typedef uint32_t (*GrRawFn_Rwidget_create)(GrRawEnum_RWidgetType);
typedef void (*GrRawFn_Rwidget_destroy)(uint32_t);
typedef int (*GrRawFn_Rwidget_is_valid)(uint32_t);
typedef GrRawEnum_RWidgetType (*GrRawFn_Rwidget_get_type)(uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_add_child)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_insert_child)(uint32_t, uint32_t, int);
typedef void (*GrRawFn_Rwidget_remove_child)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rwidget_clear_children)(uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_get_parent)(uint32_t);
typedef int (*GrRawFn_Rwidget_get_child_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_get_child)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rwidget_get_window)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_name)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwidget_get_name)(uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_find)(uint32_t, const char *);
typedef void (*GrRawFn_Rslot_set_padding)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rslot_set_halign)(uint32_t, GrRawEnum_RHAlign);
typedef void (*GrRawFn_Rslot_set_valign)(uint32_t, GrRawEnum_RVAlign);
typedef void (*GrRawFn_Rslot_set_auto)(uint32_t);
typedef void (*GrRawFn_Rslot_set_fill)(uint32_t, float);
typedef void (*GrRawFn_Rslot_set_max_size)(uint32_t, float);
typedef void (*GrRawFn_Rslot_set_grid)(uint32_t, int, int);
typedef void (*GrRawFn_Rslot_set_grid_span)(uint32_t, int, int);
typedef void (*GrRawFn_Rslot_set_anchors)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rslot_set_position)(uint32_t, float, float);
typedef void (*GrRawFn_Rslot_set_size)(uint32_t, float, float);
typedef void (*GrRawFn_Rslot_set_alignment)(uint32_t, float, float);
typedef void (*GrRawFn_Rslot_set_title)(uint32_t, const char *);
typedef void (*GrRawFn_Rwidget_set_visibility)(uint32_t, GrRawEnum_RVisibility);
typedef GrRawEnum_RVisibility (*GrRawFn_Rwidget_get_visibility)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_enabled)(uint32_t, int);
typedef int (*GrRawFn_Rwidget_is_enabled)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_hit_testable)(uint32_t, int);
typedef void (*GrRawFn_Rwidget_set_opacity)(uint32_t, float);
typedef void (*GrRawFn_Rwidget_set_transition)(uint32_t, GrRawEnum_RTransition, float);
typedef void (*GrRawFn_Rwidget_play_transition)(uint32_t, GrRawEnum_RTransition, float);
typedef void (*GrRawFn_Rwidget_set_clipping)(uint32_t, int);
typedef void (*GrRawFn_Rwidget_set_tooltip)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwidget_get_tooltip)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_cursor)(uint32_t, GrRawEnum_RCursor);
typedef void (*GrRawFn_Rwidget_set_size)(uint32_t, float, float);
typedef void (*GrRawFn_Rwidget_set_min_size)(uint32_t, float, float);
typedef void (*GrRawFn_Rwidget_set_max_size)(uint32_t, float, float);
typedef void (*GrRawFn_Rwidget_get_rect)(uint32_t, float *, float *, float *, float *);
typedef void (*GrRawFn_Rwidget_get_desired_size)(uint32_t, float *, float *);
typedef int (*GrRawFn_Rwidget_is_hovered)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_focusable)(uint32_t, int);
typedef void (*GrRawFn_Rwidget_focus)(uint32_t);
typedef int (*GrRawFn_Rwidget_is_focused)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_action)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwidget_get_action)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_window_drag)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rwidget_hit_test)(uint32_t, float, float);
typedef uint32_t (*GrRawFn_Rwidget_pick)(uint32_t, float, float);
typedef void (*GrRawFn_Rwidget_set_context_menu)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rwidget_invalidate)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_color)(uint32_t, GrRawEnum_RColorRole, float, float, float, float);
typedef void (*GrRawFn_Rwidget_clear_color)(uint32_t, GrRawEnum_RColorRole);
typedef void (*GrRawFn_Rwidget_get_color)(uint32_t, GrRawEnum_RColorRole, float *, float *, float *, float *);
typedef void (*GrRawFn_Rwidget_set_material)(uint32_t, GrRawEnum_RMaterial);
typedef GrRawEnum_RMaterial (*GrRawFn_Rwidget_get_material)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_metric)(uint32_t, GrRawEnum_RMetric, float);
typedef void (*GrRawFn_Rwidget_clear_metric)(uint32_t, GrRawEnum_RMetric);
typedef float (*GrRawFn_Rwidget_get_metric)(uint32_t, GrRawEnum_RMetric);
typedef void (*GrRawFn_Rwidget_set_class)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwidget_get_class)(uint32_t);
typedef void (*GrRawFn_Rwidget_add_class)(uint32_t, const char *);
typedef void (*GrRawFn_Rwidget_remove_class)(uint32_t, const char *);
typedef int (*GrRawFn_Rwidget_has_class)(uint32_t, const char *);
typedef int (*GrRawFn_Rwidget_set_theme)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwidget_get_theme)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_font)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_get_font)(uint32_t);
typedef void (*GrRawFn_Rpanel_set_spacing)(uint32_t, float);
typedef float (*GrRawFn_Rpanel_get_spacing)(uint32_t);
typedef void (*GrRawFn_Rgrid_set_column_fill)(uint32_t, int, float);
typedef void (*GrRawFn_Rgrid_set_row_fill)(uint32_t, int, float);
typedef void (*GrRawFn_Runiform_grid_set_columns)(uint32_t, int);
typedef void (*GrRawFn_Runiform_grid_set_min_cell_size)(uint32_t, float, float);
typedef void (*GrRawFn_Rborder_set_padding)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rborder_set_background)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rborder_set_outline)(uint32_t, float, float, float, float, float);
typedef void (*GrRawFn_Rborder_set_corner_radius)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rborder_set_shadow)(uint32_t, float, float, float);
typedef void (*GrRawFn_Rborder_set_material)(uint32_t, GrRawEnum_RMaterial);
typedef void (*GrRawFn_Rsize_box_set_aspect_ratio)(uint32_t, float);
typedef void (*GrRawFn_Rspacer_set_size)(uint32_t, float, float);
typedef void (*GrRawFn_Rscroll_box_set_orientation)(uint32_t, GrRawEnum_ROrientation);
typedef void (*GrRawFn_Rscroll_box_set_scroll_both)(uint32_t, int);
typedef void (*GrRawFn_Rscroll_box_set_offset)(uint32_t, float, float);
typedef void (*GrRawFn_Rscroll_box_get_offset)(uint32_t, float *, float *);
typedef void (*GrRawFn_Rscroll_box_scroll_to_end)(uint32_t);
typedef void (*GrRawFn_Rwidget_scroll_into_view)(uint32_t);
typedef void (*GrRawFn_Rsplitter_set_orientation)(uint32_t, GrRawEnum_ROrientation);
typedef void (*GrRawFn_Rsplitter_set_min_pane_size)(uint32_t, float);
typedef uint32_t (*GrRawFn_Rbackground_blur_create)(void);
typedef void (*GrRawFn_Rbackground_blur_set_style)(uint32_t, GrRawEnum_RBlurStyle);
typedef GrRawEnum_RBlurStyle (*GrRawFn_Rbackground_blur_get_style)(uint32_t);
typedef void (*GrRawFn_Rbackground_blur_set_radius)(uint32_t, float);
typedef float (*GrRawFn_Rbackground_blur_get_radius)(uint32_t);
typedef void (*GrRawFn_Rbackground_blur_set_tint)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rbackground_blur_clear_tint)(uint32_t);
typedef void (*GrRawFn_Rbackground_blur_set_saturation)(uint32_t, float);
typedef void (*GrRawFn_Rbackground_blur_set_grain)(uint32_t, float);
typedef void (*GrRawFn_Rbackground_blur_set_corner_radius)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rbackground_blur_set_padding)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rbackground_blur_set_shadow)(uint32_t, float);
typedef void (*GrRawFn_Rswitcher_set_index)(uint32_t, int);
typedef int (*GrRawFn_Rswitcher_get_index)(uint32_t);
typedef int (*GrRawFn_Rtab_view_add_tab)(uint32_t, const char *, uint32_t);
typedef void (*GrRawFn_Rtab_view_set_active)(uint32_t, int);
typedef int (*GrRawFn_Rtab_view_get_active)(uint32_t);
typedef void (*GrRawFn_Rtab_view_set_documents)(uint32_t, int);
typedef int (*GrRawFn_Rtab_view_get_tab_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rtab_view_get_tab)(uint32_t, int);
typedef int (*GrRawFn_Rtab_view_find_tab)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rtab_view_set_tab_title)(uint32_t, uint32_t, const char *);
typedef void (*GrRawFn_Rtab_view_set_tab_icon)(uint32_t, uint32_t, uint32_t, float, float, float, float, int);
typedef void (*GrRawFn_Rtab_view_set_tab_closable)(uint32_t, uint32_t, int);
typedef void (*GrRawFn_Rtab_view_show_tab)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rexpander_set_title)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rexpander_get_title)(uint32_t);
typedef void (*GrRawFn_Rexpander_set_expanded)(uint32_t, int);
typedef int (*GrRawFn_Rexpander_is_expanded)(uint32_t);
typedef void (*GrRawFn_Rset_layout_direction)(GrRawEnum_RDirection);
typedef GrRawEnum_RDirection (*GrRawFn_Rget_layout_direction)(void);
typedef void (*GrRawFn_Rwidget_set_direction)(uint32_t, GrRawEnum_RDirection);
typedef GrRawEnum_RDirection (*GrRawFn_Rwidget_get_direction)(uint32_t);
typedef uint32_t (*GrRawFn_Rlabel_create)(const char *);
typedef void (*GrRawFn_Rlabel_set_text)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rlabel_get_text)(uint32_t);
typedef void (*GrRawFn_Rlabel_set_font)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rlabel_set_text_size)(uint32_t, float);
typedef void (*GrRawFn_Rlabel_set_text_align)(uint32_t, GrRawEnum_RTextAlign);
typedef void (*GrRawFn_Rlabel_set_wrap)(uint32_t, int);
typedef void (*GrRawFn_Rlabel_set_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rlabel_set_markdown)(uint32_t, int);
typedef int (*GrRawFn_Rlabel_get_markdown)(uint32_t);
typedef const char * (*GrRawFn_Rlabel_get_plain_text)(uint32_t);
typedef void (*GrRawFn_Rlabel_set_selectable)(uint32_t, int);
typedef int (*GrRawFn_Rlabel_get_selectable)(uint32_t);
typedef const char * (*GrRawFn_Rlabel_get_selected_text)(uint32_t);
typedef void (*GrRawFn_Rlabel_select_all)(uint32_t);
typedef void (*GrRawFn_Rlabel_clear_selection)(uint32_t);
typedef uint32_t (*GrRawFn_Rbutton_create)(const char *);
typedef void (*GrRawFn_Rbutton_set_text)(uint32_t, const char *);
typedef void (*GrRawFn_Rbutton_set_style)(uint32_t, GrRawEnum_RButtonStyle);
typedef uint32_t (*GrRawFn_Rcheckbox_create)(const char *);
typedef void (*GrRawFn_Rcheckbox_set_text)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rcheckbox_get_text)(uint32_t);
typedef void (*GrRawFn_Rcheckbox_set_checked)(uint32_t, int);
typedef int (*GrRawFn_Rcheckbox_is_checked)(uint32_t);
typedef void (*GrRawFn_Rcheckbox_set_style)(uint32_t, GrRawEnum_RCheckboxStyle);
typedef void (*GrRawFn_Rslider_set_range)(uint32_t, float, float);
typedef void (*GrRawFn_Rslider_set_value)(uint32_t, float);
typedef float (*GrRawFn_Rslider_get_value)(uint32_t);
typedef void (*GrRawFn_Rslider_get_range)(uint32_t, float *, float *, float *);
typedef void (*GrRawFn_Rslider_set_step)(uint32_t, float);
typedef void (*GrRawFn_Rslider_set_orientation)(uint32_t, GrRawEnum_ROrientation);
typedef void (*GrRawFn_Rprogress_bar_set_value)(uint32_t, float);
typedef float (*GrRawFn_Rprogress_bar_get_value)(uint32_t);
typedef void (*GrRawFn_Rimage_set_texture)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rimage_set_tint_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rimage_set_tint_text)(uint32_t, int);
typedef void (*GrRawFn_Rimage_set_stretch)(uint32_t, GrRawEnum_RStretch);
typedef void (*GrRawFn_Rimage_set_region)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rimage_set_corner_radius)(uint32_t, float);
typedef void (*GrRawFn_Rtext_input_set_text)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rtext_input_get_text)(uint32_t);
typedef void (*GrRawFn_Rtext_input_set_placeholder)(uint32_t, const char *);
typedef void (*GrRawFn_Rtext_input_set_password)(uint32_t, int);
typedef int (*GrRawFn_Rtext_input_is_password)(uint32_t);
typedef int (*GrRawFn_Rtext_input_is_read_only)(uint32_t);
typedef void (*GrRawFn_Rtext_input_set_read_only)(uint32_t, int);
typedef void (*GrRawFn_Rtext_input_set_max_length)(uint32_t, int);
typedef void (*GrRawFn_Rtext_input_select_all)(uint32_t);
typedef void (*GrRawFn_Rtext_input_set_input_type)(uint32_t, GrRawEnum_RTextInputType);
typedef GrRawEnum_RTextInputType (*GrRawFn_Rtext_input_get_input_type)(uint32_t);
typedef void (*GrRawFn_Rtext_input_set_return_key)(uint32_t, GrRawEnum_RReturnKey);
typedef GrRawEnum_RReturnKey (*GrRawFn_Rtext_input_get_return_key)(uint32_t);
typedef void (*GrRawFn_Rspin_box_set_range)(uint32_t, double, double);
typedef void (*GrRawFn_Rspin_box_set_value)(uint32_t, double);
typedef double (*GrRawFn_Rspin_box_get_value)(uint32_t);
typedef void (*GrRawFn_Rspin_box_get_range)(uint32_t, double *, double *, double *);
typedef void (*GrRawFn_Rspin_box_set_step)(uint32_t, double);
typedef void (*GrRawFn_Rspin_box_set_decimals)(uint32_t, int);
typedef void (*GrRawFn_Rspin_box_set_buttons)(uint32_t, int);
typedef int (*GrRawFn_Rspin_box_get_buttons)(uint32_t);
typedef int (*GrRawFn_Rcombo_box_add_item)(uint32_t, const char *);
typedef void (*GrRawFn_Rcombo_box_clear_items)(uint32_t);
typedef int (*GrRawFn_Rcombo_box_get_item_count)(uint32_t);
typedef const char * (*GrRawFn_Rcombo_box_get_item_text)(uint32_t, int);
typedef void (*GrRawFn_Rcombo_box_set_selected)(uint32_t, int);
typedef int (*GrRawFn_Rcombo_box_get_selected)(uint32_t);
typedef void (*GrRawFn_Rseparator_set_orientation)(uint32_t, GrRawEnum_ROrientation);
typedef int (*GrRawFn_Rlist_view_add_item)(uint32_t, const char *);
typedef void (*GrRawFn_Rlist_view_set_item_text)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rlist_view_get_item_text)(uint32_t, int);
typedef void (*GrRawFn_Rlist_view_remove_item)(uint32_t, int);
typedef void (*GrRawFn_Rlist_view_clear_items)(uint32_t);
typedef int (*GrRawFn_Rlist_view_get_item_count)(uint32_t);
typedef void (*GrRawFn_Rlist_view_set_selected)(uint32_t, int);
typedef int (*GrRawFn_Rlist_view_get_selected)(uint32_t);
typedef void (*GrRawFn_Rlist_view_scroll_to_item)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rtree_view_add_item)(uint32_t, uint32_t, const char *);
typedef void (*GrRawFn_Rtree_item_destroy)(uint32_t);
typedef void (*GrRawFn_Rtree_view_clear_items)(uint32_t);
typedef int (*GrRawFn_Rtree_item_is_valid)(uint32_t);
typedef void (*GrRawFn_Rtree_item_set_text)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rtree_item_get_text)(uint32_t);
typedef void (*GrRawFn_Rtree_item_set_expanded)(uint32_t, int);
typedef int (*GrRawFn_Rtree_item_is_expanded)(uint32_t);
typedef int (*GrRawFn_Rtree_view_get_item_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rtree_view_get_item)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rtree_item_get_parent)(uint32_t);
typedef int (*GrRawFn_Rtree_item_get_child_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rtree_item_get_child)(uint32_t, int);
typedef void (*GrRawFn_Rtree_view_set_selected_item)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rtree_view_get_selected_item)(uint32_t);
typedef void (*GrRawFn_Rtree_item_set_icon)(uint32_t, uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rtree_item_set_text_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rtree_view_set_multi_select)(uint32_t, int);
typedef void (*GrRawFn_Rtree_item_set_selected)(uint32_t, int);
typedef int (*GrRawFn_Rtree_item_is_selected)(uint32_t);
typedef void (*GrRawFn_Rtree_view_clear_selection)(uint32_t);
typedef int (*GrRawFn_Rtree_view_get_selection_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rtree_view_get_selection)(uint32_t, int);
typedef void (*GrRawFn_Rtree_view_scroll_to_item)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rtree_view_set_drag_type)(uint32_t, const char *);
typedef uint32_t (*GrRawFn_Rtree_view_get_item_at)(uint32_t, float, float);
typedef void (*GrRawFn_Rtree_view_set_drop_highlight)(uint32_t, uint32_t, int);
typedef void (*GrRawFn_Rmenu_bar_set_native)(uint32_t, int);
typedef int (*GrRawFn_Rmenu_bar_is_native)(uint32_t);
typedef uint32_t (*GrRawFn_Rmenu_add_menu)(uint32_t, const char *);
typedef void (*GrRawFn_Rmenu_set_title)(uint32_t, const char *);
typedef uint32_t (*GrRawFn_Rmenu_add_item)(uint32_t, const char *);
typedef uint32_t (*GrRawFn_Rmenu_add_separator)(uint32_t);
typedef uint32_t (*GrRawFn_Rmenu_add_header)(uint32_t, const char *);
typedef uint32_t (*GrRawFn_Rmenu_bar_add_divider)(uint32_t);
typedef void (*GrRawFn_Rmenu_set_title_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rmenu_item_set_text)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rmenu_item_get_text)(uint32_t);
typedef void (*GrRawFn_Rmenu_item_set_shortcut)(uint32_t, GrRawEnum_RKey, uint32_t);
typedef void (*GrRawFn_Rmenu_item_set_shortcut_text)(uint32_t, const char *);
typedef void (*GrRawFn_Rmenu_item_set_checkable)(uint32_t, int);
typedef void (*GrRawFn_Rmenu_item_set_checked)(uint32_t, int);
typedef void (*GrRawFn_Rmenu_item_set_icon)(uint32_t, uint32_t, float, float, float, float, int);
typedef int (*GrRawFn_Rmenu_item_is_checked)(uint32_t);
typedef void (*GrRawFn_Rmenu_open)(uint32_t, uint32_t, float, float);
typedef void (*GrRawFn_Rwindow_close_popups)(uint32_t);
typedef void (*GrRawFn_Rtile_view_refresh)(uint32_t);
typedef int (*GrRawFn_Rtile_view_get_count)(uint32_t);
typedef void (*GrRawFn_Rtile_view_set_tile_size)(uint32_t, float, float, float);
typedef void (*GrRawFn_Rtile_view_set_empty_text)(uint32_t, const char *);
typedef void (*GrRawFn_Rtile_view_set_icon_width)(uint32_t, float);
typedef int (*GrRawFn_Rtile_view_get_section_count)(uint32_t);
typedef int (*GrRawFn_Rtile_view_get_section_of)(uint32_t, int);
typedef void (*GrRawFn_Rtile_view_set_section_folded)(uint32_t, int, int);
typedef int (*GrRawFn_Rtile_view_is_section_folded)(uint32_t, int);
typedef int (*GrRawFn_Rtile_view_get_section_at)(uint32_t, float, float);
typedef void (*GrRawFn_Rtile_view_set_selected)(uint32_t, int, int);
typedef int (*GrRawFn_Rtile_view_is_selected)(uint32_t, int);
typedef void (*GrRawFn_Rtile_view_clear_selection)(uint32_t);
typedef void (*GrRawFn_Rtile_view_select_only)(uint32_t, int);
typedef int (*GrRawFn_Rtile_view_get_current)(uint32_t);
typedef int (*GrRawFn_Rtile_view_get_selection_count)(uint32_t);
typedef int (*GrRawFn_Rtile_view_get_selection)(uint32_t, int);
typedef void (*GrRawFn_Rtile_view_scroll_to)(uint32_t, int);
typedef int (*GrRawFn_Rtile_view_get_item_at)(uint32_t, float, float);
typedef void (*GrRawFn_Rtile_view_set_drop_highlight)(uint32_t, int);
typedef void (*GrRawFn_Rtile_view_set_drag_type)(uint32_t, const char *);
typedef int (*GrRawFn_Rtable_add_column)(uint32_t, const char *, float);
typedef int (*GrRawFn_Rtable_get_column_count)(uint32_t);
typedef void (*GrRawFn_Rtable_clear_columns)(uint32_t);
typedef void (*GrRawFn_Rtable_set_column_header)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rtable_get_column_header)(uint32_t, int);
typedef void (*GrRawFn_Rtable_set_column_width)(uint32_t, int, float);
typedef float (*GrRawFn_Rtable_get_column_width)(uint32_t, int);
typedef void (*GrRawFn_Rtable_set_column_fill)(uint32_t, int, float);
typedef void (*GrRawFn_Rtable_set_column_sortable)(uint32_t, int, int);
typedef void (*GrRawFn_Rtable_set_column_align)(uint32_t, int, float);
typedef int (*GrRawFn_Rtable_add_row)(uint32_t, const char *);
typedef void (*GrRawFn_Rtable_set_cell)(uint32_t, int, int, const char *);
typedef const char * (*GrRawFn_Rtable_get_cell)(uint32_t, int, int);
typedef void (*GrRawFn_Rtable_remove_row)(uint32_t, int);
typedef void (*GrRawFn_Rtable_clear_rows)(uint32_t);
typedef int (*GrRawFn_Rtable_get_row_count)(uint32_t);
typedef void (*GrRawFn_Rtable_set_cell_text_color)(uint32_t, int, int, float, float, float, float);
typedef void (*GrRawFn_Rtable_set_multi_select)(uint32_t, int);
typedef void (*GrRawFn_Rtable_set_row_selected)(uint32_t, int, int);
typedef int (*GrRawFn_Rtable_is_row_selected)(uint32_t, int);
typedef void (*GrRawFn_Rtable_clear_selection)(uint32_t);
typedef int (*GrRawFn_Rtable_get_selection_count)(uint32_t);
typedef int (*GrRawFn_Rtable_get_selection)(uint32_t, int);
typedef void (*GrRawFn_Rtable_set_selected)(uint32_t, int);
typedef int (*GrRawFn_Rtable_get_selected)(uint32_t);
typedef void (*GrRawFn_Rtable_scroll_to_row)(uint32_t, int);
typedef void (*GrRawFn_Rtable_sort)(uint32_t, int, int);
typedef int (*GrRawFn_Rtable_get_sort_column)(uint32_t);
typedef int (*GrRawFn_Rtable_is_sort_descending)(uint32_t);
typedef void (*GrRawFn_Rtable_set_header_visible)(uint32_t, int);
typedef void (*GrRawFn_Rtable_set_grid_lines)(uint32_t, int);
typedef void (*GrRawFn_Rtable_set_striped)(uint32_t, int);
typedef void (*GrRawFn_Rdate_picker_set_date)(uint32_t, int, int, int);
typedef void (*GrRawFn_Rdate_picker_get_date)(uint32_t, int *, int *, int *);
typedef void (*GrRawFn_Rdate_picker_set_range)(uint32_t, int, int, int, int, int, int);
typedef void (*GrRawFn_Rdate_picker_set_first_day_of_week)(uint32_t, int);
typedef void (*GrRawFn_Rdate_picker_set_format)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rdate_picker_get_text)(uint32_t);
typedef void (*GrRawFn_Rdate_picker_set_open)(uint32_t, int);
typedef int (*GrRawFn_Rdate_picker_is_open)(uint32_t);
typedef void (*GrRawFn_Rtime_picker_set_time)(uint32_t, int, int, int);
typedef void (*GrRawFn_Rtime_picker_get_time)(uint32_t, int *, int *, int *);
typedef void (*GrRawFn_Rtime_picker_set_seconds_visible)(uint32_t, int);
typedef void (*GrRawFn_Rtime_picker_set_minute_step)(uint32_t, int);
typedef void (*GrRawFn_Rtoast_show)(uint32_t, const char *, double);
typedef void (*GrRawFn_Rtoast_show_kind)(uint32_t, const char *, GrRawEnum_RToastKind, double);
typedef void (*GrRawFn_Rtoast_hide)(uint32_t);
typedef void (*GrRawFn_Rtoast_clear)(uint32_t);
typedef int (*GrRawFn_Rtoast_is_shown)(uint32_t);
typedef int (*GrRawFn_Rtoast_get_count)(uint32_t);
typedef const char * (*GrRawFn_Rtoast_get_text)(uint32_t);
typedef void (*GrRawFn_Rtoast_set_queue)(uint32_t, GrRawEnum_RToastQueue);
typedef GrRawEnum_RToastQueue (*GrRawFn_Rtoast_get_queue)(uint32_t);
typedef void (*GrRawFn_Rtoast_set_max_visible)(uint32_t, int);
typedef void (*GrRawFn_Rtoast_set_kind)(uint32_t, GrRawEnum_RToastKind);
typedef void (*GrRawFn_Rtoast_set_action_text)(uint32_t, const char *);
typedef void (*GrRawFn_Rbreadcrumb_set_items)(uint32_t, const char *);
typedef int (*GrRawFn_Rbreadcrumb_add_item)(uint32_t, const char *);
typedef void (*GrRawFn_Rbreadcrumb_truncate)(uint32_t, int);
typedef int (*GrRawFn_Rbreadcrumb_get_item_count)(uint32_t);
typedef const char * (*GrRawFn_Rbreadcrumb_get_item_text)(uint32_t, int);
typedef void (*GrRawFn_Rrating_set_value)(uint32_t, float);
typedef float (*GrRawFn_Rrating_get_value)(uint32_t);
typedef void (*GrRawFn_Rrating_set_max)(uint32_t, int);
typedef int (*GrRawFn_Rrating_get_max)(uint32_t);
typedef void (*GrRawFn_Rrating_set_allow_half)(uint32_t, int);
typedef void (*GrRawFn_Rrating_set_read_only)(uint32_t, int);
typedef void (*GrRawFn_Rrating_set_star_size)(uint32_t, float);
typedef void (*GrRawFn_Rpagination_set_page_count)(uint32_t, int);
typedef int (*GrRawFn_Rpagination_get_page_count)(uint32_t);
typedef void (*GrRawFn_Rpagination_set_page)(uint32_t, int);
typedef int (*GrRawFn_Rpagination_get_page)(uint32_t);
typedef void (*GrRawFn_Rpagination_set_siblings)(uint32_t, int);
typedef void (*GrRawFn_Rplot_set_title)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rplot_get_title)(uint32_t);
typedef int (*GrRawFn_Rplot_add_series)(uint32_t, const char *);
typedef void (*GrRawFn_Rplot_remove_series)(uint32_t, int);
typedef void (*GrRawFn_Rplot_clear)(uint32_t);
typedef int (*GrRawFn_Rplot_get_series_count)(uint32_t);
typedef void (*GrRawFn_Rplot_set_series_name)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rplot_get_series_name)(uint32_t, int);
typedef void (*GrRawFn_Rplot_set_series_data)(uint32_t, int, const double *, const double *, int);
typedef void (*GrRawFn_Rplot_append_series_data)(uint32_t, int, const double *, const double *, int);
typedef void (*GrRawFn_Rplot_add_point)(uint32_t, int, double, double);
typedef void (*GrRawFn_Rplot_clear_series_data)(uint32_t, int);
typedef int (*GrRawFn_Rplot_get_point_count)(uint32_t, int);
typedef int (*GrRawFn_Rplot_get_point)(uint32_t, int, int, double *, double *);
typedef void (*GrRawFn_Rplot_set_series_max_points)(uint32_t, int, int);
typedef void (*GrRawFn_Rplot_set_series_color)(uint32_t, int, float, float, float, float);
typedef void (*GrRawFn_Rplot_set_series_line)(uint32_t, int, GrRawEnum_RPlotLine, float);
typedef void (*GrRawFn_Rplot_set_series_marker)(uint32_t, int, GrRawEnum_RPlotMarker, float);
typedef void (*GrRawFn_Rplot_set_series_marker_filled)(uint32_t, int, int);
typedef void (*GrRawFn_Rplot_set_series_step)(uint32_t, int, int);
typedef void (*GrRawFn_Rplot_set_series_fill)(uint32_t, int, float);
typedef void (*GrRawFn_Rplot_set_series_axes)(uint32_t, int, GrRawEnum_RPlotAxis, GrRawEnum_RPlotAxis);
typedef void (*GrRawFn_Rplot_set_series_visible)(uint32_t, int, int);
typedef int (*GrRawFn_Rplot_is_series_visible)(uint32_t, int);
typedef void (*GrRawFn_Rplot_set_axis_label)(uint32_t, GrRawEnum_RPlotAxis, const char *);
typedef const char * (*GrRawFn_Rplot_get_axis_label)(uint32_t, GrRawEnum_RPlotAxis);
typedef void (*GrRawFn_Rplot_set_axis_scale)(uint32_t, GrRawEnum_RPlotAxis, GrRawEnum_RPlotScale);
typedef GrRawEnum_RPlotScale (*GrRawFn_Rplot_get_axis_scale)(uint32_t, GrRawEnum_RPlotAxis);
typedef void (*GrRawFn_Rplot_set_axis_linear_threshold)(uint32_t, GrRawEnum_RPlotAxis, double);
typedef void (*GrRawFn_Rplot_set_axis_range)(uint32_t, GrRawEnum_RPlotAxis, double, double);
typedef void (*GrRawFn_Rplot_get_axis_range)(uint32_t, GrRawEnum_RPlotAxis, double *, double *);
typedef void (*GrRawFn_Rplot_set_axis_auto_fit)(uint32_t, GrRawEnum_RPlotAxis, int);
typedef int (*GrRawFn_Rplot_is_axis_auto_fit)(uint32_t, GrRawEnum_RPlotAxis);
typedef void (*GrRawFn_Rplot_set_axis_format)(uint32_t, GrRawEnum_RPlotAxis, const char *);
typedef void (*GrRawFn_Rplot_set_axis_visible)(uint32_t, GrRawEnum_RPlotAxis, int);
typedef void (*GrRawFn_Rplot_set_axis_grid)(uint32_t, GrRawEnum_RPlotAxis, int);
typedef void (*GrRawFn_Rplot_set_axis_inverted)(uint32_t, GrRawEnum_RPlotAxis, int);
typedef void (*GrRawFn_Rplot_set_axis_locked)(uint32_t, GrRawEnum_RPlotAxis, int);
typedef void (*GrRawFn_Rplot_fit)(uint32_t);
typedef void (*GrRawFn_Rplot_set_legend)(uint32_t, GrRawEnum_RPlotLegend);
typedef void (*GrRawFn_Rplot_set_crosshair)(uint32_t, int);
typedef void (*GrRawFn_Rplot_set_mouse_text)(uint32_t, int);
typedef void (*GrRawFn_Rplot_set_tooltips)(uint32_t, int);
typedef int (*GrRawFn_Rplot_get_mouse_position)(uint32_t, double *, double *);
typedef void (*GrRawFn_Rplot_data_to_point)(uint32_t, double, double, float *, float *);
typedef void (*GrRawFn_Rplot_point_to_data)(uint32_t, float, float, double *, double *);
typedef int (*GrRawFn_Rplot_add_drag_line)(uint32_t, GrRawEnum_RPlotAxis, double, const char *);
typedef void (*GrRawFn_Rplot_remove_drag_line)(uint32_t, int);
typedef int (*GrRawFn_Rplot_get_drag_line_count)(uint32_t);
typedef void (*GrRawFn_Rplot_set_drag_line_value)(uint32_t, int, double);
typedef double (*GrRawFn_Rplot_get_drag_line_value)(uint32_t, int);
typedef void (*GrRawFn_Rplot_set_drag_line_color)(uint32_t, int, float, float, float, float);
typedef uint32_t (*GrRawFn_Rchart_create)(GrRawEnum_RChartKind);
typedef void (*GrRawFn_Rchart_set_kind)(uint32_t, GrRawEnum_RChartKind);
typedef GrRawEnum_RChartKind (*GrRawFn_Rchart_get_kind)(uint32_t);
typedef void (*GrRawFn_Rchart_set_title)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rchart_get_title)(uint32_t);
typedef void (*GrRawFn_Rchart_set_format)(uint32_t, const char *);
typedef void (*GrRawFn_Rchart_set_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rchart_set_legend)(uint32_t, int);
typedef void (*GrRawFn_Rchart_clear)(uint32_t);
typedef int (*GrRawFn_Rchart_get_hovered)(uint32_t);
typedef int (*GrRawFn_Rchart_add_slice)(uint32_t, const char *, double);
typedef void (*GrRawFn_Rchart_remove_slice)(uint32_t, int);
typedef int (*GrRawFn_Rchart_get_slice_count)(uint32_t);
typedef void (*GrRawFn_Rchart_set_slice_value)(uint32_t, int, double);
typedef double (*GrRawFn_Rchart_get_slice_value)(uint32_t, int);
typedef void (*GrRawFn_Rchart_set_slice_label)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rchart_get_slice_label)(uint32_t, int);
typedef void (*GrRawFn_Rchart_set_slice_color)(uint32_t, int, float, float, float, float);
typedef double (*GrRawFn_Rchart_get_total)(uint32_t);
typedef void (*GrRawFn_Rchart_set_selected)(uint32_t, int);
typedef int (*GrRawFn_Rchart_get_selected)(uint32_t);
typedef void (*GrRawFn_Rchart_set_hole)(uint32_t, float);
typedef void (*GrRawFn_Rchart_set_center_text)(uint32_t, const char *, const char *);
typedef void (*GrRawFn_Rchart_set_range)(uint32_t, double, double);
typedef void (*GrRawFn_Rchart_get_range)(uint32_t, double *, double *);
typedef void (*GrRawFn_Rchart_set_value)(uint32_t, double);
typedef double (*GrRawFn_Rchart_get_value)(uint32_t);
typedef int (*GrRawFn_Rchart_add_band)(uint32_t, double, double, float, float, float, float);
typedef void (*GrRawFn_Rchart_clear_bands)(uint32_t);
typedef int (*GrRawFn_Rchart_get_band_count)(uint32_t);
typedef void (*GrRawFn_Rchart_set_grid)(uint32_t, int, int, const float *);
typedef int (*GrRawFn_Rchart_get_row_count)(uint32_t);
typedef int (*GrRawFn_Rchart_get_column_count)(uint32_t);
typedef void (*GrRawFn_Rchart_set_cell)(uint32_t, int, int, float);
typedef float (*GrRawFn_Rchart_get_cell)(uint32_t, int, int);
typedef void (*GrRawFn_Rchart_set_row_labels)(uint32_t, const char *);
typedef void (*GrRawFn_Rchart_set_column_labels)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rchart_get_row_label)(uint32_t, int);
typedef const char * (*GrRawFn_Rchart_get_column_label)(uint32_t, int);
typedef void (*GrRawFn_Rchart_set_color_scale)(uint32_t, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rchart_set_values)(uint32_t, const float *, int);
typedef void (*GrRawFn_Rchart_push_value)(uint32_t, float, int);
typedef int (*GrRawFn_Rchart_get_value_count)(uint32_t);
typedef float (*GrRawFn_Rchart_get_value_at)(uint32_t, int);
typedef void (*GrRawFn_Rchart_set_fill)(uint32_t, int);
typedef void (*GrRawFn_Rchart_set_marker)(uint32_t, int);
typedef int (*GrRawFn_Rpdf_is_available)(void);
typedef int (*GrRawFn_Rpdf_view_load_file)(uint32_t, const char *, const char *);
typedef int (*GrRawFn_Rpdf_view_load_memory)(uint32_t, const char *, size_t, const char *);
typedef void (*GrRawFn_Rpdf_view_close)(uint32_t);
typedef GrRawEnum_RPdfStatus (*GrRawFn_Rpdf_view_get_status)(uint32_t);
typedef int (*GrRawFn_Rpdf_view_get_page_count)(uint32_t);
typedef void (*GrRawFn_Rpdf_view_get_page_size)(uint32_t, int, float *, float *);
typedef void (*GrRawFn_Rpdf_view_set_page)(uint32_t, int);
typedef int (*GrRawFn_Rpdf_view_get_page)(uint32_t);
typedef void (*GrRawFn_Rpdf_view_set_zoom)(uint32_t, float);
typedef float (*GrRawFn_Rpdf_view_get_zoom)(uint32_t);
typedef void (*GrRawFn_Rpdf_view_set_fit)(uint32_t, GrRawEnum_RPdfFit);
typedef GrRawEnum_RPdfFit (*GrRawFn_Rpdf_view_get_fit)(uint32_t);
typedef const char * (*GrRawFn_Rpdf_view_get_title)(uint32_t);
typedef const char * (*GrRawFn_Rpdf_view_get_page_text)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rcarousel_create)(void);
typedef void (*GrRawFn_Rcarousel_set_page)(uint32_t, int, int);
typedef int (*GrRawFn_Rcarousel_get_page)(uint32_t);
typedef int (*GrRawFn_Rcarousel_get_page_count)(uint32_t);
typedef void (*GrRawFn_Rcarousel_next)(uint32_t);
typedef void (*GrRawFn_Rcarousel_prev)(uint32_t);
typedef void (*GrRawFn_Rcarousel_set_loop)(uint32_t, int);
typedef int (*GrRawFn_Rcarousel_get_loop)(uint32_t);
typedef void (*GrRawFn_Rcarousel_set_autoplay)(uint32_t, double);
typedef double (*GrRawFn_Rcarousel_get_autoplay)(uint32_t);
typedef void (*GrRawFn_Rcarousel_set_indicators_visible)(uint32_t, int);
typedef int (*GrRawFn_Rcarousel_get_indicators_visible)(uint32_t);
typedef void (*GrRawFn_Rcarousel_set_arrows_visible)(uint32_t, int);
typedef int (*GrRawFn_Rcarousel_get_arrows_visible)(uint32_t);
typedef void (*GrRawFn_Rcarousel_set_orientation)(uint32_t, GrRawEnum_ROrientation);
typedef GrRawEnum_ROrientation (*GrRawFn_Rcarousel_get_orientation)(uint32_t);
typedef uint32_t (*GrRawFn_Rmap_view_create)(void);
typedef void (*GrRawFn_Rmap_view_set_center)(uint32_t, double, double);
typedef void (*GrRawFn_Rmap_view_get_center)(uint32_t, double *, double *);
typedef void (*GrRawFn_Rmap_view_set_zoom)(uint32_t, double);
typedef double (*GrRawFn_Rmap_view_get_zoom)(uint32_t);
typedef void (*GrRawFn_Rmap_view_set_zoom_range)(uint32_t, double, double);
typedef void (*GrRawFn_Rmap_view_get_zoom_range)(uint32_t, double *, double *);
typedef void (*GrRawFn_Rmap_view_animate_to)(uint32_t, double, double, double);
typedef void (*GrRawFn_Rmap_view_screen_to_latlon)(uint32_t, float, float, double *, double *);
typedef void (*GrRawFn_Rmap_view_latlon_to_screen)(uint32_t, double, double, float *, float *);
typedef void (*GrRawFn_Rmap_view_set_tile)(uint32_t, int, int, int, const uint8_t *, int, int);
typedef void (*GrRawFn_Rmap_view_set_tile_data)(uint32_t, int, int, int, const void *, size_t);
typedef void (*GrRawFn_Rmap_view_set_tile_failed)(uint32_t, int, int, int);
typedef void (*GrRawFn_Rmap_view_set_tile_path)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rmap_view_get_tile_path)(uint32_t);
typedef void (*GrRawFn_Rmap_view_set_tile_size)(uint32_t, int);
typedef int (*GrRawFn_Rmap_view_get_tile_size)(uint32_t);
typedef void (*GrRawFn_Rmap_view_set_cache_size)(uint32_t, size_t);
typedef size_t (*GrRawFn_Rmap_view_get_cache_usage)(uint32_t);
typedef void (*GrRawFn_Rmap_view_clear_tiles)(uint32_t);
typedef GrRawEnum_RMapTileState (*GrRawFn_Rmap_view_get_tile_state)(uint32_t, int, int, int);
typedef int (*GrRawFn_Rmap_view_add_marker)(uint32_t, double, double, const char *);
typedef void (*GrRawFn_Rmap_view_remove_marker)(uint32_t, int);
typedef void (*GrRawFn_Rmap_view_clear_markers)(uint32_t);
typedef int (*GrRawFn_Rmap_view_get_marker_count)(uint32_t);
typedef void (*GrRawFn_Rmap_view_set_marker_position)(uint32_t, int, double, double);
typedef void (*GrRawFn_Rmap_view_set_marker_label)(uint32_t, int, const char *);
typedef void (*GrRawFn_Rmap_view_set_marker_color)(uint32_t, int, float, float, float, float);
typedef void (*GrRawFn_Rmap_view_set_attribution)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rmap_view_get_attribution)(uint32_t);
typedef uint32_t (*GrRawFn_Rpdf_document_create)(void);
typedef void (*GrRawFn_Rpdf_document_delete)(uint32_t);
typedef void (*GrRawFn_Rpdf_document_set_title)(uint32_t, const char *);
typedef void (*GrRawFn_Rpdf_document_set_author)(uint32_t, const char *);
typedef void (*GrRawFn_Rpdf_document_set_subject)(uint32_t, const char *);
typedef int (*GrRawFn_Rpdf_document_add_page)(uint32_t, float, float);
typedef int (*GrRawFn_Rpdf_document_get_page_count)(uint32_t);
typedef void (*GrRawFn_Rpdf_document_set_fill_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rpdf_document_set_stroke_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rpdf_document_set_line_width)(uint32_t, float);
typedef void (*GrRawFn_Rpdf_document_draw_rect)(uint32_t, float, float, float, float, float, uint32_t);
typedef void (*GrRawFn_Rpdf_document_draw_ellipse)(uint32_t, float, float, float, float, uint32_t);
typedef void (*GrRawFn_Rpdf_document_draw_line)(uint32_t, float, float, float, float);
typedef int (*GrRawFn_Rpdf_document_add_font)(uint32_t, const char *, size_t);
typedef int (*GrRawFn_Rpdf_document_add_font_from_file)(uint32_t, const char *);
typedef void (*GrRawFn_Rpdf_document_set_font)(uint32_t, int, float, uint32_t);
typedef float (*GrRawFn_Rpdf_document_get_line_height)(uint32_t);
typedef float (*GrRawFn_Rpdf_document_measure_text)(uint32_t, const char *);
typedef float (*GrRawFn_Rpdf_document_draw_text)(uint32_t, float, float, const char *);
typedef float (*GrRawFn_Rpdf_document_draw_paragraph)(uint32_t, float, float, float, const char *, GrRawEnum_RHAlign);
typedef void (*GrRawFn_Rpdf_document_draw_image)(uint32_t, float, float, float, float, const uint8_t *, int, int);
typedef int (*GrRawFn_Rpdf_document_draw_window)(uint32_t, uint32_t, float, float, float, float);
typedef int (*GrRawFn_Rpdf_document_save)(uint32_t, const char *);
typedef char * (*GrRawFn_Rpdf_document_save_memory)(uint32_t, size_t *);
typedef uint32_t (*GrRawFn_Rtext_editor_create)(const char *);
typedef void (*GrRawFn_Rtext_editor_set_text)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rtext_editor_get_text)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_get_length)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_get_line_count)(uint32_t);
typedef const char * (*GrRawFn_Rtext_editor_get_line)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_insert_text)(uint32_t, const char *);
typedef void (*GrRawFn_Rtext_editor_set_cursor)(uint32_t, int, int);
typedef void (*GrRawFn_Rtext_editor_get_cursor)(uint32_t, int *, int *);
typedef void (*GrRawFn_Rtext_editor_select)(uint32_t, int, int, int, int);
typedef void (*GrRawFn_Rtext_editor_select_all)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_get_selection)(uint32_t, int *, int *, int *, int *);
typedef const char * (*GrRawFn_Rtext_editor_get_selected_text)(uint32_t);
typedef void (*GrRawFn_Rtext_editor_scroll_to_line)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_undo)(uint32_t);
typedef void (*GrRawFn_Rtext_editor_redo)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_can_undo)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_can_redo)(uint32_t);
typedef void (*GrRawFn_Rtext_editor_set_read_only)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_set_word_wrap)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_set_line_numbers)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_set_tab_size)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_set_tab_inserts_spaces)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_set_syntax)(uint32_t, GrRawEnum_RSyntax);
typedef void (*GrRawFn_Rtext_editor_set_font)(uint32_t, uint32_t, float);
typedef void (*GrRawFn_Rtext_editor_set_placeholder)(uint32_t, const char *);
typedef void (*GrRawFn_Rtext_editor_set_zoom)(uint32_t, float);
typedef float (*GrRawFn_Rtext_editor_get_zoom)(uint32_t);
typedef void (*GrRawFn_Rtext_editor_set_zoomable)(uint32_t, int);
typedef int (*GrRawFn_Rlanguage_get_count)(void);
typedef const char * (*GrRawFn_Rlanguage_get_name)(int);
typedef const char * (*GrRawFn_Rlanguage_for_file)(const char *);
typedef void (*GrRawFn_Rtext_editor_set_language)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rtext_editor_get_language)(uint32_t);
typedef void (*GrRawFn_Rtext_editor_set_markdown)(uint32_t, int);
typedef int (*GrRawFn_Rtext_editor_get_markdown)(uint32_t);
typedef GrRawEnum_RToken (*GrRawFn_Rtext_editor_get_token)(uint32_t, int, int);
typedef void (*GrRawFn_Rtext_editor_set_completion)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_show_completions)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_is_completing)(uint32_t);
typedef void (*GrRawFn_Rtext_editor_add_completion)(uint32_t, const char *, const char *);
typedef void (*GrRawFn_Rtext_editor_add_completion_insert)(uint32_t, const char *, const char *, const char *);
typedef void (*GrRawFn_Rtext_editor_set_completion_words)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_set_auto_pairs)(uint32_t, int);
typedef void (*GrRawFn_Rtext_editor_add_marker)(uint32_t, int, int, int, GrRawEnum_RMarkerKind, const char *);
typedef void (*GrRawFn_Rtext_editor_clear_markers)(uint32_t);
typedef int (*GrRawFn_Rtext_editor_get_marker_count)(uint32_t);
typedef void (*GrRawFn_Rtheme_set_token_color)(GrRawEnum_RToken, float, float, float, float);
typedef void (*GrRawFn_Rtheme_get_token_color)(GrRawEnum_RToken, float *, float *, float *, float *);
typedef void (*GrRawFn_Rtheme_clear_token_colors)(void);
typedef uint32_t (*GrRawFn_Rheader_bar_create)(const char *);
typedef void (*GrRawFn_Rheader_bar_set_title)(uint32_t, const char *);
typedef void (*GrRawFn_Rheader_bar_set_buttons)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rheader_bar_set_button_side)(uint32_t, GrRawEnum_RHAlign);
typedef void (*GrRawFn_Rheader_bar_set_title_align)(uint32_t, GrRawEnum_RHAlign);
typedef void (*GrRawFn_Rheader_bar_set_title_notch)(uint32_t, int);
typedef void (*GrRawFn_Rheader_bar_set_background)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rdock_area_create)(void);
typedef void (*GrRawFn_Rdock_area_add_panel)(uint32_t, uint32_t, const char *, GrRawEnum_RDockSide, uint32_t, float);
typedef void (*GrRawFn_Rdock_area_move_panel)(uint32_t, uint32_t, GrRawEnum_RDockSide, uint32_t, float);
typedef void (*GrRawFn_Rdock_area_close_panel)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rdock_area_set_panel_title)(uint32_t, uint32_t, const char *);
typedef void (*GrRawFn_Rdock_area_set_panel_icon)(uint32_t, uint32_t, uint32_t, float, float, float, float, int);
typedef void (*GrRawFn_Rdock_area_set_panel_closable)(uint32_t, uint32_t, int);
typedef void (*GrRawFn_Rdock_area_hide_panel)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rdock_area_open_panel)(uint32_t, uint32_t);
typedef int (*GrRawFn_Rdock_area_is_panel_open)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rdock_area_set_close_hides)(uint32_t, int);
typedef void (*GrRawFn_Rdock_area_show_panel)(uint32_t, uint32_t);
typedef int (*GrRawFn_Rdock_area_is_panel_shown)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rdock_area_set_movable)(uint32_t, int);
typedef const char * (*GrRawFn_Rdock_area_save_layout)(uint32_t);
typedef int (*GrRawFn_Rdock_area_load_layout)(uint32_t, const char *);
typedef void (*GrRawFn_Rdock_area_set_tearable)(uint32_t, int);
typedef int (*GrRawFn_Rdock_area_is_tearable)(uint32_t);
typedef void (*GrRawFn_Rdock_area_set_float_mode)(uint32_t, GrRawEnum_RDockFloatMode);
typedef uint32_t (*GrRawFn_Rdock_area_float_panel)(uint32_t, uint32_t, int, int);
typedef void (*GrRawFn_Rdock_area_dock_panel)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rdock_area_get_panel_window)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Risland_create)(void);
typedef void (*GrRawFn_Risland_set_expanded)(uint32_t, int);
typedef int (*GrRawFn_Risland_is_expanded)(uint32_t);
typedef void (*GrRawFn_Risland_expand_for)(uint32_t, double);
typedef void (*GrRawFn_Risland_set_expand_on_hover)(uint32_t, int);
typedef void (*GrRawFn_Risland_set_expand_on_click)(uint32_t, int);
typedef void (*GrRawFn_Risland_set_attached)(uint32_t, int);
typedef void (*GrRawFn_Risland_set_notch)(uint32_t, int);
typedef int (*GrRawFn_Risland_get_notch)(uint32_t);
typedef int (*GrRawFn_Risland_is_in_notch)(uint32_t);
typedef void (*GrRawFn_Rwindow_set_island)(uint32_t, uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_get_island)(uint32_t);
typedef int (*GrRawFn_Rwindow_set_taskbar_progress)(uint32_t, GrRawEnum_RTaskbarProgress, float);
typedef int (*GrRawFn_Rwindow_request_attention)(uint32_t, int);
typedef int (*GrRawFn_Rtaskbar_set_badge)(const char *);
typedef int (*GrRawFn_Rtaskbar_set_menu)(uint32_t);
typedef int (*GrRawFn_Rtray_is_supported)(void);
typedef uint32_t (*GrRawFn_Rtray_create)(void);
typedef void (*GrRawFn_Rtray_destroy)(uint32_t);
typedef int (*GrRawFn_Rtray_is_valid)(uint32_t);
typedef void (*GrRawFn_Rtray_set_icon)(uint32_t, const uint8_t *, int, int);
typedef void (*GrRawFn_Rtray_set_tooltip)(uint32_t, const char *);
typedef void (*GrRawFn_Rtray_set_menu)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rtray_set_title)(uint32_t, const char *);
typedef int (*GrRawFn_Rtray_get_rect)(uint32_t, int *, int *, int *, int *);
typedef uint32_t (*GrRawFn_Rcolor_picker_create)(void);
typedef void (*GrRawFn_Rcolor_picker_set_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rcolor_picker_get_color)(uint32_t, float *, float *, float *, float *);
typedef void (*GrRawFn_Rcolor_picker_set_hsv)(uint32_t, float, float, float);
typedef void (*GrRawFn_Rcolor_picker_get_hsv)(uint32_t, float *, float *, float *);
typedef int (*GrRawFn_Rcolor_picker_set_hex)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rcolor_picker_get_hex)(uint32_t);
typedef void (*GrRawFn_Rcolor_picker_set_alpha_enabled)(uint32_t, int);
typedef void (*GrRawFn_Rcolor_picker_set_previous_color)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rcolor_picker_add_swatch)(uint32_t, float, float, float, float);
typedef void (*GrRawFn_Rcolor_picker_clear_swatches)(uint32_t);
typedef int (*GrRawFn_Rcolor_picker_get_swatch_count)(uint32_t);
typedef void (*GrRawFn_Rcolor_picker_set_popup)(uint32_t, int);
typedef void (*GrRawFn_Rcolor_picker_set_compact)(uint32_t, int);
typedef void (*GrRawFn_Rcolor_rgb_to_hsv)(float, float, float, float *, float *, float *);
typedef void (*GrRawFn_Rcolor_hsv_to_rgb)(float, float, float, float *, float *, float *);
typedef uint32_t (*GrRawFn_Rtimeline_create)(void);
typedef void (*GrRawFn_Rtimeline_set_duration)(uint32_t, double);
typedef double (*GrRawFn_Rtimeline_get_duration)(uint32_t);
typedef void (*GrRawFn_Rtimeline_set_time)(uint32_t, double);
typedef double (*GrRawFn_Rtimeline_get_time)(uint32_t);
typedef void (*GrRawFn_Rtimeline_set_frame_rate)(uint32_t, double);
typedef double (*GrRawFn_Rtimeline_get_frame_rate)(uint32_t);
typedef void (*GrRawFn_Rtimeline_set_snapping)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_set_view)(uint32_t, double, double);
typedef void (*GrRawFn_Rtimeline_get_view)(uint32_t, double *, double *);
typedef void (*GrRawFn_Rtimeline_set_playing)(uint32_t, int);
typedef int (*GrRawFn_Rtimeline_is_playing)(uint32_t);
typedef void (*GrRawFn_Rtimeline_set_loop)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_set_header_width)(uint32_t, float);
typedef float (*GrRawFn_Rtimeline_get_header_width)(uint32_t);
typedef void (*GrRawFn_Rtimeline_set_ruler_height)(uint32_t, float);
typedef float (*GrRawFn_Rtimeline_get_ruler_height)(uint32_t);
typedef void (*GrRawFn_Rtimeline_set_default_track_height)(uint32_t, float);
typedef float (*GrRawFn_Rtimeline_get_default_track_height)(uint32_t);
typedef int (*GrRawFn_Rtimeline_add_track)(uint32_t, const char *);
typedef void (*GrRawFn_Rtimeline_remove_track)(uint32_t, int);
typedef int (*GrRawFn_Rtimeline_get_track_count)(uint32_t);
typedef int (*GrRawFn_Rtimeline_get_track)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_set_track_name)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rtimeline_get_track_name)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_set_track_color)(uint32_t, int, float, float, float);
typedef void (*GrRawFn_Rtimeline_set_track_height)(uint32_t, int, float);
typedef void (*GrRawFn_Rtimeline_set_track_locked)(uint32_t, int, int);
typedef void (*GrRawFn_Rtimeline_set_track_muted)(uint32_t, int, int);
typedef int (*GrRawFn_Rtimeline_set_track_style)(uint32_t, int, const char *, const char *);
typedef int (*GrRawFn_Rtimeline_is_track_muted)(uint32_t, int);
typedef int (*GrRawFn_Rtimeline_add_clip)(uint32_t, int, double, double, const char *);
typedef int (*GrRawFn_Rtimeline_add_key)(uint32_t, int, double);
typedef int (*GrRawFn_Rtimeline_add_marker)(uint32_t, double, const char *);
typedef void (*GrRawFn_Rtimeline_remove_item)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_clear)(uint32_t);
typedef GrRawEnum_RTimelineItem (*GrRawFn_Rtimeline_get_item_type)(uint32_t, int);
typedef int (*GrRawFn_Rtimeline_get_item_track)(uint32_t, int);
typedef double (*GrRawFn_Rtimeline_get_item_start)(uint32_t, int);
typedef double (*GrRawFn_Rtimeline_get_item_length)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_set_item)(uint32_t, int, int, double, double);
typedef void (*GrRawFn_Rtimeline_set_item_label)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rtimeline_get_item_label)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_set_item_color)(uint32_t, int, float, float, float);
typedef int (*GrRawFn_Rtimeline_set_item_style)(uint32_t, int, const char *, const char *);
typedef void (*GrRawFn_Rtimeline_set_preset)(uint32_t, GrRawEnum_RVisualPreset);
typedef GrRawEnum_RVisualPreset (*GrRawFn_Rtimeline_get_preset)(uint32_t);
typedef int (*GrRawFn_Rtimeline_get_item_count)(uint32_t);
typedef int (*GrRawFn_Rtimeline_get_item)(uint32_t, int);
typedef void (*GrRawFn_Rtimeline_select)(uint32_t, int, int);
typedef void (*GrRawFn_Rtimeline_clear_selection)(uint32_t);
typedef int (*GrRawFn_Rtimeline_is_selected)(uint32_t, int);
typedef int (*GrRawFn_Rtimeline_get_selection_count)(uint32_t);
typedef int (*GrRawFn_Rtimeline_get_selected)(uint32_t, int);
typedef uint32_t (*GrRawFn_Rnode_graph_create)(void);
typedef int (*GrRawFn_Rnode_graph_add_node)(uint32_t, const char *, float, float);
typedef void (*GrRawFn_Rnode_graph_remove_node)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_clear)(uint32_t);
typedef int (*GrRawFn_Rnode_graph_get_node_count)(uint32_t);
typedef int (*GrRawFn_Rnode_graph_get_node)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_node_title)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rnode_graph_get_node_title)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_node_position)(uint32_t, int, float, float);
typedef void (*GrRawFn_Rnode_graph_get_node_position)(uint32_t, int, float *, float *);
typedef void (*GrRawFn_Rnode_graph_get_node_size)(uint32_t, int, float *, float *);
typedef void (*GrRawFn_Rnode_graph_set_node_color)(uint32_t, int, float, float, float);
typedef int (*GrRawFn_Rnode_graph_set_node_style)(uint32_t, int, const char *, const char *);
typedef void (*GrRawFn_Rnode_graph_set_node_content)(uint32_t, int, uint32_t);
typedef uint32_t (*GrRawFn_Rnode_graph_get_node_content)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_node_name)(uint32_t, int, const char *);
typedef const char * (*GrRawFn_Rnode_graph_get_node_name)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_find_node)(uint32_t, const char *);
typedef int (*GrRawFn_Rnode_graph_add_input)(uint32_t, int, const char *, const char *);
typedef int (*GrRawFn_Rnode_graph_add_output)(uint32_t, int, const char *, const char *);
typedef void (*GrRawFn_Rnode_graph_remove_pin)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_pin_node)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_is_pin_output)(uint32_t, int);
typedef const char * (*GrRawFn_Rnode_graph_get_pin_label)(uint32_t, int);
typedef const char * (*GrRawFn_Rnode_graph_get_pin_type)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_pin_name)(uint32_t, int, const char *);
typedef int (*GrRawFn_Rnode_graph_find_pin)(uint32_t, int, const char *);
typedef void (*GrRawFn_Rnode_graph_get_pin_position)(uint32_t, int, float *, float *);
typedef int (*GrRawFn_Rnode_graph_get_input)(uint32_t, int, int);
typedef int (*GrRawFn_Rnode_graph_get_output)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_set_type_color)(uint32_t, const char *, float, float, float);
typedef int (*GrRawFn_Rnode_graph_set_type_style)(uint32_t, const char *, const char *, const char *);
typedef int (*GrRawFn_Rnode_graph_set_pin_style)(uint32_t, int, const char *, const char *);
typedef int (*GrRawFn_Rnode_graph_connect)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_disconnect)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_link_count)(uint32_t);
typedef int (*GrRawFn_Rnode_graph_get_link)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_link_output)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_link_input)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_input_link)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_view)(uint32_t, float, float, float);
typedef void (*GrRawFn_Rnode_graph_get_view)(uint32_t, float *, float *, float *);
typedef void (*GrRawFn_Rnode_graph_to_canvas)(uint32_t, float, float, float *, float *);
typedef void (*GrRawFn_Rnode_graph_from_canvas)(uint32_t, float, float, float *, float *);
typedef void (*GrRawFn_Rnode_graph_frame_all)(uint32_t);
typedef void (*GrRawFn_Rnode_graph_set_grid_visible)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_flow_visible)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_read_only)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_preset)(uint32_t, GrRawEnum_RVisualPreset);
typedef GrRawEnum_RVisualPreset (*GrRawFn_Rnode_graph_get_preset)(uint32_t);
typedef void (*GrRawFn_Rnode_graph_select_node)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_clear_selection)(uint32_t);
typedef int (*GrRawFn_Rnode_graph_is_node_selected)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_selection_count)(uint32_t);
typedef int (*GrRawFn_Rnode_graph_get_selected_node)(uint32_t, int);
typedef int (*GrRawFn_Rnode_graph_get_node_at)(uint32_t, float, float);
typedef int (*GrRawFn_Rnode_graph_get_pin_at)(uint32_t, float, float);
typedef int (*GrRawFn_Rnode_graph_get_link_at)(uint32_t, float, float);
typedef void (*GrRawFn_Rnode_graph_set_pin_multiple)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_set_node_active)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_set_node_active_color)(uint32_t, int, float, float, float);
typedef void (*GrRawFn_Rnode_graph_set_node_deletable)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_set_node_shown)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_link_shown)(uint32_t, int);
typedef void (*GrRawFn_Rnode_graph_set_node_icon)(uint32_t, int, uint32_t);
typedef void (*GrRawFn_Rnode_graph_set_node_badge)(uint32_t, int, const char *);
typedef void (*GrRawFn_Rnode_graph_set_pin_tag)(uint32_t, int, const char *);
typedef void (*GrRawFn_Rnode_graph_set_link_hidden)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_set_pin_emphasis)(uint32_t, int, int);
typedef int (*GrRawFn_Rnode_graph_get_tag_at)(uint32_t, float, float);
typedef void (*GrRawFn_Rnode_graph_set_pin_tag_lit)(uint32_t, int, int);
typedef void (*GrRawFn_Rnode_graph_set_pin_label_width)(uint32_t, float);
typedef float (*GrRawFn_Rnode_graph_get_pin_label_width)(uint32_t);
typedef void (*GrRawFn_Rnode_graph_set_node_badge_color)(uint32_t, int, float, float, float);
typedef uint32_t (*GrRawFn_Rblock_editor_create)(void);
typedef int (*GrRawFn_Rblock_editor_add_kind)(uint32_t, const char *, const char *, GrRawEnum_RBlockShape, const char *);
typedef void (*GrRawFn_Rblock_editor_set_category_color)(uint32_t, const char *, float, float, float);
typedef void (*GrRawFn_Rblock_editor_set_palette_visible)(uint32_t, int);
typedef int (*GrRawFn_Rblock_editor_add_block)(uint32_t, const char *, float, float);
typedef void (*GrRawFn_Rblock_editor_remove_block)(uint32_t, int);
typedef void (*GrRawFn_Rblock_editor_clear)(uint32_t);
typedef int (*GrRawFn_Rblock_editor_attach)(uint32_t, int, int, GrRawEnum_RBlockPlace, int);
typedef void (*GrRawFn_Rblock_editor_detach)(uint32_t, int, float, float);
typedef int (*GrRawFn_Rblock_editor_get_script_count)(uint32_t);
typedef int (*GrRawFn_Rblock_editor_get_script)(uint32_t, int);
typedef const char * (*GrRawFn_Rblock_editor_get_kind)(uint32_t, int);
typedef int (*GrRawFn_Rblock_editor_get_next)(uint32_t, int);
typedef int (*GrRawFn_Rblock_editor_get_mouth_count)(uint32_t, int);
typedef int (*GrRawFn_Rblock_editor_get_body)(uint32_t, int, int);
typedef int (*GrRawFn_Rblock_editor_get_slot_count)(uint32_t, int);
typedef int (*GrRawFn_Rblock_editor_get_input)(uint32_t, int, int);
typedef const char * (*GrRawFn_Rblock_editor_get_value)(uint32_t, int, int);
typedef void (*GrRawFn_Rblock_editor_set_value)(uint32_t, int, int, const char *);
typedef int (*GrRawFn_Rblock_editor_get_parent)(uint32_t, int, GrRawEnum_RBlockPlace *, int *);
typedef void (*GrRawFn_Rblock_editor_get_position)(uint32_t, int, float *, float *);
typedef void (*GrRawFn_Rblock_editor_set_block_glow)(uint32_t, int, int);
typedef const char * (*GrRawFn_Rblock_editor_save)(uint32_t);
typedef int (*GrRawFn_Rblock_editor_load)(uint32_t, const char *);
typedef void (*GrRawFn_Rblock_editor_set_slot_options)(uint32_t, const char *, int, const char *);
typedef void (*GrRawFn_Rblock_editor_set_kind_visible)(uint32_t, const char *, int);
typedef int (*GrRawFn_Rblock_editor_set_kind_label)(uint32_t, const char *, const char *);
typedef void (*GrRawFn_Rblock_editor_set_block_deletable)(uint32_t, int, int);
typedef int (*GrRawFn_Rblock_editor_get_selection_count)(uint32_t);
typedef int (*GrRawFn_Rblock_editor_get_selected)(uint32_t, int);
typedef void (*GrRawFn_Rblock_editor_select)(uint32_t, int, int);
typedef void (*GrRawFn_Rblock_editor_get_view)(uint32_t, float *, float *, float *);
typedef void (*GrRawFn_Rblock_editor_set_view)(uint32_t, float, float, float);
typedef void (*GrRawFn_Rdialog_close)(uint32_t, int);
typedef int (*GrRawFn_Rdialog_run)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rpopup_close)(uint32_t, int);
typedef int (*GrRawFn_Rpopup_is_open)(uint32_t);
typedef int (*GrRawFn_Rwindow_has_dialog)(uint32_t);
typedef GrRawEnum_RMessageResult (*GrRawFn_Rmessage_box)(uint32_t, const char *, const char *, GrRawEnum_RMessageButtons);
typedef int (*GrRawFn_Rfile_dialog_get_result_count)(void);
typedef const char * (*GrRawFn_Rfile_dialog_get_result)(int);
typedef int (*GrRawFn_Rfile_register_memory)(const char *, const void *, size_t, int);
typedef void (*GrRawFn_Rfile_unregister_memory)(const char *);
typedef int (*GrRawFn_Rfile_is_memory)(const char *);
typedef char * (*GrRawFn_Rfile_read)(const char *, size_t *);
typedef int (*GrRawFn_Rfile_write)(const char *, const void *, size_t);
typedef uint32_t (*GrRawFn_Rfile_browser_create)(void);
typedef void (*GrRawFn_Rfile_browser_set_mode)(uint32_t, GrRawEnum_RFileBrowserMode);
typedef int (*GrRawFn_Rfile_browser_set_directory)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rfile_browser_get_directory)(uint32_t);
typedef void (*GrRawFn_Rfile_browser_refresh)(uint32_t);
typedef void (*GrRawFn_Rfile_browser_set_show_hidden)(uint32_t, int);
typedef void (*GrRawFn_Rfile_browser_set_multiple)(uint32_t, int);
typedef void (*GrRawFn_Rfile_browser_set_controls_visible)(uint32_t, int);
typedef void (*GrRawFn_Rfile_browser_set_places_visible)(uint32_t, int);
typedef void (*GrRawFn_Rfile_browser_set_file_name)(uint32_t, const char *);
typedef void (*GrRawFn_Rfile_browser_set_default_extension)(uint32_t, const char *);
typedef int (*GrRawFn_Rfile_browser_get_selection_count)(uint32_t);
typedef const char * (*GrRawFn_Rfile_browser_get_selection)(uint32_t, int);
typedef void (*GrRawFn_Rfile_browser_select)(uint32_t, const char *);
typedef int (*GrRawFn_Rnotification_show)(const char *, const char *, GrRawEnum_RNotificationUrgency);
typedef int (*GrRawFn_Rnotification_is_supported)(void);
typedef void (*GrRawFn_Rviewport_set_texture)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rviewport_set_stretch)(uint32_t, GrRawEnum_RStretch);
typedef void (*GrRawFn_Rviewport_set_flip_y)(uint32_t, int);
typedef int (*GrRawFn_Rviewport_set_native)(uint32_t, int);
typedef void (*GrRawFn_Rviewport_get_pixel_size)(uint32_t, int *, int *);
typedef void (*GrRawFn_Rviewport_set_realtime)(uint32_t, int);
typedef void (*GrRawFn_Rdraw_rect)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_shadow)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_rect_outline)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_circle)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_line)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_curve)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_triangle)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_image)(GrRawOpaque_RPainter *, uint32_t, float, float, float, float, float, float, float, float);
typedef void (*GrRawFn_Rdraw_text)(GrRawOpaque_RPainter *, uint32_t, float, float, float, const char *, float, float, float, float);
typedef void (*GrRawFn_Rdraw_glass)(GrRawOpaque_RPainter *, float, float, float, float, float, float, float, float, float);
typedef float (*GrRawFn_Rdraw_spring)(GrRawOpaque_RPainter *, GrRawAbi_RSpring *, float, GrRawEnum_RMotion);
typedef void (*GrRawFn_Rspring_kick)(GrRawAbi_RSpring *, float);
typedef void (*GrRawFn_Rspring_set)(GrRawAbi_RSpring *, float);
typedef void (*GrRawFn_Rdraw_push_clip_rect)(GrRawOpaque_RPainter *, float, float, float, float);
typedef void (*GrRawFn_Rdraw_pop_clip_rect)(GrRawOpaque_RPainter *);
typedef uint32_t (*GrRawFn_Rshader_create)(const void *, size_t, uint32_t);
typedef uint32_t (*GrRawFn_Rshader_create_from_file)(const char *, uint32_t);
typedef void (*GrRawFn_Rshader_destroy)(uint32_t);
typedef int (*GrRawFn_Rshader_is_valid)(uint32_t);
typedef uint32_t (*GrRawFn_Rshader_get_flags)(uint32_t);
typedef uint32_t (*GrRawFn_Reffect_get)(GrRawEnum_REffect);
typedef uint32_t (*GrRawFn_Reffect_find)(const char *);
typedef const char * (*GrRawFn_Reffect_get_name)(GrRawEnum_REffect);
typedef void (*GrRawFn_Reffect_get_defaults)(GrRawEnum_REffect, GrRawAbi_RShaderLook *);
typedef void (*GrRawFn_Rshader_look_init)(GrRawAbi_RShaderLook *);
typedef void (*GrRawFn_Rshader_look_defaults)(uint32_t, GrRawAbi_RShaderLook *);
typedef void (*GrRawFn_Rdraw_shader)(GrRawOpaque_RPainter *, uint32_t, float, float, float, float, const GrRawAbi_RShaderLook *);
typedef void (*GrRawFn_Rborder_set_effect)(uint32_t, uint32_t, const GrRawAbi_RShaderLook *);
typedef uint32_t (*GrRawFn_Rborder_get_effect)(uint32_t);
typedef uint32_t (*GrRawFn_Rwindow_create_from_xml)(const char *, size_t);
typedef uint32_t (*GrRawFn_Rwindow_create_from_xml_file)(const char *);
typedef uint32_t (*GrRawFn_Rwidget_create_from_xml)(const char *, size_t);
typedef uint32_t (*GrRawFn_Rwidget_create_from_xml_file)(const char *);
typedef void (*GrRawFn_Rxml_set_base_path)(const char *);
typedef void (*GrRawFn_Rxml_set_auto_load)(int);
typedef int (*GrRawFn_Rxml_get_auto_load)(void);
typedef void (*GrRawFn_Rxml_set_live_reload)(int);
typedef int (*GrRawFn_Rxml_get_live_reload)(void);
typedef int (*GrRawFn_Rxml_check_files)(void);
typedef int (*GrRawFn_Rxml_register_widgets)(const char *, size_t);
typedef int (*GrRawFn_Rxml_register_widgets_from_file)(const char *);
typedef void (*GrRawFn_Rxml_unregister_widget)(const char *);
typedef int (*GrRawFn_Rxml_is_widget_registered)(const char *);
typedef int (*GrRawFn_Rxml_get_registered_widget_count)(void);
typedef const char * (*GrRawFn_Rxml_get_registered_widget_name)(int);
typedef void (*GrRawFn_Rxml_unregister_tag)(const char *);
typedef int (*GrRawFn_Rxml_is_tag_registered)(const char *);
typedef const char * (*GrRawFn_Rxml_resolve_path)(const char *);
typedef int (*GrRawFn_Rwidget_set_attribute)(uint32_t, const char *, const char *);
typedef uint32_t (*GrRawFn_Rxml_document_create)(const char *);
typedef uint32_t (*GrRawFn_Rxml_document_parse)(const char *, size_t, GrRawAbi_RXmlError *);
typedef uint32_t (*GrRawFn_Rxml_document_load)(const char *);
typedef void (*GrRawFn_Rxml_document_destroy)(uint32_t);
typedef int (*GrRawFn_Rxml_document_is_valid)(uint32_t);
typedef uint32_t (*GrRawFn_Rxml_document_get_root)(uint32_t);
typedef const char * (*GrRawFn_Rxml_document_to_string)(uint32_t);
typedef int (*GrRawFn_Rxml_document_save)(uint32_t, const char *);
typedef uint32_t (*GrRawFn_Rxml_document_create_widget)(uint32_t);
typedef uint32_t (*GrRawFn_Rxml_document_create_window)(uint32_t);
typedef int (*GrRawFn_Rxml_node_is_valid)(uint32_t);
typedef uint32_t (*GrRawFn_Rxml_node_get_document)(uint32_t);
typedef const char * (*GrRawFn_Rxml_node_get_tag)(uint32_t);
typedef void (*GrRawFn_Rxml_node_set_tag)(uint32_t, const char *);
typedef int (*GrRawFn_Rxml_node_is_comment)(uint32_t);
typedef const char * (*GrRawFn_Rxml_node_get_text)(uint32_t);
typedef void (*GrRawFn_Rxml_node_set_text)(uint32_t, const char *);
typedef uint32_t (*GrRawFn_Rxml_node_get_parent)(uint32_t);
typedef int (*GrRawFn_Rxml_node_get_child_count)(uint32_t);
typedef uint32_t (*GrRawFn_Rxml_node_get_child)(uint32_t, int);
typedef int (*GrRawFn_Rxml_node_get_index)(uint32_t);
typedef uint32_t (*GrRawFn_Rxml_node_add_child)(uint32_t, const char *, int);
typedef uint32_t (*GrRawFn_Rxml_node_add_comment)(uint32_t, const char *, int);
typedef uint32_t (*GrRawFn_Rxml_node_add_xml)(uint32_t, const char *, size_t, int);
typedef void (*GrRawFn_Rxml_node_remove)(uint32_t);
typedef int (*GrRawFn_Rxml_node_move)(uint32_t, uint32_t, int);
typedef uint32_t (*GrRawFn_Rxml_node_duplicate)(uint32_t);
typedef const char * (*GrRawFn_Rxml_node_to_string)(uint32_t);
typedef int (*GrRawFn_Rxml_node_get_attribute_count)(uint32_t);
typedef const char * (*GrRawFn_Rxml_node_get_attribute_name)(uint32_t, int);
typedef const char * (*GrRawFn_Rxml_node_get_attribute_value)(uint32_t, int);
typedef const char * (*GrRawFn_Rxml_node_get_attribute)(uint32_t, const char *);
typedef void (*GrRawFn_Rxml_node_set_attribute)(uint32_t, const char *, const char *);
typedef int (*GrRawFn_Rxml_node_get_line)(uint32_t);
typedef uint32_t (*GrRawFn_Rxml_node_get_widget)(uint32_t);
typedef uint32_t (*GrRawFn_Rwidget_get_xml_node)(uint32_t);
typedef int (*GrRawFn_Rxml_get_tag_count)(void);
typedef const char * (*GrRawFn_Rxml_get_tag_name)(int);
typedef const char * (*GrRawFn_Rxml_get_tag_description)(const char *);
typedef int (*GrRawFn_Rxml_get_tag_children)(const char *);
typedef int (*GrRawFn_Rxml_get_attribute_count)(const char *);
typedef int (*GrRawFn_Rscript_load)(const char *, size_t, const char *);
typedef int (*GrRawFn_Rscript_load_file)(const char *);
typedef int (*GrRawFn_Rscript_check)(const char *, size_t, const char *);
typedef int (*GrRawFn_Rscript_check_file)(const char *);
typedef const char * (*GrRawFn_Rscript_format)(const char *, size_t, const char *);
typedef void (*GrRawFn_Rscript_reset)(void);
typedef int (*GrRawFn_Rscript_has_function)(const char *);
typedef void (*GrRawFn_Rscript_set_enabled)(int);
typedef int (*GrRawFn_Rscript_is_enabled)(void);
typedef void (*GrRawFn_Rscript_set_limits)(uint32_t, int, size_t);
typedef int (*GrRawFn_Rlocale_load_csv)(const char *);
typedef int (*GrRawFn_Rlocale_load_csv_from_memory)(const char *, size_t);
typedef void (*GrRawFn_Rlocale_clear)(void);
typedef void (*GrRawFn_Rlocale_set_text)(const char *, const char *, const char *);
typedef int (*GrRawFn_Rlocale_get_language_count)(void);
typedef const char * (*GrRawFn_Rlocale_get_language_at)(int);
typedef int (*GrRawFn_Rlocale_set_language)(const char *);
typedef const char * (*GrRawFn_Rlocale_get_language)(void);
typedef const char * (*GrRawFn_Rlocale_get_system_language)(void);
typedef void (*GrRawFn_Rlocale_set_fallback_language)(const char *);
typedef int (*GrRawFn_Rlocale_is_rtl)(void);
typedef const char * (*GrRawFn_Rtr)(const char *);
typedef int (*GrRawFn_Rtr_exists)(const char *);
typedef const char * (*GrRawFn_Rtr_plural)(const char *, int);
typedef void (*GrRawFn_Rwidget_set_text_key)(uint32_t, const char *, const char *);
typedef const char * (*GrRawFn_Rlocale_format_number)(double, int);
typedef void (*GrRawFn_Raccessibility_set_text_scale)(float);
typedef float (*GrRawFn_Raccessibility_get_text_scale)(void);
typedef void (*GrRawFn_Raccessibility_set_high_contrast)(int);
typedef int (*GrRawFn_Raccessibility_get_high_contrast)(void);
typedef void (*GrRawFn_Raccessibility_set_focus_always_visible)(int);
typedef int (*GrRawFn_Raccessibility_get_focus_always_visible)(void);
typedef void (*GrRawFn_Raccessibility_set_reduce_motion)(int);
typedef int (*GrRawFn_Raccessibility_get_reduce_motion)(void);
typedef void (*GrRawFn_Raccessibility_set_color_filter)(GrRawEnum_RColorFilter);
typedef GrRawEnum_RColorFilter (*GrRawFn_Raccessibility_get_color_filter)(void);
typedef void (*GrRawFn_Raccessibility_get_system_settings)(GrRawAbi_RAccessibilitySettings *);
typedef void (*GrRawFn_Raccessibility_follow_system)(void);
typedef void (*GrRawFn_Rwidget_set_accessible_name)(uint32_t, const char *);
typedef const char * (*GrRawFn_Rwidget_get_accessible_name)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_accessible_description)(uint32_t, const char *);
typedef void (*GrRawFn_Rwidget_set_accessible_role)(uint32_t, GrRawEnum_RAccessibleRole);
typedef GrRawEnum_RAccessibleRole (*GrRawFn_Rwidget_get_accessible_role)(uint32_t);
typedef void (*GrRawFn_Rwidget_set_accessible_hidden)(uint32_t, int);
typedef void (*GrRawFn_Rwidget_set_accessible_labelled_by)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rwidget_set_accessible_checked)(uint32_t, int);
typedef void (*GrRawFn_Raccessibility_announce)(const char *, int);
typedef int (*GrRawFn_Raccessibility_is_screen_reader_active)(void);
typedef int (*GrRawFn_Rhost_platform_is_active)(void);
typedef void (*GrRawFn_Rhost_window_set_size)(uint32_t, int, int, float);
typedef void (*GrRawFn_Rhost_window_set_insets)(uint32_t, const GrRawAbi_RInsets *, int);
typedef void (*GrRawFn_Rhost_set_system_dark)(int);
typedef void (*GrRawFn_Rhost_inject_mouse_move)(uint32_t, int, int, uint32_t);
typedef void (*GrRawFn_Rhost_inject_mouse_button)(uint32_t, int, int, GrRawEnum_RMouseButton, int, uint32_t);
typedef void (*GrRawFn_Rhost_inject_mouse_wheel)(uint32_t, float, float, uint32_t);
typedef void (*GrRawFn_Rhost_inject_mouse_leave)(uint32_t);
typedef void (*GrRawFn_Rhost_inject_key)(uint32_t, GrRawEnum_RKey, int, uint32_t, int);
typedef void (*GrRawFn_Rhost_inject_text)(uint32_t, uint32_t);
typedef void (*GrRawFn_Rhost_inject_focus)(uint32_t, int);
typedef void (*GrRawFn_Rhost_inject_close)(uint32_t);

#ifdef GOOSE_RAVEN_ABI_CHECK
static void gr_raw_verify_abi_signatures(void) {
    GrRawFn_Rinit p_Rinit = Rinit;
    (void)p_Rinit;
    GrRawFn_Rshutdown p_Rshutdown = Rshutdown;
    (void)p_Rshutdown;
    GrRawFn_Ris_initialized p_Ris_initialized = Ris_initialized;
    (void)p_Ris_initialized;
    GrRawFn_Rget_version p_Rget_version = Rget_version;
    (void)p_Rget_version;
    GrRawFn_Rmemory_get_stats p_Rmemory_get_stats = Rmemory_get_stats;
    (void)p_Rmemory_get_stats;
    GrRawFn_Rmemory_check p_Rmemory_check = Rmemory_check;
    (void)p_Rmemory_check;
    GrRawFn_Rmemory_trim p_Rmemory_trim = Rmemory_trim;
    (void)p_Rmemory_trim;
    GrRawFn_Rdraw_frame p_Rdraw_frame = Rdraw_frame;
    (void)p_Rdraw_frame;
    GrRawFn_Rwait_frame p_Rwait_frame = Rwait_frame;
    (void)p_Rwait_frame;
    GrRawFn_Rquit p_Rquit = Rquit;
    (void)p_Rquit;
    GrRawFn_Rget_exit_code p_Rget_exit_code = Rget_exit_code;
    (void)p_Rget_exit_code;
    GrRawFn_Ris_running p_Ris_running = Ris_running;
    (void)p_Ris_running;
    GrRawFn_Rpoll_events p_Rpoll_events = Rpoll_events;
    (void)p_Rpoll_events;
    GrRawFn_Rwait_events p_Rwait_events = Rwait_events;
    (void)p_Rwait_events;
    GrRawFn_Rget_delta_time p_Rget_delta_time = Rget_delta_time;
    (void)p_Rget_delta_time;
    GrRawFn_Rget_time p_Rget_time = Rget_time;
    (void)p_Rget_time;
    GrRawFn_Ris_app_paused p_Ris_app_paused = Ris_app_paused;
    (void)p_Ris_app_paused;
    GrRawFn_Rinject_app_event p_Rinject_app_event = Rinject_app_event;
    (void)p_Rinject_app_event;
    GrRawFn_Rset_ui_scale p_Rset_ui_scale = Rset_ui_scale;
    (void)p_Rset_ui_scale;
    GrRawFn_Rset_vsync p_Rset_vsync = Rset_vsync;
    (void)p_Rset_vsync;
    GrRawFn_Rget_vsync p_Rget_vsync = Rget_vsync;
    (void)p_Rget_vsync;
    GrRawFn_Rget_ui_scale p_Rget_ui_scale = Rget_ui_scale;
    (void)p_Rget_ui_scale;
    GrRawFn_Rset_animations_enabled p_Rset_animations_enabled = Rset_animations_enabled;
    (void)p_Rset_animations_enabled;
    GrRawFn_Rget_animations_enabled p_Rget_animations_enabled = Rget_animations_enabled;
    (void)p_Rget_animations_enabled;
    GrRawFn_Rset_animation_speed p_Rset_animation_speed = Rset_animation_speed;
    (void)p_Rset_animation_speed;
    GrRawFn_Rget_animation_speed p_Rget_animation_speed = Rget_animation_speed;
    (void)p_Rget_animation_speed;
    GrRawFn_Rset_animation_time_step p_Rset_animation_time_step = Rset_animation_time_step;
    (void)p_Rset_animation_time_step;
    GrRawFn_Rwake_up p_Rwake_up = Rwake_up;
    (void)p_Rwake_up;
    GrRawFn_Rget_worker_thread_count p_Rget_worker_thread_count = Rget_worker_thread_count;
    (void)p_Rget_worker_thread_count;
    GrRawFn_Ris_ui_thread p_Ris_ui_thread = Ris_ui_thread;
    (void)p_Ris_ui_thread;
    GrRawFn_Rtimer_destroy p_Rtimer_destroy = Rtimer_destroy;
    (void)p_Rtimer_destroy;
    GrRawFn_Rtimer_is_valid p_Rtimer_is_valid = Rtimer_is_valid;
    (void)p_Rtimer_is_valid;
    GrRawFn_Raction_unbind p_Raction_unbind = Raction_unbind;
    (void)p_Raction_unbind;
    GrRawFn_Raction_fire p_Raction_fire = Raction_fire;
    (void)p_Raction_fire;
    GrRawFn_Raction_get_sender p_Raction_get_sender = Raction_get_sender;
    (void)p_Raction_get_sender;
    GrRawFn_Raction_get_name p_Raction_get_name = Raction_get_name;
    (void)p_Raction_get_name;
    GrRawFn_Raction_get_argument_count p_Raction_get_argument_count = Raction_get_argument_count;
    (void)p_Raction_get_argument_count;
    GrRawFn_Raction_get_number p_Raction_get_number = Raction_get_number;
    (void)p_Raction_get_number;
    GrRawFn_Raction_get_string p_Raction_get_string = Raction_get_string;
    (void)p_Raction_get_string;
    GrRawFn_Raction_get_bool p_Raction_get_bool = Raction_get_bool;
    (void)p_Raction_get_bool;
    GrRawFn_Raction_return_number p_Raction_return_number = Raction_return_number;
    (void)p_Raction_return_number;
    GrRawFn_Raction_return_string p_Raction_return_string = Raction_return_string;
    (void)p_Raction_return_string;
    GrRawFn_Raction_return_bool p_Raction_return_bool = Raction_return_bool;
    (void)p_Raction_return_bool;
    GrRawFn_Raction_fail p_Raction_fail = Raction_fail;
    (void)p_Raction_fail;
    GrRawFn_Raction_set_builtins p_Raction_set_builtins = Raction_set_builtins;
    (void)p_Raction_set_builtins;
    GrRawFn_Raction_is_builtin p_Raction_is_builtin = Raction_is_builtin;
    (void)p_Raction_is_builtin;
    GrRawFn_Ropen_url p_Ropen_url = Ropen_url;
    (void)p_Ropen_url;
    GrRawFn_Rclipboard_set_text p_Rclipboard_set_text = Rclipboard_set_text;
    (void)p_Rclipboard_set_text;
    GrRawFn_Rclipboard_set_html p_Rclipboard_set_html = Rclipboard_set_html;
    (void)p_Rclipboard_set_html;
    GrRawFn_Rclipboard_get_text p_Rclipboard_get_text = Rclipboard_get_text;
    (void)p_Rclipboard_get_text;
    GrRawFn_Rerror_to_string p_Rerror_to_string = Rerror_to_string;
    (void)p_Rerror_to_string;
    GrRawFn_Rseverity_to_string p_Rseverity_to_string = Rseverity_to_string;
    (void)p_Rseverity_to_string;
    GrRawFn_Rwindow_get_frame_stats p_Rwindow_get_frame_stats = Rwindow_get_frame_stats;
    (void)p_Rwindow_get_frame_stats;
    GrRawFn_Rwindow_create p_Rwindow_create = Rwindow_create;
    (void)p_Rwindow_create;
    GrRawFn_Rwindow_destroy p_Rwindow_destroy = Rwindow_destroy;
    (void)p_Rwindow_destroy;
    GrRawFn_Rwindow_is_valid p_Rwindow_is_valid = Rwindow_is_valid;
    (void)p_Rwindow_is_valid;
    GrRawFn_Rwindow_set_content p_Rwindow_set_content = Rwindow_set_content;
    (void)p_Rwindow_set_content;
    GrRawFn_Rwindow_get_content p_Rwindow_get_content = Rwindow_get_content;
    (void)p_Rwindow_get_content;
    GrRawFn_Rwindow_set_title p_Rwindow_set_title = Rwindow_set_title;
    (void)p_Rwindow_set_title;
    GrRawFn_Rwindow_get_title p_Rwindow_get_title = Rwindow_get_title;
    (void)p_Rwindow_get_title;
    GrRawFn_Rwindow_set_size p_Rwindow_set_size = Rwindow_set_size;
    (void)p_Rwindow_set_size;
    GrRawFn_Rwindow_get_size p_Rwindow_get_size = Rwindow_get_size;
    (void)p_Rwindow_get_size;
    GrRawFn_Rwindow_get_safe_area p_Rwindow_get_safe_area = Rwindow_get_safe_area;
    (void)p_Rwindow_get_safe_area;
    GrRawFn_Rwindow_get_keyboard_area p_Rwindow_get_keyboard_area = Rwindow_get_keyboard_area;
    (void)p_Rwindow_get_keyboard_area;
    GrRawFn_Rwindow_clear_focus p_Rwindow_clear_focus = Rwindow_clear_focus;
    (void)p_Rwindow_clear_focus;
    GrRawFn_Rwindow_set_back_enabled p_Rwindow_set_back_enabled = Rwindow_set_back_enabled;
    (void)p_Rwindow_set_back_enabled;
    GrRawFn_Rwindow_wants_back p_Rwindow_wants_back = Rwindow_wants_back;
    (void)p_Rwindow_wants_back;
    GrRawFn_Rwindow_set_min_size p_Rwindow_set_min_size = Rwindow_set_min_size;
    (void)p_Rwindow_set_min_size;
    GrRawFn_Rwindow_set_position p_Rwindow_set_position = Rwindow_set_position;
    (void)p_Rwindow_set_position;
    GrRawFn_Rwindow_get_position p_Rwindow_get_position = Rwindow_get_position;
    (void)p_Rwindow_get_position;
    GrRawFn_Rwindow_get_framebuffer_size p_Rwindow_get_framebuffer_size = Rwindow_get_framebuffer_size;
    (void)p_Rwindow_get_framebuffer_size;
    GrRawFn_Rwindow_get_scale p_Rwindow_get_scale = Rwindow_get_scale;
    (void)p_Rwindow_get_scale;
    GrRawFn_Rwindow_show p_Rwindow_show = Rwindow_show;
    (void)p_Rwindow_show;
    GrRawFn_Rwindow_hide p_Rwindow_hide = Rwindow_hide;
    (void)p_Rwindow_hide;
    GrRawFn_Rwindow_focus p_Rwindow_focus = Rwindow_focus;
    (void)p_Rwindow_focus;
    GrRawFn_Rwindow_maximize p_Rwindow_maximize = Rwindow_maximize;
    (void)p_Rwindow_maximize;
    GrRawFn_Rwindow_minimize p_Rwindow_minimize = Rwindow_minimize;
    (void)p_Rwindow_minimize;
    GrRawFn_Rwindow_restore p_Rwindow_restore = Rwindow_restore;
    (void)p_Rwindow_restore;
    GrRawFn_Rwindow_is_maximized p_Rwindow_is_maximized = Rwindow_is_maximized;
    (void)p_Rwindow_is_maximized;
    GrRawFn_Rwindow_is_minimized p_Rwindow_is_minimized = Rwindow_is_minimized;
    (void)p_Rwindow_is_minimized;
    GrRawFn_Rwindow_is_active p_Rwindow_is_active = Rwindow_is_active;
    (void)p_Rwindow_is_active;
    GrRawFn_Rwindow_close p_Rwindow_close = Rwindow_close;
    (void)p_Rwindow_close;
    GrRawFn_Rwindow_begin_move p_Rwindow_begin_move = Rwindow_begin_move;
    (void)p_Rwindow_begin_move;
    GrRawFn_Rwindow_begin_resize p_Rwindow_begin_resize = Rwindow_begin_resize;
    (void)p_Rwindow_begin_resize;
    GrRawFn_Rwindow_set_icon p_Rwindow_set_icon = Rwindow_set_icon;
    (void)p_Rwindow_set_icon;
    GrRawFn_Rwindow_set_clear_color p_Rwindow_set_clear_color = Rwindow_set_clear_color;
    (void)p_Rwindow_set_clear_color;
    GrRawFn_Rwindow_set_background p_Rwindow_set_background = Rwindow_set_background;
    (void)p_Rwindow_set_background;
    GrRawFn_Rwindow_set_backdrop p_Rwindow_set_backdrop = Rwindow_set_backdrop;
    (void)p_Rwindow_set_backdrop;
    GrRawFn_Rwindow_get_backdrop p_Rwindow_get_backdrop = Rwindow_get_backdrop;
    (void)p_Rwindow_get_backdrop;
    GrRawFn_Rwindow_set_theme p_Rwindow_set_theme = Rwindow_set_theme;
    (void)p_Rwindow_set_theme;
    GrRawFn_Rwindow_get_theme p_Rwindow_get_theme = Rwindow_get_theme;
    (void)p_Rwindow_get_theme;
    GrRawFn_Rwindow_has_own_theme p_Rwindow_has_own_theme = Rwindow_has_own_theme;
    (void)p_Rwindow_has_own_theme;
    GrRawFn_Rwindow_set_opacity p_Rwindow_set_opacity = Rwindow_set_opacity;
    (void)p_Rwindow_set_opacity;
    GrRawFn_Rwindow_get_opacity p_Rwindow_get_opacity = Rwindow_get_opacity;
    (void)p_Rwindow_get_opacity;
    GrRawFn_Rwindow_set_topmost p_Rwindow_set_topmost = Rwindow_set_topmost;
    (void)p_Rwindow_set_topmost;
    GrRawFn_Rwindow_set_owner p_Rwindow_set_owner = Rwindow_set_owner;
    (void)p_Rwindow_set_owner;
    GrRawFn_Rwindow_get_owner p_Rwindow_get_owner = Rwindow_get_owner;
    (void)p_Rwindow_get_owner;
    GrRawFn_Rwindow_set_picture_in_picture p_Rwindow_set_picture_in_picture = Rwindow_set_picture_in_picture;
    (void)p_Rwindow_set_picture_in_picture;
    GrRawFn_Rwindow_is_picture_in_picture p_Rwindow_is_picture_in_picture = Rwindow_is_picture_in_picture;
    (void)p_Rwindow_is_picture_in_picture;
    GrRawFn_Rwindow_set_picture_in_picture_layout p_Rwindow_set_picture_in_picture_layout = Rwindow_set_picture_in_picture_layout;
    (void)p_Rwindow_set_picture_in_picture_layout;
    GrRawFn_Rwindow_center p_Rwindow_center = Rwindow_center;
    (void)p_Rwindow_center;
    GrRawFn_Rwindow_set_inspector p_Rwindow_set_inspector = Rwindow_set_inspector;
    (void)p_Rwindow_set_inspector;
    GrRawFn_Rwindow_is_inspector_shown p_Rwindow_is_inspector_shown = Rwindow_is_inspector_shown;
    (void)p_Rwindow_is_inspector_shown;
    GrRawFn_Rwindow_get_inspector p_Rwindow_get_inspector = Rwindow_get_inspector;
    (void)p_Rwindow_get_inspector;
    GrRawFn_Rwindow_is_splash_screen p_Rwindow_is_splash_screen = Rwindow_is_splash_screen;
    (void)p_Rwindow_is_splash_screen;
    GrRawFn_Rwindow_request_redraw p_Rwindow_request_redraw = Rwindow_request_redraw;
    (void)p_Rwindow_request_redraw;
    GrRawFn_Rwindow_set_continuous_redraw p_Rwindow_set_continuous_redraw = Rwindow_set_continuous_redraw;
    (void)p_Rwindow_set_continuous_redraw;
    GrRawFn_Rdrop_set_highlight_rect p_Rdrop_set_highlight_rect = Rdrop_set_highlight_rect;
    (void)p_Rdrop_set_highlight_rect;
    GrRawFn_Rwindow_get_focused_widget p_Rwindow_get_focused_widget = Rwindow_get_focused_widget;
    (void)p_Rwindow_get_focused_widget;
    GrRawFn_Rwindow_get_hovered_widget p_Rwindow_get_hovered_widget = Rwindow_get_hovered_widget;
    (void)p_Rwindow_get_hovered_widget;
    GrRawFn_Rwindow_get_mouse_position p_Rwindow_get_mouse_position = Rwindow_get_mouse_position;
    (void)p_Rwindow_get_mouse_position;
    GrRawFn_Rwindow_inject_mouse_move p_Rwindow_inject_mouse_move = Rwindow_inject_mouse_move;
    (void)p_Rwindow_inject_mouse_move;
    GrRawFn_Rwindow_inject_mouse_button p_Rwindow_inject_mouse_button = Rwindow_inject_mouse_button;
    (void)p_Rwindow_inject_mouse_button;
    GrRawFn_Rwindow_inject_mouse_wheel p_Rwindow_inject_mouse_wheel = Rwindow_inject_mouse_wheel;
    (void)p_Rwindow_inject_mouse_wheel;
    GrRawFn_Rwindow_inject_key p_Rwindow_inject_key = Rwindow_inject_key;
    (void)p_Rwindow_inject_key;
    GrRawFn_Rwindow_inject_text p_Rwindow_inject_text = Rwindow_inject_text;
    (void)p_Rwindow_inject_text;
    GrRawFn_Rwindow_inject_drag p_Rwindow_inject_drag = Rwindow_inject_drag;
    (void)p_Rwindow_inject_drag;
    GrRawFn_Rwindow_inject_back p_Rwindow_inject_back = Rwindow_inject_back;
    (void)p_Rwindow_inject_back;
    GrRawFn_Rwindow_is_key_down p_Rwindow_is_key_down = Rwindow_is_key_down;
    (void)p_Rwindow_is_key_down;
    GrRawFn_Rwindow_is_mouse_button_down p_Rwindow_is_mouse_button_down = Rwindow_is_mouse_button_down;
    (void)p_Rwindow_is_mouse_button_down;
    GrRawFn_Rwindow_get_modifiers p_Rwindow_get_modifiers = Rwindow_get_modifiers;
    (void)p_Rwindow_get_modifiers;
    GrRawFn_Rwindow_is_mouse_inside p_Rwindow_is_mouse_inside = Rwindow_is_mouse_inside;
    (void)p_Rwindow_is_mouse_inside;
    GrRawFn_Rwindow_wants_text_input p_Rwindow_wants_text_input = Rwindow_wants_text_input;
    (void)p_Rwindow_wants_text_input;
    GrRawFn_Rwindow_get_text_input_info p_Rwindow_get_text_input_info = Rwindow_get_text_input_info;
    (void)p_Rwindow_get_text_input_info;
    GrRawFn_Rwindow_get_text_input_text p_Rwindow_get_text_input_text = Rwindow_get_text_input_text;
    (void)p_Rwindow_get_text_input_text;
    GrRawFn_Rwindow_get_text_input_selection p_Rwindow_get_text_input_selection = Rwindow_get_text_input_selection;
    (void)p_Rwindow_get_text_input_selection;
    GrRawFn_Rwindow_set_text_input_selection p_Rwindow_set_text_input_selection = Rwindow_set_text_input_selection;
    (void)p_Rwindow_set_text_input_selection;
    GrRawFn_Rwindow_replace_text_input p_Rwindow_replace_text_input = Rwindow_replace_text_input;
    (void)p_Rwindow_replace_text_input;
    GrRawFn_Rwindow_has_popup p_Rwindow_has_popup = Rwindow_has_popup;
    (void)p_Rwindow_has_popup;
    GrRawFn_Rwindow_get_text_input_rect p_Rwindow_get_text_input_rect = Rwindow_get_text_input_rect;
    (void)p_Rwindow_get_text_input_rect;
    GrRawFn_Rwindow_get_popup_count p_Rwindow_get_popup_count = Rwindow_get_popup_count;
    (void)p_Rwindow_get_popup_count;
    GrRawFn_Rwindow_get_popup p_Rwindow_get_popup = Rwindow_get_popup;
    (void)p_Rwindow_get_popup;
    GrRawFn_Rwindow_set_tab_navigation p_Rwindow_set_tab_navigation = Rwindow_set_tab_navigation;
    (void)p_Rwindow_set_tab_navigation;
    GrRawFn_Rdrag_begin p_Rdrag_begin = Rdrag_begin;
    (void)p_Rdrag_begin;
    GrRawFn_Rdrag_is_active p_Rdrag_is_active = Rdrag_is_active;
    (void)p_Rdrag_is_active;
    GrRawFn_Rdrag_get_type p_Rdrag_get_type = Rdrag_get_type;
    (void)p_Rdrag_get_type;
    GrRawFn_Rdrag_get_data p_Rdrag_get_data = Rdrag_get_data;
    (void)p_Rdrag_get_data;
    GrRawFn_Rdrag_cancel p_Rdrag_cancel = Rdrag_cancel;
    (void)p_Rdrag_cancel;
    GrRawFn_Rwindow_register_shortcut p_Rwindow_register_shortcut = Rwindow_register_shortcut;
    (void)p_Rwindow_register_shortcut;
    GrRawFn_Rwindow_unregister_shortcut p_Rwindow_unregister_shortcut = Rwindow_unregister_shortcut;
    (void)p_Rwindow_unregister_shortcut;
    GrRawFn_Rtouch_get_settings p_Rtouch_get_settings = Rtouch_get_settings;
    (void)p_Rtouch_get_settings;
    GrRawFn_Rtouch_set_settings p_Rtouch_set_settings = Rtouch_set_settings;
    (void)p_Rtouch_set_settings;
    GrRawFn_Rtouch_get_default_settings p_Rtouch_get_default_settings = Rtouch_get_default_settings;
    (void)p_Rtouch_get_default_settings;
    GrRawFn_Rwindow_set_touch_settings p_Rwindow_set_touch_settings = Rwindow_set_touch_settings;
    (void)p_Rwindow_set_touch_settings;
    GrRawFn_Rwindow_get_touch_settings p_Rwindow_get_touch_settings = Rwindow_get_touch_settings;
    (void)p_Rwindow_get_touch_settings;
    GrRawFn_Rwidget_set_touch_mode p_Rwidget_set_touch_mode = Rwidget_set_touch_mode;
    (void)p_Rwidget_set_touch_mode;
    GrRawFn_Rwidget_get_touch_mode p_Rwidget_get_touch_mode = Rwidget_get_touch_mode;
    (void)p_Rwidget_get_touch_mode;
    GrRawFn_Rwidget_set_touch_gestures p_Rwidget_set_touch_gestures = Rwidget_set_touch_gestures;
    (void)p_Rwidget_set_touch_gestures;
    GrRawFn_Rwidget_get_touch_gestures p_Rwidget_get_touch_gestures = Rwidget_get_touch_gestures;
    (void)p_Rwidget_get_touch_gestures;
    GrRawFn_Rwidget_set_pen_mouse p_Rwidget_set_pen_mouse = Rwidget_set_pen_mouse;
    (void)p_Rwidget_set_pen_mouse;
    GrRawFn_Rwidget_get_pen_mouse p_Rwidget_get_pen_mouse = Rwidget_get_pen_mouse;
    (void)p_Rwidget_get_pen_mouse;
    GrRawFn_Rwindow_get_touch_count p_Rwindow_get_touch_count = Rwindow_get_touch_count;
    (void)p_Rwindow_get_touch_count;
    GrRawFn_Rwindow_is_pen_in_range p_Rwindow_is_pen_in_range = Rwindow_is_pen_in_range;
    (void)p_Rwindow_is_pen_in_range;
    GrRawFn_Rwindow_is_touch_active p_Rwindow_is_touch_active = Rwindow_is_touch_active;
    (void)p_Rwindow_is_touch_active;
    GrRawFn_Rwindow_inject_touch p_Rwindow_inject_touch = Rwindow_inject_touch;
    (void)p_Rwindow_inject_touch;
    GrRawFn_Rwindow_inject_pen p_Rwindow_inject_pen = Rwindow_inject_pen;
    (void)p_Rwindow_inject_pen;
    GrRawFn_Rwindow_inject_trackpad_gesture p_Rwindow_inject_trackpad_gesture = Rwindow_inject_trackpad_gesture;
    (void)p_Rwindow_inject_trackpad_gesture;
    GrRawFn_Rwindow_inject_trackpad_scroll p_Rwindow_inject_trackpad_scroll = Rwindow_inject_trackpad_scroll;
    (void)p_Rwindow_inject_trackpad_scroll;
    GrRawFn_Rwindow_inject_trackpad_scroll_end p_Rwindow_inject_trackpad_scroll_end = Rwindow_inject_trackpad_scroll_end;
    (void)p_Rwindow_inject_trackpad_scroll_end;
    GrRawFn_Rwindow_advance_touch p_Rwindow_advance_touch = Rwindow_advance_touch;
    (void)p_Rwindow_advance_touch;
    GrRawFn_Rlook_set p_Rlook_set = Rlook_set;
    (void)p_Rlook_set;
    GrRawFn_Rlook_get p_Rlook_get = Rlook_get;
    (void)p_Rlook_get;
    GrRawFn_Rtheme_apply p_Rtheme_apply = Rtheme_apply;
    (void)p_Rtheme_apply;
    GrRawFn_Rtheme_set_color p_Rtheme_set_color = Rtheme_set_color;
    (void)p_Rtheme_set_color;
    GrRawFn_Rtheme_get_color p_Rtheme_get_color = Rtheme_get_color;
    (void)p_Rtheme_get_color;
    GrRawFn_Rtheme_set_metric p_Rtheme_set_metric = Rtheme_set_metric;
    (void)p_Rtheme_set_metric;
    GrRawFn_Rtheme_get_metric p_Rtheme_get_metric = Rtheme_get_metric;
    (void)p_Rtheme_get_metric;
    GrRawFn_Rtheme_set_material p_Rtheme_set_material = Rtheme_set_material;
    (void)p_Rtheme_set_material;
    GrRawFn_Rtheme_get_material p_Rtheme_get_material = Rtheme_get_material;
    (void)p_Rtheme_get_material;
    GrRawFn_Rtheme_set_font p_Rtheme_set_font = Rtheme_set_font;
    (void)p_Rtheme_set_font;
    GrRawFn_Rtheme_get_font p_Rtheme_get_font = Rtheme_get_font;
    (void)p_Rtheme_get_font;
    GrRawFn_Rtheme_set_accent p_Rtheme_set_accent = Rtheme_set_accent;
    (void)p_Rtheme_set_accent;
    GrRawFn_Rtheme_set_dark p_Rtheme_set_dark = Rtheme_set_dark;
    (void)p_Rtheme_set_dark;
    GrRawFn_Rtheme_get_system_dark p_Rtheme_get_system_dark = Rtheme_get_system_dark;
    (void)p_Rtheme_get_system_dark;
    GrRawFn_Rtheme_follow_system p_Rtheme_follow_system = Rtheme_follow_system;
    (void)p_Rtheme_follow_system;
    GrRawFn_Rtheme_is_dark p_Rtheme_is_dark = Rtheme_is_dark;
    (void)p_Rtheme_is_dark;
    GrRawFn_Rtheme_set_wallpaper p_Rtheme_set_wallpaper = Rtheme_set_wallpaper;
    (void)p_Rtheme_set_wallpaper;
    GrRawFn_Rtheme_get_wallpaper p_Rtheme_get_wallpaper = Rtheme_get_wallpaper;
    (void)p_Rtheme_get_wallpaper;
    GrRawFn_Rtheme_set_style_color p_Rtheme_set_style_color = Rtheme_set_style_color;
    (void)p_Rtheme_set_style_color;
    GrRawFn_Rtheme_set_style_metric p_Rtheme_set_style_metric = Rtheme_set_style_metric;
    (void)p_Rtheme_set_style_metric;
    GrRawFn_Rtheme_set_style_material p_Rtheme_set_style_material = Rtheme_set_style_material;
    (void)p_Rtheme_set_style_material;
    GrRawFn_Rtheme_clear_styles p_Rtheme_clear_styles = Rtheme_clear_styles;
    (void)p_Rtheme_clear_styles;
    GrRawFn_Rtheme_load p_Rtheme_load = Rtheme_load;
    (void)p_Rtheme_load;
    GrRawFn_Rtheme_load_from_memory p_Rtheme_load_from_memory = Rtheme_load_from_memory;
    (void)p_Rtheme_load_from_memory;
    GrRawFn_Rtheme_use p_Rtheme_use = Rtheme_use;
    (void)p_Rtheme_use;
    GrRawFn_Rtheme_get_name p_Rtheme_get_name = Rtheme_get_name;
    (void)p_Rtheme_get_name;
    GrRawFn_Rtheme_get_count p_Rtheme_get_count = Rtheme_get_count;
    (void)p_Rtheme_get_count;
    GrRawFn_Rtheme_get_name_at p_Rtheme_get_name_at = Rtheme_get_name_at;
    (void)p_Rtheme_get_name_at;
    GrRawFn_Rtheme_save p_Rtheme_save = Rtheme_save;
    (void)p_Rtheme_save;
    GrRawFn_Rfont_create p_Rfont_create = Rfont_create;
    (void)p_Rfont_create;
    GrRawFn_Rfont_create_from_file p_Rfont_create_from_file = Rfont_create_from_file;
    (void)p_Rfont_create_from_file;
    GrRawFn_Rfont_destroy p_Rfont_destroy = Rfont_destroy;
    (void)p_Rfont_destroy;
    GrRawFn_Rfont_is_valid p_Rfont_is_valid = Rfont_is_valid;
    (void)p_Rfont_is_valid;
    GrRawFn_Rfont_get_default p_Rfont_get_default = Rfont_get_default;
    (void)p_Rfont_get_default;
    GrRawFn_Rfont_get_monospace p_Rfont_get_monospace = Rfont_get_monospace;
    (void)p_Rfont_get_monospace;
    GrRawFn_Rfont_set_fallback p_Rfont_set_fallback = Rfont_set_fallback;
    (void)p_Rfont_set_fallback;
    GrRawFn_Rfont_set_variant p_Rfont_set_variant = Rfont_set_variant;
    (void)p_Rfont_set_variant;
    GrRawFn_Rfont_get_variant p_Rfont_get_variant = Rfont_get_variant;
    (void)p_Rfont_get_variant;
    GrRawFn_Rfont_measure_text p_Rfont_measure_text = Rfont_measure_text;
    (void)p_Rfont_measure_text;
    GrRawFn_Rtexture_create p_Rtexture_create = Rtexture_create;
    (void)p_Rtexture_create;
    GrRawFn_Rtexture_create_async p_Rtexture_create_async = Rtexture_create_async;
    (void)p_Rtexture_create_async;
    GrRawFn_Rtexture_create_from_svg p_Rtexture_create_from_svg = Rtexture_create_from_svg;
    (void)p_Rtexture_create_from_svg;
    GrRawFn_Rtexture_get_density p_Rtexture_get_density = Rtexture_get_density;
    (void)p_Rtexture_get_density;
    GrRawFn_Rtexture_create_from_file p_Rtexture_create_from_file = Rtexture_create_from_file;
    (void)p_Rtexture_create_from_file;
    GrRawFn_Rtexture_create_from_file_async p_Rtexture_create_from_file_async = Rtexture_create_from_file_async;
    (void)p_Rtexture_create_from_file_async;
    GrRawFn_Rtexture_create_from_pixels p_Rtexture_create_from_pixels = Rtexture_create_from_pixels;
    (void)p_Rtexture_create_from_pixels;
    GrRawFn_Rtexture_update p_Rtexture_update = Rtexture_update;
    (void)p_Rtexture_update;
    GrRawFn_Rtexture_is_ready p_Rtexture_is_ready = Rtexture_is_ready;
    (void)p_Rtexture_is_ready;
    GrRawFn_Rtexture_wait p_Rtexture_wait = Rtexture_wait;
    (void)p_Rtexture_wait;
    GrRawFn_Rtexture_destroy p_Rtexture_destroy = Rtexture_destroy;
    (void)p_Rtexture_destroy;
    GrRawFn_Rtexture_is_valid p_Rtexture_is_valid = Rtexture_is_valid;
    (void)p_Rtexture_is_valid;
    GrRawFn_Rtexture_get_size p_Rtexture_get_size = Rtexture_get_size;
    (void)p_Rtexture_get_size;
    GrRawFn_Rtexture_set_filter p_Rtexture_set_filter = Rtexture_set_filter;
    (void)p_Rtexture_set_filter;
    GrRawFn_Rwidget_create p_Rwidget_create = Rwidget_create;
    (void)p_Rwidget_create;
    GrRawFn_Rwidget_destroy p_Rwidget_destroy = Rwidget_destroy;
    (void)p_Rwidget_destroy;
    GrRawFn_Rwidget_is_valid p_Rwidget_is_valid = Rwidget_is_valid;
    (void)p_Rwidget_is_valid;
    GrRawFn_Rwidget_get_type p_Rwidget_get_type = Rwidget_get_type;
    (void)p_Rwidget_get_type;
    GrRawFn_Rwidget_add_child p_Rwidget_add_child = Rwidget_add_child;
    (void)p_Rwidget_add_child;
    GrRawFn_Rwidget_insert_child p_Rwidget_insert_child = Rwidget_insert_child;
    (void)p_Rwidget_insert_child;
    GrRawFn_Rwidget_remove_child p_Rwidget_remove_child = Rwidget_remove_child;
    (void)p_Rwidget_remove_child;
    GrRawFn_Rwidget_clear_children p_Rwidget_clear_children = Rwidget_clear_children;
    (void)p_Rwidget_clear_children;
    GrRawFn_Rwidget_get_parent p_Rwidget_get_parent = Rwidget_get_parent;
    (void)p_Rwidget_get_parent;
    GrRawFn_Rwidget_get_child_count p_Rwidget_get_child_count = Rwidget_get_child_count;
    (void)p_Rwidget_get_child_count;
    GrRawFn_Rwidget_get_child p_Rwidget_get_child = Rwidget_get_child;
    (void)p_Rwidget_get_child;
    GrRawFn_Rwidget_get_window p_Rwidget_get_window = Rwidget_get_window;
    (void)p_Rwidget_get_window;
    GrRawFn_Rwidget_set_name p_Rwidget_set_name = Rwidget_set_name;
    (void)p_Rwidget_set_name;
    GrRawFn_Rwidget_get_name p_Rwidget_get_name = Rwidget_get_name;
    (void)p_Rwidget_get_name;
    GrRawFn_Rwidget_find p_Rwidget_find = Rwidget_find;
    (void)p_Rwidget_find;
    GrRawFn_Rslot_set_padding p_Rslot_set_padding = Rslot_set_padding;
    (void)p_Rslot_set_padding;
    GrRawFn_Rslot_set_halign p_Rslot_set_halign = Rslot_set_halign;
    (void)p_Rslot_set_halign;
    GrRawFn_Rslot_set_valign p_Rslot_set_valign = Rslot_set_valign;
    (void)p_Rslot_set_valign;
    GrRawFn_Rslot_set_auto p_Rslot_set_auto = Rslot_set_auto;
    (void)p_Rslot_set_auto;
    GrRawFn_Rslot_set_fill p_Rslot_set_fill = Rslot_set_fill;
    (void)p_Rslot_set_fill;
    GrRawFn_Rslot_set_max_size p_Rslot_set_max_size = Rslot_set_max_size;
    (void)p_Rslot_set_max_size;
    GrRawFn_Rslot_set_grid p_Rslot_set_grid = Rslot_set_grid;
    (void)p_Rslot_set_grid;
    GrRawFn_Rslot_set_grid_span p_Rslot_set_grid_span = Rslot_set_grid_span;
    (void)p_Rslot_set_grid_span;
    GrRawFn_Rslot_set_anchors p_Rslot_set_anchors = Rslot_set_anchors;
    (void)p_Rslot_set_anchors;
    GrRawFn_Rslot_set_position p_Rslot_set_position = Rslot_set_position;
    (void)p_Rslot_set_position;
    GrRawFn_Rslot_set_size p_Rslot_set_size = Rslot_set_size;
    (void)p_Rslot_set_size;
    GrRawFn_Rslot_set_alignment p_Rslot_set_alignment = Rslot_set_alignment;
    (void)p_Rslot_set_alignment;
    GrRawFn_Rslot_set_title p_Rslot_set_title = Rslot_set_title;
    (void)p_Rslot_set_title;
    GrRawFn_Rwidget_set_visibility p_Rwidget_set_visibility = Rwidget_set_visibility;
    (void)p_Rwidget_set_visibility;
    GrRawFn_Rwidget_get_visibility p_Rwidget_get_visibility = Rwidget_get_visibility;
    (void)p_Rwidget_get_visibility;
    GrRawFn_Rwidget_set_enabled p_Rwidget_set_enabled = Rwidget_set_enabled;
    (void)p_Rwidget_set_enabled;
    GrRawFn_Rwidget_is_enabled p_Rwidget_is_enabled = Rwidget_is_enabled;
    (void)p_Rwidget_is_enabled;
    GrRawFn_Rwidget_set_hit_testable p_Rwidget_set_hit_testable = Rwidget_set_hit_testable;
    (void)p_Rwidget_set_hit_testable;
    GrRawFn_Rwidget_set_opacity p_Rwidget_set_opacity = Rwidget_set_opacity;
    (void)p_Rwidget_set_opacity;
    GrRawFn_Rwidget_set_transition p_Rwidget_set_transition = Rwidget_set_transition;
    (void)p_Rwidget_set_transition;
    GrRawFn_Rwidget_play_transition p_Rwidget_play_transition = Rwidget_play_transition;
    (void)p_Rwidget_play_transition;
    GrRawFn_Rwidget_set_clipping p_Rwidget_set_clipping = Rwidget_set_clipping;
    (void)p_Rwidget_set_clipping;
    GrRawFn_Rwidget_set_tooltip p_Rwidget_set_tooltip = Rwidget_set_tooltip;
    (void)p_Rwidget_set_tooltip;
    GrRawFn_Rwidget_get_tooltip p_Rwidget_get_tooltip = Rwidget_get_tooltip;
    (void)p_Rwidget_get_tooltip;
    GrRawFn_Rwidget_set_cursor p_Rwidget_set_cursor = Rwidget_set_cursor;
    (void)p_Rwidget_set_cursor;
    GrRawFn_Rwidget_set_size p_Rwidget_set_size = Rwidget_set_size;
    (void)p_Rwidget_set_size;
    GrRawFn_Rwidget_set_min_size p_Rwidget_set_min_size = Rwidget_set_min_size;
    (void)p_Rwidget_set_min_size;
    GrRawFn_Rwidget_set_max_size p_Rwidget_set_max_size = Rwidget_set_max_size;
    (void)p_Rwidget_set_max_size;
    GrRawFn_Rwidget_get_rect p_Rwidget_get_rect = Rwidget_get_rect;
    (void)p_Rwidget_get_rect;
    GrRawFn_Rwidget_get_desired_size p_Rwidget_get_desired_size = Rwidget_get_desired_size;
    (void)p_Rwidget_get_desired_size;
    GrRawFn_Rwidget_is_hovered p_Rwidget_is_hovered = Rwidget_is_hovered;
    (void)p_Rwidget_is_hovered;
    GrRawFn_Rwidget_set_focusable p_Rwidget_set_focusable = Rwidget_set_focusable;
    (void)p_Rwidget_set_focusable;
    GrRawFn_Rwidget_focus p_Rwidget_focus = Rwidget_focus;
    (void)p_Rwidget_focus;
    GrRawFn_Rwidget_is_focused p_Rwidget_is_focused = Rwidget_is_focused;
    (void)p_Rwidget_is_focused;
    GrRawFn_Rwidget_set_action p_Rwidget_set_action = Rwidget_set_action;
    (void)p_Rwidget_set_action;
    GrRawFn_Rwidget_get_action p_Rwidget_get_action = Rwidget_get_action;
    (void)p_Rwidget_get_action;
    GrRawFn_Rwidget_set_window_drag p_Rwidget_set_window_drag = Rwidget_set_window_drag;
    (void)p_Rwidget_set_window_drag;
    GrRawFn_Rwidget_hit_test p_Rwidget_hit_test = Rwidget_hit_test;
    (void)p_Rwidget_hit_test;
    GrRawFn_Rwidget_pick p_Rwidget_pick = Rwidget_pick;
    (void)p_Rwidget_pick;
    GrRawFn_Rwidget_set_context_menu p_Rwidget_set_context_menu = Rwidget_set_context_menu;
    (void)p_Rwidget_set_context_menu;
    GrRawFn_Rwidget_invalidate p_Rwidget_invalidate = Rwidget_invalidate;
    (void)p_Rwidget_invalidate;
    GrRawFn_Rwidget_set_color p_Rwidget_set_color = Rwidget_set_color;
    (void)p_Rwidget_set_color;
    GrRawFn_Rwidget_clear_color p_Rwidget_clear_color = Rwidget_clear_color;
    (void)p_Rwidget_clear_color;
    GrRawFn_Rwidget_get_color p_Rwidget_get_color = Rwidget_get_color;
    (void)p_Rwidget_get_color;
    GrRawFn_Rwidget_set_material p_Rwidget_set_material = Rwidget_set_material;
    (void)p_Rwidget_set_material;
    GrRawFn_Rwidget_get_material p_Rwidget_get_material = Rwidget_get_material;
    (void)p_Rwidget_get_material;
    GrRawFn_Rwidget_set_metric p_Rwidget_set_metric = Rwidget_set_metric;
    (void)p_Rwidget_set_metric;
    GrRawFn_Rwidget_clear_metric p_Rwidget_clear_metric = Rwidget_clear_metric;
    (void)p_Rwidget_clear_metric;
    GrRawFn_Rwidget_get_metric p_Rwidget_get_metric = Rwidget_get_metric;
    (void)p_Rwidget_get_metric;
    GrRawFn_Rwidget_set_class p_Rwidget_set_class = Rwidget_set_class;
    (void)p_Rwidget_set_class;
    GrRawFn_Rwidget_get_class p_Rwidget_get_class = Rwidget_get_class;
    (void)p_Rwidget_get_class;
    GrRawFn_Rwidget_add_class p_Rwidget_add_class = Rwidget_add_class;
    (void)p_Rwidget_add_class;
    GrRawFn_Rwidget_remove_class p_Rwidget_remove_class = Rwidget_remove_class;
    (void)p_Rwidget_remove_class;
    GrRawFn_Rwidget_has_class p_Rwidget_has_class = Rwidget_has_class;
    (void)p_Rwidget_has_class;
    GrRawFn_Rwidget_set_theme p_Rwidget_set_theme = Rwidget_set_theme;
    (void)p_Rwidget_set_theme;
    GrRawFn_Rwidget_get_theme p_Rwidget_get_theme = Rwidget_get_theme;
    (void)p_Rwidget_get_theme;
    GrRawFn_Rwidget_set_font p_Rwidget_set_font = Rwidget_set_font;
    (void)p_Rwidget_set_font;
    GrRawFn_Rwidget_get_font p_Rwidget_get_font = Rwidget_get_font;
    (void)p_Rwidget_get_font;
    GrRawFn_Rpanel_set_spacing p_Rpanel_set_spacing = Rpanel_set_spacing;
    (void)p_Rpanel_set_spacing;
    GrRawFn_Rpanel_get_spacing p_Rpanel_get_spacing = Rpanel_get_spacing;
    (void)p_Rpanel_get_spacing;
    GrRawFn_Rgrid_set_column_fill p_Rgrid_set_column_fill = Rgrid_set_column_fill;
    (void)p_Rgrid_set_column_fill;
    GrRawFn_Rgrid_set_row_fill p_Rgrid_set_row_fill = Rgrid_set_row_fill;
    (void)p_Rgrid_set_row_fill;
    GrRawFn_Runiform_grid_set_columns p_Runiform_grid_set_columns = Runiform_grid_set_columns;
    (void)p_Runiform_grid_set_columns;
    GrRawFn_Runiform_grid_set_min_cell_size p_Runiform_grid_set_min_cell_size = Runiform_grid_set_min_cell_size;
    (void)p_Runiform_grid_set_min_cell_size;
    GrRawFn_Rborder_set_padding p_Rborder_set_padding = Rborder_set_padding;
    (void)p_Rborder_set_padding;
    GrRawFn_Rborder_set_background p_Rborder_set_background = Rborder_set_background;
    (void)p_Rborder_set_background;
    GrRawFn_Rborder_set_outline p_Rborder_set_outline = Rborder_set_outline;
    (void)p_Rborder_set_outline;
    GrRawFn_Rborder_set_corner_radius p_Rborder_set_corner_radius = Rborder_set_corner_radius;
    (void)p_Rborder_set_corner_radius;
    GrRawFn_Rborder_set_shadow p_Rborder_set_shadow = Rborder_set_shadow;
    (void)p_Rborder_set_shadow;
    GrRawFn_Rborder_set_material p_Rborder_set_material = Rborder_set_material;
    (void)p_Rborder_set_material;
    GrRawFn_Rsize_box_set_aspect_ratio p_Rsize_box_set_aspect_ratio = Rsize_box_set_aspect_ratio;
    (void)p_Rsize_box_set_aspect_ratio;
    GrRawFn_Rspacer_set_size p_Rspacer_set_size = Rspacer_set_size;
    (void)p_Rspacer_set_size;
    GrRawFn_Rscroll_box_set_orientation p_Rscroll_box_set_orientation = Rscroll_box_set_orientation;
    (void)p_Rscroll_box_set_orientation;
    GrRawFn_Rscroll_box_set_scroll_both p_Rscroll_box_set_scroll_both = Rscroll_box_set_scroll_both;
    (void)p_Rscroll_box_set_scroll_both;
    GrRawFn_Rscroll_box_set_offset p_Rscroll_box_set_offset = Rscroll_box_set_offset;
    (void)p_Rscroll_box_set_offset;
    GrRawFn_Rscroll_box_get_offset p_Rscroll_box_get_offset = Rscroll_box_get_offset;
    (void)p_Rscroll_box_get_offset;
    GrRawFn_Rscroll_box_scroll_to_end p_Rscroll_box_scroll_to_end = Rscroll_box_scroll_to_end;
    (void)p_Rscroll_box_scroll_to_end;
    GrRawFn_Rwidget_scroll_into_view p_Rwidget_scroll_into_view = Rwidget_scroll_into_view;
    (void)p_Rwidget_scroll_into_view;
    GrRawFn_Rsplitter_set_orientation p_Rsplitter_set_orientation = Rsplitter_set_orientation;
    (void)p_Rsplitter_set_orientation;
    GrRawFn_Rsplitter_set_min_pane_size p_Rsplitter_set_min_pane_size = Rsplitter_set_min_pane_size;
    (void)p_Rsplitter_set_min_pane_size;
    GrRawFn_Rbackground_blur_create p_Rbackground_blur_create = Rbackground_blur_create;
    (void)p_Rbackground_blur_create;
    GrRawFn_Rbackground_blur_set_style p_Rbackground_blur_set_style = Rbackground_blur_set_style;
    (void)p_Rbackground_blur_set_style;
    GrRawFn_Rbackground_blur_get_style p_Rbackground_blur_get_style = Rbackground_blur_get_style;
    (void)p_Rbackground_blur_get_style;
    GrRawFn_Rbackground_blur_set_radius p_Rbackground_blur_set_radius = Rbackground_blur_set_radius;
    (void)p_Rbackground_blur_set_radius;
    GrRawFn_Rbackground_blur_get_radius p_Rbackground_blur_get_radius = Rbackground_blur_get_radius;
    (void)p_Rbackground_blur_get_radius;
    GrRawFn_Rbackground_blur_set_tint p_Rbackground_blur_set_tint = Rbackground_blur_set_tint;
    (void)p_Rbackground_blur_set_tint;
    GrRawFn_Rbackground_blur_clear_tint p_Rbackground_blur_clear_tint = Rbackground_blur_clear_tint;
    (void)p_Rbackground_blur_clear_tint;
    GrRawFn_Rbackground_blur_set_saturation p_Rbackground_blur_set_saturation = Rbackground_blur_set_saturation;
    (void)p_Rbackground_blur_set_saturation;
    GrRawFn_Rbackground_blur_set_grain p_Rbackground_blur_set_grain = Rbackground_blur_set_grain;
    (void)p_Rbackground_blur_set_grain;
    GrRawFn_Rbackground_blur_set_corner_radius p_Rbackground_blur_set_corner_radius = Rbackground_blur_set_corner_radius;
    (void)p_Rbackground_blur_set_corner_radius;
    GrRawFn_Rbackground_blur_set_padding p_Rbackground_blur_set_padding = Rbackground_blur_set_padding;
    (void)p_Rbackground_blur_set_padding;
    GrRawFn_Rbackground_blur_set_shadow p_Rbackground_blur_set_shadow = Rbackground_blur_set_shadow;
    (void)p_Rbackground_blur_set_shadow;
    GrRawFn_Rswitcher_set_index p_Rswitcher_set_index = Rswitcher_set_index;
    (void)p_Rswitcher_set_index;
    GrRawFn_Rswitcher_get_index p_Rswitcher_get_index = Rswitcher_get_index;
    (void)p_Rswitcher_get_index;
    GrRawFn_Rtab_view_add_tab p_Rtab_view_add_tab = Rtab_view_add_tab;
    (void)p_Rtab_view_add_tab;
    GrRawFn_Rtab_view_set_active p_Rtab_view_set_active = Rtab_view_set_active;
    (void)p_Rtab_view_set_active;
    GrRawFn_Rtab_view_get_active p_Rtab_view_get_active = Rtab_view_get_active;
    (void)p_Rtab_view_get_active;
    GrRawFn_Rtab_view_set_documents p_Rtab_view_set_documents = Rtab_view_set_documents;
    (void)p_Rtab_view_set_documents;
    GrRawFn_Rtab_view_get_tab_count p_Rtab_view_get_tab_count = Rtab_view_get_tab_count;
    (void)p_Rtab_view_get_tab_count;
    GrRawFn_Rtab_view_get_tab p_Rtab_view_get_tab = Rtab_view_get_tab;
    (void)p_Rtab_view_get_tab;
    GrRawFn_Rtab_view_find_tab p_Rtab_view_find_tab = Rtab_view_find_tab;
    (void)p_Rtab_view_find_tab;
    GrRawFn_Rtab_view_set_tab_title p_Rtab_view_set_tab_title = Rtab_view_set_tab_title;
    (void)p_Rtab_view_set_tab_title;
    GrRawFn_Rtab_view_set_tab_icon p_Rtab_view_set_tab_icon = Rtab_view_set_tab_icon;
    (void)p_Rtab_view_set_tab_icon;
    GrRawFn_Rtab_view_set_tab_closable p_Rtab_view_set_tab_closable = Rtab_view_set_tab_closable;
    (void)p_Rtab_view_set_tab_closable;
    GrRawFn_Rtab_view_show_tab p_Rtab_view_show_tab = Rtab_view_show_tab;
    (void)p_Rtab_view_show_tab;
    GrRawFn_Rexpander_set_title p_Rexpander_set_title = Rexpander_set_title;
    (void)p_Rexpander_set_title;
    GrRawFn_Rexpander_get_title p_Rexpander_get_title = Rexpander_get_title;
    (void)p_Rexpander_get_title;
    GrRawFn_Rexpander_set_expanded p_Rexpander_set_expanded = Rexpander_set_expanded;
    (void)p_Rexpander_set_expanded;
    GrRawFn_Rexpander_is_expanded p_Rexpander_is_expanded = Rexpander_is_expanded;
    (void)p_Rexpander_is_expanded;
    GrRawFn_Rset_layout_direction p_Rset_layout_direction = Rset_layout_direction;
    (void)p_Rset_layout_direction;
    GrRawFn_Rget_layout_direction p_Rget_layout_direction = Rget_layout_direction;
    (void)p_Rget_layout_direction;
    GrRawFn_Rwidget_set_direction p_Rwidget_set_direction = Rwidget_set_direction;
    (void)p_Rwidget_set_direction;
    GrRawFn_Rwidget_get_direction p_Rwidget_get_direction = Rwidget_get_direction;
    (void)p_Rwidget_get_direction;
    GrRawFn_Rlabel_create p_Rlabel_create = Rlabel_create;
    (void)p_Rlabel_create;
    GrRawFn_Rlabel_set_text p_Rlabel_set_text = Rlabel_set_text;
    (void)p_Rlabel_set_text;
    GrRawFn_Rlabel_get_text p_Rlabel_get_text = Rlabel_get_text;
    (void)p_Rlabel_get_text;
    GrRawFn_Rlabel_set_font p_Rlabel_set_font = Rlabel_set_font;
    (void)p_Rlabel_set_font;
    GrRawFn_Rlabel_set_text_size p_Rlabel_set_text_size = Rlabel_set_text_size;
    (void)p_Rlabel_set_text_size;
    GrRawFn_Rlabel_set_text_align p_Rlabel_set_text_align = Rlabel_set_text_align;
    (void)p_Rlabel_set_text_align;
    GrRawFn_Rlabel_set_wrap p_Rlabel_set_wrap = Rlabel_set_wrap;
    (void)p_Rlabel_set_wrap;
    GrRawFn_Rlabel_set_color p_Rlabel_set_color = Rlabel_set_color;
    (void)p_Rlabel_set_color;
    GrRawFn_Rlabel_set_markdown p_Rlabel_set_markdown = Rlabel_set_markdown;
    (void)p_Rlabel_set_markdown;
    GrRawFn_Rlabel_get_markdown p_Rlabel_get_markdown = Rlabel_get_markdown;
    (void)p_Rlabel_get_markdown;
    GrRawFn_Rlabel_get_plain_text p_Rlabel_get_plain_text = Rlabel_get_plain_text;
    (void)p_Rlabel_get_plain_text;
    GrRawFn_Rlabel_set_selectable p_Rlabel_set_selectable = Rlabel_set_selectable;
    (void)p_Rlabel_set_selectable;
    GrRawFn_Rlabel_get_selectable p_Rlabel_get_selectable = Rlabel_get_selectable;
    (void)p_Rlabel_get_selectable;
    GrRawFn_Rlabel_get_selected_text p_Rlabel_get_selected_text = Rlabel_get_selected_text;
    (void)p_Rlabel_get_selected_text;
    GrRawFn_Rlabel_select_all p_Rlabel_select_all = Rlabel_select_all;
    (void)p_Rlabel_select_all;
    GrRawFn_Rlabel_clear_selection p_Rlabel_clear_selection = Rlabel_clear_selection;
    (void)p_Rlabel_clear_selection;
    GrRawFn_Rbutton_create p_Rbutton_create = Rbutton_create;
    (void)p_Rbutton_create;
    GrRawFn_Rbutton_set_text p_Rbutton_set_text = Rbutton_set_text;
    (void)p_Rbutton_set_text;
    GrRawFn_Rbutton_set_style p_Rbutton_set_style = Rbutton_set_style;
    (void)p_Rbutton_set_style;
    GrRawFn_Rcheckbox_create p_Rcheckbox_create = Rcheckbox_create;
    (void)p_Rcheckbox_create;
    GrRawFn_Rcheckbox_set_text p_Rcheckbox_set_text = Rcheckbox_set_text;
    (void)p_Rcheckbox_set_text;
    GrRawFn_Rcheckbox_get_text p_Rcheckbox_get_text = Rcheckbox_get_text;
    (void)p_Rcheckbox_get_text;
    GrRawFn_Rcheckbox_set_checked p_Rcheckbox_set_checked = Rcheckbox_set_checked;
    (void)p_Rcheckbox_set_checked;
    GrRawFn_Rcheckbox_is_checked p_Rcheckbox_is_checked = Rcheckbox_is_checked;
    (void)p_Rcheckbox_is_checked;
    GrRawFn_Rcheckbox_set_style p_Rcheckbox_set_style = Rcheckbox_set_style;
    (void)p_Rcheckbox_set_style;
    GrRawFn_Rslider_set_range p_Rslider_set_range = Rslider_set_range;
    (void)p_Rslider_set_range;
    GrRawFn_Rslider_set_value p_Rslider_set_value = Rslider_set_value;
    (void)p_Rslider_set_value;
    GrRawFn_Rslider_get_value p_Rslider_get_value = Rslider_get_value;
    (void)p_Rslider_get_value;
    GrRawFn_Rslider_get_range p_Rslider_get_range = Rslider_get_range;
    (void)p_Rslider_get_range;
    GrRawFn_Rslider_set_step p_Rslider_set_step = Rslider_set_step;
    (void)p_Rslider_set_step;
    GrRawFn_Rslider_set_orientation p_Rslider_set_orientation = Rslider_set_orientation;
    (void)p_Rslider_set_orientation;
    GrRawFn_Rprogress_bar_set_value p_Rprogress_bar_set_value = Rprogress_bar_set_value;
    (void)p_Rprogress_bar_set_value;
    GrRawFn_Rprogress_bar_get_value p_Rprogress_bar_get_value = Rprogress_bar_get_value;
    (void)p_Rprogress_bar_get_value;
    GrRawFn_Rimage_set_texture p_Rimage_set_texture = Rimage_set_texture;
    (void)p_Rimage_set_texture;
    GrRawFn_Rimage_set_tint_color p_Rimage_set_tint_color = Rimage_set_tint_color;
    (void)p_Rimage_set_tint_color;
    GrRawFn_Rimage_set_tint_text p_Rimage_set_tint_text = Rimage_set_tint_text;
    (void)p_Rimage_set_tint_text;
    GrRawFn_Rimage_set_stretch p_Rimage_set_stretch = Rimage_set_stretch;
    (void)p_Rimage_set_stretch;
    GrRawFn_Rimage_set_region p_Rimage_set_region = Rimage_set_region;
    (void)p_Rimage_set_region;
    GrRawFn_Rimage_set_corner_radius p_Rimage_set_corner_radius = Rimage_set_corner_radius;
    (void)p_Rimage_set_corner_radius;
    GrRawFn_Rtext_input_set_text p_Rtext_input_set_text = Rtext_input_set_text;
    (void)p_Rtext_input_set_text;
    GrRawFn_Rtext_input_get_text p_Rtext_input_get_text = Rtext_input_get_text;
    (void)p_Rtext_input_get_text;
    GrRawFn_Rtext_input_set_placeholder p_Rtext_input_set_placeholder = Rtext_input_set_placeholder;
    (void)p_Rtext_input_set_placeholder;
    GrRawFn_Rtext_input_set_password p_Rtext_input_set_password = Rtext_input_set_password;
    (void)p_Rtext_input_set_password;
    GrRawFn_Rtext_input_is_password p_Rtext_input_is_password = Rtext_input_is_password;
    (void)p_Rtext_input_is_password;
    GrRawFn_Rtext_input_is_read_only p_Rtext_input_is_read_only = Rtext_input_is_read_only;
    (void)p_Rtext_input_is_read_only;
    GrRawFn_Rtext_input_set_read_only p_Rtext_input_set_read_only = Rtext_input_set_read_only;
    (void)p_Rtext_input_set_read_only;
    GrRawFn_Rtext_input_set_max_length p_Rtext_input_set_max_length = Rtext_input_set_max_length;
    (void)p_Rtext_input_set_max_length;
    GrRawFn_Rtext_input_select_all p_Rtext_input_select_all = Rtext_input_select_all;
    (void)p_Rtext_input_select_all;
    GrRawFn_Rtext_input_set_input_type p_Rtext_input_set_input_type = Rtext_input_set_input_type;
    (void)p_Rtext_input_set_input_type;
    GrRawFn_Rtext_input_get_input_type p_Rtext_input_get_input_type = Rtext_input_get_input_type;
    (void)p_Rtext_input_get_input_type;
    GrRawFn_Rtext_input_set_return_key p_Rtext_input_set_return_key = Rtext_input_set_return_key;
    (void)p_Rtext_input_set_return_key;
    GrRawFn_Rtext_input_get_return_key p_Rtext_input_get_return_key = Rtext_input_get_return_key;
    (void)p_Rtext_input_get_return_key;
    GrRawFn_Rspin_box_set_range p_Rspin_box_set_range = Rspin_box_set_range;
    (void)p_Rspin_box_set_range;
    GrRawFn_Rspin_box_set_value p_Rspin_box_set_value = Rspin_box_set_value;
    (void)p_Rspin_box_set_value;
    GrRawFn_Rspin_box_get_value p_Rspin_box_get_value = Rspin_box_get_value;
    (void)p_Rspin_box_get_value;
    GrRawFn_Rspin_box_get_range p_Rspin_box_get_range = Rspin_box_get_range;
    (void)p_Rspin_box_get_range;
    GrRawFn_Rspin_box_set_step p_Rspin_box_set_step = Rspin_box_set_step;
    (void)p_Rspin_box_set_step;
    GrRawFn_Rspin_box_set_decimals p_Rspin_box_set_decimals = Rspin_box_set_decimals;
    (void)p_Rspin_box_set_decimals;
    GrRawFn_Rspin_box_set_buttons p_Rspin_box_set_buttons = Rspin_box_set_buttons;
    (void)p_Rspin_box_set_buttons;
    GrRawFn_Rspin_box_get_buttons p_Rspin_box_get_buttons = Rspin_box_get_buttons;
    (void)p_Rspin_box_get_buttons;
    GrRawFn_Rcombo_box_add_item p_Rcombo_box_add_item = Rcombo_box_add_item;
    (void)p_Rcombo_box_add_item;
    GrRawFn_Rcombo_box_clear_items p_Rcombo_box_clear_items = Rcombo_box_clear_items;
    (void)p_Rcombo_box_clear_items;
    GrRawFn_Rcombo_box_get_item_count p_Rcombo_box_get_item_count = Rcombo_box_get_item_count;
    (void)p_Rcombo_box_get_item_count;
    GrRawFn_Rcombo_box_get_item_text p_Rcombo_box_get_item_text = Rcombo_box_get_item_text;
    (void)p_Rcombo_box_get_item_text;
    GrRawFn_Rcombo_box_set_selected p_Rcombo_box_set_selected = Rcombo_box_set_selected;
    (void)p_Rcombo_box_set_selected;
    GrRawFn_Rcombo_box_get_selected p_Rcombo_box_get_selected = Rcombo_box_get_selected;
    (void)p_Rcombo_box_get_selected;
    GrRawFn_Rseparator_set_orientation p_Rseparator_set_orientation = Rseparator_set_orientation;
    (void)p_Rseparator_set_orientation;
    GrRawFn_Rlist_view_add_item p_Rlist_view_add_item = Rlist_view_add_item;
    (void)p_Rlist_view_add_item;
    GrRawFn_Rlist_view_set_item_text p_Rlist_view_set_item_text = Rlist_view_set_item_text;
    (void)p_Rlist_view_set_item_text;
    GrRawFn_Rlist_view_get_item_text p_Rlist_view_get_item_text = Rlist_view_get_item_text;
    (void)p_Rlist_view_get_item_text;
    GrRawFn_Rlist_view_remove_item p_Rlist_view_remove_item = Rlist_view_remove_item;
    (void)p_Rlist_view_remove_item;
    GrRawFn_Rlist_view_clear_items p_Rlist_view_clear_items = Rlist_view_clear_items;
    (void)p_Rlist_view_clear_items;
    GrRawFn_Rlist_view_get_item_count p_Rlist_view_get_item_count = Rlist_view_get_item_count;
    (void)p_Rlist_view_get_item_count;
    GrRawFn_Rlist_view_set_selected p_Rlist_view_set_selected = Rlist_view_set_selected;
    (void)p_Rlist_view_set_selected;
    GrRawFn_Rlist_view_get_selected p_Rlist_view_get_selected = Rlist_view_get_selected;
    (void)p_Rlist_view_get_selected;
    GrRawFn_Rlist_view_scroll_to_item p_Rlist_view_scroll_to_item = Rlist_view_scroll_to_item;
    (void)p_Rlist_view_scroll_to_item;
    GrRawFn_Rtree_view_add_item p_Rtree_view_add_item = Rtree_view_add_item;
    (void)p_Rtree_view_add_item;
    GrRawFn_Rtree_item_destroy p_Rtree_item_destroy = Rtree_item_destroy;
    (void)p_Rtree_item_destroy;
    GrRawFn_Rtree_view_clear_items p_Rtree_view_clear_items = Rtree_view_clear_items;
    (void)p_Rtree_view_clear_items;
    GrRawFn_Rtree_item_is_valid p_Rtree_item_is_valid = Rtree_item_is_valid;
    (void)p_Rtree_item_is_valid;
    GrRawFn_Rtree_item_set_text p_Rtree_item_set_text = Rtree_item_set_text;
    (void)p_Rtree_item_set_text;
    GrRawFn_Rtree_item_get_text p_Rtree_item_get_text = Rtree_item_get_text;
    (void)p_Rtree_item_get_text;
    GrRawFn_Rtree_item_set_expanded p_Rtree_item_set_expanded = Rtree_item_set_expanded;
    (void)p_Rtree_item_set_expanded;
    GrRawFn_Rtree_item_is_expanded p_Rtree_item_is_expanded = Rtree_item_is_expanded;
    (void)p_Rtree_item_is_expanded;
    GrRawFn_Rtree_view_get_item_count p_Rtree_view_get_item_count = Rtree_view_get_item_count;
    (void)p_Rtree_view_get_item_count;
    GrRawFn_Rtree_view_get_item p_Rtree_view_get_item = Rtree_view_get_item;
    (void)p_Rtree_view_get_item;
    GrRawFn_Rtree_item_get_parent p_Rtree_item_get_parent = Rtree_item_get_parent;
    (void)p_Rtree_item_get_parent;
    GrRawFn_Rtree_item_get_child_count p_Rtree_item_get_child_count = Rtree_item_get_child_count;
    (void)p_Rtree_item_get_child_count;
    GrRawFn_Rtree_item_get_child p_Rtree_item_get_child = Rtree_item_get_child;
    (void)p_Rtree_item_get_child;
    GrRawFn_Rtree_view_set_selected_item p_Rtree_view_set_selected_item = Rtree_view_set_selected_item;
    (void)p_Rtree_view_set_selected_item;
    GrRawFn_Rtree_view_get_selected_item p_Rtree_view_get_selected_item = Rtree_view_get_selected_item;
    (void)p_Rtree_view_get_selected_item;
    GrRawFn_Rtree_item_set_icon p_Rtree_item_set_icon = Rtree_item_set_icon;
    (void)p_Rtree_item_set_icon;
    GrRawFn_Rtree_item_set_text_color p_Rtree_item_set_text_color = Rtree_item_set_text_color;
    (void)p_Rtree_item_set_text_color;
    GrRawFn_Rtree_view_set_multi_select p_Rtree_view_set_multi_select = Rtree_view_set_multi_select;
    (void)p_Rtree_view_set_multi_select;
    GrRawFn_Rtree_item_set_selected p_Rtree_item_set_selected = Rtree_item_set_selected;
    (void)p_Rtree_item_set_selected;
    GrRawFn_Rtree_item_is_selected p_Rtree_item_is_selected = Rtree_item_is_selected;
    (void)p_Rtree_item_is_selected;
    GrRawFn_Rtree_view_clear_selection p_Rtree_view_clear_selection = Rtree_view_clear_selection;
    (void)p_Rtree_view_clear_selection;
    GrRawFn_Rtree_view_get_selection_count p_Rtree_view_get_selection_count = Rtree_view_get_selection_count;
    (void)p_Rtree_view_get_selection_count;
    GrRawFn_Rtree_view_get_selection p_Rtree_view_get_selection = Rtree_view_get_selection;
    (void)p_Rtree_view_get_selection;
    GrRawFn_Rtree_view_scroll_to_item p_Rtree_view_scroll_to_item = Rtree_view_scroll_to_item;
    (void)p_Rtree_view_scroll_to_item;
    GrRawFn_Rtree_view_set_drag_type p_Rtree_view_set_drag_type = Rtree_view_set_drag_type;
    (void)p_Rtree_view_set_drag_type;
    GrRawFn_Rtree_view_get_item_at p_Rtree_view_get_item_at = Rtree_view_get_item_at;
    (void)p_Rtree_view_get_item_at;
    GrRawFn_Rtree_view_set_drop_highlight p_Rtree_view_set_drop_highlight = Rtree_view_set_drop_highlight;
    (void)p_Rtree_view_set_drop_highlight;
    GrRawFn_Rmenu_bar_set_native p_Rmenu_bar_set_native = Rmenu_bar_set_native;
    (void)p_Rmenu_bar_set_native;
    GrRawFn_Rmenu_bar_is_native p_Rmenu_bar_is_native = Rmenu_bar_is_native;
    (void)p_Rmenu_bar_is_native;
    GrRawFn_Rmenu_add_menu p_Rmenu_add_menu = Rmenu_add_menu;
    (void)p_Rmenu_add_menu;
    GrRawFn_Rmenu_set_title p_Rmenu_set_title = Rmenu_set_title;
    (void)p_Rmenu_set_title;
    GrRawFn_Rmenu_add_item p_Rmenu_add_item = Rmenu_add_item;
    (void)p_Rmenu_add_item;
    GrRawFn_Rmenu_add_separator p_Rmenu_add_separator = Rmenu_add_separator;
    (void)p_Rmenu_add_separator;
    GrRawFn_Rmenu_add_header p_Rmenu_add_header = Rmenu_add_header;
    (void)p_Rmenu_add_header;
    GrRawFn_Rmenu_bar_add_divider p_Rmenu_bar_add_divider = Rmenu_bar_add_divider;
    (void)p_Rmenu_bar_add_divider;
    GrRawFn_Rmenu_set_title_color p_Rmenu_set_title_color = Rmenu_set_title_color;
    (void)p_Rmenu_set_title_color;
    GrRawFn_Rmenu_item_set_text p_Rmenu_item_set_text = Rmenu_item_set_text;
    (void)p_Rmenu_item_set_text;
    GrRawFn_Rmenu_item_get_text p_Rmenu_item_get_text = Rmenu_item_get_text;
    (void)p_Rmenu_item_get_text;
    GrRawFn_Rmenu_item_set_shortcut p_Rmenu_item_set_shortcut = Rmenu_item_set_shortcut;
    (void)p_Rmenu_item_set_shortcut;
    GrRawFn_Rmenu_item_set_shortcut_text p_Rmenu_item_set_shortcut_text = Rmenu_item_set_shortcut_text;
    (void)p_Rmenu_item_set_shortcut_text;
    GrRawFn_Rmenu_item_set_checkable p_Rmenu_item_set_checkable = Rmenu_item_set_checkable;
    (void)p_Rmenu_item_set_checkable;
    GrRawFn_Rmenu_item_set_checked p_Rmenu_item_set_checked = Rmenu_item_set_checked;
    (void)p_Rmenu_item_set_checked;
    GrRawFn_Rmenu_item_set_icon p_Rmenu_item_set_icon = Rmenu_item_set_icon;
    (void)p_Rmenu_item_set_icon;
    GrRawFn_Rmenu_item_is_checked p_Rmenu_item_is_checked = Rmenu_item_is_checked;
    (void)p_Rmenu_item_is_checked;
    GrRawFn_Rmenu_open p_Rmenu_open = Rmenu_open;
    (void)p_Rmenu_open;
    GrRawFn_Rwindow_close_popups p_Rwindow_close_popups = Rwindow_close_popups;
    (void)p_Rwindow_close_popups;
    GrRawFn_Rtile_view_refresh p_Rtile_view_refresh = Rtile_view_refresh;
    (void)p_Rtile_view_refresh;
    GrRawFn_Rtile_view_get_count p_Rtile_view_get_count = Rtile_view_get_count;
    (void)p_Rtile_view_get_count;
    GrRawFn_Rtile_view_set_tile_size p_Rtile_view_set_tile_size = Rtile_view_set_tile_size;
    (void)p_Rtile_view_set_tile_size;
    GrRawFn_Rtile_view_set_empty_text p_Rtile_view_set_empty_text = Rtile_view_set_empty_text;
    (void)p_Rtile_view_set_empty_text;
    GrRawFn_Rtile_view_set_icon_width p_Rtile_view_set_icon_width = Rtile_view_set_icon_width;
    (void)p_Rtile_view_set_icon_width;
    GrRawFn_Rtile_view_get_section_count p_Rtile_view_get_section_count = Rtile_view_get_section_count;
    (void)p_Rtile_view_get_section_count;
    GrRawFn_Rtile_view_get_section_of p_Rtile_view_get_section_of = Rtile_view_get_section_of;
    (void)p_Rtile_view_get_section_of;
    GrRawFn_Rtile_view_set_section_folded p_Rtile_view_set_section_folded = Rtile_view_set_section_folded;
    (void)p_Rtile_view_set_section_folded;
    GrRawFn_Rtile_view_is_section_folded p_Rtile_view_is_section_folded = Rtile_view_is_section_folded;
    (void)p_Rtile_view_is_section_folded;
    GrRawFn_Rtile_view_get_section_at p_Rtile_view_get_section_at = Rtile_view_get_section_at;
    (void)p_Rtile_view_get_section_at;
    GrRawFn_Rtile_view_set_selected p_Rtile_view_set_selected = Rtile_view_set_selected;
    (void)p_Rtile_view_set_selected;
    GrRawFn_Rtile_view_is_selected p_Rtile_view_is_selected = Rtile_view_is_selected;
    (void)p_Rtile_view_is_selected;
    GrRawFn_Rtile_view_clear_selection p_Rtile_view_clear_selection = Rtile_view_clear_selection;
    (void)p_Rtile_view_clear_selection;
    GrRawFn_Rtile_view_select_only p_Rtile_view_select_only = Rtile_view_select_only;
    (void)p_Rtile_view_select_only;
    GrRawFn_Rtile_view_get_current p_Rtile_view_get_current = Rtile_view_get_current;
    (void)p_Rtile_view_get_current;
    GrRawFn_Rtile_view_get_selection_count p_Rtile_view_get_selection_count = Rtile_view_get_selection_count;
    (void)p_Rtile_view_get_selection_count;
    GrRawFn_Rtile_view_get_selection p_Rtile_view_get_selection = Rtile_view_get_selection;
    (void)p_Rtile_view_get_selection;
    GrRawFn_Rtile_view_scroll_to p_Rtile_view_scroll_to = Rtile_view_scroll_to;
    (void)p_Rtile_view_scroll_to;
    GrRawFn_Rtile_view_get_item_at p_Rtile_view_get_item_at = Rtile_view_get_item_at;
    (void)p_Rtile_view_get_item_at;
    GrRawFn_Rtile_view_set_drop_highlight p_Rtile_view_set_drop_highlight = Rtile_view_set_drop_highlight;
    (void)p_Rtile_view_set_drop_highlight;
    GrRawFn_Rtile_view_set_drag_type p_Rtile_view_set_drag_type = Rtile_view_set_drag_type;
    (void)p_Rtile_view_set_drag_type;
    GrRawFn_Rtable_add_column p_Rtable_add_column = Rtable_add_column;
    (void)p_Rtable_add_column;
    GrRawFn_Rtable_get_column_count p_Rtable_get_column_count = Rtable_get_column_count;
    (void)p_Rtable_get_column_count;
    GrRawFn_Rtable_clear_columns p_Rtable_clear_columns = Rtable_clear_columns;
    (void)p_Rtable_clear_columns;
    GrRawFn_Rtable_set_column_header p_Rtable_set_column_header = Rtable_set_column_header;
    (void)p_Rtable_set_column_header;
    GrRawFn_Rtable_get_column_header p_Rtable_get_column_header = Rtable_get_column_header;
    (void)p_Rtable_get_column_header;
    GrRawFn_Rtable_set_column_width p_Rtable_set_column_width = Rtable_set_column_width;
    (void)p_Rtable_set_column_width;
    GrRawFn_Rtable_get_column_width p_Rtable_get_column_width = Rtable_get_column_width;
    (void)p_Rtable_get_column_width;
    GrRawFn_Rtable_set_column_fill p_Rtable_set_column_fill = Rtable_set_column_fill;
    (void)p_Rtable_set_column_fill;
    GrRawFn_Rtable_set_column_sortable p_Rtable_set_column_sortable = Rtable_set_column_sortable;
    (void)p_Rtable_set_column_sortable;
    GrRawFn_Rtable_set_column_align p_Rtable_set_column_align = Rtable_set_column_align;
    (void)p_Rtable_set_column_align;
    GrRawFn_Rtable_add_row p_Rtable_add_row = Rtable_add_row;
    (void)p_Rtable_add_row;
    GrRawFn_Rtable_set_cell p_Rtable_set_cell = Rtable_set_cell;
    (void)p_Rtable_set_cell;
    GrRawFn_Rtable_get_cell p_Rtable_get_cell = Rtable_get_cell;
    (void)p_Rtable_get_cell;
    GrRawFn_Rtable_remove_row p_Rtable_remove_row = Rtable_remove_row;
    (void)p_Rtable_remove_row;
    GrRawFn_Rtable_clear_rows p_Rtable_clear_rows = Rtable_clear_rows;
    (void)p_Rtable_clear_rows;
    GrRawFn_Rtable_get_row_count p_Rtable_get_row_count = Rtable_get_row_count;
    (void)p_Rtable_get_row_count;
    GrRawFn_Rtable_set_cell_text_color p_Rtable_set_cell_text_color = Rtable_set_cell_text_color;
    (void)p_Rtable_set_cell_text_color;
    GrRawFn_Rtable_set_multi_select p_Rtable_set_multi_select = Rtable_set_multi_select;
    (void)p_Rtable_set_multi_select;
    GrRawFn_Rtable_set_row_selected p_Rtable_set_row_selected = Rtable_set_row_selected;
    (void)p_Rtable_set_row_selected;
    GrRawFn_Rtable_is_row_selected p_Rtable_is_row_selected = Rtable_is_row_selected;
    (void)p_Rtable_is_row_selected;
    GrRawFn_Rtable_clear_selection p_Rtable_clear_selection = Rtable_clear_selection;
    (void)p_Rtable_clear_selection;
    GrRawFn_Rtable_get_selection_count p_Rtable_get_selection_count = Rtable_get_selection_count;
    (void)p_Rtable_get_selection_count;
    GrRawFn_Rtable_get_selection p_Rtable_get_selection = Rtable_get_selection;
    (void)p_Rtable_get_selection;
    GrRawFn_Rtable_set_selected p_Rtable_set_selected = Rtable_set_selected;
    (void)p_Rtable_set_selected;
    GrRawFn_Rtable_get_selected p_Rtable_get_selected = Rtable_get_selected;
    (void)p_Rtable_get_selected;
    GrRawFn_Rtable_scroll_to_row p_Rtable_scroll_to_row = Rtable_scroll_to_row;
    (void)p_Rtable_scroll_to_row;
    GrRawFn_Rtable_sort p_Rtable_sort = Rtable_sort;
    (void)p_Rtable_sort;
    GrRawFn_Rtable_get_sort_column p_Rtable_get_sort_column = Rtable_get_sort_column;
    (void)p_Rtable_get_sort_column;
    GrRawFn_Rtable_is_sort_descending p_Rtable_is_sort_descending = Rtable_is_sort_descending;
    (void)p_Rtable_is_sort_descending;
    GrRawFn_Rtable_set_header_visible p_Rtable_set_header_visible = Rtable_set_header_visible;
    (void)p_Rtable_set_header_visible;
    GrRawFn_Rtable_set_grid_lines p_Rtable_set_grid_lines = Rtable_set_grid_lines;
    (void)p_Rtable_set_grid_lines;
    GrRawFn_Rtable_set_striped p_Rtable_set_striped = Rtable_set_striped;
    (void)p_Rtable_set_striped;
    GrRawFn_Rdate_picker_set_date p_Rdate_picker_set_date = Rdate_picker_set_date;
    (void)p_Rdate_picker_set_date;
    GrRawFn_Rdate_picker_get_date p_Rdate_picker_get_date = Rdate_picker_get_date;
    (void)p_Rdate_picker_get_date;
    GrRawFn_Rdate_picker_set_range p_Rdate_picker_set_range = Rdate_picker_set_range;
    (void)p_Rdate_picker_set_range;
    GrRawFn_Rdate_picker_set_first_day_of_week p_Rdate_picker_set_first_day_of_week = Rdate_picker_set_first_day_of_week;
    (void)p_Rdate_picker_set_first_day_of_week;
    GrRawFn_Rdate_picker_set_format p_Rdate_picker_set_format = Rdate_picker_set_format;
    (void)p_Rdate_picker_set_format;
    GrRawFn_Rdate_picker_get_text p_Rdate_picker_get_text = Rdate_picker_get_text;
    (void)p_Rdate_picker_get_text;
    GrRawFn_Rdate_picker_set_open p_Rdate_picker_set_open = Rdate_picker_set_open;
    (void)p_Rdate_picker_set_open;
    GrRawFn_Rdate_picker_is_open p_Rdate_picker_is_open = Rdate_picker_is_open;
    (void)p_Rdate_picker_is_open;
    GrRawFn_Rtime_picker_set_time p_Rtime_picker_set_time = Rtime_picker_set_time;
    (void)p_Rtime_picker_set_time;
    GrRawFn_Rtime_picker_get_time p_Rtime_picker_get_time = Rtime_picker_get_time;
    (void)p_Rtime_picker_get_time;
    GrRawFn_Rtime_picker_set_seconds_visible p_Rtime_picker_set_seconds_visible = Rtime_picker_set_seconds_visible;
    (void)p_Rtime_picker_set_seconds_visible;
    GrRawFn_Rtime_picker_set_minute_step p_Rtime_picker_set_minute_step = Rtime_picker_set_minute_step;
    (void)p_Rtime_picker_set_minute_step;
    GrRawFn_Rtoast_show p_Rtoast_show = Rtoast_show;
    (void)p_Rtoast_show;
    GrRawFn_Rtoast_show_kind p_Rtoast_show_kind = Rtoast_show_kind;
    (void)p_Rtoast_show_kind;
    GrRawFn_Rtoast_hide p_Rtoast_hide = Rtoast_hide;
    (void)p_Rtoast_hide;
    GrRawFn_Rtoast_clear p_Rtoast_clear = Rtoast_clear;
    (void)p_Rtoast_clear;
    GrRawFn_Rtoast_is_shown p_Rtoast_is_shown = Rtoast_is_shown;
    (void)p_Rtoast_is_shown;
    GrRawFn_Rtoast_get_count p_Rtoast_get_count = Rtoast_get_count;
    (void)p_Rtoast_get_count;
    GrRawFn_Rtoast_get_text p_Rtoast_get_text = Rtoast_get_text;
    (void)p_Rtoast_get_text;
    GrRawFn_Rtoast_set_queue p_Rtoast_set_queue = Rtoast_set_queue;
    (void)p_Rtoast_set_queue;
    GrRawFn_Rtoast_get_queue p_Rtoast_get_queue = Rtoast_get_queue;
    (void)p_Rtoast_get_queue;
    GrRawFn_Rtoast_set_max_visible p_Rtoast_set_max_visible = Rtoast_set_max_visible;
    (void)p_Rtoast_set_max_visible;
    GrRawFn_Rtoast_set_kind p_Rtoast_set_kind = Rtoast_set_kind;
    (void)p_Rtoast_set_kind;
    GrRawFn_Rtoast_set_action_text p_Rtoast_set_action_text = Rtoast_set_action_text;
    (void)p_Rtoast_set_action_text;
    GrRawFn_Rbreadcrumb_set_items p_Rbreadcrumb_set_items = Rbreadcrumb_set_items;
    (void)p_Rbreadcrumb_set_items;
    GrRawFn_Rbreadcrumb_add_item p_Rbreadcrumb_add_item = Rbreadcrumb_add_item;
    (void)p_Rbreadcrumb_add_item;
    GrRawFn_Rbreadcrumb_truncate p_Rbreadcrumb_truncate = Rbreadcrumb_truncate;
    (void)p_Rbreadcrumb_truncate;
    GrRawFn_Rbreadcrumb_get_item_count p_Rbreadcrumb_get_item_count = Rbreadcrumb_get_item_count;
    (void)p_Rbreadcrumb_get_item_count;
    GrRawFn_Rbreadcrumb_get_item_text p_Rbreadcrumb_get_item_text = Rbreadcrumb_get_item_text;
    (void)p_Rbreadcrumb_get_item_text;
    GrRawFn_Rrating_set_value p_Rrating_set_value = Rrating_set_value;
    (void)p_Rrating_set_value;
    GrRawFn_Rrating_get_value p_Rrating_get_value = Rrating_get_value;
    (void)p_Rrating_get_value;
    GrRawFn_Rrating_set_max p_Rrating_set_max = Rrating_set_max;
    (void)p_Rrating_set_max;
    GrRawFn_Rrating_get_max p_Rrating_get_max = Rrating_get_max;
    (void)p_Rrating_get_max;
    GrRawFn_Rrating_set_allow_half p_Rrating_set_allow_half = Rrating_set_allow_half;
    (void)p_Rrating_set_allow_half;
    GrRawFn_Rrating_set_read_only p_Rrating_set_read_only = Rrating_set_read_only;
    (void)p_Rrating_set_read_only;
    GrRawFn_Rrating_set_star_size p_Rrating_set_star_size = Rrating_set_star_size;
    (void)p_Rrating_set_star_size;
    GrRawFn_Rpagination_set_page_count p_Rpagination_set_page_count = Rpagination_set_page_count;
    (void)p_Rpagination_set_page_count;
    GrRawFn_Rpagination_get_page_count p_Rpagination_get_page_count = Rpagination_get_page_count;
    (void)p_Rpagination_get_page_count;
    GrRawFn_Rpagination_set_page p_Rpagination_set_page = Rpagination_set_page;
    (void)p_Rpagination_set_page;
    GrRawFn_Rpagination_get_page p_Rpagination_get_page = Rpagination_get_page;
    (void)p_Rpagination_get_page;
    GrRawFn_Rpagination_set_siblings p_Rpagination_set_siblings = Rpagination_set_siblings;
    (void)p_Rpagination_set_siblings;
    GrRawFn_Rplot_set_title p_Rplot_set_title = Rplot_set_title;
    (void)p_Rplot_set_title;
    GrRawFn_Rplot_get_title p_Rplot_get_title = Rplot_get_title;
    (void)p_Rplot_get_title;
    GrRawFn_Rplot_add_series p_Rplot_add_series = Rplot_add_series;
    (void)p_Rplot_add_series;
    GrRawFn_Rplot_remove_series p_Rplot_remove_series = Rplot_remove_series;
    (void)p_Rplot_remove_series;
    GrRawFn_Rplot_clear p_Rplot_clear = Rplot_clear;
    (void)p_Rplot_clear;
    GrRawFn_Rplot_get_series_count p_Rplot_get_series_count = Rplot_get_series_count;
    (void)p_Rplot_get_series_count;
    GrRawFn_Rplot_set_series_name p_Rplot_set_series_name = Rplot_set_series_name;
    (void)p_Rplot_set_series_name;
    GrRawFn_Rplot_get_series_name p_Rplot_get_series_name = Rplot_get_series_name;
    (void)p_Rplot_get_series_name;
    GrRawFn_Rplot_set_series_data p_Rplot_set_series_data = Rplot_set_series_data;
    (void)p_Rplot_set_series_data;
    GrRawFn_Rplot_append_series_data p_Rplot_append_series_data = Rplot_append_series_data;
    (void)p_Rplot_append_series_data;
    GrRawFn_Rplot_add_point p_Rplot_add_point = Rplot_add_point;
    (void)p_Rplot_add_point;
    GrRawFn_Rplot_clear_series_data p_Rplot_clear_series_data = Rplot_clear_series_data;
    (void)p_Rplot_clear_series_data;
    GrRawFn_Rplot_get_point_count p_Rplot_get_point_count = Rplot_get_point_count;
    (void)p_Rplot_get_point_count;
    GrRawFn_Rplot_get_point p_Rplot_get_point = Rplot_get_point;
    (void)p_Rplot_get_point;
    GrRawFn_Rplot_set_series_max_points p_Rplot_set_series_max_points = Rplot_set_series_max_points;
    (void)p_Rplot_set_series_max_points;
    GrRawFn_Rplot_set_series_color p_Rplot_set_series_color = Rplot_set_series_color;
    (void)p_Rplot_set_series_color;
    GrRawFn_Rplot_set_series_line p_Rplot_set_series_line = Rplot_set_series_line;
    (void)p_Rplot_set_series_line;
    GrRawFn_Rplot_set_series_marker p_Rplot_set_series_marker = Rplot_set_series_marker;
    (void)p_Rplot_set_series_marker;
    GrRawFn_Rplot_set_series_marker_filled p_Rplot_set_series_marker_filled = Rplot_set_series_marker_filled;
    (void)p_Rplot_set_series_marker_filled;
    GrRawFn_Rplot_set_series_step p_Rplot_set_series_step = Rplot_set_series_step;
    (void)p_Rplot_set_series_step;
    GrRawFn_Rplot_set_series_fill p_Rplot_set_series_fill = Rplot_set_series_fill;
    (void)p_Rplot_set_series_fill;
    GrRawFn_Rplot_set_series_axes p_Rplot_set_series_axes = Rplot_set_series_axes;
    (void)p_Rplot_set_series_axes;
    GrRawFn_Rplot_set_series_visible p_Rplot_set_series_visible = Rplot_set_series_visible;
    (void)p_Rplot_set_series_visible;
    GrRawFn_Rplot_is_series_visible p_Rplot_is_series_visible = Rplot_is_series_visible;
    (void)p_Rplot_is_series_visible;
    GrRawFn_Rplot_set_axis_label p_Rplot_set_axis_label = Rplot_set_axis_label;
    (void)p_Rplot_set_axis_label;
    GrRawFn_Rplot_get_axis_label p_Rplot_get_axis_label = Rplot_get_axis_label;
    (void)p_Rplot_get_axis_label;
    GrRawFn_Rplot_set_axis_scale p_Rplot_set_axis_scale = Rplot_set_axis_scale;
    (void)p_Rplot_set_axis_scale;
    GrRawFn_Rplot_get_axis_scale p_Rplot_get_axis_scale = Rplot_get_axis_scale;
    (void)p_Rplot_get_axis_scale;
    GrRawFn_Rplot_set_axis_linear_threshold p_Rplot_set_axis_linear_threshold = Rplot_set_axis_linear_threshold;
    (void)p_Rplot_set_axis_linear_threshold;
    GrRawFn_Rplot_set_axis_range p_Rplot_set_axis_range = Rplot_set_axis_range;
    (void)p_Rplot_set_axis_range;
    GrRawFn_Rplot_get_axis_range p_Rplot_get_axis_range = Rplot_get_axis_range;
    (void)p_Rplot_get_axis_range;
    GrRawFn_Rplot_set_axis_auto_fit p_Rplot_set_axis_auto_fit = Rplot_set_axis_auto_fit;
    (void)p_Rplot_set_axis_auto_fit;
    GrRawFn_Rplot_is_axis_auto_fit p_Rplot_is_axis_auto_fit = Rplot_is_axis_auto_fit;
    (void)p_Rplot_is_axis_auto_fit;
    GrRawFn_Rplot_set_axis_format p_Rplot_set_axis_format = Rplot_set_axis_format;
    (void)p_Rplot_set_axis_format;
    GrRawFn_Rplot_set_axis_visible p_Rplot_set_axis_visible = Rplot_set_axis_visible;
    (void)p_Rplot_set_axis_visible;
    GrRawFn_Rplot_set_axis_grid p_Rplot_set_axis_grid = Rplot_set_axis_grid;
    (void)p_Rplot_set_axis_grid;
    GrRawFn_Rplot_set_axis_inverted p_Rplot_set_axis_inverted = Rplot_set_axis_inverted;
    (void)p_Rplot_set_axis_inverted;
    GrRawFn_Rplot_set_axis_locked p_Rplot_set_axis_locked = Rplot_set_axis_locked;
    (void)p_Rplot_set_axis_locked;
    GrRawFn_Rplot_fit p_Rplot_fit = Rplot_fit;
    (void)p_Rplot_fit;
    GrRawFn_Rplot_set_legend p_Rplot_set_legend = Rplot_set_legend;
    (void)p_Rplot_set_legend;
    GrRawFn_Rplot_set_crosshair p_Rplot_set_crosshair = Rplot_set_crosshair;
    (void)p_Rplot_set_crosshair;
    GrRawFn_Rplot_set_mouse_text p_Rplot_set_mouse_text = Rplot_set_mouse_text;
    (void)p_Rplot_set_mouse_text;
    GrRawFn_Rplot_set_tooltips p_Rplot_set_tooltips = Rplot_set_tooltips;
    (void)p_Rplot_set_tooltips;
    GrRawFn_Rplot_get_mouse_position p_Rplot_get_mouse_position = Rplot_get_mouse_position;
    (void)p_Rplot_get_mouse_position;
    GrRawFn_Rplot_data_to_point p_Rplot_data_to_point = Rplot_data_to_point;
    (void)p_Rplot_data_to_point;
    GrRawFn_Rplot_point_to_data p_Rplot_point_to_data = Rplot_point_to_data;
    (void)p_Rplot_point_to_data;
    GrRawFn_Rplot_add_drag_line p_Rplot_add_drag_line = Rplot_add_drag_line;
    (void)p_Rplot_add_drag_line;
    GrRawFn_Rplot_remove_drag_line p_Rplot_remove_drag_line = Rplot_remove_drag_line;
    (void)p_Rplot_remove_drag_line;
    GrRawFn_Rplot_get_drag_line_count p_Rplot_get_drag_line_count = Rplot_get_drag_line_count;
    (void)p_Rplot_get_drag_line_count;
    GrRawFn_Rplot_set_drag_line_value p_Rplot_set_drag_line_value = Rplot_set_drag_line_value;
    (void)p_Rplot_set_drag_line_value;
    GrRawFn_Rplot_get_drag_line_value p_Rplot_get_drag_line_value = Rplot_get_drag_line_value;
    (void)p_Rplot_get_drag_line_value;
    GrRawFn_Rplot_set_drag_line_color p_Rplot_set_drag_line_color = Rplot_set_drag_line_color;
    (void)p_Rplot_set_drag_line_color;
    GrRawFn_Rchart_create p_Rchart_create = Rchart_create;
    (void)p_Rchart_create;
    GrRawFn_Rchart_set_kind p_Rchart_set_kind = Rchart_set_kind;
    (void)p_Rchart_set_kind;
    GrRawFn_Rchart_get_kind p_Rchart_get_kind = Rchart_get_kind;
    (void)p_Rchart_get_kind;
    GrRawFn_Rchart_set_title p_Rchart_set_title = Rchart_set_title;
    (void)p_Rchart_set_title;
    GrRawFn_Rchart_get_title p_Rchart_get_title = Rchart_get_title;
    (void)p_Rchart_get_title;
    GrRawFn_Rchart_set_format p_Rchart_set_format = Rchart_set_format;
    (void)p_Rchart_set_format;
    GrRawFn_Rchart_set_color p_Rchart_set_color = Rchart_set_color;
    (void)p_Rchart_set_color;
    GrRawFn_Rchart_set_legend p_Rchart_set_legend = Rchart_set_legend;
    (void)p_Rchart_set_legend;
    GrRawFn_Rchart_clear p_Rchart_clear = Rchart_clear;
    (void)p_Rchart_clear;
    GrRawFn_Rchart_get_hovered p_Rchart_get_hovered = Rchart_get_hovered;
    (void)p_Rchart_get_hovered;
    GrRawFn_Rchart_add_slice p_Rchart_add_slice = Rchart_add_slice;
    (void)p_Rchart_add_slice;
    GrRawFn_Rchart_remove_slice p_Rchart_remove_slice = Rchart_remove_slice;
    (void)p_Rchart_remove_slice;
    GrRawFn_Rchart_get_slice_count p_Rchart_get_slice_count = Rchart_get_slice_count;
    (void)p_Rchart_get_slice_count;
    GrRawFn_Rchart_set_slice_value p_Rchart_set_slice_value = Rchart_set_slice_value;
    (void)p_Rchart_set_slice_value;
    GrRawFn_Rchart_get_slice_value p_Rchart_get_slice_value = Rchart_get_slice_value;
    (void)p_Rchart_get_slice_value;
    GrRawFn_Rchart_set_slice_label p_Rchart_set_slice_label = Rchart_set_slice_label;
    (void)p_Rchart_set_slice_label;
    GrRawFn_Rchart_get_slice_label p_Rchart_get_slice_label = Rchart_get_slice_label;
    (void)p_Rchart_get_slice_label;
    GrRawFn_Rchart_set_slice_color p_Rchart_set_slice_color = Rchart_set_slice_color;
    (void)p_Rchart_set_slice_color;
    GrRawFn_Rchart_get_total p_Rchart_get_total = Rchart_get_total;
    (void)p_Rchart_get_total;
    GrRawFn_Rchart_set_selected p_Rchart_set_selected = Rchart_set_selected;
    (void)p_Rchart_set_selected;
    GrRawFn_Rchart_get_selected p_Rchart_get_selected = Rchart_get_selected;
    (void)p_Rchart_get_selected;
    GrRawFn_Rchart_set_hole p_Rchart_set_hole = Rchart_set_hole;
    (void)p_Rchart_set_hole;
    GrRawFn_Rchart_set_center_text p_Rchart_set_center_text = Rchart_set_center_text;
    (void)p_Rchart_set_center_text;
    GrRawFn_Rchart_set_range p_Rchart_set_range = Rchart_set_range;
    (void)p_Rchart_set_range;
    GrRawFn_Rchart_get_range p_Rchart_get_range = Rchart_get_range;
    (void)p_Rchart_get_range;
    GrRawFn_Rchart_set_value p_Rchart_set_value = Rchart_set_value;
    (void)p_Rchart_set_value;
    GrRawFn_Rchart_get_value p_Rchart_get_value = Rchart_get_value;
    (void)p_Rchart_get_value;
    GrRawFn_Rchart_add_band p_Rchart_add_band = Rchart_add_band;
    (void)p_Rchart_add_band;
    GrRawFn_Rchart_clear_bands p_Rchart_clear_bands = Rchart_clear_bands;
    (void)p_Rchart_clear_bands;
    GrRawFn_Rchart_get_band_count p_Rchart_get_band_count = Rchart_get_band_count;
    (void)p_Rchart_get_band_count;
    GrRawFn_Rchart_set_grid p_Rchart_set_grid = Rchart_set_grid;
    (void)p_Rchart_set_grid;
    GrRawFn_Rchart_get_row_count p_Rchart_get_row_count = Rchart_get_row_count;
    (void)p_Rchart_get_row_count;
    GrRawFn_Rchart_get_column_count p_Rchart_get_column_count = Rchart_get_column_count;
    (void)p_Rchart_get_column_count;
    GrRawFn_Rchart_set_cell p_Rchart_set_cell = Rchart_set_cell;
    (void)p_Rchart_set_cell;
    GrRawFn_Rchart_get_cell p_Rchart_get_cell = Rchart_get_cell;
    (void)p_Rchart_get_cell;
    GrRawFn_Rchart_set_row_labels p_Rchart_set_row_labels = Rchart_set_row_labels;
    (void)p_Rchart_set_row_labels;
    GrRawFn_Rchart_set_column_labels p_Rchart_set_column_labels = Rchart_set_column_labels;
    (void)p_Rchart_set_column_labels;
    GrRawFn_Rchart_get_row_label p_Rchart_get_row_label = Rchart_get_row_label;
    (void)p_Rchart_get_row_label;
    GrRawFn_Rchart_get_column_label p_Rchart_get_column_label = Rchart_get_column_label;
    (void)p_Rchart_get_column_label;
    GrRawFn_Rchart_set_color_scale p_Rchart_set_color_scale = Rchart_set_color_scale;
    (void)p_Rchart_set_color_scale;
    GrRawFn_Rchart_set_values p_Rchart_set_values = Rchart_set_values;
    (void)p_Rchart_set_values;
    GrRawFn_Rchart_push_value p_Rchart_push_value = Rchart_push_value;
    (void)p_Rchart_push_value;
    GrRawFn_Rchart_get_value_count p_Rchart_get_value_count = Rchart_get_value_count;
    (void)p_Rchart_get_value_count;
    GrRawFn_Rchart_get_value_at p_Rchart_get_value_at = Rchart_get_value_at;
    (void)p_Rchart_get_value_at;
    GrRawFn_Rchart_set_fill p_Rchart_set_fill = Rchart_set_fill;
    (void)p_Rchart_set_fill;
    GrRawFn_Rchart_set_marker p_Rchart_set_marker = Rchart_set_marker;
    (void)p_Rchart_set_marker;
    GrRawFn_Rpdf_is_available p_Rpdf_is_available = Rpdf_is_available;
    (void)p_Rpdf_is_available;
    GrRawFn_Rpdf_view_load_file p_Rpdf_view_load_file = Rpdf_view_load_file;
    (void)p_Rpdf_view_load_file;
    GrRawFn_Rpdf_view_load_memory p_Rpdf_view_load_memory = Rpdf_view_load_memory;
    (void)p_Rpdf_view_load_memory;
    GrRawFn_Rpdf_view_close p_Rpdf_view_close = Rpdf_view_close;
    (void)p_Rpdf_view_close;
    GrRawFn_Rpdf_view_get_status p_Rpdf_view_get_status = Rpdf_view_get_status;
    (void)p_Rpdf_view_get_status;
    GrRawFn_Rpdf_view_get_page_count p_Rpdf_view_get_page_count = Rpdf_view_get_page_count;
    (void)p_Rpdf_view_get_page_count;
    GrRawFn_Rpdf_view_get_page_size p_Rpdf_view_get_page_size = Rpdf_view_get_page_size;
    (void)p_Rpdf_view_get_page_size;
    GrRawFn_Rpdf_view_set_page p_Rpdf_view_set_page = Rpdf_view_set_page;
    (void)p_Rpdf_view_set_page;
    GrRawFn_Rpdf_view_get_page p_Rpdf_view_get_page = Rpdf_view_get_page;
    (void)p_Rpdf_view_get_page;
    GrRawFn_Rpdf_view_set_zoom p_Rpdf_view_set_zoom = Rpdf_view_set_zoom;
    (void)p_Rpdf_view_set_zoom;
    GrRawFn_Rpdf_view_get_zoom p_Rpdf_view_get_zoom = Rpdf_view_get_zoom;
    (void)p_Rpdf_view_get_zoom;
    GrRawFn_Rpdf_view_set_fit p_Rpdf_view_set_fit = Rpdf_view_set_fit;
    (void)p_Rpdf_view_set_fit;
    GrRawFn_Rpdf_view_get_fit p_Rpdf_view_get_fit = Rpdf_view_get_fit;
    (void)p_Rpdf_view_get_fit;
    GrRawFn_Rpdf_view_get_title p_Rpdf_view_get_title = Rpdf_view_get_title;
    (void)p_Rpdf_view_get_title;
    GrRawFn_Rpdf_view_get_page_text p_Rpdf_view_get_page_text = Rpdf_view_get_page_text;
    (void)p_Rpdf_view_get_page_text;
    GrRawFn_Rcarousel_create p_Rcarousel_create = Rcarousel_create;
    (void)p_Rcarousel_create;
    GrRawFn_Rcarousel_set_page p_Rcarousel_set_page = Rcarousel_set_page;
    (void)p_Rcarousel_set_page;
    GrRawFn_Rcarousel_get_page p_Rcarousel_get_page = Rcarousel_get_page;
    (void)p_Rcarousel_get_page;
    GrRawFn_Rcarousel_get_page_count p_Rcarousel_get_page_count = Rcarousel_get_page_count;
    (void)p_Rcarousel_get_page_count;
    GrRawFn_Rcarousel_next p_Rcarousel_next = Rcarousel_next;
    (void)p_Rcarousel_next;
    GrRawFn_Rcarousel_prev p_Rcarousel_prev = Rcarousel_prev;
    (void)p_Rcarousel_prev;
    GrRawFn_Rcarousel_set_loop p_Rcarousel_set_loop = Rcarousel_set_loop;
    (void)p_Rcarousel_set_loop;
    GrRawFn_Rcarousel_get_loop p_Rcarousel_get_loop = Rcarousel_get_loop;
    (void)p_Rcarousel_get_loop;
    GrRawFn_Rcarousel_set_autoplay p_Rcarousel_set_autoplay = Rcarousel_set_autoplay;
    (void)p_Rcarousel_set_autoplay;
    GrRawFn_Rcarousel_get_autoplay p_Rcarousel_get_autoplay = Rcarousel_get_autoplay;
    (void)p_Rcarousel_get_autoplay;
    GrRawFn_Rcarousel_set_indicators_visible p_Rcarousel_set_indicators_visible = Rcarousel_set_indicators_visible;
    (void)p_Rcarousel_set_indicators_visible;
    GrRawFn_Rcarousel_get_indicators_visible p_Rcarousel_get_indicators_visible = Rcarousel_get_indicators_visible;
    (void)p_Rcarousel_get_indicators_visible;
    GrRawFn_Rcarousel_set_arrows_visible p_Rcarousel_set_arrows_visible = Rcarousel_set_arrows_visible;
    (void)p_Rcarousel_set_arrows_visible;
    GrRawFn_Rcarousel_get_arrows_visible p_Rcarousel_get_arrows_visible = Rcarousel_get_arrows_visible;
    (void)p_Rcarousel_get_arrows_visible;
    GrRawFn_Rcarousel_set_orientation p_Rcarousel_set_orientation = Rcarousel_set_orientation;
    (void)p_Rcarousel_set_orientation;
    GrRawFn_Rcarousel_get_orientation p_Rcarousel_get_orientation = Rcarousel_get_orientation;
    (void)p_Rcarousel_get_orientation;
    GrRawFn_Rmap_view_create p_Rmap_view_create = Rmap_view_create;
    (void)p_Rmap_view_create;
    GrRawFn_Rmap_view_set_center p_Rmap_view_set_center = Rmap_view_set_center;
    (void)p_Rmap_view_set_center;
    GrRawFn_Rmap_view_get_center p_Rmap_view_get_center = Rmap_view_get_center;
    (void)p_Rmap_view_get_center;
    GrRawFn_Rmap_view_set_zoom p_Rmap_view_set_zoom = Rmap_view_set_zoom;
    (void)p_Rmap_view_set_zoom;
    GrRawFn_Rmap_view_get_zoom p_Rmap_view_get_zoom = Rmap_view_get_zoom;
    (void)p_Rmap_view_get_zoom;
    GrRawFn_Rmap_view_set_zoom_range p_Rmap_view_set_zoom_range = Rmap_view_set_zoom_range;
    (void)p_Rmap_view_set_zoom_range;
    GrRawFn_Rmap_view_get_zoom_range p_Rmap_view_get_zoom_range = Rmap_view_get_zoom_range;
    (void)p_Rmap_view_get_zoom_range;
    GrRawFn_Rmap_view_animate_to p_Rmap_view_animate_to = Rmap_view_animate_to;
    (void)p_Rmap_view_animate_to;
    GrRawFn_Rmap_view_screen_to_latlon p_Rmap_view_screen_to_latlon = Rmap_view_screen_to_latlon;
    (void)p_Rmap_view_screen_to_latlon;
    GrRawFn_Rmap_view_latlon_to_screen p_Rmap_view_latlon_to_screen = Rmap_view_latlon_to_screen;
    (void)p_Rmap_view_latlon_to_screen;
    GrRawFn_Rmap_view_set_tile p_Rmap_view_set_tile = Rmap_view_set_tile;
    (void)p_Rmap_view_set_tile;
    GrRawFn_Rmap_view_set_tile_data p_Rmap_view_set_tile_data = Rmap_view_set_tile_data;
    (void)p_Rmap_view_set_tile_data;
    GrRawFn_Rmap_view_set_tile_failed p_Rmap_view_set_tile_failed = Rmap_view_set_tile_failed;
    (void)p_Rmap_view_set_tile_failed;
    GrRawFn_Rmap_view_set_tile_path p_Rmap_view_set_tile_path = Rmap_view_set_tile_path;
    (void)p_Rmap_view_set_tile_path;
    GrRawFn_Rmap_view_get_tile_path p_Rmap_view_get_tile_path = Rmap_view_get_tile_path;
    (void)p_Rmap_view_get_tile_path;
    GrRawFn_Rmap_view_set_tile_size p_Rmap_view_set_tile_size = Rmap_view_set_tile_size;
    (void)p_Rmap_view_set_tile_size;
    GrRawFn_Rmap_view_get_tile_size p_Rmap_view_get_tile_size = Rmap_view_get_tile_size;
    (void)p_Rmap_view_get_tile_size;
    GrRawFn_Rmap_view_set_cache_size p_Rmap_view_set_cache_size = Rmap_view_set_cache_size;
    (void)p_Rmap_view_set_cache_size;
    GrRawFn_Rmap_view_get_cache_usage p_Rmap_view_get_cache_usage = Rmap_view_get_cache_usage;
    (void)p_Rmap_view_get_cache_usage;
    GrRawFn_Rmap_view_clear_tiles p_Rmap_view_clear_tiles = Rmap_view_clear_tiles;
    (void)p_Rmap_view_clear_tiles;
    GrRawFn_Rmap_view_get_tile_state p_Rmap_view_get_tile_state = Rmap_view_get_tile_state;
    (void)p_Rmap_view_get_tile_state;
    GrRawFn_Rmap_view_add_marker p_Rmap_view_add_marker = Rmap_view_add_marker;
    (void)p_Rmap_view_add_marker;
    GrRawFn_Rmap_view_remove_marker p_Rmap_view_remove_marker = Rmap_view_remove_marker;
    (void)p_Rmap_view_remove_marker;
    GrRawFn_Rmap_view_clear_markers p_Rmap_view_clear_markers = Rmap_view_clear_markers;
    (void)p_Rmap_view_clear_markers;
    GrRawFn_Rmap_view_get_marker_count p_Rmap_view_get_marker_count = Rmap_view_get_marker_count;
    (void)p_Rmap_view_get_marker_count;
    GrRawFn_Rmap_view_set_marker_position p_Rmap_view_set_marker_position = Rmap_view_set_marker_position;
    (void)p_Rmap_view_set_marker_position;
    GrRawFn_Rmap_view_set_marker_label p_Rmap_view_set_marker_label = Rmap_view_set_marker_label;
    (void)p_Rmap_view_set_marker_label;
    GrRawFn_Rmap_view_set_marker_color p_Rmap_view_set_marker_color = Rmap_view_set_marker_color;
    (void)p_Rmap_view_set_marker_color;
    GrRawFn_Rmap_view_set_attribution p_Rmap_view_set_attribution = Rmap_view_set_attribution;
    (void)p_Rmap_view_set_attribution;
    GrRawFn_Rmap_view_get_attribution p_Rmap_view_get_attribution = Rmap_view_get_attribution;
    (void)p_Rmap_view_get_attribution;
    GrRawFn_Rpdf_document_create p_Rpdf_document_create = Rpdf_document_create;
    (void)p_Rpdf_document_create;
    GrRawFn_Rpdf_document_delete p_Rpdf_document_delete = Rpdf_document_delete;
    (void)p_Rpdf_document_delete;
    GrRawFn_Rpdf_document_set_title p_Rpdf_document_set_title = Rpdf_document_set_title;
    (void)p_Rpdf_document_set_title;
    GrRawFn_Rpdf_document_set_author p_Rpdf_document_set_author = Rpdf_document_set_author;
    (void)p_Rpdf_document_set_author;
    GrRawFn_Rpdf_document_set_subject p_Rpdf_document_set_subject = Rpdf_document_set_subject;
    (void)p_Rpdf_document_set_subject;
    GrRawFn_Rpdf_document_add_page p_Rpdf_document_add_page = Rpdf_document_add_page;
    (void)p_Rpdf_document_add_page;
    GrRawFn_Rpdf_document_get_page_count p_Rpdf_document_get_page_count = Rpdf_document_get_page_count;
    (void)p_Rpdf_document_get_page_count;
    GrRawFn_Rpdf_document_set_fill_color p_Rpdf_document_set_fill_color = Rpdf_document_set_fill_color;
    (void)p_Rpdf_document_set_fill_color;
    GrRawFn_Rpdf_document_set_stroke_color p_Rpdf_document_set_stroke_color = Rpdf_document_set_stroke_color;
    (void)p_Rpdf_document_set_stroke_color;
    GrRawFn_Rpdf_document_set_line_width p_Rpdf_document_set_line_width = Rpdf_document_set_line_width;
    (void)p_Rpdf_document_set_line_width;
    GrRawFn_Rpdf_document_draw_rect p_Rpdf_document_draw_rect = Rpdf_document_draw_rect;
    (void)p_Rpdf_document_draw_rect;
    GrRawFn_Rpdf_document_draw_ellipse p_Rpdf_document_draw_ellipse = Rpdf_document_draw_ellipse;
    (void)p_Rpdf_document_draw_ellipse;
    GrRawFn_Rpdf_document_draw_line p_Rpdf_document_draw_line = Rpdf_document_draw_line;
    (void)p_Rpdf_document_draw_line;
    GrRawFn_Rpdf_document_add_font p_Rpdf_document_add_font = Rpdf_document_add_font;
    (void)p_Rpdf_document_add_font;
    GrRawFn_Rpdf_document_add_font_from_file p_Rpdf_document_add_font_from_file = Rpdf_document_add_font_from_file;
    (void)p_Rpdf_document_add_font_from_file;
    GrRawFn_Rpdf_document_set_font p_Rpdf_document_set_font = Rpdf_document_set_font;
    (void)p_Rpdf_document_set_font;
    GrRawFn_Rpdf_document_get_line_height p_Rpdf_document_get_line_height = Rpdf_document_get_line_height;
    (void)p_Rpdf_document_get_line_height;
    GrRawFn_Rpdf_document_measure_text p_Rpdf_document_measure_text = Rpdf_document_measure_text;
    (void)p_Rpdf_document_measure_text;
    GrRawFn_Rpdf_document_draw_text p_Rpdf_document_draw_text = Rpdf_document_draw_text;
    (void)p_Rpdf_document_draw_text;
    GrRawFn_Rpdf_document_draw_paragraph p_Rpdf_document_draw_paragraph = Rpdf_document_draw_paragraph;
    (void)p_Rpdf_document_draw_paragraph;
    GrRawFn_Rpdf_document_draw_image p_Rpdf_document_draw_image = Rpdf_document_draw_image;
    (void)p_Rpdf_document_draw_image;
    GrRawFn_Rpdf_document_draw_window p_Rpdf_document_draw_window = Rpdf_document_draw_window;
    (void)p_Rpdf_document_draw_window;
    GrRawFn_Rpdf_document_save p_Rpdf_document_save = Rpdf_document_save;
    (void)p_Rpdf_document_save;
    GrRawFn_Rpdf_document_save_memory p_Rpdf_document_save_memory = Rpdf_document_save_memory;
    (void)p_Rpdf_document_save_memory;
    GrRawFn_Rtext_editor_create p_Rtext_editor_create = Rtext_editor_create;
    (void)p_Rtext_editor_create;
    GrRawFn_Rtext_editor_set_text p_Rtext_editor_set_text = Rtext_editor_set_text;
    (void)p_Rtext_editor_set_text;
    GrRawFn_Rtext_editor_get_text p_Rtext_editor_get_text = Rtext_editor_get_text;
    (void)p_Rtext_editor_get_text;
    GrRawFn_Rtext_editor_get_length p_Rtext_editor_get_length = Rtext_editor_get_length;
    (void)p_Rtext_editor_get_length;
    GrRawFn_Rtext_editor_get_line_count p_Rtext_editor_get_line_count = Rtext_editor_get_line_count;
    (void)p_Rtext_editor_get_line_count;
    GrRawFn_Rtext_editor_get_line p_Rtext_editor_get_line = Rtext_editor_get_line;
    (void)p_Rtext_editor_get_line;
    GrRawFn_Rtext_editor_insert_text p_Rtext_editor_insert_text = Rtext_editor_insert_text;
    (void)p_Rtext_editor_insert_text;
    GrRawFn_Rtext_editor_set_cursor p_Rtext_editor_set_cursor = Rtext_editor_set_cursor;
    (void)p_Rtext_editor_set_cursor;
    GrRawFn_Rtext_editor_get_cursor p_Rtext_editor_get_cursor = Rtext_editor_get_cursor;
    (void)p_Rtext_editor_get_cursor;
    GrRawFn_Rtext_editor_select p_Rtext_editor_select = Rtext_editor_select;
    (void)p_Rtext_editor_select;
    GrRawFn_Rtext_editor_select_all p_Rtext_editor_select_all = Rtext_editor_select_all;
    (void)p_Rtext_editor_select_all;
    GrRawFn_Rtext_editor_get_selection p_Rtext_editor_get_selection = Rtext_editor_get_selection;
    (void)p_Rtext_editor_get_selection;
    GrRawFn_Rtext_editor_get_selected_text p_Rtext_editor_get_selected_text = Rtext_editor_get_selected_text;
    (void)p_Rtext_editor_get_selected_text;
    GrRawFn_Rtext_editor_scroll_to_line p_Rtext_editor_scroll_to_line = Rtext_editor_scroll_to_line;
    (void)p_Rtext_editor_scroll_to_line;
    GrRawFn_Rtext_editor_undo p_Rtext_editor_undo = Rtext_editor_undo;
    (void)p_Rtext_editor_undo;
    GrRawFn_Rtext_editor_redo p_Rtext_editor_redo = Rtext_editor_redo;
    (void)p_Rtext_editor_redo;
    GrRawFn_Rtext_editor_can_undo p_Rtext_editor_can_undo = Rtext_editor_can_undo;
    (void)p_Rtext_editor_can_undo;
    GrRawFn_Rtext_editor_can_redo p_Rtext_editor_can_redo = Rtext_editor_can_redo;
    (void)p_Rtext_editor_can_redo;
    GrRawFn_Rtext_editor_set_read_only p_Rtext_editor_set_read_only = Rtext_editor_set_read_only;
    (void)p_Rtext_editor_set_read_only;
    GrRawFn_Rtext_editor_set_word_wrap p_Rtext_editor_set_word_wrap = Rtext_editor_set_word_wrap;
    (void)p_Rtext_editor_set_word_wrap;
    GrRawFn_Rtext_editor_set_line_numbers p_Rtext_editor_set_line_numbers = Rtext_editor_set_line_numbers;
    (void)p_Rtext_editor_set_line_numbers;
    GrRawFn_Rtext_editor_set_tab_size p_Rtext_editor_set_tab_size = Rtext_editor_set_tab_size;
    (void)p_Rtext_editor_set_tab_size;
    GrRawFn_Rtext_editor_set_tab_inserts_spaces p_Rtext_editor_set_tab_inserts_spaces = Rtext_editor_set_tab_inserts_spaces;
    (void)p_Rtext_editor_set_tab_inserts_spaces;
    GrRawFn_Rtext_editor_set_syntax p_Rtext_editor_set_syntax = Rtext_editor_set_syntax;
    (void)p_Rtext_editor_set_syntax;
    GrRawFn_Rtext_editor_set_font p_Rtext_editor_set_font = Rtext_editor_set_font;
    (void)p_Rtext_editor_set_font;
    GrRawFn_Rtext_editor_set_placeholder p_Rtext_editor_set_placeholder = Rtext_editor_set_placeholder;
    (void)p_Rtext_editor_set_placeholder;
    GrRawFn_Rtext_editor_set_zoom p_Rtext_editor_set_zoom = Rtext_editor_set_zoom;
    (void)p_Rtext_editor_set_zoom;
    GrRawFn_Rtext_editor_get_zoom p_Rtext_editor_get_zoom = Rtext_editor_get_zoom;
    (void)p_Rtext_editor_get_zoom;
    GrRawFn_Rtext_editor_set_zoomable p_Rtext_editor_set_zoomable = Rtext_editor_set_zoomable;
    (void)p_Rtext_editor_set_zoomable;
    GrRawFn_Rlanguage_get_count p_Rlanguage_get_count = Rlanguage_get_count;
    (void)p_Rlanguage_get_count;
    GrRawFn_Rlanguage_get_name p_Rlanguage_get_name = Rlanguage_get_name;
    (void)p_Rlanguage_get_name;
    GrRawFn_Rlanguage_for_file p_Rlanguage_for_file = Rlanguage_for_file;
    (void)p_Rlanguage_for_file;
    GrRawFn_Rtext_editor_set_language p_Rtext_editor_set_language = Rtext_editor_set_language;
    (void)p_Rtext_editor_set_language;
    GrRawFn_Rtext_editor_get_language p_Rtext_editor_get_language = Rtext_editor_get_language;
    (void)p_Rtext_editor_get_language;
    GrRawFn_Rtext_editor_set_markdown p_Rtext_editor_set_markdown = Rtext_editor_set_markdown;
    (void)p_Rtext_editor_set_markdown;
    GrRawFn_Rtext_editor_get_markdown p_Rtext_editor_get_markdown = Rtext_editor_get_markdown;
    (void)p_Rtext_editor_get_markdown;
    GrRawFn_Rtext_editor_get_token p_Rtext_editor_get_token = Rtext_editor_get_token;
    (void)p_Rtext_editor_get_token;
    GrRawFn_Rtext_editor_set_completion p_Rtext_editor_set_completion = Rtext_editor_set_completion;
    (void)p_Rtext_editor_set_completion;
    GrRawFn_Rtext_editor_show_completions p_Rtext_editor_show_completions = Rtext_editor_show_completions;
    (void)p_Rtext_editor_show_completions;
    GrRawFn_Rtext_editor_is_completing p_Rtext_editor_is_completing = Rtext_editor_is_completing;
    (void)p_Rtext_editor_is_completing;
    GrRawFn_Rtext_editor_add_completion p_Rtext_editor_add_completion = Rtext_editor_add_completion;
    (void)p_Rtext_editor_add_completion;
    GrRawFn_Rtext_editor_add_completion_insert p_Rtext_editor_add_completion_insert = Rtext_editor_add_completion_insert;
    (void)p_Rtext_editor_add_completion_insert;
    GrRawFn_Rtext_editor_set_completion_words p_Rtext_editor_set_completion_words = Rtext_editor_set_completion_words;
    (void)p_Rtext_editor_set_completion_words;
    GrRawFn_Rtext_editor_set_auto_pairs p_Rtext_editor_set_auto_pairs = Rtext_editor_set_auto_pairs;
    (void)p_Rtext_editor_set_auto_pairs;
    GrRawFn_Rtext_editor_add_marker p_Rtext_editor_add_marker = Rtext_editor_add_marker;
    (void)p_Rtext_editor_add_marker;
    GrRawFn_Rtext_editor_clear_markers p_Rtext_editor_clear_markers = Rtext_editor_clear_markers;
    (void)p_Rtext_editor_clear_markers;
    GrRawFn_Rtext_editor_get_marker_count p_Rtext_editor_get_marker_count = Rtext_editor_get_marker_count;
    (void)p_Rtext_editor_get_marker_count;
    GrRawFn_Rtheme_set_token_color p_Rtheme_set_token_color = Rtheme_set_token_color;
    (void)p_Rtheme_set_token_color;
    GrRawFn_Rtheme_get_token_color p_Rtheme_get_token_color = Rtheme_get_token_color;
    (void)p_Rtheme_get_token_color;
    GrRawFn_Rtheme_clear_token_colors p_Rtheme_clear_token_colors = Rtheme_clear_token_colors;
    (void)p_Rtheme_clear_token_colors;
    GrRawFn_Rheader_bar_create p_Rheader_bar_create = Rheader_bar_create;
    (void)p_Rheader_bar_create;
    GrRawFn_Rheader_bar_set_title p_Rheader_bar_set_title = Rheader_bar_set_title;
    (void)p_Rheader_bar_set_title;
    GrRawFn_Rheader_bar_set_buttons p_Rheader_bar_set_buttons = Rheader_bar_set_buttons;
    (void)p_Rheader_bar_set_buttons;
    GrRawFn_Rheader_bar_set_button_side p_Rheader_bar_set_button_side = Rheader_bar_set_button_side;
    (void)p_Rheader_bar_set_button_side;
    GrRawFn_Rheader_bar_set_title_align p_Rheader_bar_set_title_align = Rheader_bar_set_title_align;
    (void)p_Rheader_bar_set_title_align;
    GrRawFn_Rheader_bar_set_title_notch p_Rheader_bar_set_title_notch = Rheader_bar_set_title_notch;
    (void)p_Rheader_bar_set_title_notch;
    GrRawFn_Rheader_bar_set_background p_Rheader_bar_set_background = Rheader_bar_set_background;
    (void)p_Rheader_bar_set_background;
    GrRawFn_Rdock_area_create p_Rdock_area_create = Rdock_area_create;
    (void)p_Rdock_area_create;
    GrRawFn_Rdock_area_add_panel p_Rdock_area_add_panel = Rdock_area_add_panel;
    (void)p_Rdock_area_add_panel;
    GrRawFn_Rdock_area_move_panel p_Rdock_area_move_panel = Rdock_area_move_panel;
    (void)p_Rdock_area_move_panel;
    GrRawFn_Rdock_area_close_panel p_Rdock_area_close_panel = Rdock_area_close_panel;
    (void)p_Rdock_area_close_panel;
    GrRawFn_Rdock_area_set_panel_title p_Rdock_area_set_panel_title = Rdock_area_set_panel_title;
    (void)p_Rdock_area_set_panel_title;
    GrRawFn_Rdock_area_set_panel_icon p_Rdock_area_set_panel_icon = Rdock_area_set_panel_icon;
    (void)p_Rdock_area_set_panel_icon;
    GrRawFn_Rdock_area_set_panel_closable p_Rdock_area_set_panel_closable = Rdock_area_set_panel_closable;
    (void)p_Rdock_area_set_panel_closable;
    GrRawFn_Rdock_area_hide_panel p_Rdock_area_hide_panel = Rdock_area_hide_panel;
    (void)p_Rdock_area_hide_panel;
    GrRawFn_Rdock_area_open_panel p_Rdock_area_open_panel = Rdock_area_open_panel;
    (void)p_Rdock_area_open_panel;
    GrRawFn_Rdock_area_is_panel_open p_Rdock_area_is_panel_open = Rdock_area_is_panel_open;
    (void)p_Rdock_area_is_panel_open;
    GrRawFn_Rdock_area_set_close_hides p_Rdock_area_set_close_hides = Rdock_area_set_close_hides;
    (void)p_Rdock_area_set_close_hides;
    GrRawFn_Rdock_area_show_panel p_Rdock_area_show_panel = Rdock_area_show_panel;
    (void)p_Rdock_area_show_panel;
    GrRawFn_Rdock_area_is_panel_shown p_Rdock_area_is_panel_shown = Rdock_area_is_panel_shown;
    (void)p_Rdock_area_is_panel_shown;
    GrRawFn_Rdock_area_set_movable p_Rdock_area_set_movable = Rdock_area_set_movable;
    (void)p_Rdock_area_set_movable;
    GrRawFn_Rdock_area_save_layout p_Rdock_area_save_layout = Rdock_area_save_layout;
    (void)p_Rdock_area_save_layout;
    GrRawFn_Rdock_area_load_layout p_Rdock_area_load_layout = Rdock_area_load_layout;
    (void)p_Rdock_area_load_layout;
    GrRawFn_Rdock_area_set_tearable p_Rdock_area_set_tearable = Rdock_area_set_tearable;
    (void)p_Rdock_area_set_tearable;
    GrRawFn_Rdock_area_is_tearable p_Rdock_area_is_tearable = Rdock_area_is_tearable;
    (void)p_Rdock_area_is_tearable;
    GrRawFn_Rdock_area_set_float_mode p_Rdock_area_set_float_mode = Rdock_area_set_float_mode;
    (void)p_Rdock_area_set_float_mode;
    GrRawFn_Rdock_area_float_panel p_Rdock_area_float_panel = Rdock_area_float_panel;
    (void)p_Rdock_area_float_panel;
    GrRawFn_Rdock_area_dock_panel p_Rdock_area_dock_panel = Rdock_area_dock_panel;
    (void)p_Rdock_area_dock_panel;
    GrRawFn_Rdock_area_get_panel_window p_Rdock_area_get_panel_window = Rdock_area_get_panel_window;
    (void)p_Rdock_area_get_panel_window;
    GrRawFn_Risland_create p_Risland_create = Risland_create;
    (void)p_Risland_create;
    GrRawFn_Risland_set_expanded p_Risland_set_expanded = Risland_set_expanded;
    (void)p_Risland_set_expanded;
    GrRawFn_Risland_is_expanded p_Risland_is_expanded = Risland_is_expanded;
    (void)p_Risland_is_expanded;
    GrRawFn_Risland_expand_for p_Risland_expand_for = Risland_expand_for;
    (void)p_Risland_expand_for;
    GrRawFn_Risland_set_expand_on_hover p_Risland_set_expand_on_hover = Risland_set_expand_on_hover;
    (void)p_Risland_set_expand_on_hover;
    GrRawFn_Risland_set_expand_on_click p_Risland_set_expand_on_click = Risland_set_expand_on_click;
    (void)p_Risland_set_expand_on_click;
    GrRawFn_Risland_set_attached p_Risland_set_attached = Risland_set_attached;
    (void)p_Risland_set_attached;
    GrRawFn_Risland_set_notch p_Risland_set_notch = Risland_set_notch;
    (void)p_Risland_set_notch;
    GrRawFn_Risland_get_notch p_Risland_get_notch = Risland_get_notch;
    (void)p_Risland_get_notch;
    GrRawFn_Risland_is_in_notch p_Risland_is_in_notch = Risland_is_in_notch;
    (void)p_Risland_is_in_notch;
    GrRawFn_Rwindow_set_island p_Rwindow_set_island = Rwindow_set_island;
    (void)p_Rwindow_set_island;
    GrRawFn_Rwindow_get_island p_Rwindow_get_island = Rwindow_get_island;
    (void)p_Rwindow_get_island;
    GrRawFn_Rwindow_set_taskbar_progress p_Rwindow_set_taskbar_progress = Rwindow_set_taskbar_progress;
    (void)p_Rwindow_set_taskbar_progress;
    GrRawFn_Rwindow_request_attention p_Rwindow_request_attention = Rwindow_request_attention;
    (void)p_Rwindow_request_attention;
    GrRawFn_Rtaskbar_set_badge p_Rtaskbar_set_badge = Rtaskbar_set_badge;
    (void)p_Rtaskbar_set_badge;
    GrRawFn_Rtaskbar_set_menu p_Rtaskbar_set_menu = Rtaskbar_set_menu;
    (void)p_Rtaskbar_set_menu;
    GrRawFn_Rtray_is_supported p_Rtray_is_supported = Rtray_is_supported;
    (void)p_Rtray_is_supported;
    GrRawFn_Rtray_create p_Rtray_create = Rtray_create;
    (void)p_Rtray_create;
    GrRawFn_Rtray_destroy p_Rtray_destroy = Rtray_destroy;
    (void)p_Rtray_destroy;
    GrRawFn_Rtray_is_valid p_Rtray_is_valid = Rtray_is_valid;
    (void)p_Rtray_is_valid;
    GrRawFn_Rtray_set_icon p_Rtray_set_icon = Rtray_set_icon;
    (void)p_Rtray_set_icon;
    GrRawFn_Rtray_set_tooltip p_Rtray_set_tooltip = Rtray_set_tooltip;
    (void)p_Rtray_set_tooltip;
    GrRawFn_Rtray_set_menu p_Rtray_set_menu = Rtray_set_menu;
    (void)p_Rtray_set_menu;
    GrRawFn_Rtray_set_title p_Rtray_set_title = Rtray_set_title;
    (void)p_Rtray_set_title;
    GrRawFn_Rtray_get_rect p_Rtray_get_rect = Rtray_get_rect;
    (void)p_Rtray_get_rect;
    GrRawFn_Rcolor_picker_create p_Rcolor_picker_create = Rcolor_picker_create;
    (void)p_Rcolor_picker_create;
    GrRawFn_Rcolor_picker_set_color p_Rcolor_picker_set_color = Rcolor_picker_set_color;
    (void)p_Rcolor_picker_set_color;
    GrRawFn_Rcolor_picker_get_color p_Rcolor_picker_get_color = Rcolor_picker_get_color;
    (void)p_Rcolor_picker_get_color;
    GrRawFn_Rcolor_picker_set_hsv p_Rcolor_picker_set_hsv = Rcolor_picker_set_hsv;
    (void)p_Rcolor_picker_set_hsv;
    GrRawFn_Rcolor_picker_get_hsv p_Rcolor_picker_get_hsv = Rcolor_picker_get_hsv;
    (void)p_Rcolor_picker_get_hsv;
    GrRawFn_Rcolor_picker_set_hex p_Rcolor_picker_set_hex = Rcolor_picker_set_hex;
    (void)p_Rcolor_picker_set_hex;
    GrRawFn_Rcolor_picker_get_hex p_Rcolor_picker_get_hex = Rcolor_picker_get_hex;
    (void)p_Rcolor_picker_get_hex;
    GrRawFn_Rcolor_picker_set_alpha_enabled p_Rcolor_picker_set_alpha_enabled = Rcolor_picker_set_alpha_enabled;
    (void)p_Rcolor_picker_set_alpha_enabled;
    GrRawFn_Rcolor_picker_set_previous_color p_Rcolor_picker_set_previous_color = Rcolor_picker_set_previous_color;
    (void)p_Rcolor_picker_set_previous_color;
    GrRawFn_Rcolor_picker_add_swatch p_Rcolor_picker_add_swatch = Rcolor_picker_add_swatch;
    (void)p_Rcolor_picker_add_swatch;
    GrRawFn_Rcolor_picker_clear_swatches p_Rcolor_picker_clear_swatches = Rcolor_picker_clear_swatches;
    (void)p_Rcolor_picker_clear_swatches;
    GrRawFn_Rcolor_picker_get_swatch_count p_Rcolor_picker_get_swatch_count = Rcolor_picker_get_swatch_count;
    (void)p_Rcolor_picker_get_swatch_count;
    GrRawFn_Rcolor_picker_set_popup p_Rcolor_picker_set_popup = Rcolor_picker_set_popup;
    (void)p_Rcolor_picker_set_popup;
    GrRawFn_Rcolor_picker_set_compact p_Rcolor_picker_set_compact = Rcolor_picker_set_compact;
    (void)p_Rcolor_picker_set_compact;
    GrRawFn_Rcolor_rgb_to_hsv p_Rcolor_rgb_to_hsv = Rcolor_rgb_to_hsv;
    (void)p_Rcolor_rgb_to_hsv;
    GrRawFn_Rcolor_hsv_to_rgb p_Rcolor_hsv_to_rgb = Rcolor_hsv_to_rgb;
    (void)p_Rcolor_hsv_to_rgb;
    GrRawFn_Rtimeline_create p_Rtimeline_create = Rtimeline_create;
    (void)p_Rtimeline_create;
    GrRawFn_Rtimeline_set_duration p_Rtimeline_set_duration = Rtimeline_set_duration;
    (void)p_Rtimeline_set_duration;
    GrRawFn_Rtimeline_get_duration p_Rtimeline_get_duration = Rtimeline_get_duration;
    (void)p_Rtimeline_get_duration;
    GrRawFn_Rtimeline_set_time p_Rtimeline_set_time = Rtimeline_set_time;
    (void)p_Rtimeline_set_time;
    GrRawFn_Rtimeline_get_time p_Rtimeline_get_time = Rtimeline_get_time;
    (void)p_Rtimeline_get_time;
    GrRawFn_Rtimeline_set_frame_rate p_Rtimeline_set_frame_rate = Rtimeline_set_frame_rate;
    (void)p_Rtimeline_set_frame_rate;
    GrRawFn_Rtimeline_get_frame_rate p_Rtimeline_get_frame_rate = Rtimeline_get_frame_rate;
    (void)p_Rtimeline_get_frame_rate;
    GrRawFn_Rtimeline_set_snapping p_Rtimeline_set_snapping = Rtimeline_set_snapping;
    (void)p_Rtimeline_set_snapping;
    GrRawFn_Rtimeline_set_view p_Rtimeline_set_view = Rtimeline_set_view;
    (void)p_Rtimeline_set_view;
    GrRawFn_Rtimeline_get_view p_Rtimeline_get_view = Rtimeline_get_view;
    (void)p_Rtimeline_get_view;
    GrRawFn_Rtimeline_set_playing p_Rtimeline_set_playing = Rtimeline_set_playing;
    (void)p_Rtimeline_set_playing;
    GrRawFn_Rtimeline_is_playing p_Rtimeline_is_playing = Rtimeline_is_playing;
    (void)p_Rtimeline_is_playing;
    GrRawFn_Rtimeline_set_loop p_Rtimeline_set_loop = Rtimeline_set_loop;
    (void)p_Rtimeline_set_loop;
    GrRawFn_Rtimeline_set_header_width p_Rtimeline_set_header_width = Rtimeline_set_header_width;
    (void)p_Rtimeline_set_header_width;
    GrRawFn_Rtimeline_get_header_width p_Rtimeline_get_header_width = Rtimeline_get_header_width;
    (void)p_Rtimeline_get_header_width;
    GrRawFn_Rtimeline_set_ruler_height p_Rtimeline_set_ruler_height = Rtimeline_set_ruler_height;
    (void)p_Rtimeline_set_ruler_height;
    GrRawFn_Rtimeline_get_ruler_height p_Rtimeline_get_ruler_height = Rtimeline_get_ruler_height;
    (void)p_Rtimeline_get_ruler_height;
    GrRawFn_Rtimeline_set_default_track_height p_Rtimeline_set_default_track_height = Rtimeline_set_default_track_height;
    (void)p_Rtimeline_set_default_track_height;
    GrRawFn_Rtimeline_get_default_track_height p_Rtimeline_get_default_track_height = Rtimeline_get_default_track_height;
    (void)p_Rtimeline_get_default_track_height;
    GrRawFn_Rtimeline_add_track p_Rtimeline_add_track = Rtimeline_add_track;
    (void)p_Rtimeline_add_track;
    GrRawFn_Rtimeline_remove_track p_Rtimeline_remove_track = Rtimeline_remove_track;
    (void)p_Rtimeline_remove_track;
    GrRawFn_Rtimeline_get_track_count p_Rtimeline_get_track_count = Rtimeline_get_track_count;
    (void)p_Rtimeline_get_track_count;
    GrRawFn_Rtimeline_get_track p_Rtimeline_get_track = Rtimeline_get_track;
    (void)p_Rtimeline_get_track;
    GrRawFn_Rtimeline_set_track_name p_Rtimeline_set_track_name = Rtimeline_set_track_name;
    (void)p_Rtimeline_set_track_name;
    GrRawFn_Rtimeline_get_track_name p_Rtimeline_get_track_name = Rtimeline_get_track_name;
    (void)p_Rtimeline_get_track_name;
    GrRawFn_Rtimeline_set_track_color p_Rtimeline_set_track_color = Rtimeline_set_track_color;
    (void)p_Rtimeline_set_track_color;
    GrRawFn_Rtimeline_set_track_height p_Rtimeline_set_track_height = Rtimeline_set_track_height;
    (void)p_Rtimeline_set_track_height;
    GrRawFn_Rtimeline_set_track_locked p_Rtimeline_set_track_locked = Rtimeline_set_track_locked;
    (void)p_Rtimeline_set_track_locked;
    GrRawFn_Rtimeline_set_track_muted p_Rtimeline_set_track_muted = Rtimeline_set_track_muted;
    (void)p_Rtimeline_set_track_muted;
    GrRawFn_Rtimeline_set_track_style p_Rtimeline_set_track_style = Rtimeline_set_track_style;
    (void)p_Rtimeline_set_track_style;
    GrRawFn_Rtimeline_is_track_muted p_Rtimeline_is_track_muted = Rtimeline_is_track_muted;
    (void)p_Rtimeline_is_track_muted;
    GrRawFn_Rtimeline_add_clip p_Rtimeline_add_clip = Rtimeline_add_clip;
    (void)p_Rtimeline_add_clip;
    GrRawFn_Rtimeline_add_key p_Rtimeline_add_key = Rtimeline_add_key;
    (void)p_Rtimeline_add_key;
    GrRawFn_Rtimeline_add_marker p_Rtimeline_add_marker = Rtimeline_add_marker;
    (void)p_Rtimeline_add_marker;
    GrRawFn_Rtimeline_remove_item p_Rtimeline_remove_item = Rtimeline_remove_item;
    (void)p_Rtimeline_remove_item;
    GrRawFn_Rtimeline_clear p_Rtimeline_clear = Rtimeline_clear;
    (void)p_Rtimeline_clear;
    GrRawFn_Rtimeline_get_item_type p_Rtimeline_get_item_type = Rtimeline_get_item_type;
    (void)p_Rtimeline_get_item_type;
    GrRawFn_Rtimeline_get_item_track p_Rtimeline_get_item_track = Rtimeline_get_item_track;
    (void)p_Rtimeline_get_item_track;
    GrRawFn_Rtimeline_get_item_start p_Rtimeline_get_item_start = Rtimeline_get_item_start;
    (void)p_Rtimeline_get_item_start;
    GrRawFn_Rtimeline_get_item_length p_Rtimeline_get_item_length = Rtimeline_get_item_length;
    (void)p_Rtimeline_get_item_length;
    GrRawFn_Rtimeline_set_item p_Rtimeline_set_item = Rtimeline_set_item;
    (void)p_Rtimeline_set_item;
    GrRawFn_Rtimeline_set_item_label p_Rtimeline_set_item_label = Rtimeline_set_item_label;
    (void)p_Rtimeline_set_item_label;
    GrRawFn_Rtimeline_get_item_label p_Rtimeline_get_item_label = Rtimeline_get_item_label;
    (void)p_Rtimeline_get_item_label;
    GrRawFn_Rtimeline_set_item_color p_Rtimeline_set_item_color = Rtimeline_set_item_color;
    (void)p_Rtimeline_set_item_color;
    GrRawFn_Rtimeline_set_item_style p_Rtimeline_set_item_style = Rtimeline_set_item_style;
    (void)p_Rtimeline_set_item_style;
    GrRawFn_Rtimeline_set_preset p_Rtimeline_set_preset = Rtimeline_set_preset;
    (void)p_Rtimeline_set_preset;
    GrRawFn_Rtimeline_get_preset p_Rtimeline_get_preset = Rtimeline_get_preset;
    (void)p_Rtimeline_get_preset;
    GrRawFn_Rtimeline_get_item_count p_Rtimeline_get_item_count = Rtimeline_get_item_count;
    (void)p_Rtimeline_get_item_count;
    GrRawFn_Rtimeline_get_item p_Rtimeline_get_item = Rtimeline_get_item;
    (void)p_Rtimeline_get_item;
    GrRawFn_Rtimeline_select p_Rtimeline_select = Rtimeline_select;
    (void)p_Rtimeline_select;
    GrRawFn_Rtimeline_clear_selection p_Rtimeline_clear_selection = Rtimeline_clear_selection;
    (void)p_Rtimeline_clear_selection;
    GrRawFn_Rtimeline_is_selected p_Rtimeline_is_selected = Rtimeline_is_selected;
    (void)p_Rtimeline_is_selected;
    GrRawFn_Rtimeline_get_selection_count p_Rtimeline_get_selection_count = Rtimeline_get_selection_count;
    (void)p_Rtimeline_get_selection_count;
    GrRawFn_Rtimeline_get_selected p_Rtimeline_get_selected = Rtimeline_get_selected;
    (void)p_Rtimeline_get_selected;
    GrRawFn_Rnode_graph_create p_Rnode_graph_create = Rnode_graph_create;
    (void)p_Rnode_graph_create;
    GrRawFn_Rnode_graph_add_node p_Rnode_graph_add_node = Rnode_graph_add_node;
    (void)p_Rnode_graph_add_node;
    GrRawFn_Rnode_graph_remove_node p_Rnode_graph_remove_node = Rnode_graph_remove_node;
    (void)p_Rnode_graph_remove_node;
    GrRawFn_Rnode_graph_clear p_Rnode_graph_clear = Rnode_graph_clear;
    (void)p_Rnode_graph_clear;
    GrRawFn_Rnode_graph_get_node_count p_Rnode_graph_get_node_count = Rnode_graph_get_node_count;
    (void)p_Rnode_graph_get_node_count;
    GrRawFn_Rnode_graph_get_node p_Rnode_graph_get_node = Rnode_graph_get_node;
    (void)p_Rnode_graph_get_node;
    GrRawFn_Rnode_graph_set_node_title p_Rnode_graph_set_node_title = Rnode_graph_set_node_title;
    (void)p_Rnode_graph_set_node_title;
    GrRawFn_Rnode_graph_get_node_title p_Rnode_graph_get_node_title = Rnode_graph_get_node_title;
    (void)p_Rnode_graph_get_node_title;
    GrRawFn_Rnode_graph_set_node_position p_Rnode_graph_set_node_position = Rnode_graph_set_node_position;
    (void)p_Rnode_graph_set_node_position;
    GrRawFn_Rnode_graph_get_node_position p_Rnode_graph_get_node_position = Rnode_graph_get_node_position;
    (void)p_Rnode_graph_get_node_position;
    GrRawFn_Rnode_graph_get_node_size p_Rnode_graph_get_node_size = Rnode_graph_get_node_size;
    (void)p_Rnode_graph_get_node_size;
    GrRawFn_Rnode_graph_set_node_color p_Rnode_graph_set_node_color = Rnode_graph_set_node_color;
    (void)p_Rnode_graph_set_node_color;
    GrRawFn_Rnode_graph_set_node_style p_Rnode_graph_set_node_style = Rnode_graph_set_node_style;
    (void)p_Rnode_graph_set_node_style;
    GrRawFn_Rnode_graph_set_node_content p_Rnode_graph_set_node_content = Rnode_graph_set_node_content;
    (void)p_Rnode_graph_set_node_content;
    GrRawFn_Rnode_graph_get_node_content p_Rnode_graph_get_node_content = Rnode_graph_get_node_content;
    (void)p_Rnode_graph_get_node_content;
    GrRawFn_Rnode_graph_set_node_name p_Rnode_graph_set_node_name = Rnode_graph_set_node_name;
    (void)p_Rnode_graph_set_node_name;
    GrRawFn_Rnode_graph_get_node_name p_Rnode_graph_get_node_name = Rnode_graph_get_node_name;
    (void)p_Rnode_graph_get_node_name;
    GrRawFn_Rnode_graph_find_node p_Rnode_graph_find_node = Rnode_graph_find_node;
    (void)p_Rnode_graph_find_node;
    GrRawFn_Rnode_graph_add_input p_Rnode_graph_add_input = Rnode_graph_add_input;
    (void)p_Rnode_graph_add_input;
    GrRawFn_Rnode_graph_add_output p_Rnode_graph_add_output = Rnode_graph_add_output;
    (void)p_Rnode_graph_add_output;
    GrRawFn_Rnode_graph_remove_pin p_Rnode_graph_remove_pin = Rnode_graph_remove_pin;
    (void)p_Rnode_graph_remove_pin;
    GrRawFn_Rnode_graph_get_pin_node p_Rnode_graph_get_pin_node = Rnode_graph_get_pin_node;
    (void)p_Rnode_graph_get_pin_node;
    GrRawFn_Rnode_graph_is_pin_output p_Rnode_graph_is_pin_output = Rnode_graph_is_pin_output;
    (void)p_Rnode_graph_is_pin_output;
    GrRawFn_Rnode_graph_get_pin_label p_Rnode_graph_get_pin_label = Rnode_graph_get_pin_label;
    (void)p_Rnode_graph_get_pin_label;
    GrRawFn_Rnode_graph_get_pin_type p_Rnode_graph_get_pin_type = Rnode_graph_get_pin_type;
    (void)p_Rnode_graph_get_pin_type;
    GrRawFn_Rnode_graph_set_pin_name p_Rnode_graph_set_pin_name = Rnode_graph_set_pin_name;
    (void)p_Rnode_graph_set_pin_name;
    GrRawFn_Rnode_graph_find_pin p_Rnode_graph_find_pin = Rnode_graph_find_pin;
    (void)p_Rnode_graph_find_pin;
    GrRawFn_Rnode_graph_get_pin_position p_Rnode_graph_get_pin_position = Rnode_graph_get_pin_position;
    (void)p_Rnode_graph_get_pin_position;
    GrRawFn_Rnode_graph_get_input p_Rnode_graph_get_input = Rnode_graph_get_input;
    (void)p_Rnode_graph_get_input;
    GrRawFn_Rnode_graph_get_output p_Rnode_graph_get_output = Rnode_graph_get_output;
    (void)p_Rnode_graph_get_output;
    GrRawFn_Rnode_graph_set_type_color p_Rnode_graph_set_type_color = Rnode_graph_set_type_color;
    (void)p_Rnode_graph_set_type_color;
    GrRawFn_Rnode_graph_set_type_style p_Rnode_graph_set_type_style = Rnode_graph_set_type_style;
    (void)p_Rnode_graph_set_type_style;
    GrRawFn_Rnode_graph_set_pin_style p_Rnode_graph_set_pin_style = Rnode_graph_set_pin_style;
    (void)p_Rnode_graph_set_pin_style;
    GrRawFn_Rnode_graph_connect p_Rnode_graph_connect = Rnode_graph_connect;
    (void)p_Rnode_graph_connect;
    GrRawFn_Rnode_graph_disconnect p_Rnode_graph_disconnect = Rnode_graph_disconnect;
    (void)p_Rnode_graph_disconnect;
    GrRawFn_Rnode_graph_get_link_count p_Rnode_graph_get_link_count = Rnode_graph_get_link_count;
    (void)p_Rnode_graph_get_link_count;
    GrRawFn_Rnode_graph_get_link p_Rnode_graph_get_link = Rnode_graph_get_link;
    (void)p_Rnode_graph_get_link;
    GrRawFn_Rnode_graph_get_link_output p_Rnode_graph_get_link_output = Rnode_graph_get_link_output;
    (void)p_Rnode_graph_get_link_output;
    GrRawFn_Rnode_graph_get_link_input p_Rnode_graph_get_link_input = Rnode_graph_get_link_input;
    (void)p_Rnode_graph_get_link_input;
    GrRawFn_Rnode_graph_get_input_link p_Rnode_graph_get_input_link = Rnode_graph_get_input_link;
    (void)p_Rnode_graph_get_input_link;
    GrRawFn_Rnode_graph_set_view p_Rnode_graph_set_view = Rnode_graph_set_view;
    (void)p_Rnode_graph_set_view;
    GrRawFn_Rnode_graph_get_view p_Rnode_graph_get_view = Rnode_graph_get_view;
    (void)p_Rnode_graph_get_view;
    GrRawFn_Rnode_graph_to_canvas p_Rnode_graph_to_canvas = Rnode_graph_to_canvas;
    (void)p_Rnode_graph_to_canvas;
    GrRawFn_Rnode_graph_from_canvas p_Rnode_graph_from_canvas = Rnode_graph_from_canvas;
    (void)p_Rnode_graph_from_canvas;
    GrRawFn_Rnode_graph_frame_all p_Rnode_graph_frame_all = Rnode_graph_frame_all;
    (void)p_Rnode_graph_frame_all;
    GrRawFn_Rnode_graph_set_grid_visible p_Rnode_graph_set_grid_visible = Rnode_graph_set_grid_visible;
    (void)p_Rnode_graph_set_grid_visible;
    GrRawFn_Rnode_graph_set_flow_visible p_Rnode_graph_set_flow_visible = Rnode_graph_set_flow_visible;
    (void)p_Rnode_graph_set_flow_visible;
    GrRawFn_Rnode_graph_set_read_only p_Rnode_graph_set_read_only = Rnode_graph_set_read_only;
    (void)p_Rnode_graph_set_read_only;
    GrRawFn_Rnode_graph_set_preset p_Rnode_graph_set_preset = Rnode_graph_set_preset;
    (void)p_Rnode_graph_set_preset;
    GrRawFn_Rnode_graph_get_preset p_Rnode_graph_get_preset = Rnode_graph_get_preset;
    (void)p_Rnode_graph_get_preset;
    GrRawFn_Rnode_graph_select_node p_Rnode_graph_select_node = Rnode_graph_select_node;
    (void)p_Rnode_graph_select_node;
    GrRawFn_Rnode_graph_clear_selection p_Rnode_graph_clear_selection = Rnode_graph_clear_selection;
    (void)p_Rnode_graph_clear_selection;
    GrRawFn_Rnode_graph_is_node_selected p_Rnode_graph_is_node_selected = Rnode_graph_is_node_selected;
    (void)p_Rnode_graph_is_node_selected;
    GrRawFn_Rnode_graph_get_selection_count p_Rnode_graph_get_selection_count = Rnode_graph_get_selection_count;
    (void)p_Rnode_graph_get_selection_count;
    GrRawFn_Rnode_graph_get_selected_node p_Rnode_graph_get_selected_node = Rnode_graph_get_selected_node;
    (void)p_Rnode_graph_get_selected_node;
    GrRawFn_Rnode_graph_get_node_at p_Rnode_graph_get_node_at = Rnode_graph_get_node_at;
    (void)p_Rnode_graph_get_node_at;
    GrRawFn_Rnode_graph_get_pin_at p_Rnode_graph_get_pin_at = Rnode_graph_get_pin_at;
    (void)p_Rnode_graph_get_pin_at;
    GrRawFn_Rnode_graph_get_link_at p_Rnode_graph_get_link_at = Rnode_graph_get_link_at;
    (void)p_Rnode_graph_get_link_at;
    GrRawFn_Rnode_graph_set_pin_multiple p_Rnode_graph_set_pin_multiple = Rnode_graph_set_pin_multiple;
    (void)p_Rnode_graph_set_pin_multiple;
    GrRawFn_Rnode_graph_set_node_active p_Rnode_graph_set_node_active = Rnode_graph_set_node_active;
    (void)p_Rnode_graph_set_node_active;
    GrRawFn_Rnode_graph_set_node_active_color p_Rnode_graph_set_node_active_color = Rnode_graph_set_node_active_color;
    (void)p_Rnode_graph_set_node_active_color;
    GrRawFn_Rnode_graph_set_node_deletable p_Rnode_graph_set_node_deletable = Rnode_graph_set_node_deletable;
    (void)p_Rnode_graph_set_node_deletable;
    GrRawFn_Rnode_graph_set_node_shown p_Rnode_graph_set_node_shown = Rnode_graph_set_node_shown;
    (void)p_Rnode_graph_set_node_shown;
    GrRawFn_Rnode_graph_set_link_shown p_Rnode_graph_set_link_shown = Rnode_graph_set_link_shown;
    (void)p_Rnode_graph_set_link_shown;
    GrRawFn_Rnode_graph_set_node_icon p_Rnode_graph_set_node_icon = Rnode_graph_set_node_icon;
    (void)p_Rnode_graph_set_node_icon;
    GrRawFn_Rnode_graph_set_node_badge p_Rnode_graph_set_node_badge = Rnode_graph_set_node_badge;
    (void)p_Rnode_graph_set_node_badge;
    GrRawFn_Rnode_graph_set_pin_tag p_Rnode_graph_set_pin_tag = Rnode_graph_set_pin_tag;
    (void)p_Rnode_graph_set_pin_tag;
    GrRawFn_Rnode_graph_set_link_hidden p_Rnode_graph_set_link_hidden = Rnode_graph_set_link_hidden;
    (void)p_Rnode_graph_set_link_hidden;
    GrRawFn_Rnode_graph_set_pin_emphasis p_Rnode_graph_set_pin_emphasis = Rnode_graph_set_pin_emphasis;
    (void)p_Rnode_graph_set_pin_emphasis;
    GrRawFn_Rnode_graph_get_tag_at p_Rnode_graph_get_tag_at = Rnode_graph_get_tag_at;
    (void)p_Rnode_graph_get_tag_at;
    GrRawFn_Rnode_graph_set_pin_tag_lit p_Rnode_graph_set_pin_tag_lit = Rnode_graph_set_pin_tag_lit;
    (void)p_Rnode_graph_set_pin_tag_lit;
    GrRawFn_Rnode_graph_set_pin_label_width p_Rnode_graph_set_pin_label_width = Rnode_graph_set_pin_label_width;
    (void)p_Rnode_graph_set_pin_label_width;
    GrRawFn_Rnode_graph_get_pin_label_width p_Rnode_graph_get_pin_label_width = Rnode_graph_get_pin_label_width;
    (void)p_Rnode_graph_get_pin_label_width;
    GrRawFn_Rnode_graph_set_node_badge_color p_Rnode_graph_set_node_badge_color = Rnode_graph_set_node_badge_color;
    (void)p_Rnode_graph_set_node_badge_color;
    GrRawFn_Rblock_editor_create p_Rblock_editor_create = Rblock_editor_create;
    (void)p_Rblock_editor_create;
    GrRawFn_Rblock_editor_add_kind p_Rblock_editor_add_kind = Rblock_editor_add_kind;
    (void)p_Rblock_editor_add_kind;
    GrRawFn_Rblock_editor_set_category_color p_Rblock_editor_set_category_color = Rblock_editor_set_category_color;
    (void)p_Rblock_editor_set_category_color;
    GrRawFn_Rblock_editor_set_palette_visible p_Rblock_editor_set_palette_visible = Rblock_editor_set_palette_visible;
    (void)p_Rblock_editor_set_palette_visible;
    GrRawFn_Rblock_editor_add_block p_Rblock_editor_add_block = Rblock_editor_add_block;
    (void)p_Rblock_editor_add_block;
    GrRawFn_Rblock_editor_remove_block p_Rblock_editor_remove_block = Rblock_editor_remove_block;
    (void)p_Rblock_editor_remove_block;
    GrRawFn_Rblock_editor_clear p_Rblock_editor_clear = Rblock_editor_clear;
    (void)p_Rblock_editor_clear;
    GrRawFn_Rblock_editor_attach p_Rblock_editor_attach = Rblock_editor_attach;
    (void)p_Rblock_editor_attach;
    GrRawFn_Rblock_editor_detach p_Rblock_editor_detach = Rblock_editor_detach;
    (void)p_Rblock_editor_detach;
    GrRawFn_Rblock_editor_get_script_count p_Rblock_editor_get_script_count = Rblock_editor_get_script_count;
    (void)p_Rblock_editor_get_script_count;
    GrRawFn_Rblock_editor_get_script p_Rblock_editor_get_script = Rblock_editor_get_script;
    (void)p_Rblock_editor_get_script;
    GrRawFn_Rblock_editor_get_kind p_Rblock_editor_get_kind = Rblock_editor_get_kind;
    (void)p_Rblock_editor_get_kind;
    GrRawFn_Rblock_editor_get_next p_Rblock_editor_get_next = Rblock_editor_get_next;
    (void)p_Rblock_editor_get_next;
    GrRawFn_Rblock_editor_get_mouth_count p_Rblock_editor_get_mouth_count = Rblock_editor_get_mouth_count;
    (void)p_Rblock_editor_get_mouth_count;
    GrRawFn_Rblock_editor_get_body p_Rblock_editor_get_body = Rblock_editor_get_body;
    (void)p_Rblock_editor_get_body;
    GrRawFn_Rblock_editor_get_slot_count p_Rblock_editor_get_slot_count = Rblock_editor_get_slot_count;
    (void)p_Rblock_editor_get_slot_count;
    GrRawFn_Rblock_editor_get_input p_Rblock_editor_get_input = Rblock_editor_get_input;
    (void)p_Rblock_editor_get_input;
    GrRawFn_Rblock_editor_get_value p_Rblock_editor_get_value = Rblock_editor_get_value;
    (void)p_Rblock_editor_get_value;
    GrRawFn_Rblock_editor_set_value p_Rblock_editor_set_value = Rblock_editor_set_value;
    (void)p_Rblock_editor_set_value;
    GrRawFn_Rblock_editor_get_parent p_Rblock_editor_get_parent = Rblock_editor_get_parent;
    (void)p_Rblock_editor_get_parent;
    GrRawFn_Rblock_editor_get_position p_Rblock_editor_get_position = Rblock_editor_get_position;
    (void)p_Rblock_editor_get_position;
    GrRawFn_Rblock_editor_set_block_glow p_Rblock_editor_set_block_glow = Rblock_editor_set_block_glow;
    (void)p_Rblock_editor_set_block_glow;
    GrRawFn_Rblock_editor_save p_Rblock_editor_save = Rblock_editor_save;
    (void)p_Rblock_editor_save;
    GrRawFn_Rblock_editor_load p_Rblock_editor_load = Rblock_editor_load;
    (void)p_Rblock_editor_load;
    GrRawFn_Rblock_editor_set_slot_options p_Rblock_editor_set_slot_options = Rblock_editor_set_slot_options;
    (void)p_Rblock_editor_set_slot_options;
    GrRawFn_Rblock_editor_set_kind_visible p_Rblock_editor_set_kind_visible = Rblock_editor_set_kind_visible;
    (void)p_Rblock_editor_set_kind_visible;
    GrRawFn_Rblock_editor_set_kind_label p_Rblock_editor_set_kind_label = Rblock_editor_set_kind_label;
    (void)p_Rblock_editor_set_kind_label;
    GrRawFn_Rblock_editor_set_block_deletable p_Rblock_editor_set_block_deletable = Rblock_editor_set_block_deletable;
    (void)p_Rblock_editor_set_block_deletable;
    GrRawFn_Rblock_editor_get_selection_count p_Rblock_editor_get_selection_count = Rblock_editor_get_selection_count;
    (void)p_Rblock_editor_get_selection_count;
    GrRawFn_Rblock_editor_get_selected p_Rblock_editor_get_selected = Rblock_editor_get_selected;
    (void)p_Rblock_editor_get_selected;
    GrRawFn_Rblock_editor_select p_Rblock_editor_select = Rblock_editor_select;
    (void)p_Rblock_editor_select;
    GrRawFn_Rblock_editor_get_view p_Rblock_editor_get_view = Rblock_editor_get_view;
    (void)p_Rblock_editor_get_view;
    GrRawFn_Rblock_editor_set_view p_Rblock_editor_set_view = Rblock_editor_set_view;
    (void)p_Rblock_editor_set_view;
    GrRawFn_Rdialog_close p_Rdialog_close = Rdialog_close;
    (void)p_Rdialog_close;
    GrRawFn_Rdialog_run p_Rdialog_run = Rdialog_run;
    (void)p_Rdialog_run;
    GrRawFn_Rpopup_close p_Rpopup_close = Rpopup_close;
    (void)p_Rpopup_close;
    GrRawFn_Rpopup_is_open p_Rpopup_is_open = Rpopup_is_open;
    (void)p_Rpopup_is_open;
    GrRawFn_Rwindow_has_dialog p_Rwindow_has_dialog = Rwindow_has_dialog;
    (void)p_Rwindow_has_dialog;
    GrRawFn_Rmessage_box p_Rmessage_box = Rmessage_box;
    (void)p_Rmessage_box;
    GrRawFn_Rfile_dialog_get_result_count p_Rfile_dialog_get_result_count = Rfile_dialog_get_result_count;
    (void)p_Rfile_dialog_get_result_count;
    GrRawFn_Rfile_dialog_get_result p_Rfile_dialog_get_result = Rfile_dialog_get_result;
    (void)p_Rfile_dialog_get_result;
    GrRawFn_Rfile_register_memory p_Rfile_register_memory = Rfile_register_memory;
    (void)p_Rfile_register_memory;
    GrRawFn_Rfile_unregister_memory p_Rfile_unregister_memory = Rfile_unregister_memory;
    (void)p_Rfile_unregister_memory;
    GrRawFn_Rfile_is_memory p_Rfile_is_memory = Rfile_is_memory;
    (void)p_Rfile_is_memory;
    GrRawFn_Rfile_read p_Rfile_read = Rfile_read;
    (void)p_Rfile_read;
    GrRawFn_Rfile_write p_Rfile_write = Rfile_write;
    (void)p_Rfile_write;
    GrRawFn_Rfile_browser_create p_Rfile_browser_create = Rfile_browser_create;
    (void)p_Rfile_browser_create;
    GrRawFn_Rfile_browser_set_mode p_Rfile_browser_set_mode = Rfile_browser_set_mode;
    (void)p_Rfile_browser_set_mode;
    GrRawFn_Rfile_browser_set_directory p_Rfile_browser_set_directory = Rfile_browser_set_directory;
    (void)p_Rfile_browser_set_directory;
    GrRawFn_Rfile_browser_get_directory p_Rfile_browser_get_directory = Rfile_browser_get_directory;
    (void)p_Rfile_browser_get_directory;
    GrRawFn_Rfile_browser_refresh p_Rfile_browser_refresh = Rfile_browser_refresh;
    (void)p_Rfile_browser_refresh;
    GrRawFn_Rfile_browser_set_show_hidden p_Rfile_browser_set_show_hidden = Rfile_browser_set_show_hidden;
    (void)p_Rfile_browser_set_show_hidden;
    GrRawFn_Rfile_browser_set_multiple p_Rfile_browser_set_multiple = Rfile_browser_set_multiple;
    (void)p_Rfile_browser_set_multiple;
    GrRawFn_Rfile_browser_set_controls_visible p_Rfile_browser_set_controls_visible = Rfile_browser_set_controls_visible;
    (void)p_Rfile_browser_set_controls_visible;
    GrRawFn_Rfile_browser_set_places_visible p_Rfile_browser_set_places_visible = Rfile_browser_set_places_visible;
    (void)p_Rfile_browser_set_places_visible;
    GrRawFn_Rfile_browser_set_file_name p_Rfile_browser_set_file_name = Rfile_browser_set_file_name;
    (void)p_Rfile_browser_set_file_name;
    GrRawFn_Rfile_browser_set_default_extension p_Rfile_browser_set_default_extension = Rfile_browser_set_default_extension;
    (void)p_Rfile_browser_set_default_extension;
    GrRawFn_Rfile_browser_get_selection_count p_Rfile_browser_get_selection_count = Rfile_browser_get_selection_count;
    (void)p_Rfile_browser_get_selection_count;
    GrRawFn_Rfile_browser_get_selection p_Rfile_browser_get_selection = Rfile_browser_get_selection;
    (void)p_Rfile_browser_get_selection;
    GrRawFn_Rfile_browser_select p_Rfile_browser_select = Rfile_browser_select;
    (void)p_Rfile_browser_select;
    GrRawFn_Rnotification_show p_Rnotification_show = Rnotification_show;
    (void)p_Rnotification_show;
    GrRawFn_Rnotification_is_supported p_Rnotification_is_supported = Rnotification_is_supported;
    (void)p_Rnotification_is_supported;
    GrRawFn_Rviewport_set_texture p_Rviewport_set_texture = Rviewport_set_texture;
    (void)p_Rviewport_set_texture;
    GrRawFn_Rviewport_set_stretch p_Rviewport_set_stretch = Rviewport_set_stretch;
    (void)p_Rviewport_set_stretch;
    GrRawFn_Rviewport_set_flip_y p_Rviewport_set_flip_y = Rviewport_set_flip_y;
    (void)p_Rviewport_set_flip_y;
    GrRawFn_Rviewport_set_native p_Rviewport_set_native = Rviewport_set_native;
    (void)p_Rviewport_set_native;
    GrRawFn_Rviewport_get_pixel_size p_Rviewport_get_pixel_size = Rviewport_get_pixel_size;
    (void)p_Rviewport_get_pixel_size;
    GrRawFn_Rviewport_set_realtime p_Rviewport_set_realtime = Rviewport_set_realtime;
    (void)p_Rviewport_set_realtime;
    GrRawFn_Rdraw_rect p_Rdraw_rect = Rdraw_rect;
    (void)p_Rdraw_rect;
    GrRawFn_Rdraw_shadow p_Rdraw_shadow = Rdraw_shadow;
    (void)p_Rdraw_shadow;
    GrRawFn_Rdraw_rect_outline p_Rdraw_rect_outline = Rdraw_rect_outline;
    (void)p_Rdraw_rect_outline;
    GrRawFn_Rdraw_circle p_Rdraw_circle = Rdraw_circle;
    (void)p_Rdraw_circle;
    GrRawFn_Rdraw_line p_Rdraw_line = Rdraw_line;
    (void)p_Rdraw_line;
    GrRawFn_Rdraw_curve p_Rdraw_curve = Rdraw_curve;
    (void)p_Rdraw_curve;
    GrRawFn_Rdraw_triangle p_Rdraw_triangle = Rdraw_triangle;
    (void)p_Rdraw_triangle;
    GrRawFn_Rdraw_image p_Rdraw_image = Rdraw_image;
    (void)p_Rdraw_image;
    GrRawFn_Rdraw_text p_Rdraw_text = Rdraw_text;
    (void)p_Rdraw_text;
    GrRawFn_Rdraw_glass p_Rdraw_glass = Rdraw_glass;
    (void)p_Rdraw_glass;
    GrRawFn_Rdraw_spring p_Rdraw_spring = Rdraw_spring;
    (void)p_Rdraw_spring;
    GrRawFn_Rspring_kick p_Rspring_kick = Rspring_kick;
    (void)p_Rspring_kick;
    GrRawFn_Rspring_set p_Rspring_set = Rspring_set;
    (void)p_Rspring_set;
    GrRawFn_Rdraw_push_clip_rect p_Rdraw_push_clip_rect = Rdraw_push_clip_rect;
    (void)p_Rdraw_push_clip_rect;
    GrRawFn_Rdraw_pop_clip_rect p_Rdraw_pop_clip_rect = Rdraw_pop_clip_rect;
    (void)p_Rdraw_pop_clip_rect;
    GrRawFn_Rshader_create p_Rshader_create = Rshader_create;
    (void)p_Rshader_create;
    GrRawFn_Rshader_create_from_file p_Rshader_create_from_file = Rshader_create_from_file;
    (void)p_Rshader_create_from_file;
    GrRawFn_Rshader_destroy p_Rshader_destroy = Rshader_destroy;
    (void)p_Rshader_destroy;
    GrRawFn_Rshader_is_valid p_Rshader_is_valid = Rshader_is_valid;
    (void)p_Rshader_is_valid;
    GrRawFn_Rshader_get_flags p_Rshader_get_flags = Rshader_get_flags;
    (void)p_Rshader_get_flags;
    GrRawFn_Reffect_get p_Reffect_get = Reffect_get;
    (void)p_Reffect_get;
    GrRawFn_Reffect_find p_Reffect_find = Reffect_find;
    (void)p_Reffect_find;
    GrRawFn_Reffect_get_name p_Reffect_get_name = Reffect_get_name;
    (void)p_Reffect_get_name;
    GrRawFn_Reffect_get_defaults p_Reffect_get_defaults = Reffect_get_defaults;
    (void)p_Reffect_get_defaults;
    GrRawFn_Rshader_look_init p_Rshader_look_init = Rshader_look_init;
    (void)p_Rshader_look_init;
    GrRawFn_Rshader_look_defaults p_Rshader_look_defaults = Rshader_look_defaults;
    (void)p_Rshader_look_defaults;
    GrRawFn_Rdraw_shader p_Rdraw_shader = Rdraw_shader;
    (void)p_Rdraw_shader;
    GrRawFn_Rborder_set_effect p_Rborder_set_effect = Rborder_set_effect;
    (void)p_Rborder_set_effect;
    GrRawFn_Rborder_get_effect p_Rborder_get_effect = Rborder_get_effect;
    (void)p_Rborder_get_effect;
    GrRawFn_Rwindow_create_from_xml p_Rwindow_create_from_xml = Rwindow_create_from_xml;
    (void)p_Rwindow_create_from_xml;
    GrRawFn_Rwindow_create_from_xml_file p_Rwindow_create_from_xml_file = Rwindow_create_from_xml_file;
    (void)p_Rwindow_create_from_xml_file;
    GrRawFn_Rwidget_create_from_xml p_Rwidget_create_from_xml = Rwidget_create_from_xml;
    (void)p_Rwidget_create_from_xml;
    GrRawFn_Rwidget_create_from_xml_file p_Rwidget_create_from_xml_file = Rwidget_create_from_xml_file;
    (void)p_Rwidget_create_from_xml_file;
    GrRawFn_Rxml_set_base_path p_Rxml_set_base_path = Rxml_set_base_path;
    (void)p_Rxml_set_base_path;
    GrRawFn_Rxml_set_auto_load p_Rxml_set_auto_load = Rxml_set_auto_load;
    (void)p_Rxml_set_auto_load;
    GrRawFn_Rxml_get_auto_load p_Rxml_get_auto_load = Rxml_get_auto_load;
    (void)p_Rxml_get_auto_load;
    GrRawFn_Rxml_set_live_reload p_Rxml_set_live_reload = Rxml_set_live_reload;
    (void)p_Rxml_set_live_reload;
    GrRawFn_Rxml_get_live_reload p_Rxml_get_live_reload = Rxml_get_live_reload;
    (void)p_Rxml_get_live_reload;
    GrRawFn_Rxml_check_files p_Rxml_check_files = Rxml_check_files;
    (void)p_Rxml_check_files;
    GrRawFn_Rxml_register_widgets p_Rxml_register_widgets = Rxml_register_widgets;
    (void)p_Rxml_register_widgets;
    GrRawFn_Rxml_register_widgets_from_file p_Rxml_register_widgets_from_file = Rxml_register_widgets_from_file;
    (void)p_Rxml_register_widgets_from_file;
    GrRawFn_Rxml_unregister_widget p_Rxml_unregister_widget = Rxml_unregister_widget;
    (void)p_Rxml_unregister_widget;
    GrRawFn_Rxml_is_widget_registered p_Rxml_is_widget_registered = Rxml_is_widget_registered;
    (void)p_Rxml_is_widget_registered;
    GrRawFn_Rxml_get_registered_widget_count p_Rxml_get_registered_widget_count = Rxml_get_registered_widget_count;
    (void)p_Rxml_get_registered_widget_count;
    GrRawFn_Rxml_get_registered_widget_name p_Rxml_get_registered_widget_name = Rxml_get_registered_widget_name;
    (void)p_Rxml_get_registered_widget_name;
    GrRawFn_Rxml_unregister_tag p_Rxml_unregister_tag = Rxml_unregister_tag;
    (void)p_Rxml_unregister_tag;
    GrRawFn_Rxml_is_tag_registered p_Rxml_is_tag_registered = Rxml_is_tag_registered;
    (void)p_Rxml_is_tag_registered;
    GrRawFn_Rxml_resolve_path p_Rxml_resolve_path = Rxml_resolve_path;
    (void)p_Rxml_resolve_path;
    GrRawFn_Rwidget_set_attribute p_Rwidget_set_attribute = Rwidget_set_attribute;
    (void)p_Rwidget_set_attribute;
    GrRawFn_Rxml_document_create p_Rxml_document_create = Rxml_document_create;
    (void)p_Rxml_document_create;
    GrRawFn_Rxml_document_parse p_Rxml_document_parse = Rxml_document_parse;
    (void)p_Rxml_document_parse;
    GrRawFn_Rxml_document_load p_Rxml_document_load = Rxml_document_load;
    (void)p_Rxml_document_load;
    GrRawFn_Rxml_document_destroy p_Rxml_document_destroy = Rxml_document_destroy;
    (void)p_Rxml_document_destroy;
    GrRawFn_Rxml_document_is_valid p_Rxml_document_is_valid = Rxml_document_is_valid;
    (void)p_Rxml_document_is_valid;
    GrRawFn_Rxml_document_get_root p_Rxml_document_get_root = Rxml_document_get_root;
    (void)p_Rxml_document_get_root;
    GrRawFn_Rxml_document_to_string p_Rxml_document_to_string = Rxml_document_to_string;
    (void)p_Rxml_document_to_string;
    GrRawFn_Rxml_document_save p_Rxml_document_save = Rxml_document_save;
    (void)p_Rxml_document_save;
    GrRawFn_Rxml_document_create_widget p_Rxml_document_create_widget = Rxml_document_create_widget;
    (void)p_Rxml_document_create_widget;
    GrRawFn_Rxml_document_create_window p_Rxml_document_create_window = Rxml_document_create_window;
    (void)p_Rxml_document_create_window;
    GrRawFn_Rxml_node_is_valid p_Rxml_node_is_valid = Rxml_node_is_valid;
    (void)p_Rxml_node_is_valid;
    GrRawFn_Rxml_node_get_document p_Rxml_node_get_document = Rxml_node_get_document;
    (void)p_Rxml_node_get_document;
    GrRawFn_Rxml_node_get_tag p_Rxml_node_get_tag = Rxml_node_get_tag;
    (void)p_Rxml_node_get_tag;
    GrRawFn_Rxml_node_set_tag p_Rxml_node_set_tag = Rxml_node_set_tag;
    (void)p_Rxml_node_set_tag;
    GrRawFn_Rxml_node_is_comment p_Rxml_node_is_comment = Rxml_node_is_comment;
    (void)p_Rxml_node_is_comment;
    GrRawFn_Rxml_node_get_text p_Rxml_node_get_text = Rxml_node_get_text;
    (void)p_Rxml_node_get_text;
    GrRawFn_Rxml_node_set_text p_Rxml_node_set_text = Rxml_node_set_text;
    (void)p_Rxml_node_set_text;
    GrRawFn_Rxml_node_get_parent p_Rxml_node_get_parent = Rxml_node_get_parent;
    (void)p_Rxml_node_get_parent;
    GrRawFn_Rxml_node_get_child_count p_Rxml_node_get_child_count = Rxml_node_get_child_count;
    (void)p_Rxml_node_get_child_count;
    GrRawFn_Rxml_node_get_child p_Rxml_node_get_child = Rxml_node_get_child;
    (void)p_Rxml_node_get_child;
    GrRawFn_Rxml_node_get_index p_Rxml_node_get_index = Rxml_node_get_index;
    (void)p_Rxml_node_get_index;
    GrRawFn_Rxml_node_add_child p_Rxml_node_add_child = Rxml_node_add_child;
    (void)p_Rxml_node_add_child;
    GrRawFn_Rxml_node_add_comment p_Rxml_node_add_comment = Rxml_node_add_comment;
    (void)p_Rxml_node_add_comment;
    GrRawFn_Rxml_node_add_xml p_Rxml_node_add_xml = Rxml_node_add_xml;
    (void)p_Rxml_node_add_xml;
    GrRawFn_Rxml_node_remove p_Rxml_node_remove = Rxml_node_remove;
    (void)p_Rxml_node_remove;
    GrRawFn_Rxml_node_move p_Rxml_node_move = Rxml_node_move;
    (void)p_Rxml_node_move;
    GrRawFn_Rxml_node_duplicate p_Rxml_node_duplicate = Rxml_node_duplicate;
    (void)p_Rxml_node_duplicate;
    GrRawFn_Rxml_node_to_string p_Rxml_node_to_string = Rxml_node_to_string;
    (void)p_Rxml_node_to_string;
    GrRawFn_Rxml_node_get_attribute_count p_Rxml_node_get_attribute_count = Rxml_node_get_attribute_count;
    (void)p_Rxml_node_get_attribute_count;
    GrRawFn_Rxml_node_get_attribute_name p_Rxml_node_get_attribute_name = Rxml_node_get_attribute_name;
    (void)p_Rxml_node_get_attribute_name;
    GrRawFn_Rxml_node_get_attribute_value p_Rxml_node_get_attribute_value = Rxml_node_get_attribute_value;
    (void)p_Rxml_node_get_attribute_value;
    GrRawFn_Rxml_node_get_attribute p_Rxml_node_get_attribute = Rxml_node_get_attribute;
    (void)p_Rxml_node_get_attribute;
    GrRawFn_Rxml_node_set_attribute p_Rxml_node_set_attribute = Rxml_node_set_attribute;
    (void)p_Rxml_node_set_attribute;
    GrRawFn_Rxml_node_get_line p_Rxml_node_get_line = Rxml_node_get_line;
    (void)p_Rxml_node_get_line;
    GrRawFn_Rxml_node_get_widget p_Rxml_node_get_widget = Rxml_node_get_widget;
    (void)p_Rxml_node_get_widget;
    GrRawFn_Rwidget_get_xml_node p_Rwidget_get_xml_node = Rwidget_get_xml_node;
    (void)p_Rwidget_get_xml_node;
    GrRawFn_Rxml_get_tag_count p_Rxml_get_tag_count = Rxml_get_tag_count;
    (void)p_Rxml_get_tag_count;
    GrRawFn_Rxml_get_tag_name p_Rxml_get_tag_name = Rxml_get_tag_name;
    (void)p_Rxml_get_tag_name;
    GrRawFn_Rxml_get_tag_description p_Rxml_get_tag_description = Rxml_get_tag_description;
    (void)p_Rxml_get_tag_description;
    GrRawFn_Rxml_get_tag_children p_Rxml_get_tag_children = Rxml_get_tag_children;
    (void)p_Rxml_get_tag_children;
    GrRawFn_Rxml_get_attribute_count p_Rxml_get_attribute_count = Rxml_get_attribute_count;
    (void)p_Rxml_get_attribute_count;
    GrRawFn_Rscript_load p_Rscript_load = Rscript_load;
    (void)p_Rscript_load;
    GrRawFn_Rscript_load_file p_Rscript_load_file = Rscript_load_file;
    (void)p_Rscript_load_file;
    GrRawFn_Rscript_check p_Rscript_check = Rscript_check;
    (void)p_Rscript_check;
    GrRawFn_Rscript_check_file p_Rscript_check_file = Rscript_check_file;
    (void)p_Rscript_check_file;
    GrRawFn_Rscript_format p_Rscript_format = Rscript_format;
    (void)p_Rscript_format;
    GrRawFn_Rscript_reset p_Rscript_reset = Rscript_reset;
    (void)p_Rscript_reset;
    GrRawFn_Rscript_has_function p_Rscript_has_function = Rscript_has_function;
    (void)p_Rscript_has_function;
    GrRawFn_Rscript_set_enabled p_Rscript_set_enabled = Rscript_set_enabled;
    (void)p_Rscript_set_enabled;
    GrRawFn_Rscript_is_enabled p_Rscript_is_enabled = Rscript_is_enabled;
    (void)p_Rscript_is_enabled;
    GrRawFn_Rscript_set_limits p_Rscript_set_limits = Rscript_set_limits;
    (void)p_Rscript_set_limits;
    GrRawFn_Rlocale_load_csv p_Rlocale_load_csv = Rlocale_load_csv;
    (void)p_Rlocale_load_csv;
    GrRawFn_Rlocale_load_csv_from_memory p_Rlocale_load_csv_from_memory = Rlocale_load_csv_from_memory;
    (void)p_Rlocale_load_csv_from_memory;
    GrRawFn_Rlocale_clear p_Rlocale_clear = Rlocale_clear;
    (void)p_Rlocale_clear;
    GrRawFn_Rlocale_set_text p_Rlocale_set_text = Rlocale_set_text;
    (void)p_Rlocale_set_text;
    GrRawFn_Rlocale_get_language_count p_Rlocale_get_language_count = Rlocale_get_language_count;
    (void)p_Rlocale_get_language_count;
    GrRawFn_Rlocale_get_language_at p_Rlocale_get_language_at = Rlocale_get_language_at;
    (void)p_Rlocale_get_language_at;
    GrRawFn_Rlocale_set_language p_Rlocale_set_language = Rlocale_set_language;
    (void)p_Rlocale_set_language;
    GrRawFn_Rlocale_get_language p_Rlocale_get_language = Rlocale_get_language;
    (void)p_Rlocale_get_language;
    GrRawFn_Rlocale_get_system_language p_Rlocale_get_system_language = Rlocale_get_system_language;
    (void)p_Rlocale_get_system_language;
    GrRawFn_Rlocale_set_fallback_language p_Rlocale_set_fallback_language = Rlocale_set_fallback_language;
    (void)p_Rlocale_set_fallback_language;
    GrRawFn_Rlocale_is_rtl p_Rlocale_is_rtl = Rlocale_is_rtl;
    (void)p_Rlocale_is_rtl;
    GrRawFn_Rtr p_Rtr = Rtr;
    (void)p_Rtr;
    GrRawFn_Rtr_exists p_Rtr_exists = Rtr_exists;
    (void)p_Rtr_exists;
    GrRawFn_Rtr_plural p_Rtr_plural = Rtr_plural;
    (void)p_Rtr_plural;
    GrRawFn_Rwidget_set_text_key p_Rwidget_set_text_key = Rwidget_set_text_key;
    (void)p_Rwidget_set_text_key;
    GrRawFn_Rlocale_format_number p_Rlocale_format_number = Rlocale_format_number;
    (void)p_Rlocale_format_number;
    GrRawFn_Raccessibility_set_text_scale p_Raccessibility_set_text_scale = Raccessibility_set_text_scale;
    (void)p_Raccessibility_set_text_scale;
    GrRawFn_Raccessibility_get_text_scale p_Raccessibility_get_text_scale = Raccessibility_get_text_scale;
    (void)p_Raccessibility_get_text_scale;
    GrRawFn_Raccessibility_set_high_contrast p_Raccessibility_set_high_contrast = Raccessibility_set_high_contrast;
    (void)p_Raccessibility_set_high_contrast;
    GrRawFn_Raccessibility_get_high_contrast p_Raccessibility_get_high_contrast = Raccessibility_get_high_contrast;
    (void)p_Raccessibility_get_high_contrast;
    GrRawFn_Raccessibility_set_focus_always_visible p_Raccessibility_set_focus_always_visible = Raccessibility_set_focus_always_visible;
    (void)p_Raccessibility_set_focus_always_visible;
    GrRawFn_Raccessibility_get_focus_always_visible p_Raccessibility_get_focus_always_visible = Raccessibility_get_focus_always_visible;
    (void)p_Raccessibility_get_focus_always_visible;
    GrRawFn_Raccessibility_set_reduce_motion p_Raccessibility_set_reduce_motion = Raccessibility_set_reduce_motion;
    (void)p_Raccessibility_set_reduce_motion;
    GrRawFn_Raccessibility_get_reduce_motion p_Raccessibility_get_reduce_motion = Raccessibility_get_reduce_motion;
    (void)p_Raccessibility_get_reduce_motion;
    GrRawFn_Raccessibility_set_color_filter p_Raccessibility_set_color_filter = Raccessibility_set_color_filter;
    (void)p_Raccessibility_set_color_filter;
    GrRawFn_Raccessibility_get_color_filter p_Raccessibility_get_color_filter = Raccessibility_get_color_filter;
    (void)p_Raccessibility_get_color_filter;
    GrRawFn_Raccessibility_get_system_settings p_Raccessibility_get_system_settings = Raccessibility_get_system_settings;
    (void)p_Raccessibility_get_system_settings;
    GrRawFn_Raccessibility_follow_system p_Raccessibility_follow_system = Raccessibility_follow_system;
    (void)p_Raccessibility_follow_system;
    GrRawFn_Rwidget_set_accessible_name p_Rwidget_set_accessible_name = Rwidget_set_accessible_name;
    (void)p_Rwidget_set_accessible_name;
    GrRawFn_Rwidget_get_accessible_name p_Rwidget_get_accessible_name = Rwidget_get_accessible_name;
    (void)p_Rwidget_get_accessible_name;
    GrRawFn_Rwidget_set_accessible_description p_Rwidget_set_accessible_description = Rwidget_set_accessible_description;
    (void)p_Rwidget_set_accessible_description;
    GrRawFn_Rwidget_set_accessible_role p_Rwidget_set_accessible_role = Rwidget_set_accessible_role;
    (void)p_Rwidget_set_accessible_role;
    GrRawFn_Rwidget_get_accessible_role p_Rwidget_get_accessible_role = Rwidget_get_accessible_role;
    (void)p_Rwidget_get_accessible_role;
    GrRawFn_Rwidget_set_accessible_hidden p_Rwidget_set_accessible_hidden = Rwidget_set_accessible_hidden;
    (void)p_Rwidget_set_accessible_hidden;
    GrRawFn_Rwidget_set_accessible_labelled_by p_Rwidget_set_accessible_labelled_by = Rwidget_set_accessible_labelled_by;
    (void)p_Rwidget_set_accessible_labelled_by;
    GrRawFn_Rwidget_set_accessible_checked p_Rwidget_set_accessible_checked = Rwidget_set_accessible_checked;
    (void)p_Rwidget_set_accessible_checked;
    GrRawFn_Raccessibility_announce p_Raccessibility_announce = Raccessibility_announce;
    (void)p_Raccessibility_announce;
    GrRawFn_Raccessibility_is_screen_reader_active p_Raccessibility_is_screen_reader_active = Raccessibility_is_screen_reader_active;
    (void)p_Raccessibility_is_screen_reader_active;
    GrRawFn_Rhost_platform_is_active p_Rhost_platform_is_active = Rhost_platform_is_active;
    (void)p_Rhost_platform_is_active;
    GrRawFn_Rhost_window_set_size p_Rhost_window_set_size = Rhost_window_set_size;
    (void)p_Rhost_window_set_size;
    GrRawFn_Rhost_window_set_insets p_Rhost_window_set_insets = Rhost_window_set_insets;
    (void)p_Rhost_window_set_insets;
    GrRawFn_Rhost_set_system_dark p_Rhost_set_system_dark = Rhost_set_system_dark;
    (void)p_Rhost_set_system_dark;
    GrRawFn_Rhost_inject_mouse_move p_Rhost_inject_mouse_move = Rhost_inject_mouse_move;
    (void)p_Rhost_inject_mouse_move;
    GrRawFn_Rhost_inject_mouse_button p_Rhost_inject_mouse_button = Rhost_inject_mouse_button;
    (void)p_Rhost_inject_mouse_button;
    GrRawFn_Rhost_inject_mouse_wheel p_Rhost_inject_mouse_wheel = Rhost_inject_mouse_wheel;
    (void)p_Rhost_inject_mouse_wheel;
    GrRawFn_Rhost_inject_mouse_leave p_Rhost_inject_mouse_leave = Rhost_inject_mouse_leave;
    (void)p_Rhost_inject_mouse_leave;
    GrRawFn_Rhost_inject_key p_Rhost_inject_key = Rhost_inject_key;
    (void)p_Rhost_inject_key;
    GrRawFn_Rhost_inject_text p_Rhost_inject_text = Rhost_inject_text;
    (void)p_Rhost_inject_text;
    GrRawFn_Rhost_inject_focus p_Rhost_inject_focus = Rhost_inject_focus;
    (void)p_Rhost_inject_focus;
    GrRawFn_Rhost_inject_close p_Rhost_inject_close = Rhost_inject_close;
    (void)p_Rhost_inject_close;
}
#endif

int32_t goose_raven_raw_Rinit(int32_t backend) {
    if (!goose_raven_internal_ensure_lib()) { return 0; }
    static GrRawFn_Rinit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rinit");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn((GrRawEnum_RBackend)backend));
    return res;
#ifdef GOOSE_RAVEN_ABI_CHECK
    (void)gr_raw_verify_abi_signatures;
#endif
}

void goose_raven_raw_Rshutdown(void) {
    static GrRawFn_Rshutdown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshutdown");
    }
    if (!s_fn) { return; }
    s_fn();
}

int32_t goose_raven_raw_Ris_initialized(void) {
    static GrRawFn_Ris_initialized s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Ris_initialized");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rget_version(GrRawBytesRw dst) {
    static GrRawFn_Rget_version s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_version");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn();
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rmemory_get_stats(GrRaw_RMemoryStats *stats) {
    static GrRawFn_Rmemory_get_stats s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmemory_get_stats");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RMemoryStats *)(void *)stats);
}

int32_t goose_raven_raw_Rmemory_check(void) {
    static GrRawFn_Rmemory_check s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmemory_check");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rmemory_trim(void) {
    static GrRawFn_Rmemory_trim s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmemory_trim");
    }
    if (!s_fn) { return; }
    s_fn();
}

int32_t goose_raven_raw_Rdraw_frame(void) {
    static GrRawFn_Rdraw_frame s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_frame");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rwait_frame(double timeout_seconds) {
    static GrRawFn_Rwait_frame s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwait_frame");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeout_seconds));
    return res;
}

void goose_raven_raw_Rquit(int32_t exit_code) {
    static GrRawFn_Rquit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rquit");
    }
    if (!s_fn) { return; }
    s_fn((int)exit_code);
}

int32_t goose_raven_raw_Rget_exit_code(void) {
    static GrRawFn_Rget_exit_code s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_exit_code");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Ris_running(void) {
    static GrRawFn_Ris_running s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Ris_running");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rpoll_events(void) {
    static GrRawFn_Rpoll_events s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpoll_events");
    }
    if (!s_fn) { return; }
    s_fn();
}

void goose_raven_raw_Rwait_events(double timeout_seconds) {
    static GrRawFn_Rwait_events s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwait_events");
    }
    if (!s_fn) { return; }
    s_fn(timeout_seconds);
}

double goose_raven_raw_Rget_delta_time(void) {
    static GrRawFn_Rget_delta_time s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_delta_time");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn());
    return res;
}

double goose_raven_raw_Rget_time(void) {
    static GrRawFn_Rget_time s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_time");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn());
    return res;
}

int32_t goose_raven_raw_Ris_app_paused(void) {
    static GrRawFn_Ris_app_paused s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Ris_app_paused");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rinject_app_event(int32_t event) {
    static GrRawFn_Rinject_app_event s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rinject_app_event");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RAppEvent)event);
}

void goose_raven_raw_Rset_ui_scale(float scale) {
    static GrRawFn_Rset_ui_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rset_ui_scale");
    }
    if (!s_fn) { return; }
    s_fn(scale);
}

void goose_raven_raw_Rset_vsync(int32_t enabled) {
    static GrRawFn_Rset_vsync s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rset_vsync");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Rget_vsync(void) {
    static GrRawFn_Rget_vsync s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_vsync");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

float goose_raven_raw_Rget_ui_scale(void) {
    static GrRawFn_Rget_ui_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_ui_scale");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn());
    return res;
}

void goose_raven_raw_Rset_animations_enabled(int32_t enabled) {
    static GrRawFn_Rset_animations_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rset_animations_enabled");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Rget_animations_enabled(void) {
    static GrRawFn_Rget_animations_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_animations_enabled");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rset_animation_speed(float speed) {
    static GrRawFn_Rset_animation_speed s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rset_animation_speed");
    }
    if (!s_fn) { return; }
    s_fn(speed);
}

float goose_raven_raw_Rget_animation_speed(void) {
    static GrRawFn_Rget_animation_speed s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_animation_speed");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn());
    return res;
}

void goose_raven_raw_Rset_animation_time_step(double seconds) {
    static GrRawFn_Rset_animation_time_step s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rset_animation_time_step");
    }
    if (!s_fn) { return; }
    s_fn(seconds);
}

void goose_raven_raw_Rwake_up(void) {
    static GrRawFn_Rwake_up s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwake_up");
    }
    if (!s_fn) { return; }
    s_fn();
}

int32_t goose_raven_raw_Rget_worker_thread_count(void) {
    static GrRawFn_Rget_worker_thread_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_worker_thread_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Ris_ui_thread(void) {
    static GrRawFn_Ris_ui_thread s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Ris_ui_thread");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtimer_destroy(uint32_t timer) {
    static GrRawFn_Rtimer_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimer_destroy");
    }
    if (!s_fn) { return; }
    s_fn(timer);
}

int32_t goose_raven_raw_Rtimer_is_valid(uint32_t timer) {
    static GrRawFn_Rtimer_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimer_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timer));
    return res;
}

void goose_raven_raw_Raction_unbind(GrRawBytesRo name) {
    static GrRawFn_Raction_unbind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_unbind");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(name_c);
    if (name_heap) { free(name_c); }
}

void goose_raven_raw_Raction_fire(GrRawBytesRo name, uint32_t sender) {
    static GrRawFn_Raction_fire s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_fire");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(name_c, sender);
    if (name_heap) { free(name_c); }
}

uint32_t goose_raven_raw_Raction_get_sender(uint64_t context) {
    static GrRawFn_Raction_get_sender s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_get_sender");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn((const GrRawOpaque_RActionContext *)(uintptr_t)context));
    return res;
}

int64_t goose_raven_raw_Raction_get_name(uint64_t context, GrRawBytesRw dst) {
    static GrRawFn_Raction_get_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_get_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((const GrRawOpaque_RActionContext *)(uintptr_t)context);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Raction_get_argument_count(uint64_t context) {
    static GrRawFn_Raction_get_argument_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_get_argument_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn((const GrRawOpaque_RActionContext *)(uintptr_t)context));
    return res;
}

double goose_raven_raw_Raction_get_number(uint64_t context, int32_t index) {
    static GrRawFn_Raction_get_number s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_get_number");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn((const GrRawOpaque_RActionContext *)(uintptr_t)context, (int)index));
    return res;
}

int64_t goose_raven_raw_Raction_get_string(uint64_t context, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Raction_get_string s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_get_string");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((const GrRawOpaque_RActionContext *)(uintptr_t)context, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Raction_get_bool(uint64_t context, int32_t index) {
    static GrRawFn_Raction_get_bool s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_get_bool");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn((const GrRawOpaque_RActionContext *)(uintptr_t)context, (int)index));
    return res;
}

void goose_raven_raw_Raction_return_number(uint64_t context, double value) {
    static GrRawFn_Raction_return_number s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_return_number");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RActionContext *)(uintptr_t)context, value);
}

void goose_raven_raw_Raction_return_string(uint64_t context, GrRawBytesRo value) {
    static GrRawFn_Raction_return_string s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_return_string");
    }
    if (!s_fn) { return; }
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    s_fn((GrRawOpaque_RActionContext *)(uintptr_t)context, value_c);
    if (value_heap) { free(value_c); }
}

void goose_raven_raw_Raction_return_bool(uint64_t context, int32_t value) {
    static GrRawFn_Raction_return_bool s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_return_bool");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RActionContext *)(uintptr_t)context, (int)value);
}

void goose_raven_raw_Raction_fail(uint64_t context, GrRawBytesRo message) {
    static GrRawFn_Raction_fail s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_fail");
    }
    if (!s_fn) { return; }
    char message_stack[512];
    int message_heap = 0;
    char *message_c = gr_raw_cstr(message, message_stack, sizeof(message_stack), &message_heap);
    s_fn((GrRawOpaque_RActionContext *)(uintptr_t)context, message_c);
    if (message_heap) { free(message_c); }
}

void goose_raven_raw_Raction_set_builtins(int32_t enabled) {
    static GrRawFn_Raction_set_builtins s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_set_builtins");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Raction_is_builtin(GrRawBytesRo name) {
    static GrRawFn_Raction_is_builtin s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raction_is_builtin");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int32_t goose_raven_raw_Ropen_url(GrRawBytesRo url) {
    static GrRawFn_Ropen_url s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Ropen_url");
    }
    if (!s_fn) { return 0; }
    char url_stack[512];
    int url_heap = 0;
    char *url_c = gr_raw_cstr(url, url_stack, sizeof(url_stack), &url_heap);
    int32_t res = (int32_t)(s_fn(url_c));
    if (url_heap) { free(url_c); }
    return res;
}

void goose_raven_raw_Rclipboard_set_text(GrRawBytesRo text) {
    static GrRawFn_Rclipboard_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rclipboard_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rclipboard_set_html(GrRawBytesRo text, GrRawBytesRo html) {
    static GrRawFn_Rclipboard_set_html s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rclipboard_set_html");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    char html_stack[512];
    int html_heap = 0;
    char *html_c = gr_raw_cstr(html, html_stack, sizeof(html_stack), &html_heap);
    s_fn(text_c, html_c);
    if (text_heap) { free(text_c); }
    if (html_heap) { free(html_c); }
}

int64_t goose_raven_raw_Rclipboard_get_text(GrRawBytesRw dst) {
    static GrRawFn_Rclipboard_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rclipboard_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn();
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rerror_to_string(int32_t error, GrRawBytesRw dst) {
    static GrRawFn_Rerror_to_string s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rerror_to_string");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((GrRawEnum_RError)error);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rseverity_to_string(int32_t severity, GrRawBytesRw dst) {
    static GrRawFn_Rseverity_to_string s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rseverity_to_string");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((GrRawEnum_RSeverity)severity);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwindow_get_frame_stats(uint32_t window, GrRaw_RFrameStats *stats) {
    static GrRawFn_Rwindow_get_frame_stats s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_frame_stats");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawAbi_RFrameStats *)(void *)stats);
}

uint32_t goose_raven_raw_Rwindow_create(GrRawBytesRo title, int32_t width, int32_t height, uint32_t flags) {
    static GrRawFn_Rwindow_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    uint32_t res = (uint32_t)(s_fn(title_c, (int)width, (int)height, flags));
    if (title_heap) { free(title_c); }
    return res;
}

void goose_raven_raw_Rwindow_destroy(uint32_t window) {
    static GrRawFn_Rwindow_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_destroy");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

int32_t goose_raven_raw_Rwindow_is_valid(uint32_t window) {
    static GrRawFn_Rwindow_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_set_content(uint32_t window, uint32_t widget) {
    static GrRawFn_Rwindow_set_content s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_content");
    }
    if (!s_fn) { return; }
    s_fn(window, widget);
}

uint32_t goose_raven_raw_Rwindow_get_content(uint32_t window) {
    static GrRawFn_Rwindow_get_content s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_content");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_set_title(uint32_t window, GrRawBytesRo title) {
    static GrRawFn_Rwindow_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(window, title_c);
    if (title_heap) { free(title_c); }
}

int64_t goose_raven_raw_Rwindow_get_title(uint32_t window, GrRawBytesRw dst) {
    static GrRawFn_Rwindow_get_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_title");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(window);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwindow_set_size(uint32_t window, int32_t width, int32_t height) {
    static GrRawFn_Rwindow_set_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_size");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)width, (int)height);
}

void goose_raven_raw_Rwindow_get_size(uint32_t window, int32_t *width, int32_t *height) {
    static GrRawFn_Rwindow_get_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_size");
    }
    if (!s_fn) { return; }
    int width_tmp = (int)(width ? *width : 0);
    int height_tmp = (int)(height ? *height : 0);
    s_fn(window, &width_tmp, &height_tmp);
    if (width) { *width = (int32_t)width_tmp; }
    if (height) { *height = (int32_t)height_tmp; }
}

void goose_raven_raw_Rwindow_get_safe_area(uint32_t window, GrRaw_RInsets *insets) {
    static GrRawFn_Rwindow_get_safe_area s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_safe_area");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawAbi_RInsets *)(void *)insets);
}

void goose_raven_raw_Rwindow_get_keyboard_area(uint32_t window, GrRaw_RInsets *insets) {
    static GrRawFn_Rwindow_get_keyboard_area s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_keyboard_area");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawAbi_RInsets *)(void *)insets);
}

void goose_raven_raw_Rwindow_clear_focus(uint32_t window) {
    static GrRawFn_Rwindow_clear_focus s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_clear_focus");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_set_back_enabled(uint32_t window, int32_t enabled) {
    static GrRawFn_Rwindow_set_back_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_back_enabled");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)enabled);
}

int32_t goose_raven_raw_Rwindow_wants_back(uint32_t window) {
    static GrRawFn_Rwindow_wants_back s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_wants_back");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_set_min_size(uint32_t window, int32_t width, int32_t height) {
    static GrRawFn_Rwindow_set_min_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_min_size");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)width, (int)height);
}

void goose_raven_raw_Rwindow_set_position(uint32_t window, int32_t x, int32_t y) {
    static GrRawFn_Rwindow_set_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_position");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)x, (int)y);
}

void goose_raven_raw_Rwindow_get_position(uint32_t window, int32_t *x, int32_t *y) {
    static GrRawFn_Rwindow_get_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_position");
    }
    if (!s_fn) { return; }
    int x_tmp = (int)(x ? *x : 0);
    int y_tmp = (int)(y ? *y : 0);
    s_fn(window, &x_tmp, &y_tmp);
    if (x) { *x = (int32_t)x_tmp; }
    if (y) { *y = (int32_t)y_tmp; }
}

void goose_raven_raw_Rwindow_get_framebuffer_size(uint32_t window, int32_t *width, int32_t *height) {
    static GrRawFn_Rwindow_get_framebuffer_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_framebuffer_size");
    }
    if (!s_fn) { return; }
    int width_tmp = (int)(width ? *width : 0);
    int height_tmp = (int)(height ? *height : 0);
    s_fn(window, &width_tmp, &height_tmp);
    if (width) { *width = (int32_t)width_tmp; }
    if (height) { *height = (int32_t)height_tmp; }
}

float goose_raven_raw_Rwindow_get_scale(uint32_t window) {
    static GrRawFn_Rwindow_get_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_scale");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_show(uint32_t window) {
    static GrRawFn_Rwindow_show s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_show");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_hide(uint32_t window) {
    static GrRawFn_Rwindow_hide s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_hide");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_focus(uint32_t window) {
    static GrRawFn_Rwindow_focus s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_focus");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_maximize(uint32_t window) {
    static GrRawFn_Rwindow_maximize s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_maximize");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_minimize(uint32_t window) {
    static GrRawFn_Rwindow_minimize s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_minimize");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_restore(uint32_t window) {
    static GrRawFn_Rwindow_restore s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_restore");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

int32_t goose_raven_raw_Rwindow_is_maximized(uint32_t window) {
    static GrRawFn_Rwindow_is_maximized s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_maximized");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_minimized(uint32_t window) {
    static GrRawFn_Rwindow_is_minimized s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_minimized");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_active(uint32_t window) {
    static GrRawFn_Rwindow_is_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_active");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_close(uint32_t window) {
    static GrRawFn_Rwindow_close s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_close");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_begin_move(uint32_t window) {
    static GrRawFn_Rwindow_begin_move s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_begin_move");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_begin_resize(uint32_t window, int32_t edge) {
    static GrRawFn_Rwindow_begin_resize s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_begin_resize");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RWindowEdge)edge);
}

void goose_raven_raw_Rwindow_set_icon(uint32_t window, GrRawBytesRo rgba, int32_t width, int32_t height) {
    static GrRawFn_Rwindow_set_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_icon");
    }
    if (!s_fn) { return; }
    if (!rgba.data || width <= 0 || height <= 0 || (int64_t)width * (int64_t)height > (rgba.len / 4)) { return; }
    s_fn(window, rgba.data, (int)width, (int)height);
}

void goose_raven_raw_Rwindow_set_clear_color(uint32_t window, float r, float g, float b, float a) {
    static GrRawFn_Rwindow_set_clear_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_clear_color");
    }
    if (!s_fn) { return; }
    s_fn(window, r, g, b, a);
}

void goose_raven_raw_Rwindow_set_background(uint32_t window, uint32_t texture) {
    static GrRawFn_Rwindow_set_background s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_background");
    }
    if (!s_fn) { return; }
    s_fn(window, texture);
}

int32_t goose_raven_raw_Rwindow_set_backdrop(uint32_t window, int32_t backdrop) {
    static GrRawFn_Rwindow_set_backdrop s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_backdrop");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (GrRawEnum_RBackdrop)backdrop));
    return res;
}

int32_t goose_raven_raw_Rwindow_get_backdrop(uint32_t window) {
    static GrRawFn_Rwindow_get_backdrop s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_backdrop");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_set_theme(uint32_t window, GrRawBytesRo name) {
    static GrRawFn_Rwindow_set_theme s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_theme");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(window, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int64_t goose_raven_raw_Rwindow_get_theme(uint32_t window, GrRawBytesRw dst) {
    static GrRawFn_Rwindow_get_theme s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_theme");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(window);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rwindow_has_own_theme(uint32_t window) {
    static GrRawFn_Rwindow_has_own_theme s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_has_own_theme");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_set_opacity(uint32_t window, float opacity) {
    static GrRawFn_Rwindow_set_opacity s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_opacity");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, opacity));
    return res;
}

float goose_raven_raw_Rwindow_get_opacity(uint32_t window) {
    static GrRawFn_Rwindow_get_opacity s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_opacity");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_set_topmost(uint32_t window, int32_t topmost) {
    static GrRawFn_Rwindow_set_topmost s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_topmost");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (int)topmost));
    return res;
}

int32_t goose_raven_raw_Rwindow_set_owner(uint32_t window, uint32_t owner) {
    static GrRawFn_Rwindow_set_owner s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_owner");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, owner));
    return res;
}

uint32_t goose_raven_raw_Rwindow_get_owner(uint32_t window) {
    static GrRawFn_Rwindow_get_owner s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_owner");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_set_picture_in_picture(uint32_t window, int32_t enabled) {
    static GrRawFn_Rwindow_set_picture_in_picture s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_picture_in_picture");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (int)enabled));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_picture_in_picture(uint32_t window) {
    static GrRawFn_Rwindow_is_picture_in_picture s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_picture_in_picture");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_set_picture_in_picture_layout(uint32_t window, int32_t width, int32_t height, int32_t corner) {
    static GrRawFn_Rwindow_set_picture_in_picture_layout s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_picture_in_picture_layout");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)width, (int)height, (GrRawEnum_RPictureInPictureCorner)corner);
}

void goose_raven_raw_Rwindow_center(uint32_t window) {
    static GrRawFn_Rwindow_center s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_center");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_set_inspector(uint32_t window, int32_t shown) {
    static GrRawFn_Rwindow_set_inspector s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_inspector");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)shown);
}

int32_t goose_raven_raw_Rwindow_is_inspector_shown(uint32_t window) {
    static GrRawFn_Rwindow_is_inspector_shown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_inspector_shown");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

uint32_t goose_raven_raw_Rwindow_get_inspector(uint32_t window) {
    static GrRawFn_Rwindow_get_inspector s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_inspector");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_splash_screen(uint32_t window) {
    static GrRawFn_Rwindow_is_splash_screen s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_splash_screen");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_request_redraw(uint32_t window) {
    static GrRawFn_Rwindow_request_redraw s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_request_redraw");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_set_continuous_redraw(uint32_t window, int32_t enabled) {
    static GrRawFn_Rwindow_set_continuous_redraw s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_continuous_redraw");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)enabled);
}

void goose_raven_raw_Rdrop_set_highlight_rect(float x, float y, float width, float height) {
    static GrRawFn_Rdrop_set_highlight_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdrop_set_highlight_rect");
    }
    if (!s_fn) { return; }
    s_fn(x, y, width, height);
}

uint32_t goose_raven_raw_Rwindow_get_focused_widget(uint32_t window) {
    static GrRawFn_Rwindow_get_focused_widget s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_focused_widget");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

uint32_t goose_raven_raw_Rwindow_get_hovered_widget(uint32_t window) {
    static GrRawFn_Rwindow_get_hovered_widget s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_hovered_widget");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_get_mouse_position(uint32_t window, float *x, float *y) {
    static GrRawFn_Rwindow_get_mouse_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_mouse_position");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(window, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

void goose_raven_raw_Rwindow_inject_mouse_move(uint32_t window, float x, float y) {
    static GrRawFn_Rwindow_inject_mouse_move s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_mouse_move");
    }
    if (!s_fn) { return; }
    s_fn(window, x, y);
}

void goose_raven_raw_Rwindow_inject_mouse_button(uint32_t window, int32_t button, int32_t pressed) {
    static GrRawFn_Rwindow_inject_mouse_button s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_mouse_button");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RMouseButton)button, (int)pressed);
}

void goose_raven_raw_Rwindow_inject_mouse_wheel(uint32_t window, float wheel_x, float wheel_y) {
    static GrRawFn_Rwindow_inject_mouse_wheel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_mouse_wheel");
    }
    if (!s_fn) { return; }
    s_fn(window, wheel_x, wheel_y);
}

void goose_raven_raw_Rwindow_inject_key(uint32_t window, int32_t key, int32_t pressed, uint32_t modifiers) {
    static GrRawFn_Rwindow_inject_key s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_key");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RKey)key, (int)pressed, modifiers);
}

void goose_raven_raw_Rwindow_inject_text(uint32_t window, GrRawBytesRo text) {
    static GrRawFn_Rwindow_inject_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(window, text_c);
    if (text_heap) { free(text_c); }
}

int32_t goose_raven_raw_Rwindow_inject_drag(uint32_t window, float x, float y, int32_t inside) {
    static GrRawFn_Rwindow_inject_drag s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_drag");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, x, y, (int)inside));
    return res;
}

int32_t goose_raven_raw_Rwindow_inject_back(uint32_t window) {
    static GrRawFn_Rwindow_inject_back s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_back");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_key_down(uint32_t window, int32_t key) {
    static GrRawFn_Rwindow_is_key_down s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_key_down");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (GrRawEnum_RKey)key));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_mouse_button_down(uint32_t window, int32_t button) {
    static GrRawFn_Rwindow_is_mouse_button_down s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_mouse_button_down");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (GrRawEnum_RMouseButton)button));
    return res;
}

uint32_t goose_raven_raw_Rwindow_get_modifiers(uint32_t window) {
    static GrRawFn_Rwindow_get_modifiers s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_modifiers");
    }
    if (!s_fn) { return 0; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_mouse_inside(uint32_t window) {
    static GrRawFn_Rwindow_is_mouse_inside s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_mouse_inside");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_wants_text_input(uint32_t window) {
    static GrRawFn_Rwindow_wants_text_input s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_wants_text_input");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_get_text_input_info(uint32_t window, GrRaw_RTextInputInfo *info) {
    static GrRawFn_Rwindow_get_text_input_info s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_text_input_info");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (GrRawAbi_RTextInputInfo *)(void *)info));
    return res;
}

int64_t goose_raven_raw_Rwindow_get_text_input_text(uint32_t window, GrRawBytesRw dst) {
    static GrRawFn_Rwindow_get_text_input_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_text_input_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(window);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rwindow_get_text_input_selection(uint32_t window, int32_t *start, int32_t *end) {
    static GrRawFn_Rwindow_get_text_input_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_text_input_selection");
    }
    if (!s_fn) { return 0; }
    int start_tmp = (int)(start ? *start : 0);
    int end_tmp = (int)(end ? *end : 0);
    int32_t res = (int32_t)(s_fn(window, &start_tmp, &end_tmp));
    if (start) { *start = (int32_t)start_tmp; }
    if (end) { *end = (int32_t)end_tmp; }
    return res;
}

int32_t goose_raven_raw_Rwindow_set_text_input_selection(uint32_t window, int32_t start, int32_t end) {
    static GrRawFn_Rwindow_set_text_input_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_text_input_selection");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (int)start, (int)end));
    return res;
}

int32_t goose_raven_raw_Rwindow_replace_text_input(uint32_t window, int32_t start, int32_t end, GrRawBytesRo text) {
    static GrRawFn_Rwindow_replace_text_input s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_replace_text_input");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(window, (int)start, (int)end, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

int32_t goose_raven_raw_Rwindow_has_popup(uint32_t window) {
    static GrRawFn_Rwindow_has_popup s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_has_popup");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_get_text_input_rect(uint32_t window, int32_t *x, int32_t *y, int32_t *width, int32_t *height) {
    static GrRawFn_Rwindow_get_text_input_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_text_input_rect");
    }
    if (!s_fn) { return 0; }
    int x_tmp = (int)(x ? *x : 0);
    int y_tmp = (int)(y ? *y : 0);
    int width_tmp = (int)(width ? *width : 0);
    int height_tmp = (int)(height ? *height : 0);
    int32_t res = (int32_t)(s_fn(window, &x_tmp, &y_tmp, &width_tmp, &height_tmp));
    if (x) { *x = (int32_t)x_tmp; }
    if (y) { *y = (int32_t)y_tmp; }
    if (width) { *width = (int32_t)width_tmp; }
    if (height) { *height = (int32_t)height_tmp; }
    return res;
}

int32_t goose_raven_raw_Rwindow_get_popup_count(uint32_t window) {
    static GrRawFn_Rwindow_get_popup_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_popup_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

uint32_t goose_raven_raw_Rwindow_get_popup(uint32_t window, int32_t index) {
    static GrRawFn_Rwindow_get_popup s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_popup");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window, (int)index));
    return res;
}

void goose_raven_raw_Rwindow_set_tab_navigation(uint32_t window, int32_t enabled) {
    static GrRawFn_Rwindow_set_tab_navigation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_tab_navigation");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)enabled);
}

int32_t goose_raven_raw_Rdrag_begin(uint32_t source, GrRawBytesRo type, GrRawBytesRo data, GrRawBytesRo label) {
    static GrRawFn_Rdrag_begin s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdrag_begin");
    }
    if (!s_fn) { return 0; }
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    char data_stack[512];
    int data_heap = 0;
    char *data_c = gr_raw_cstr(data, data_stack, sizeof(data_stack), &data_heap);
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(source, type_c, data_c, label_c));
    if (type_heap) { free(type_c); }
    if (data_heap) { free(data_c); }
    if (label_heap) { free(label_c); }
    return res;
}

int32_t goose_raven_raw_Rdrag_is_active(uint32_t window) {
    static GrRawFn_Rdrag_is_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdrag_is_active");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int64_t goose_raven_raw_Rdrag_get_type(uint32_t window, GrRawBytesRw dst) {
    static GrRawFn_Rdrag_get_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdrag_get_type");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(window);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rdrag_get_data(uint32_t window, GrRawBytesRw dst) {
    static GrRawFn_Rdrag_get_data s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdrag_get_data");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(window);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rdrag_cancel(uint32_t window) {
    static GrRawFn_Rdrag_cancel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdrag_cancel");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_register_shortcut(uint32_t window, int32_t key, uint32_t modifiers, GrRawBytesRo action) {
    static GrRawFn_Rwindow_register_shortcut s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_register_shortcut");
    }
    if (!s_fn) { return; }
    char action_stack[512];
    int action_heap = 0;
    char *action_c = gr_raw_cstr(action, action_stack, sizeof(action_stack), &action_heap);
    s_fn(window, (GrRawEnum_RKey)key, modifiers, action_c);
    if (action_heap) { free(action_c); }
}

void goose_raven_raw_Rwindow_unregister_shortcut(uint32_t window, int32_t key, uint32_t modifiers) {
    static GrRawFn_Rwindow_unregister_shortcut s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_unregister_shortcut");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RKey)key, modifiers);
}

void goose_raven_raw_Rtouch_get_settings(GrRaw_RTouchSettings *settings) {
    static GrRawFn_Rtouch_get_settings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtouch_get_settings");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RTouchSettings *)(void *)settings);
}

void goose_raven_raw_Rtouch_set_settings(GrRaw_RTouchSettings *settings) {
    static GrRawFn_Rtouch_set_settings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtouch_set_settings");
    }
    if (!s_fn) { return; }
    s_fn((const GrRawAbi_RTouchSettings *)(const void *)settings);
}

void goose_raven_raw_Rtouch_get_default_settings(GrRaw_RTouchSettings *settings) {
    static GrRawFn_Rtouch_get_default_settings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtouch_get_default_settings");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RTouchSettings *)(void *)settings);
}

void goose_raven_raw_Rwindow_set_touch_settings(uint32_t window, GrRaw_RTouchSettings *settings) {
    static GrRawFn_Rwindow_set_touch_settings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_touch_settings");
    }
    if (!s_fn) { return; }
    s_fn(window, (const GrRawAbi_RTouchSettings *)(const void *)settings);
}

void goose_raven_raw_Rwindow_get_touch_settings(uint32_t window, GrRaw_RTouchSettings *settings) {
    static GrRawFn_Rwindow_get_touch_settings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_touch_settings");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawAbi_RTouchSettings *)(void *)settings);
}

void goose_raven_raw_Rwidget_set_touch_mode(uint32_t widget, int32_t mode) {
    static GrRawFn_Rwidget_set_touch_mode s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_touch_mode");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RTouchMode)mode);
}

int32_t goose_raven_raw_Rwidget_get_touch_mode(uint32_t widget) {
    static GrRawFn_Rwidget_get_touch_mode s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_touch_mode");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_touch_gestures(uint32_t widget, int32_t enabled) {
    static GrRawFn_Rwidget_set_touch_gestures s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_touch_gestures");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)enabled);
}

int32_t goose_raven_raw_Rwidget_get_touch_gestures(uint32_t widget) {
    static GrRawFn_Rwidget_get_touch_gestures s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_touch_gestures");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_pen_mouse(uint32_t widget, int32_t enabled) {
    static GrRawFn_Rwidget_set_pen_mouse s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_pen_mouse");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)enabled);
}

int32_t goose_raven_raw_Rwidget_get_pen_mouse(uint32_t widget) {
    static GrRawFn_Rwidget_get_pen_mouse s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_pen_mouse");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

int32_t goose_raven_raw_Rwindow_get_touch_count(uint32_t window) {
    static GrRawFn_Rwindow_get_touch_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_touch_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_pen_in_range(uint32_t window) {
    static GrRawFn_Rwindow_is_pen_in_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_pen_in_range");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_is_touch_active(uint32_t window) {
    static GrRawFn_Rwindow_is_touch_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_is_touch_active");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

void goose_raven_raw_Rwindow_inject_touch(uint32_t window, int32_t id, int32_t phase, float x, float y) {
    static GrRawFn_Rwindow_inject_touch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_touch");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)id, (GrRawEnum_RTouchPhase)phase, x, y);
}

void goose_raven_raw_Rwindow_inject_pen(uint32_t window, int32_t phase, float x, float y, float pressure, float tilt_x, float tilt_y, uint32_t buttons, int32_t eraser) {
    static GrRawFn_Rwindow_inject_pen s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_pen");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RPenPhase)phase, x, y, pressure, tilt_x, tilt_y, buttons, (int)eraser);
}

void goose_raven_raw_Rwindow_inject_trackpad_gesture(uint32_t window, int32_t kind, int32_t phase, float x, float y, float scale_delta, float rotation_delta, float pan_x, float pan_y, int32_t fingers) {
    static GrRawFn_Rwindow_inject_trackpad_gesture s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_trackpad_gesture");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RGestureKind)kind, (GrRawEnum_RGesturePhase)phase, x, y, scale_delta, rotation_delta, pan_x, pan_y, (int)fingers);
}

void goose_raven_raw_Rwindow_inject_trackpad_scroll(uint32_t window, float dx, float dy) {
    static GrRawFn_Rwindow_inject_trackpad_scroll s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_trackpad_scroll");
    }
    if (!s_fn) { return; }
    s_fn(window, dx, dy);
}

void goose_raven_raw_Rwindow_inject_trackpad_scroll_end(uint32_t window) {
    static GrRawFn_Rwindow_inject_trackpad_scroll_end s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_inject_trackpad_scroll_end");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rwindow_advance_touch(uint32_t window, double seconds) {
    static GrRawFn_Rwindow_advance_touch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_advance_touch");
    }
    if (!s_fn) { return; }
    s_fn(window, seconds);
}

void goose_raven_raw_Rlook_set(int32_t look) {
    static GrRawFn_Rlook_set s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlook_set");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RLook)look);
}

int32_t goose_raven_raw_Rlook_get(void) {
    static GrRawFn_Rlook_get s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlook_get");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtheme_apply(int32_t theme) {
    static GrRawFn_Rtheme_apply s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_apply");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RTheme)theme);
}

void goose_raven_raw_Rtheme_set_color(int32_t role, float r, float g, float b, float a) {
    static GrRawFn_Rtheme_set_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_color");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RColorRole)role, r, g, b, a);
}

void goose_raven_raw_Rtheme_get_color(int32_t role, float *r, float *g, float *b, float *a) {
    static GrRawFn_Rtheme_get_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_color");
    }
    if (!s_fn) { return; }
    float r_tmp = (float)(r ? *r : 0);
    float g_tmp = (float)(g ? *g : 0);
    float b_tmp = (float)(b ? *b : 0);
    float a_tmp = (float)(a ? *a : 0);
    s_fn((GrRawEnum_RColorRole)role, &r_tmp, &g_tmp, &b_tmp, &a_tmp);
    if (r) { *r = (float)r_tmp; }
    if (g) { *g = (float)g_tmp; }
    if (b) { *b = (float)b_tmp; }
    if (a) { *a = (float)a_tmp; }
}

void goose_raven_raw_Rtheme_set_metric(int32_t metric, float value) {
    static GrRawFn_Rtheme_set_metric s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_metric");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RMetric)metric, value);
}

float goose_raven_raw_Rtheme_get_metric(int32_t metric) {
    static GrRawFn_Rtheme_get_metric s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_metric");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn((GrRawEnum_RMetric)metric));
    return res;
}

void goose_raven_raw_Rtheme_set_material(int32_t material) {
    static GrRawFn_Rtheme_set_material s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_material");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RMaterial)material);
}

int32_t goose_raven_raw_Rtheme_get_material(void) {
    static GrRawFn_Rtheme_get_material s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_material");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtheme_set_font(uint32_t font) {
    static GrRawFn_Rtheme_set_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_font");
    }
    if (!s_fn) { return; }
    s_fn(font);
}

uint32_t goose_raven_raw_Rtheme_get_font(void) {
    static GrRawFn_Rtheme_get_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_font");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtheme_set_accent(float r, float g, float b) {
    static GrRawFn_Rtheme_set_accent s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_accent");
    }
    if (!s_fn) { return; }
    s_fn(r, g, b);
}

void goose_raven_raw_Rtheme_set_dark(int32_t dark) {
    static GrRawFn_Rtheme_set_dark s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_dark");
    }
    if (!s_fn) { return; }
    s_fn((int)dark);
}

int32_t goose_raven_raw_Rtheme_get_system_dark(void) {
    static GrRawFn_Rtheme_get_system_dark s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_system_dark");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtheme_follow_system(int32_t enabled) {
    static GrRawFn_Rtheme_follow_system s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_follow_system");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Rtheme_is_dark(void) {
    static GrRawFn_Rtheme_is_dark s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_is_dark");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtheme_set_wallpaper(uint32_t texture) {
    static GrRawFn_Rtheme_set_wallpaper s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_wallpaper");
    }
    if (!s_fn) { return; }
    s_fn(texture);
}

uint32_t goose_raven_raw_Rtheme_get_wallpaper(void) {
    static GrRawFn_Rtheme_get_wallpaper s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_wallpaper");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtheme_set_style_color(GrRawBytesRo widget, GrRawBytesRo style_class, int32_t role, float r, float g, float b, float a) {
    static GrRawFn_Rtheme_set_style_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_style_color");
    }
    if (!s_fn) { return; }
    char widget_stack[512];
    int widget_heap = 0;
    char *widget_c = gr_raw_cstr(widget, widget_stack, sizeof(widget_stack), &widget_heap);
    char style_class_stack[512];
    int style_class_heap = 0;
    char *style_class_c = gr_raw_cstr(style_class, style_class_stack, sizeof(style_class_stack), &style_class_heap);
    s_fn(widget_c, style_class_c, (GrRawEnum_RColorRole)role, r, g, b, a);
    if (widget_heap) { free(widget_c); }
    if (style_class_heap) { free(style_class_c); }
}

void goose_raven_raw_Rtheme_set_style_metric(GrRawBytesRo widget, GrRawBytesRo style_class, int32_t metric, float value) {
    static GrRawFn_Rtheme_set_style_metric s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_style_metric");
    }
    if (!s_fn) { return; }
    char widget_stack[512];
    int widget_heap = 0;
    char *widget_c = gr_raw_cstr(widget, widget_stack, sizeof(widget_stack), &widget_heap);
    char style_class_stack[512];
    int style_class_heap = 0;
    char *style_class_c = gr_raw_cstr(style_class, style_class_stack, sizeof(style_class_stack), &style_class_heap);
    s_fn(widget_c, style_class_c, (GrRawEnum_RMetric)metric, value);
    if (widget_heap) { free(widget_c); }
    if (style_class_heap) { free(style_class_c); }
}

void goose_raven_raw_Rtheme_set_style_material(GrRawBytesRo widget, GrRawBytesRo style_class, int32_t material) {
    static GrRawFn_Rtheme_set_style_material s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_style_material");
    }
    if (!s_fn) { return; }
    char widget_stack[512];
    int widget_heap = 0;
    char *widget_c = gr_raw_cstr(widget, widget_stack, sizeof(widget_stack), &widget_heap);
    char style_class_stack[512];
    int style_class_heap = 0;
    char *style_class_c = gr_raw_cstr(style_class, style_class_stack, sizeof(style_class_stack), &style_class_heap);
    s_fn(widget_c, style_class_c, (GrRawEnum_RMaterial)material);
    if (widget_heap) { free(widget_c); }
    if (style_class_heap) { free(style_class_c); }
}

void goose_raven_raw_Rtheme_clear_styles(void) {
    static GrRawFn_Rtheme_clear_styles s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_clear_styles");
    }
    if (!s_fn) { return; }
    s_fn();
}

int64_t goose_raven_raw_Rtheme_load(GrRawBytesRo path, GrRawBytesRw dst) {
    static GrRawFn_Rtheme_load s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_load");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    const char *res = s_fn(path_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (path_heap) { free(path_c); }
    return copied;
}

int64_t goose_raven_raw_Rtheme_load_from_memory(GrRawBytesRo xml, GrRawBytesRw dst) {
    static GrRawFn_Rtheme_load_from_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_load_from_memory");
    }
    if (!s_fn) { return 0; }
    const char *xml_ptr = (xml.data && xml.len > 0) ? (const char *)xml.data : "";
    size_t xml_len = xml.len > 0 ? (size_t)xml.len : 0u;
    const char *res = s_fn(xml_ptr, xml_len);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rtheme_use(GrRawBytesRo name) {
    static GrRawFn_Rtheme_use s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_use");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int64_t goose_raven_raw_Rtheme_get_name(GrRawBytesRw dst) {
    static GrRawFn_Rtheme_get_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn();
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rtheme_get_count(void) {
    static GrRawFn_Rtheme_get_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rtheme_get_name_at(int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rtheme_get_name_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_name_at");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rtheme_save(GrRawBytesRo path, GrRawBytesRo name) {
    static GrRawFn_Rtheme_save s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_save");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(path_c, name_c));
    if (path_heap) { free(path_c); }
    if (name_heap) { free(name_c); }
    return res;
}

uint32_t goose_raven_raw_Rfont_create(GrRawBytesRo data) {
    static GrRawFn_Rfont_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *data_ptr = (data.data && data.len > 0) ? (const char *)data.data : "";
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    uint32_t res = (uint32_t)(s_fn(data_ptr, data_len));
    return res;
}

uint32_t goose_raven_raw_Rfont_create_from_file(GrRawBytesRo path) {
    static GrRawFn_Rfont_create_from_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_create_from_file");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rfont_destroy(uint32_t font) {
    static GrRawFn_Rfont_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_destroy");
    }
    if (!s_fn) { return; }
    s_fn(font);
}

int32_t goose_raven_raw_Rfont_is_valid(uint32_t font) {
    static GrRawFn_Rfont_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(font));
    return res;
}

uint32_t goose_raven_raw_Rfont_get_default(void) {
    static GrRawFn_Rfont_get_default s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_get_default");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

uint32_t goose_raven_raw_Rfont_get_monospace(void) {
    static GrRawFn_Rfont_get_monospace s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_get_monospace");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rfont_set_fallback(uint32_t font, uint32_t fallback) {
    static GrRawFn_Rfont_set_fallback s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_set_fallback");
    }
    if (!s_fn) { return; }
    s_fn(font, fallback);
}

void goose_raven_raw_Rfont_set_variant(uint32_t font, int32_t style, uint32_t variant) {
    static GrRawFn_Rfont_set_variant s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_set_variant");
    }
    if (!s_fn) { return; }
    s_fn(font, (GrRawEnum_RFontStyle)style, variant);
}

uint32_t goose_raven_raw_Rfont_get_variant(uint32_t font, int32_t style) {
    static GrRawFn_Rfont_get_variant s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_get_variant");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(font, (GrRawEnum_RFontStyle)style));
    return res;
}

void goose_raven_raw_Rfont_measure_text(uint32_t font, float size, GrRawBytesRo text, float *width, float *height) {
    static GrRawFn_Rfont_measure_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfont_measure_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    float width_tmp = (float)(width ? *width : 0);
    float height_tmp = (float)(height ? *height : 0);
    s_fn(font, size, text_c, &width_tmp, &height_tmp);
    if (text_heap) { free(text_c); }
    if (width) { *width = (float)width_tmp; }
    if (height) { *height = (float)height_tmp; }
}

uint32_t goose_raven_raw_Rtexture_create(GrRawBytesRo data) {
    static GrRawFn_Rtexture_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *data_ptr = (data.data && data.len > 0) ? (const char *)data.data : "";
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    uint32_t res = (uint32_t)(s_fn(data_ptr, data_len));
    return res;
}

uint32_t goose_raven_raw_Rtexture_create_async(GrRawBytesRo data) {
    static GrRawFn_Rtexture_create_async s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_create_async");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *data_ptr = (data.data && data.len > 0) ? (const char *)data.data : "";
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    uint32_t res = (uint32_t)(s_fn(data_ptr, data_len));
    return res;
}

uint32_t goose_raven_raw_Rtexture_create_from_svg(GrRawBytesRo svg, float scale) {
    static GrRawFn_Rtexture_create_from_svg s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_create_from_svg");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *svg_ptr = (svg.data && svg.len > 0) ? (const char *)svg.data : "";
    size_t svg_len = svg.len > 0 ? (size_t)svg.len : 0u;
    uint32_t res = (uint32_t)(s_fn(svg_ptr, svg_len, scale));
    return res;
}

float goose_raven_raw_Rtexture_get_density(uint32_t texture) {
    static GrRawFn_Rtexture_get_density s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_get_density");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(texture));
    return res;
}

uint32_t goose_raven_raw_Rtexture_create_from_file(GrRawBytesRo path) {
    static GrRawFn_Rtexture_create_from_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_create_from_file");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

uint32_t goose_raven_raw_Rtexture_create_from_file_async(GrRawBytesRo path) {
    static GrRawFn_Rtexture_create_from_file_async s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_create_from_file_async");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

uint32_t goose_raven_raw_Rtexture_create_from_pixels(GrRawBytesRo rgba, int32_t width, int32_t height) {
    static GrRawFn_Rtexture_create_from_pixels s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_create_from_pixels");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    if (!rgba.data || width <= 0 || height <= 0 || (int64_t)width * (int64_t)height > (rgba.len / 4)) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(rgba.data, (int)width, (int)height));
    return res;
}

void goose_raven_raw_Rtexture_update(uint32_t texture, GrRawBytesRo rgba, int32_t width, int32_t height) {
    static GrRawFn_Rtexture_update s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_update");
    }
    if (!s_fn) { return; }
    if (!rgba.data || width <= 0 || height <= 0 || (int64_t)width * (int64_t)height > (rgba.len / 4)) { return; }
    s_fn(texture, rgba.data, (int)width, (int)height);
}

int32_t goose_raven_raw_Rtexture_is_ready(uint32_t texture) {
    static GrRawFn_Rtexture_is_ready s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_is_ready");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(texture));
    return res;
}

void goose_raven_raw_Rtexture_wait(uint32_t texture) {
    static GrRawFn_Rtexture_wait s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_wait");
    }
    if (!s_fn) { return; }
    s_fn(texture);
}

void goose_raven_raw_Rtexture_destroy(uint32_t texture) {
    static GrRawFn_Rtexture_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_destroy");
    }
    if (!s_fn) { return; }
    s_fn(texture);
}

int32_t goose_raven_raw_Rtexture_is_valid(uint32_t texture) {
    static GrRawFn_Rtexture_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(texture));
    return res;
}

void goose_raven_raw_Rtexture_get_size(uint32_t texture, int32_t *width, int32_t *height) {
    static GrRawFn_Rtexture_get_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_get_size");
    }
    if (!s_fn) { return; }
    int width_tmp = (int)(width ? *width : 0);
    int height_tmp = (int)(height ? *height : 0);
    s_fn(texture, &width_tmp, &height_tmp);
    if (width) { *width = (int32_t)width_tmp; }
    if (height) { *height = (int32_t)height_tmp; }
}

void goose_raven_raw_Rtexture_set_filter(uint32_t texture, int32_t filter) {
    static GrRawFn_Rtexture_set_filter s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtexture_set_filter");
    }
    if (!s_fn) { return; }
    s_fn(texture, (GrRawEnum_RFilterType)filter);
}

uint32_t goose_raven_raw_Rwidget_create(int32_t type) {
    static GrRawFn_Rwidget_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn((GrRawEnum_RWidgetType)type));
    return res;
}

void goose_raven_raw_Rwidget_destroy(uint32_t widget) {
    static GrRawFn_Rwidget_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_destroy");
    }
    if (!s_fn) { return; }
    s_fn(widget);
}

int32_t goose_raven_raw_Rwidget_is_valid(uint32_t widget) {
    static GrRawFn_Rwidget_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

int32_t goose_raven_raw_Rwidget_get_type(uint32_t widget) {
    static GrRawFn_Rwidget_get_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_type");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

uint32_t goose_raven_raw_Rwidget_add_child(uint32_t parent, uint32_t child) {
    static GrRawFn_Rwidget_add_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_add_child");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(parent, child));
    return res;
}

uint32_t goose_raven_raw_Rwidget_insert_child(uint32_t parent, uint32_t child, int32_t index) {
    static GrRawFn_Rwidget_insert_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_insert_child");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(parent, child, (int)index));
    return res;
}

void goose_raven_raw_Rwidget_remove_child(uint32_t parent, uint32_t child) {
    static GrRawFn_Rwidget_remove_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_remove_child");
    }
    if (!s_fn) { return; }
    s_fn(parent, child);
}

void goose_raven_raw_Rwidget_clear_children(uint32_t parent) {
    static GrRawFn_Rwidget_clear_children s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_clear_children");
    }
    if (!s_fn) { return; }
    s_fn(parent);
}

uint32_t goose_raven_raw_Rwidget_get_parent(uint32_t widget) {
    static GrRawFn_Rwidget_get_parent s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_parent");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(widget));
    return res;
}

int32_t goose_raven_raw_Rwidget_get_child_count(uint32_t widget) {
    static GrRawFn_Rwidget_get_child_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_child_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

uint32_t goose_raven_raw_Rwidget_get_child(uint32_t widget, int32_t index) {
    static GrRawFn_Rwidget_get_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_child");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(widget, (int)index));
    return res;
}

uint32_t goose_raven_raw_Rwidget_get_window(uint32_t widget) {
    static GrRawFn_Rwidget_get_window s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_window");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_name(uint32_t widget, GrRawBytesRo name) {
    static GrRawFn_Rwidget_set_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(widget, name_c);
    if (name_heap) { free(name_c); }
}

int64_t goose_raven_raw_Rwidget_get_name(uint32_t widget, GrRawBytesRw dst) {
    static GrRawFn_Rwidget_get_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(widget);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

uint32_t goose_raven_raw_Rwidget_find(uint32_t scope, GrRawBytesRo name) {
    static GrRawFn_Rwidget_find s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_find");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    uint32_t res = (uint32_t)(s_fn(scope, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

void goose_raven_raw_Rslot_set_padding(uint32_t child, float left, float top, float right, float bottom) {
    static GrRawFn_Rslot_set_padding s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_padding");
    }
    if (!s_fn) { return; }
    s_fn(child, left, top, right, bottom);
}

void goose_raven_raw_Rslot_set_halign(uint32_t child, int32_t align) {
    static GrRawFn_Rslot_set_halign s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_halign");
    }
    if (!s_fn) { return; }
    s_fn(child, (GrRawEnum_RHAlign)align);
}

void goose_raven_raw_Rslot_set_valign(uint32_t child, int32_t align) {
    static GrRawFn_Rslot_set_valign s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_valign");
    }
    if (!s_fn) { return; }
    s_fn(child, (GrRawEnum_RVAlign)align);
}

void goose_raven_raw_Rslot_set_auto(uint32_t child) {
    static GrRawFn_Rslot_set_auto s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_auto");
    }
    if (!s_fn) { return; }
    s_fn(child);
}

void goose_raven_raw_Rslot_set_fill(uint32_t child, float coefficient) {
    static GrRawFn_Rslot_set_fill s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_fill");
    }
    if (!s_fn) { return; }
    s_fn(child, coefficient);
}

void goose_raven_raw_Rslot_set_max_size(uint32_t child, float max_size) {
    static GrRawFn_Rslot_set_max_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_max_size");
    }
    if (!s_fn) { return; }
    s_fn(child, max_size);
}

void goose_raven_raw_Rslot_set_grid(uint32_t child, int32_t column, int32_t row) {
    static GrRawFn_Rslot_set_grid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_grid");
    }
    if (!s_fn) { return; }
    s_fn(child, (int)column, (int)row);
}

void goose_raven_raw_Rslot_set_grid_span(uint32_t child, int32_t column_span, int32_t row_span) {
    static GrRawFn_Rslot_set_grid_span s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_grid_span");
    }
    if (!s_fn) { return; }
    s_fn(child, (int)column_span, (int)row_span);
}

void goose_raven_raw_Rslot_set_anchors(uint32_t child, float min_x, float min_y, float max_x, float max_y) {
    static GrRawFn_Rslot_set_anchors s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_anchors");
    }
    if (!s_fn) { return; }
    s_fn(child, min_x, min_y, max_x, max_y);
}

void goose_raven_raw_Rslot_set_position(uint32_t child, float x, float y) {
    static GrRawFn_Rslot_set_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_position");
    }
    if (!s_fn) { return; }
    s_fn(child, x, y);
}

void goose_raven_raw_Rslot_set_size(uint32_t child, float width, float height) {
    static GrRawFn_Rslot_set_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_size");
    }
    if (!s_fn) { return; }
    s_fn(child, width, height);
}

void goose_raven_raw_Rslot_set_alignment(uint32_t child, float x, float y) {
    static GrRawFn_Rslot_set_alignment s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_alignment");
    }
    if (!s_fn) { return; }
    s_fn(child, x, y);
}

void goose_raven_raw_Rslot_set_title(uint32_t child, GrRawBytesRo title) {
    static GrRawFn_Rslot_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslot_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(child, title_c);
    if (title_heap) { free(title_c); }
}

void goose_raven_raw_Rwidget_set_visibility(uint32_t widget, int32_t visibility) {
    static GrRawFn_Rwidget_set_visibility s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_visibility");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RVisibility)visibility);
}

int32_t goose_raven_raw_Rwidget_get_visibility(uint32_t widget) {
    static GrRawFn_Rwidget_get_visibility s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_visibility");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_enabled(uint32_t widget, int32_t enabled) {
    static GrRawFn_Rwidget_set_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_enabled");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)enabled);
}

int32_t goose_raven_raw_Rwidget_is_enabled(uint32_t widget) {
    static GrRawFn_Rwidget_is_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_is_enabled");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_hit_testable(uint32_t widget, int32_t hit_testable) {
    static GrRawFn_Rwidget_set_hit_testable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_hit_testable");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)hit_testable);
}

void goose_raven_raw_Rwidget_set_opacity(uint32_t widget, float opacity) {
    static GrRawFn_Rwidget_set_opacity s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_opacity");
    }
    if (!s_fn) { return; }
    s_fn(widget, opacity);
}

void goose_raven_raw_Rwidget_set_transition(uint32_t widget, int32_t transition, float delay_seconds) {
    static GrRawFn_Rwidget_set_transition s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_transition");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RTransition)transition, delay_seconds);
}

void goose_raven_raw_Rwidget_play_transition(uint32_t widget, int32_t transition, float delay_seconds) {
    static GrRawFn_Rwidget_play_transition s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_play_transition");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RTransition)transition, delay_seconds);
}

void goose_raven_raw_Rwidget_set_clipping(uint32_t widget, int32_t clip) {
    static GrRawFn_Rwidget_set_clipping s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_clipping");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)clip);
}

void goose_raven_raw_Rwidget_set_tooltip(uint32_t widget, GrRawBytesRo text) {
    static GrRawFn_Rwidget_set_tooltip s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_tooltip");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(widget, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rwidget_get_tooltip(uint32_t widget, GrRawBytesRw dst) {
    static GrRawFn_Rwidget_get_tooltip s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_tooltip");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(widget);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwidget_set_cursor(uint32_t widget, int32_t cursor) {
    static GrRawFn_Rwidget_set_cursor s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_cursor");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RCursor)cursor);
}

void goose_raven_raw_Rwidget_set_size(uint32_t widget, float width, float height) {
    static GrRawFn_Rwidget_set_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_size");
    }
    if (!s_fn) { return; }
    s_fn(widget, width, height);
}

void goose_raven_raw_Rwidget_set_min_size(uint32_t widget, float width, float height) {
    static GrRawFn_Rwidget_set_min_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_min_size");
    }
    if (!s_fn) { return; }
    s_fn(widget, width, height);
}

void goose_raven_raw_Rwidget_set_max_size(uint32_t widget, float width, float height) {
    static GrRawFn_Rwidget_set_max_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_max_size");
    }
    if (!s_fn) { return; }
    s_fn(widget, width, height);
}

void goose_raven_raw_Rwidget_get_rect(uint32_t widget, float *x, float *y, float *width, float *height) {
    static GrRawFn_Rwidget_get_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_rect");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    float width_tmp = (float)(width ? *width : 0);
    float height_tmp = (float)(height ? *height : 0);
    s_fn(widget, &x_tmp, &y_tmp, &width_tmp, &height_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
    if (width) { *width = (float)width_tmp; }
    if (height) { *height = (float)height_tmp; }
}

void goose_raven_raw_Rwidget_get_desired_size(uint32_t widget, float *width, float *height) {
    static GrRawFn_Rwidget_get_desired_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_desired_size");
    }
    if (!s_fn) { return; }
    float width_tmp = (float)(width ? *width : 0);
    float height_tmp = (float)(height ? *height : 0);
    s_fn(widget, &width_tmp, &height_tmp);
    if (width) { *width = (float)width_tmp; }
    if (height) { *height = (float)height_tmp; }
}

int32_t goose_raven_raw_Rwidget_is_hovered(uint32_t widget) {
    static GrRawFn_Rwidget_is_hovered s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_is_hovered");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_focusable(uint32_t widget, int32_t focusable) {
    static GrRawFn_Rwidget_set_focusable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_focusable");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)focusable);
}

void goose_raven_raw_Rwidget_focus(uint32_t widget) {
    static GrRawFn_Rwidget_focus s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_focus");
    }
    if (!s_fn) { return; }
    s_fn(widget);
}

int32_t goose_raven_raw_Rwidget_is_focused(uint32_t widget) {
    static GrRawFn_Rwidget_is_focused s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_is_focused");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_action(uint32_t widget, GrRawBytesRo action) {
    static GrRawFn_Rwidget_set_action s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_action");
    }
    if (!s_fn) { return; }
    char action_stack[512];
    int action_heap = 0;
    char *action_c = gr_raw_cstr(action, action_stack, sizeof(action_stack), &action_heap);
    s_fn(widget, action_c);
    if (action_heap) { free(action_c); }
}

int64_t goose_raven_raw_Rwidget_get_action(uint32_t widget, GrRawBytesRw dst) {
    static GrRawFn_Rwidget_get_action s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_action");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(widget);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwidget_set_window_drag(uint32_t widget, int32_t enabled) {
    static GrRawFn_Rwidget_set_window_drag s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_window_drag");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)enabled);
}

uint32_t goose_raven_raw_Rwidget_hit_test(uint32_t root, float x, float y) {
    static GrRawFn_Rwidget_hit_test s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_hit_test");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(root, x, y));
    return res;
}

uint32_t goose_raven_raw_Rwidget_pick(uint32_t root, float x, float y) {
    static GrRawFn_Rwidget_pick s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_pick");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(root, x, y));
    return res;
}

void goose_raven_raw_Rwidget_set_context_menu(uint32_t widget, uint32_t menu) {
    static GrRawFn_Rwidget_set_context_menu s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_context_menu");
    }
    if (!s_fn) { return; }
    s_fn(widget, menu);
}

void goose_raven_raw_Rwidget_invalidate(uint32_t widget) {
    static GrRawFn_Rwidget_invalidate s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_invalidate");
    }
    if (!s_fn) { return; }
    s_fn(widget);
}

void goose_raven_raw_Rwidget_set_color(uint32_t widget, int32_t role, float r, float g, float b, float a) {
    static GrRawFn_Rwidget_set_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_color");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RColorRole)role, r, g, b, a);
}

void goose_raven_raw_Rwidget_clear_color(uint32_t widget, int32_t role) {
    static GrRawFn_Rwidget_clear_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_clear_color");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RColorRole)role);
}

void goose_raven_raw_Rwidget_get_color(uint32_t widget, int32_t role, float *r, float *g, float *b, float *a) {
    static GrRawFn_Rwidget_get_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_color");
    }
    if (!s_fn) { return; }
    float r_tmp = (float)(r ? *r : 0);
    float g_tmp = (float)(g ? *g : 0);
    float b_tmp = (float)(b ? *b : 0);
    float a_tmp = (float)(a ? *a : 0);
    s_fn(widget, (GrRawEnum_RColorRole)role, &r_tmp, &g_tmp, &b_tmp, &a_tmp);
    if (r) { *r = (float)r_tmp; }
    if (g) { *g = (float)g_tmp; }
    if (b) { *b = (float)b_tmp; }
    if (a) { *a = (float)a_tmp; }
}

void goose_raven_raw_Rwidget_set_material(uint32_t widget, int32_t material) {
    static GrRawFn_Rwidget_set_material s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_material");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RMaterial)material);
}

int32_t goose_raven_raw_Rwidget_get_material(uint32_t widget) {
    static GrRawFn_Rwidget_get_material s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_material");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_metric(uint32_t widget, int32_t metric, float value) {
    static GrRawFn_Rwidget_set_metric s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_metric");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RMetric)metric, value);
}

void goose_raven_raw_Rwidget_clear_metric(uint32_t widget, int32_t metric) {
    static GrRawFn_Rwidget_clear_metric s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_clear_metric");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RMetric)metric);
}

float goose_raven_raw_Rwidget_get_metric(uint32_t widget, int32_t metric) {
    static GrRawFn_Rwidget_get_metric s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_metric");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(widget, (GrRawEnum_RMetric)metric));
    return res;
}

void goose_raven_raw_Rwidget_set_class(uint32_t widget, GrRawBytesRo classes) {
    static GrRawFn_Rwidget_set_class s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_class");
    }
    if (!s_fn) { return; }
    char classes_stack[512];
    int classes_heap = 0;
    char *classes_c = gr_raw_cstr(classes, classes_stack, sizeof(classes_stack), &classes_heap);
    s_fn(widget, classes_c);
    if (classes_heap) { free(classes_c); }
}

int64_t goose_raven_raw_Rwidget_get_class(uint32_t widget, GrRawBytesRw dst) {
    static GrRawFn_Rwidget_get_class s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_class");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(widget);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwidget_add_class(uint32_t widget, GrRawBytesRo style_class) {
    static GrRawFn_Rwidget_add_class s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_add_class");
    }
    if (!s_fn) { return; }
    char style_class_stack[512];
    int style_class_heap = 0;
    char *style_class_c = gr_raw_cstr(style_class, style_class_stack, sizeof(style_class_stack), &style_class_heap);
    s_fn(widget, style_class_c);
    if (style_class_heap) { free(style_class_c); }
}

void goose_raven_raw_Rwidget_remove_class(uint32_t widget, GrRawBytesRo style_class) {
    static GrRawFn_Rwidget_remove_class s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_remove_class");
    }
    if (!s_fn) { return; }
    char style_class_stack[512];
    int style_class_heap = 0;
    char *style_class_c = gr_raw_cstr(style_class, style_class_stack, sizeof(style_class_stack), &style_class_heap);
    s_fn(widget, style_class_c);
    if (style_class_heap) { free(style_class_c); }
}

int32_t goose_raven_raw_Rwidget_has_class(uint32_t widget, GrRawBytesRo style_class) {
    static GrRawFn_Rwidget_has_class s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_has_class");
    }
    if (!s_fn) { return 0; }
    char style_class_stack[512];
    int style_class_heap = 0;
    char *style_class_c = gr_raw_cstr(style_class, style_class_stack, sizeof(style_class_stack), &style_class_heap);
    int32_t res = (int32_t)(s_fn(widget, style_class_c));
    if (style_class_heap) { free(style_class_c); }
    return res;
}

int32_t goose_raven_raw_Rwidget_set_theme(uint32_t widget, GrRawBytesRo name) {
    static GrRawFn_Rwidget_set_theme s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_theme");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(widget, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int64_t goose_raven_raw_Rwidget_get_theme(uint32_t widget, GrRawBytesRw dst) {
    static GrRawFn_Rwidget_get_theme s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_theme");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(widget);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwidget_set_font(uint32_t widget, uint32_t font) {
    static GrRawFn_Rwidget_set_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_font");
    }
    if (!s_fn) { return; }
    s_fn(widget, font);
}

uint32_t goose_raven_raw_Rwidget_get_font(uint32_t widget) {
    static GrRawFn_Rwidget_get_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_font");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rpanel_set_spacing(uint32_t panel, float spacing) {
    static GrRawFn_Rpanel_set_spacing s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpanel_set_spacing");
    }
    if (!s_fn) { return; }
    s_fn(panel, spacing);
}

float goose_raven_raw_Rpanel_get_spacing(uint32_t panel) {
    static GrRawFn_Rpanel_get_spacing s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpanel_get_spacing");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(panel));
    return res;
}

void goose_raven_raw_Rgrid_set_column_fill(uint32_t grid, int32_t column, float coefficient) {
    static GrRawFn_Rgrid_set_column_fill s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rgrid_set_column_fill");
    }
    if (!s_fn) { return; }
    s_fn(grid, (int)column, coefficient);
}

void goose_raven_raw_Rgrid_set_row_fill(uint32_t grid, int32_t row, float coefficient) {
    static GrRawFn_Rgrid_set_row_fill s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rgrid_set_row_fill");
    }
    if (!s_fn) { return; }
    s_fn(grid, (int)row, coefficient);
}

void goose_raven_raw_Runiform_grid_set_columns(uint32_t grid, int32_t columns) {
    static GrRawFn_Runiform_grid_set_columns s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Runiform_grid_set_columns");
    }
    if (!s_fn) { return; }
    s_fn(grid, (int)columns);
}

void goose_raven_raw_Runiform_grid_set_min_cell_size(uint32_t grid, float width, float height) {
    static GrRawFn_Runiform_grid_set_min_cell_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Runiform_grid_set_min_cell_size");
    }
    if (!s_fn) { return; }
    s_fn(grid, width, height);
}

void goose_raven_raw_Rborder_set_padding(uint32_t border, float left, float top, float right, float bottom) {
    static GrRawFn_Rborder_set_padding s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_padding");
    }
    if (!s_fn) { return; }
    s_fn(border, left, top, right, bottom);
}

void goose_raven_raw_Rborder_set_background(uint32_t border, float r, float g, float b, float a) {
    static GrRawFn_Rborder_set_background s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_background");
    }
    if (!s_fn) { return; }
    s_fn(border, r, g, b, a);
}

void goose_raven_raw_Rborder_set_outline(uint32_t border, float width, float r, float g, float b, float a) {
    static GrRawFn_Rborder_set_outline s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_outline");
    }
    if (!s_fn) { return; }
    s_fn(border, width, r, g, b, a);
}

void goose_raven_raw_Rborder_set_corner_radius(uint32_t border, float top_left, float top_right, float bottom_right, float bottom_left) {
    static GrRawFn_Rborder_set_corner_radius s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_corner_radius");
    }
    if (!s_fn) { return; }
    s_fn(border, top_left, top_right, bottom_right, bottom_left);
}

void goose_raven_raw_Rborder_set_shadow(uint32_t border, float blur, float offset_x, float offset_y) {
    static GrRawFn_Rborder_set_shadow s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_shadow");
    }
    if (!s_fn) { return; }
    s_fn(border, blur, offset_x, offset_y);
}

void goose_raven_raw_Rborder_set_material(uint32_t border, int32_t material) {
    static GrRawFn_Rborder_set_material s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_material");
    }
    if (!s_fn) { return; }
    s_fn(border, (GrRawEnum_RMaterial)material);
}

void goose_raven_raw_Rsize_box_set_aspect_ratio(uint32_t size_box, float ratio) {
    static GrRawFn_Rsize_box_set_aspect_ratio s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rsize_box_set_aspect_ratio");
    }
    if (!s_fn) { return; }
    s_fn(size_box, ratio);
}

void goose_raven_raw_Rspacer_set_size(uint32_t spacer, float width, float height) {
    static GrRawFn_Rspacer_set_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspacer_set_size");
    }
    if (!s_fn) { return; }
    s_fn(spacer, width, height);
}

void goose_raven_raw_Rscroll_box_set_orientation(uint32_t scroll_box, int32_t orientation) {
    static GrRawFn_Rscroll_box_set_orientation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscroll_box_set_orientation");
    }
    if (!s_fn) { return; }
    s_fn(scroll_box, (GrRawEnum_ROrientation)orientation);
}

void goose_raven_raw_Rscroll_box_set_scroll_both(uint32_t scroll_box, int32_t enabled) {
    static GrRawFn_Rscroll_box_set_scroll_both s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscroll_box_set_scroll_both");
    }
    if (!s_fn) { return; }
    s_fn(scroll_box, (int)enabled);
}

void goose_raven_raw_Rscroll_box_set_offset(uint32_t scroll_box, float x, float y) {
    static GrRawFn_Rscroll_box_set_offset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscroll_box_set_offset");
    }
    if (!s_fn) { return; }
    s_fn(scroll_box, x, y);
}

void goose_raven_raw_Rscroll_box_get_offset(uint32_t scroll_box, float *x, float *y) {
    static GrRawFn_Rscroll_box_get_offset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscroll_box_get_offset");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(scroll_box, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

void goose_raven_raw_Rscroll_box_scroll_to_end(uint32_t scroll_box) {
    static GrRawFn_Rscroll_box_scroll_to_end s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscroll_box_scroll_to_end");
    }
    if (!s_fn) { return; }
    s_fn(scroll_box);
}

void goose_raven_raw_Rwidget_scroll_into_view(uint32_t widget) {
    static GrRawFn_Rwidget_scroll_into_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_scroll_into_view");
    }
    if (!s_fn) { return; }
    s_fn(widget);
}

void goose_raven_raw_Rsplitter_set_orientation(uint32_t splitter, int32_t orientation) {
    static GrRawFn_Rsplitter_set_orientation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rsplitter_set_orientation");
    }
    if (!s_fn) { return; }
    s_fn(splitter, (GrRawEnum_ROrientation)orientation);
}

void goose_raven_raw_Rsplitter_set_min_pane_size(uint32_t splitter, float size) {
    static GrRawFn_Rsplitter_set_min_pane_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rsplitter_set_min_pane_size");
    }
    if (!s_fn) { return; }
    s_fn(splitter, size);
}

uint32_t goose_raven_raw_Rbackground_blur_create(void) {
    static GrRawFn_Rbackground_blur_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rbackground_blur_set_style(uint32_t blur, int32_t style) {
    static GrRawFn_Rbackground_blur_set_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_style");
    }
    if (!s_fn) { return; }
    s_fn(blur, (GrRawEnum_RBlurStyle)style);
}

int32_t goose_raven_raw_Rbackground_blur_get_style(uint32_t blur) {
    static GrRawFn_Rbackground_blur_get_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_get_style");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(blur));
    return res;
}

void goose_raven_raw_Rbackground_blur_set_radius(uint32_t blur, float radius) {
    static GrRawFn_Rbackground_blur_set_radius s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_radius");
    }
    if (!s_fn) { return; }
    s_fn(blur, radius);
}

float goose_raven_raw_Rbackground_blur_get_radius(uint32_t blur) {
    static GrRawFn_Rbackground_blur_get_radius s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_get_radius");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(blur));
    return res;
}

void goose_raven_raw_Rbackground_blur_set_tint(uint32_t blur, float r, float g, float b, float a) {
    static GrRawFn_Rbackground_blur_set_tint s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_tint");
    }
    if (!s_fn) { return; }
    s_fn(blur, r, g, b, a);
}

void goose_raven_raw_Rbackground_blur_clear_tint(uint32_t blur) {
    static GrRawFn_Rbackground_blur_clear_tint s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_clear_tint");
    }
    if (!s_fn) { return; }
    s_fn(blur);
}

void goose_raven_raw_Rbackground_blur_set_saturation(uint32_t blur, float saturation) {
    static GrRawFn_Rbackground_blur_set_saturation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_saturation");
    }
    if (!s_fn) { return; }
    s_fn(blur, saturation);
}

void goose_raven_raw_Rbackground_blur_set_grain(uint32_t blur, float grain) {
    static GrRawFn_Rbackground_blur_set_grain s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_grain");
    }
    if (!s_fn) { return; }
    s_fn(blur, grain);
}

void goose_raven_raw_Rbackground_blur_set_corner_radius(uint32_t blur, float top_left, float top_right, float bottom_right, float bottom_left) {
    static GrRawFn_Rbackground_blur_set_corner_radius s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_corner_radius");
    }
    if (!s_fn) { return; }
    s_fn(blur, top_left, top_right, bottom_right, bottom_left);
}

void goose_raven_raw_Rbackground_blur_set_padding(uint32_t blur, float left, float top, float right, float bottom) {
    static GrRawFn_Rbackground_blur_set_padding s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_padding");
    }
    if (!s_fn) { return; }
    s_fn(blur, left, top, right, bottom);
}

void goose_raven_raw_Rbackground_blur_set_shadow(uint32_t blur, float shadow_blur) {
    static GrRawFn_Rbackground_blur_set_shadow s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbackground_blur_set_shadow");
    }
    if (!s_fn) { return; }
    s_fn(blur, shadow_blur);
}

void goose_raven_raw_Rswitcher_set_index(uint32_t switcher, int32_t index) {
    static GrRawFn_Rswitcher_set_index s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rswitcher_set_index");
    }
    if (!s_fn) { return; }
    s_fn(switcher, (int)index);
}

int32_t goose_raven_raw_Rswitcher_get_index(uint32_t switcher) {
    static GrRawFn_Rswitcher_get_index s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rswitcher_get_index");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(switcher));
    return res;
}

int32_t goose_raven_raw_Rtab_view_add_tab(uint32_t tab_view, GrRawBytesRo title, uint32_t content) {
    static GrRawFn_Rtab_view_add_tab s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_add_tab");
    }
    if (!s_fn) { return 0; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    int32_t res = (int32_t)(s_fn(tab_view, title_c, content));
    if (title_heap) { free(title_c); }
    return res;
}

void goose_raven_raw_Rtab_view_set_active(uint32_t tab_view, int32_t index) {
    static GrRawFn_Rtab_view_set_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_set_active");
    }
    if (!s_fn) { return; }
    s_fn(tab_view, (int)index);
}

int32_t goose_raven_raw_Rtab_view_get_active(uint32_t tab_view) {
    static GrRawFn_Rtab_view_get_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_get_active");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tab_view));
    return res;
}

void goose_raven_raw_Rtab_view_set_documents(uint32_t tab_view, int32_t documents) {
    static GrRawFn_Rtab_view_set_documents s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_set_documents");
    }
    if (!s_fn) { return; }
    s_fn(tab_view, (int)documents);
}

int32_t goose_raven_raw_Rtab_view_get_tab_count(uint32_t tab_view) {
    static GrRawFn_Rtab_view_get_tab_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_get_tab_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tab_view));
    return res;
}

uint32_t goose_raven_raw_Rtab_view_get_tab(uint32_t tab_view, int32_t index) {
    static GrRawFn_Rtab_view_get_tab s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_get_tab");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(tab_view, (int)index));
    return res;
}

int32_t goose_raven_raw_Rtab_view_find_tab(uint32_t tab_view, uint32_t content) {
    static GrRawFn_Rtab_view_find_tab s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_find_tab");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tab_view, content));
    return res;
}

void goose_raven_raw_Rtab_view_set_tab_title(uint32_t tab_view, uint32_t content, GrRawBytesRo title) {
    static GrRawFn_Rtab_view_set_tab_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_set_tab_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(tab_view, content, title_c);
    if (title_heap) { free(title_c); }
}

void goose_raven_raw_Rtab_view_set_tab_icon(uint32_t tab_view, uint32_t content, uint32_t texture, float u0, float v0, float u1, float v1, int32_t tint) {
    static GrRawFn_Rtab_view_set_tab_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_set_tab_icon");
    }
    if (!s_fn) { return; }
    s_fn(tab_view, content, texture, u0, v0, u1, v1, (int)tint);
}

void goose_raven_raw_Rtab_view_set_tab_closable(uint32_t tab_view, uint32_t content, int32_t closable) {
    static GrRawFn_Rtab_view_set_tab_closable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_set_tab_closable");
    }
    if (!s_fn) { return; }
    s_fn(tab_view, content, (int)closable);
}

void goose_raven_raw_Rtab_view_show_tab(uint32_t tab_view, uint32_t content) {
    static GrRawFn_Rtab_view_show_tab s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtab_view_show_tab");
    }
    if (!s_fn) { return; }
    s_fn(tab_view, content);
}

void goose_raven_raw_Rexpander_set_title(uint32_t expander, GrRawBytesRo title) {
    static GrRawFn_Rexpander_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rexpander_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(expander, title_c);
    if (title_heap) { free(title_c); }
}

int64_t goose_raven_raw_Rexpander_get_title(uint32_t expander, GrRawBytesRw dst) {
    static GrRawFn_Rexpander_get_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rexpander_get_title");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(expander);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rexpander_set_expanded(uint32_t expander, int32_t expanded) {
    static GrRawFn_Rexpander_set_expanded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rexpander_set_expanded");
    }
    if (!s_fn) { return; }
    s_fn(expander, (int)expanded);
}

int32_t goose_raven_raw_Rexpander_is_expanded(uint32_t expander) {
    static GrRawFn_Rexpander_is_expanded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rexpander_is_expanded");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(expander));
    return res;
}

void goose_raven_raw_Rset_layout_direction(int32_t direction) {
    static GrRawFn_Rset_layout_direction s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rset_layout_direction");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RDirection)direction);
}

int32_t goose_raven_raw_Rget_layout_direction(void) {
    static GrRawFn_Rget_layout_direction s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rget_layout_direction");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rwidget_set_direction(uint32_t widget, int32_t direction) {
    static GrRawFn_Rwidget_set_direction s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_direction");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RDirection)direction);
}

int32_t goose_raven_raw_Rwidget_get_direction(uint32_t widget) {
    static GrRawFn_Rwidget_get_direction s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_direction");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

uint32_t goose_raven_raw_Rlabel_create(GrRawBytesRo text) {
    static GrRawFn_Rlabel_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rlabel_set_text(uint32_t label, GrRawBytesRo text) {
    static GrRawFn_Rlabel_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(label, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rlabel_get_text(uint32_t label, GrRawBytesRw dst) {
    static GrRawFn_Rlabel_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(label);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rlabel_set_font(uint32_t label, uint32_t font) {
    static GrRawFn_Rlabel_set_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_font");
    }
    if (!s_fn) { return; }
    s_fn(label, font);
}

void goose_raven_raw_Rlabel_set_text_size(uint32_t label, float size) {
    static GrRawFn_Rlabel_set_text_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_text_size");
    }
    if (!s_fn) { return; }
    s_fn(label, size);
}

void goose_raven_raw_Rlabel_set_text_align(uint32_t label, int32_t align) {
    static GrRawFn_Rlabel_set_text_align s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_text_align");
    }
    if (!s_fn) { return; }
    s_fn(label, (GrRawEnum_RTextAlign)align);
}

void goose_raven_raw_Rlabel_set_wrap(uint32_t label, int32_t wrap) {
    static GrRawFn_Rlabel_set_wrap s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_wrap");
    }
    if (!s_fn) { return; }
    s_fn(label, (int)wrap);
}

void goose_raven_raw_Rlabel_set_color(uint32_t label, float r, float g, float b, float a) {
    static GrRawFn_Rlabel_set_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_color");
    }
    if (!s_fn) { return; }
    s_fn(label, r, g, b, a);
}

void goose_raven_raw_Rlabel_set_markdown(uint32_t label, int32_t enabled) {
    static GrRawFn_Rlabel_set_markdown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_markdown");
    }
    if (!s_fn) { return; }
    s_fn(label, (int)enabled);
}

int32_t goose_raven_raw_Rlabel_get_markdown(uint32_t label) {
    static GrRawFn_Rlabel_get_markdown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_get_markdown");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(label));
    return res;
}

int64_t goose_raven_raw_Rlabel_get_plain_text(uint32_t label, GrRawBytesRw dst) {
    static GrRawFn_Rlabel_get_plain_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_get_plain_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(label);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rlabel_set_selectable(uint32_t label, int32_t selectable) {
    static GrRawFn_Rlabel_set_selectable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_set_selectable");
    }
    if (!s_fn) { return; }
    s_fn(label, (int)selectable);
}

int32_t goose_raven_raw_Rlabel_get_selectable(uint32_t label) {
    static GrRawFn_Rlabel_get_selectable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_get_selectable");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(label));
    return res;
}

int64_t goose_raven_raw_Rlabel_get_selected_text(uint32_t label, GrRawBytesRw dst) {
    static GrRawFn_Rlabel_get_selected_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_get_selected_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(label);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rlabel_select_all(uint32_t label) {
    static GrRawFn_Rlabel_select_all s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_select_all");
    }
    if (!s_fn) { return; }
    s_fn(label);
}

void goose_raven_raw_Rlabel_clear_selection(uint32_t label) {
    static GrRawFn_Rlabel_clear_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlabel_clear_selection");
    }
    if (!s_fn) { return; }
    s_fn(label);
}

uint32_t goose_raven_raw_Rbutton_create(GrRawBytesRo text) {
    static GrRawFn_Rbutton_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbutton_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rbutton_set_text(uint32_t button, GrRawBytesRo text) {
    static GrRawFn_Rbutton_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbutton_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(button, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rbutton_set_style(uint32_t button, int32_t style) {
    static GrRawFn_Rbutton_set_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbutton_set_style");
    }
    if (!s_fn) { return; }
    s_fn(button, (GrRawEnum_RButtonStyle)style);
}

uint32_t goose_raven_raw_Rcheckbox_create(GrRawBytesRo text) {
    static GrRawFn_Rcheckbox_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcheckbox_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rcheckbox_set_text(uint32_t checkbox, GrRawBytesRo text) {
    static GrRawFn_Rcheckbox_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcheckbox_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(checkbox, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rcheckbox_get_text(uint32_t checkbox, GrRawBytesRw dst) {
    static GrRawFn_Rcheckbox_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcheckbox_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(checkbox);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rcheckbox_set_checked(uint32_t checkbox, int32_t checked) {
    static GrRawFn_Rcheckbox_set_checked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcheckbox_set_checked");
    }
    if (!s_fn) { return; }
    s_fn(checkbox, (int)checked);
}

int32_t goose_raven_raw_Rcheckbox_is_checked(uint32_t checkbox) {
    static GrRawFn_Rcheckbox_is_checked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcheckbox_is_checked");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(checkbox));
    return res;
}

void goose_raven_raw_Rcheckbox_set_style(uint32_t checkbox, int32_t style) {
    static GrRawFn_Rcheckbox_set_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcheckbox_set_style");
    }
    if (!s_fn) { return; }
    s_fn(checkbox, (GrRawEnum_RCheckboxStyle)style);
}

void goose_raven_raw_Rslider_set_range(uint32_t slider, float minimum, float maximum) {
    static GrRawFn_Rslider_set_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslider_set_range");
    }
    if (!s_fn) { return; }
    s_fn(slider, minimum, maximum);
}

void goose_raven_raw_Rslider_set_value(uint32_t slider, float value) {
    static GrRawFn_Rslider_set_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslider_set_value");
    }
    if (!s_fn) { return; }
    s_fn(slider, value);
}

float goose_raven_raw_Rslider_get_value(uint32_t slider) {
    static GrRawFn_Rslider_get_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslider_get_value");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(slider));
    return res;
}

void goose_raven_raw_Rslider_get_range(uint32_t slider, float *minimum, float *maximum, float *step) {
    static GrRawFn_Rslider_get_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslider_get_range");
    }
    if (!s_fn) { return; }
    float minimum_tmp = (float)(minimum ? *minimum : 0);
    float maximum_tmp = (float)(maximum ? *maximum : 0);
    float step_tmp = (float)(step ? *step : 0);
    s_fn(slider, &minimum_tmp, &maximum_tmp, &step_tmp);
    if (minimum) { *minimum = (float)minimum_tmp; }
    if (maximum) { *maximum = (float)maximum_tmp; }
    if (step) { *step = (float)step_tmp; }
}

void goose_raven_raw_Rslider_set_step(uint32_t slider, float step) {
    static GrRawFn_Rslider_set_step s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslider_set_step");
    }
    if (!s_fn) { return; }
    s_fn(slider, step);
}

void goose_raven_raw_Rslider_set_orientation(uint32_t slider, int32_t orientation) {
    static GrRawFn_Rslider_set_orientation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rslider_set_orientation");
    }
    if (!s_fn) { return; }
    s_fn(slider, (GrRawEnum_ROrientation)orientation);
}

void goose_raven_raw_Rprogress_bar_set_value(uint32_t progress_bar, float value) {
    static GrRawFn_Rprogress_bar_set_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rprogress_bar_set_value");
    }
    if (!s_fn) { return; }
    s_fn(progress_bar, value);
}

float goose_raven_raw_Rprogress_bar_get_value(uint32_t progress_bar) {
    static GrRawFn_Rprogress_bar_get_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rprogress_bar_get_value");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(progress_bar));
    return res;
}

void goose_raven_raw_Rimage_set_texture(uint32_t image, uint32_t texture) {
    static GrRawFn_Rimage_set_texture s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rimage_set_texture");
    }
    if (!s_fn) { return; }
    s_fn(image, texture);
}

void goose_raven_raw_Rimage_set_tint_color(uint32_t image, float r, float g, float b, float a) {
    static GrRawFn_Rimage_set_tint_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rimage_set_tint_color");
    }
    if (!s_fn) { return; }
    s_fn(image, r, g, b, a);
}

void goose_raven_raw_Rimage_set_tint_text(uint32_t image, int32_t enabled) {
    static GrRawFn_Rimage_set_tint_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rimage_set_tint_text");
    }
    if (!s_fn) { return; }
    s_fn(image, (int)enabled);
}

void goose_raven_raw_Rimage_set_stretch(uint32_t image, int32_t stretch) {
    static GrRawFn_Rimage_set_stretch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rimage_set_stretch");
    }
    if (!s_fn) { return; }
    s_fn(image, (GrRawEnum_RStretch)stretch);
}

void goose_raven_raw_Rimage_set_region(uint32_t image, float min_u, float min_v, float max_u, float max_v) {
    static GrRawFn_Rimage_set_region s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rimage_set_region");
    }
    if (!s_fn) { return; }
    s_fn(image, min_u, min_v, max_u, max_v);
}

void goose_raven_raw_Rimage_set_corner_radius(uint32_t image, float radius) {
    static GrRawFn_Rimage_set_corner_radius s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rimage_set_corner_radius");
    }
    if (!s_fn) { return; }
    s_fn(image, radius);
}

void goose_raven_raw_Rtext_input_set_text(uint32_t text_input, GrRawBytesRo text) {
    static GrRawFn_Rtext_input_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(text_input, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rtext_input_get_text(uint32_t text_input, GrRawBytesRw dst) {
    static GrRawFn_Rtext_input_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(text_input);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtext_input_set_placeholder(uint32_t text_input, GrRawBytesRo text) {
    static GrRawFn_Rtext_input_set_placeholder s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_placeholder");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(text_input, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtext_input_set_password(uint32_t text_input, int32_t password) {
    static GrRawFn_Rtext_input_set_password s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_password");
    }
    if (!s_fn) { return; }
    s_fn(text_input, (int)password);
}

int32_t goose_raven_raw_Rtext_input_is_password(uint32_t text_input) {
    static GrRawFn_Rtext_input_is_password s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_is_password");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(text_input));
    return res;
}

int32_t goose_raven_raw_Rtext_input_is_read_only(uint32_t text_input) {
    static GrRawFn_Rtext_input_is_read_only s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_is_read_only");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(text_input));
    return res;
}

void goose_raven_raw_Rtext_input_set_read_only(uint32_t text_input, int32_t read_only) {
    static GrRawFn_Rtext_input_set_read_only s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_read_only");
    }
    if (!s_fn) { return; }
    s_fn(text_input, (int)read_only);
}

void goose_raven_raw_Rtext_input_set_max_length(uint32_t text_input, int32_t max_length) {
    static GrRawFn_Rtext_input_set_max_length s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_max_length");
    }
    if (!s_fn) { return; }
    s_fn(text_input, (int)max_length);
}

void goose_raven_raw_Rtext_input_select_all(uint32_t text_input) {
    static GrRawFn_Rtext_input_select_all s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_select_all");
    }
    if (!s_fn) { return; }
    s_fn(text_input);
}

void goose_raven_raw_Rtext_input_set_input_type(uint32_t text_input, int32_t type) {
    static GrRawFn_Rtext_input_set_input_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_input_type");
    }
    if (!s_fn) { return; }
    s_fn(text_input, (GrRawEnum_RTextInputType)type);
}

int32_t goose_raven_raw_Rtext_input_get_input_type(uint32_t text_input) {
    static GrRawFn_Rtext_input_get_input_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_get_input_type");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(text_input));
    return res;
}

void goose_raven_raw_Rtext_input_set_return_key(uint32_t text_input, int32_t key) {
    static GrRawFn_Rtext_input_set_return_key s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_set_return_key");
    }
    if (!s_fn) { return; }
    s_fn(text_input, (GrRawEnum_RReturnKey)key);
}

int32_t goose_raven_raw_Rtext_input_get_return_key(uint32_t text_input) {
    static GrRawFn_Rtext_input_get_return_key s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_input_get_return_key");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(text_input));
    return res;
}

void goose_raven_raw_Rspin_box_set_range(uint32_t spin_box, double minimum, double maximum) {
    static GrRawFn_Rspin_box_set_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_set_range");
    }
    if (!s_fn) { return; }
    s_fn(spin_box, minimum, maximum);
}

void goose_raven_raw_Rspin_box_set_value(uint32_t spin_box, double value) {
    static GrRawFn_Rspin_box_set_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_set_value");
    }
    if (!s_fn) { return; }
    s_fn(spin_box, value);
}

double goose_raven_raw_Rspin_box_get_value(uint32_t spin_box) {
    static GrRawFn_Rspin_box_get_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_get_value");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(spin_box));
    return res;
}

void goose_raven_raw_Rspin_box_get_range(uint32_t spin_box, double *minimum, double *maximum, double *step) {
    static GrRawFn_Rspin_box_get_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_get_range");
    }
    if (!s_fn) { return; }
    double minimum_tmp = (double)(minimum ? *minimum : 0);
    double maximum_tmp = (double)(maximum ? *maximum : 0);
    double step_tmp = (double)(step ? *step : 0);
    s_fn(spin_box, &minimum_tmp, &maximum_tmp, &step_tmp);
    if (minimum) { *minimum = (double)minimum_tmp; }
    if (maximum) { *maximum = (double)maximum_tmp; }
    if (step) { *step = (double)step_tmp; }
}

void goose_raven_raw_Rspin_box_set_step(uint32_t spin_box, double step) {
    static GrRawFn_Rspin_box_set_step s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_set_step");
    }
    if (!s_fn) { return; }
    s_fn(spin_box, step);
}

void goose_raven_raw_Rspin_box_set_decimals(uint32_t spin_box, int32_t decimals) {
    static GrRawFn_Rspin_box_set_decimals s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_set_decimals");
    }
    if (!s_fn) { return; }
    s_fn(spin_box, (int)decimals);
}

void goose_raven_raw_Rspin_box_set_buttons(uint32_t spin_box, int32_t buttons) {
    static GrRawFn_Rspin_box_set_buttons s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_set_buttons");
    }
    if (!s_fn) { return; }
    s_fn(spin_box, (int)buttons);
}

int32_t goose_raven_raw_Rspin_box_get_buttons(uint32_t spin_box) {
    static GrRawFn_Rspin_box_get_buttons s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspin_box_get_buttons");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(spin_box));
    return res;
}

int32_t goose_raven_raw_Rcombo_box_add_item(uint32_t combo_box, GrRawBytesRo text) {
    static GrRawFn_Rcombo_box_add_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcombo_box_add_item");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(combo_box, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rcombo_box_clear_items(uint32_t combo_box) {
    static GrRawFn_Rcombo_box_clear_items s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcombo_box_clear_items");
    }
    if (!s_fn) { return; }
    s_fn(combo_box);
}

int32_t goose_raven_raw_Rcombo_box_get_item_count(uint32_t combo_box) {
    static GrRawFn_Rcombo_box_get_item_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcombo_box_get_item_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(combo_box));
    return res;
}

int64_t goose_raven_raw_Rcombo_box_get_item_text(uint32_t combo_box, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rcombo_box_get_item_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcombo_box_get_item_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(combo_box, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rcombo_box_set_selected(uint32_t combo_box, int32_t index) {
    static GrRawFn_Rcombo_box_set_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcombo_box_set_selected");
    }
    if (!s_fn) { return; }
    s_fn(combo_box, (int)index);
}

int32_t goose_raven_raw_Rcombo_box_get_selected(uint32_t combo_box) {
    static GrRawFn_Rcombo_box_get_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcombo_box_get_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(combo_box));
    return res;
}

void goose_raven_raw_Rseparator_set_orientation(uint32_t separator, int32_t orientation) {
    static GrRawFn_Rseparator_set_orientation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rseparator_set_orientation");
    }
    if (!s_fn) { return; }
    s_fn(separator, (GrRawEnum_ROrientation)orientation);
}

int32_t goose_raven_raw_Rlist_view_add_item(uint32_t list_view, GrRawBytesRo text) {
    static GrRawFn_Rlist_view_add_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_add_item");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(list_view, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rlist_view_set_item_text(uint32_t list_view, int32_t index, GrRawBytesRo text) {
    static GrRawFn_Rlist_view_set_item_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_set_item_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(list_view, (int)index, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rlist_view_get_item_text(uint32_t list_view, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rlist_view_get_item_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_get_item_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(list_view, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rlist_view_remove_item(uint32_t list_view, int32_t index) {
    static GrRawFn_Rlist_view_remove_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_remove_item");
    }
    if (!s_fn) { return; }
    s_fn(list_view, (int)index);
}

void goose_raven_raw_Rlist_view_clear_items(uint32_t list_view) {
    static GrRawFn_Rlist_view_clear_items s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_clear_items");
    }
    if (!s_fn) { return; }
    s_fn(list_view);
}

int32_t goose_raven_raw_Rlist_view_get_item_count(uint32_t list_view) {
    static GrRawFn_Rlist_view_get_item_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_get_item_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(list_view));
    return res;
}

void goose_raven_raw_Rlist_view_set_selected(uint32_t list_view, int32_t index) {
    static GrRawFn_Rlist_view_set_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_set_selected");
    }
    if (!s_fn) { return; }
    s_fn(list_view, (int)index);
}

int32_t goose_raven_raw_Rlist_view_get_selected(uint32_t list_view) {
    static GrRawFn_Rlist_view_get_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_get_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(list_view));
    return res;
}

void goose_raven_raw_Rlist_view_scroll_to_item(uint32_t list_view, int32_t index) {
    static GrRawFn_Rlist_view_scroll_to_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlist_view_scroll_to_item");
    }
    if (!s_fn) { return; }
    s_fn(list_view, (int)index);
}

uint32_t goose_raven_raw_Rtree_view_add_item(uint32_t tree_view, uint32_t parent_item, GrRawBytesRo text) {
    static GrRawFn_Rtree_view_add_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_add_item");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(tree_view, parent_item, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rtree_item_destroy(uint32_t item) {
    static GrRawFn_Rtree_item_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_destroy");
    }
    if (!s_fn) { return; }
    s_fn(item);
}

void goose_raven_raw_Rtree_view_clear_items(uint32_t tree_view) {
    static GrRawFn_Rtree_view_clear_items s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_clear_items");
    }
    if (!s_fn) { return; }
    s_fn(tree_view);
}

int32_t goose_raven_raw_Rtree_item_is_valid(uint32_t item) {
    static GrRawFn_Rtree_item_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(item));
    return res;
}

void goose_raven_raw_Rtree_item_set_text(uint32_t item, GrRawBytesRo text) {
    static GrRawFn_Rtree_item_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(item, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rtree_item_get_text(uint32_t item, GrRawBytesRw dst) {
    static GrRawFn_Rtree_item_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(item);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtree_item_set_expanded(uint32_t item, int32_t expanded) {
    static GrRawFn_Rtree_item_set_expanded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_set_expanded");
    }
    if (!s_fn) { return; }
    s_fn(item, (int)expanded);
}

int32_t goose_raven_raw_Rtree_item_is_expanded(uint32_t item) {
    static GrRawFn_Rtree_item_is_expanded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_is_expanded");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(item));
    return res;
}

int32_t goose_raven_raw_Rtree_view_get_item_count(uint32_t tree_view) {
    static GrRawFn_Rtree_view_get_item_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_get_item_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tree_view));
    return res;
}

uint32_t goose_raven_raw_Rtree_view_get_item(uint32_t tree_view, int32_t index) {
    static GrRawFn_Rtree_view_get_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_get_item");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(tree_view, (int)index));
    return res;
}

uint32_t goose_raven_raw_Rtree_item_get_parent(uint32_t item) {
    static GrRawFn_Rtree_item_get_parent s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_get_parent");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(item));
    return res;
}

int32_t goose_raven_raw_Rtree_item_get_child_count(uint32_t item) {
    static GrRawFn_Rtree_item_get_child_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_get_child_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(item));
    return res;
}

uint32_t goose_raven_raw_Rtree_item_get_child(uint32_t item, int32_t index) {
    static GrRawFn_Rtree_item_get_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_get_child");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(item, (int)index));
    return res;
}

void goose_raven_raw_Rtree_view_set_selected_item(uint32_t tree_view, uint32_t item) {
    static GrRawFn_Rtree_view_set_selected_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_set_selected_item");
    }
    if (!s_fn) { return; }
    s_fn(tree_view, item);
}

uint32_t goose_raven_raw_Rtree_view_get_selected_item(uint32_t tree_view) {
    static GrRawFn_Rtree_view_get_selected_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_get_selected_item");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(tree_view));
    return res;
}

void goose_raven_raw_Rtree_item_set_icon(uint32_t item, uint32_t texture, float u0, float v0, float u1, float v1) {
    static GrRawFn_Rtree_item_set_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_set_icon");
    }
    if (!s_fn) { return; }
    s_fn(item, texture, u0, v0, u1, v1);
}

void goose_raven_raw_Rtree_item_set_text_color(uint32_t item, float r, float g, float b, float a) {
    static GrRawFn_Rtree_item_set_text_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_set_text_color");
    }
    if (!s_fn) { return; }
    s_fn(item, r, g, b, a);
}

void goose_raven_raw_Rtree_view_set_multi_select(uint32_t tree_view, int32_t enabled) {
    static GrRawFn_Rtree_view_set_multi_select s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_set_multi_select");
    }
    if (!s_fn) { return; }
    s_fn(tree_view, (int)enabled);
}

void goose_raven_raw_Rtree_item_set_selected(uint32_t item, int32_t selected) {
    static GrRawFn_Rtree_item_set_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_set_selected");
    }
    if (!s_fn) { return; }
    s_fn(item, (int)selected);
}

int32_t goose_raven_raw_Rtree_item_is_selected(uint32_t item) {
    static GrRawFn_Rtree_item_is_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_item_is_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(item));
    return res;
}

void goose_raven_raw_Rtree_view_clear_selection(uint32_t tree_view) {
    static GrRawFn_Rtree_view_clear_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_clear_selection");
    }
    if (!s_fn) { return; }
    s_fn(tree_view);
}

int32_t goose_raven_raw_Rtree_view_get_selection_count(uint32_t tree_view) {
    static GrRawFn_Rtree_view_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tree_view));
    return res;
}

uint32_t goose_raven_raw_Rtree_view_get_selection(uint32_t tree_view, int32_t index) {
    static GrRawFn_Rtree_view_get_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_get_selection");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(tree_view, (int)index));
    return res;
}

void goose_raven_raw_Rtree_view_scroll_to_item(uint32_t tree_view, uint32_t item) {
    static GrRawFn_Rtree_view_scroll_to_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_scroll_to_item");
    }
    if (!s_fn) { return; }
    s_fn(tree_view, item);
}

void goose_raven_raw_Rtree_view_set_drag_type(uint32_t tree_view, GrRawBytesRo type) {
    static GrRawFn_Rtree_view_set_drag_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_set_drag_type");
    }
    if (!s_fn) { return; }
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    s_fn(tree_view, type_c);
    if (type_heap) { free(type_c); }
}

uint32_t goose_raven_raw_Rtree_view_get_item_at(uint32_t tree_view, float local_x, float local_y) {
    static GrRawFn_Rtree_view_get_item_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_get_item_at");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(tree_view, local_x, local_y));
    return res;
}

void goose_raven_raw_Rtree_view_set_drop_highlight(uint32_t tree_view, uint32_t item, int32_t whole_tree) {
    static GrRawFn_Rtree_view_set_drop_highlight s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtree_view_set_drop_highlight");
    }
    if (!s_fn) { return; }
    s_fn(tree_view, item, (int)whole_tree);
}

void goose_raven_raw_Rmenu_bar_set_native(uint32_t menu_bar, int32_t native) {
    static GrRawFn_Rmenu_bar_set_native s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_bar_set_native");
    }
    if (!s_fn) { return; }
    s_fn(menu_bar, (int)native);
}

int32_t goose_raven_raw_Rmenu_bar_is_native(uint32_t menu_bar) {
    static GrRawFn_Rmenu_bar_is_native s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_bar_is_native");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(menu_bar));
    return res;
}

uint32_t goose_raven_raw_Rmenu_add_menu(uint32_t menu_bar_or_menu, GrRawBytesRo title) {
    static GrRawFn_Rmenu_add_menu s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_add_menu");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    uint32_t res = (uint32_t)(s_fn(menu_bar_or_menu, title_c));
    if (title_heap) { free(title_c); }
    return res;
}

void goose_raven_raw_Rmenu_set_title(uint32_t menu, GrRawBytesRo title) {
    static GrRawFn_Rmenu_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(menu, title_c);
    if (title_heap) { free(title_c); }
}

uint32_t goose_raven_raw_Rmenu_add_item(uint32_t menu, GrRawBytesRo text) {
    static GrRawFn_Rmenu_add_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_add_item");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(menu, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

uint32_t goose_raven_raw_Rmenu_add_separator(uint32_t menu) {
    static GrRawFn_Rmenu_add_separator s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_add_separator");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(menu));
    return res;
}

uint32_t goose_raven_raw_Rmenu_add_header(uint32_t menu, GrRawBytesRo text) {
    static GrRawFn_Rmenu_add_header s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_add_header");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(menu, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

uint32_t goose_raven_raw_Rmenu_bar_add_divider(uint32_t menu_bar) {
    static GrRawFn_Rmenu_bar_add_divider s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_bar_add_divider");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(menu_bar));
    return res;
}

void goose_raven_raw_Rmenu_set_title_color(uint32_t menu, float r, float g, float b, float a) {
    static GrRawFn_Rmenu_set_title_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_set_title_color");
    }
    if (!s_fn) { return; }
    s_fn(menu, r, g, b, a);
}

void goose_raven_raw_Rmenu_item_set_text(uint32_t item, GrRawBytesRo text) {
    static GrRawFn_Rmenu_item_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(item, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rmenu_item_get_text(uint32_t item, GrRawBytesRw dst) {
    static GrRawFn_Rmenu_item_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(item);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rmenu_item_set_shortcut(uint32_t item, int32_t key, uint32_t modifiers) {
    static GrRawFn_Rmenu_item_set_shortcut s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_set_shortcut");
    }
    if (!s_fn) { return; }
    s_fn(item, (GrRawEnum_RKey)key, modifiers);
}

void goose_raven_raw_Rmenu_item_set_shortcut_text(uint32_t item, GrRawBytesRo text) {
    static GrRawFn_Rmenu_item_set_shortcut_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_set_shortcut_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(item, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rmenu_item_set_checkable(uint32_t item, int32_t checkable) {
    static GrRawFn_Rmenu_item_set_checkable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_set_checkable");
    }
    if (!s_fn) { return; }
    s_fn(item, (int)checkable);
}

void goose_raven_raw_Rmenu_item_set_checked(uint32_t item, int32_t checked) {
    static GrRawFn_Rmenu_item_set_checked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_set_checked");
    }
    if (!s_fn) { return; }
    s_fn(item, (int)checked);
}

void goose_raven_raw_Rmenu_item_set_icon(uint32_t item, uint32_t texture, float u0, float v0, float u1, float v1, int32_t tint) {
    static GrRawFn_Rmenu_item_set_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_set_icon");
    }
    if (!s_fn) { return; }
    s_fn(item, texture, u0, v0, u1, v1, (int)tint);
}

int32_t goose_raven_raw_Rmenu_item_is_checked(uint32_t item) {
    static GrRawFn_Rmenu_item_is_checked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_item_is_checked");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(item));
    return res;
}

void goose_raven_raw_Rmenu_open(uint32_t menu, uint32_t window, float x, float y) {
    static GrRawFn_Rmenu_open s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmenu_open");
    }
    if (!s_fn) { return; }
    s_fn(menu, window, x, y);
}

void goose_raven_raw_Rwindow_close_popups(uint32_t window) {
    static GrRawFn_Rwindow_close_popups s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_close_popups");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rtile_view_refresh(uint32_t tile_view) {
    static GrRawFn_Rtile_view_refresh s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_refresh");
    }
    if (!s_fn) { return; }
    s_fn(tile_view);
}

int32_t goose_raven_raw_Rtile_view_get_count(uint32_t tile_view) {
    static GrRawFn_Rtile_view_get_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view));
    return res;
}

void goose_raven_raw_Rtile_view_set_tile_size(uint32_t tile_view, float width, float height, float icon_size) {
    static GrRawFn_Rtile_view_set_tile_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_tile_size");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, width, height, icon_size);
}

void goose_raven_raw_Rtile_view_set_empty_text(uint32_t tile_view, GrRawBytesRo text) {
    static GrRawFn_Rtile_view_set_empty_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_empty_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(tile_view, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtile_view_set_icon_width(uint32_t tile_view, float width) {
    static GrRawFn_Rtile_view_set_icon_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_icon_width");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, width);
}

int32_t goose_raven_raw_Rtile_view_get_section_count(uint32_t tile_view) {
    static GrRawFn_Rtile_view_get_section_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_section_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view));
    return res;
}

int32_t goose_raven_raw_Rtile_view_get_section_of(uint32_t tile_view, int32_t index) {
    static GrRawFn_Rtile_view_get_section_of s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_section_of");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view, (int)index));
    return res;
}

void goose_raven_raw_Rtile_view_set_section_folded(uint32_t tile_view, int32_t section, int32_t folded) {
    static GrRawFn_Rtile_view_set_section_folded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_section_folded");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, (int)section, (int)folded);
}

int32_t goose_raven_raw_Rtile_view_is_section_folded(uint32_t tile_view, int32_t section) {
    static GrRawFn_Rtile_view_is_section_folded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_is_section_folded");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view, (int)section));
    return res;
}

int32_t goose_raven_raw_Rtile_view_get_section_at(uint32_t tile_view, float local_x, float local_y) {
    static GrRawFn_Rtile_view_get_section_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_section_at");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view, local_x, local_y));
    return res;
}

void goose_raven_raw_Rtile_view_set_selected(uint32_t tile_view, int32_t index, int32_t selected) {
    static GrRawFn_Rtile_view_set_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_selected");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, (int)index, (int)selected);
}

int32_t goose_raven_raw_Rtile_view_is_selected(uint32_t tile_view, int32_t index) {
    static GrRawFn_Rtile_view_is_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_is_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view, (int)index));
    return res;
}

void goose_raven_raw_Rtile_view_clear_selection(uint32_t tile_view) {
    static GrRawFn_Rtile_view_clear_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_clear_selection");
    }
    if (!s_fn) { return; }
    s_fn(tile_view);
}

void goose_raven_raw_Rtile_view_select_only(uint32_t tile_view, int32_t index) {
    static GrRawFn_Rtile_view_select_only s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_select_only");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, (int)index);
}

int32_t goose_raven_raw_Rtile_view_get_current(uint32_t tile_view) {
    static GrRawFn_Rtile_view_get_current s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_current");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view));
    return res;
}

int32_t goose_raven_raw_Rtile_view_get_selection_count(uint32_t tile_view) {
    static GrRawFn_Rtile_view_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view));
    return res;
}

int32_t goose_raven_raw_Rtile_view_get_selection(uint32_t tile_view, int32_t nth) {
    static GrRawFn_Rtile_view_get_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_selection");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view, (int)nth));
    return res;
}

void goose_raven_raw_Rtile_view_scroll_to(uint32_t tile_view, int32_t index) {
    static GrRawFn_Rtile_view_scroll_to s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_scroll_to");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, (int)index);
}

int32_t goose_raven_raw_Rtile_view_get_item_at(uint32_t tile_view, float local_x, float local_y) {
    static GrRawFn_Rtile_view_get_item_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_get_item_at");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tile_view, local_x, local_y));
    return res;
}

void goose_raven_raw_Rtile_view_set_drop_highlight(uint32_t tile_view, int32_t index) {
    static GrRawFn_Rtile_view_set_drop_highlight s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_drop_highlight");
    }
    if (!s_fn) { return; }
    s_fn(tile_view, (int)index);
}

void goose_raven_raw_Rtile_view_set_drag_type(uint32_t tile_view, GrRawBytesRo type) {
    static GrRawFn_Rtile_view_set_drag_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtile_view_set_drag_type");
    }
    if (!s_fn) { return; }
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    s_fn(tile_view, type_c);
    if (type_heap) { free(type_c); }
}

int32_t goose_raven_raw_Rtable_add_column(uint32_t table, GrRawBytesRo header, float width) {
    static GrRawFn_Rtable_add_column s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_add_column");
    }
    if (!s_fn) { return 0; }
    char header_stack[512];
    int header_heap = 0;
    char *header_c = gr_raw_cstr(header, header_stack, sizeof(header_stack), &header_heap);
    int32_t res = (int32_t)(s_fn(table, header_c, width));
    if (header_heap) { free(header_c); }
    return res;
}

int32_t goose_raven_raw_Rtable_get_column_count(uint32_t table) {
    static GrRawFn_Rtable_get_column_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_column_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table));
    return res;
}

void goose_raven_raw_Rtable_clear_columns(uint32_t table) {
    static GrRawFn_Rtable_clear_columns s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_clear_columns");
    }
    if (!s_fn) { return; }
    s_fn(table);
}

void goose_raven_raw_Rtable_set_column_header(uint32_t table, int32_t column, GrRawBytesRo header) {
    static GrRawFn_Rtable_set_column_header s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_column_header");
    }
    if (!s_fn) { return; }
    char header_stack[512];
    int header_heap = 0;
    char *header_c = gr_raw_cstr(header, header_stack, sizeof(header_stack), &header_heap);
    s_fn(table, (int)column, header_c);
    if (header_heap) { free(header_c); }
}

int64_t goose_raven_raw_Rtable_get_column_header(uint32_t table, int32_t column, GrRawBytesRw dst) {
    static GrRawFn_Rtable_get_column_header s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_column_header");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(table, (int)column);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtable_set_column_width(uint32_t table, int32_t column, float width) {
    static GrRawFn_Rtable_set_column_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_column_width");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)column, width);
}

float goose_raven_raw_Rtable_get_column_width(uint32_t table, int32_t column) {
    static GrRawFn_Rtable_get_column_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_column_width");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(table, (int)column));
    return res;
}

void goose_raven_raw_Rtable_set_column_fill(uint32_t table, int32_t column, float fill) {
    static GrRawFn_Rtable_set_column_fill s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_column_fill");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)column, fill);
}

void goose_raven_raw_Rtable_set_column_sortable(uint32_t table, int32_t column, int32_t sortable) {
    static GrRawFn_Rtable_set_column_sortable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_column_sortable");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)column, (int)sortable);
}

void goose_raven_raw_Rtable_set_column_align(uint32_t table, int32_t column, float align) {
    static GrRawFn_Rtable_set_column_align s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_column_align");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)column, align);
}

int32_t goose_raven_raw_Rtable_add_row(uint32_t table, GrRawBytesRo cells) {
    static GrRawFn_Rtable_add_row s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_add_row");
    }
    if (!s_fn) { return 0; }
    char cells_stack[512];
    int cells_heap = 0;
    char *cells_c = gr_raw_cstr(cells, cells_stack, sizeof(cells_stack), &cells_heap);
    int32_t res = (int32_t)(s_fn(table, cells_c));
    if (cells_heap) { free(cells_c); }
    return res;
}

void goose_raven_raw_Rtable_set_cell(uint32_t table, int32_t row, int32_t column, GrRawBytesRo text) {
    static GrRawFn_Rtable_set_cell s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_cell");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(table, (int)row, (int)column, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rtable_get_cell(uint32_t table, int32_t row, int32_t column, GrRawBytesRw dst) {
    static GrRawFn_Rtable_get_cell s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_cell");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(table, (int)row, (int)column);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtable_remove_row(uint32_t table, int32_t row) {
    static GrRawFn_Rtable_remove_row s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_remove_row");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)row);
}

void goose_raven_raw_Rtable_clear_rows(uint32_t table) {
    static GrRawFn_Rtable_clear_rows s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_clear_rows");
    }
    if (!s_fn) { return; }
    s_fn(table);
}

int32_t goose_raven_raw_Rtable_get_row_count(uint32_t table) {
    static GrRawFn_Rtable_get_row_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_row_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table));
    return res;
}

void goose_raven_raw_Rtable_set_cell_text_color(uint32_t table, int32_t row, int32_t column, float r, float g, float b, float a) {
    static GrRawFn_Rtable_set_cell_text_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_cell_text_color");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)row, (int)column, r, g, b, a);
}

void goose_raven_raw_Rtable_set_multi_select(uint32_t table, int32_t enabled) {
    static GrRawFn_Rtable_set_multi_select s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_multi_select");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)enabled);
}

void goose_raven_raw_Rtable_set_row_selected(uint32_t table, int32_t row, int32_t selected) {
    static GrRawFn_Rtable_set_row_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_row_selected");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)row, (int)selected);
}

int32_t goose_raven_raw_Rtable_is_row_selected(uint32_t table, int32_t row) {
    static GrRawFn_Rtable_is_row_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_is_row_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table, (int)row));
    return res;
}

void goose_raven_raw_Rtable_clear_selection(uint32_t table) {
    static GrRawFn_Rtable_clear_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_clear_selection");
    }
    if (!s_fn) { return; }
    s_fn(table);
}

int32_t goose_raven_raw_Rtable_get_selection_count(uint32_t table) {
    static GrRawFn_Rtable_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table));
    return res;
}

int32_t goose_raven_raw_Rtable_get_selection(uint32_t table, int32_t index) {
    static GrRawFn_Rtable_get_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_selection");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table, (int)index));
    return res;
}

void goose_raven_raw_Rtable_set_selected(uint32_t table, int32_t row) {
    static GrRawFn_Rtable_set_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_selected");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)row);
}

int32_t goose_raven_raw_Rtable_get_selected(uint32_t table) {
    static GrRawFn_Rtable_get_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table));
    return res;
}

void goose_raven_raw_Rtable_scroll_to_row(uint32_t table, int32_t row) {
    static GrRawFn_Rtable_scroll_to_row s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_scroll_to_row");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)row);
}

void goose_raven_raw_Rtable_sort(uint32_t table, int32_t column, int32_t descending) {
    static GrRawFn_Rtable_sort s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_sort");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)column, (int)descending);
}

int32_t goose_raven_raw_Rtable_get_sort_column(uint32_t table) {
    static GrRawFn_Rtable_get_sort_column s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_get_sort_column");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table));
    return res;
}

int32_t goose_raven_raw_Rtable_is_sort_descending(uint32_t table) {
    static GrRawFn_Rtable_is_sort_descending s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_is_sort_descending");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(table));
    return res;
}

void goose_raven_raw_Rtable_set_header_visible(uint32_t table, int32_t visible) {
    static GrRawFn_Rtable_set_header_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_header_visible");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)visible);
}

void goose_raven_raw_Rtable_set_grid_lines(uint32_t table, int32_t visible) {
    static GrRawFn_Rtable_set_grid_lines s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_grid_lines");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)visible);
}

void goose_raven_raw_Rtable_set_striped(uint32_t table, int32_t striped) {
    static GrRawFn_Rtable_set_striped s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtable_set_striped");
    }
    if (!s_fn) { return; }
    s_fn(table, (int)striped);
}

void goose_raven_raw_Rdate_picker_set_date(uint32_t date_picker, int32_t year, int32_t month, int32_t day) {
    static GrRawFn_Rdate_picker_set_date s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_set_date");
    }
    if (!s_fn) { return; }
    s_fn(date_picker, (int)year, (int)month, (int)day);
}

void goose_raven_raw_Rdate_picker_get_date(uint32_t date_picker, int32_t *year, int32_t *month, int32_t *day) {
    static GrRawFn_Rdate_picker_get_date s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_get_date");
    }
    if (!s_fn) { return; }
    int year_tmp = (int)(year ? *year : 0);
    int month_tmp = (int)(month ? *month : 0);
    int day_tmp = (int)(day ? *day : 0);
    s_fn(date_picker, &year_tmp, &month_tmp, &day_tmp);
    if (year) { *year = (int32_t)year_tmp; }
    if (month) { *month = (int32_t)month_tmp; }
    if (day) { *day = (int32_t)day_tmp; }
}

void goose_raven_raw_Rdate_picker_set_range(uint32_t date_picker, int32_t min_year, int32_t min_month, int32_t min_day, int32_t max_year, int32_t max_month, int32_t max_day) {
    static GrRawFn_Rdate_picker_set_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_set_range");
    }
    if (!s_fn) { return; }
    s_fn(date_picker, (int)min_year, (int)min_month, (int)min_day, (int)max_year, (int)max_month, (int)max_day);
}

void goose_raven_raw_Rdate_picker_set_first_day_of_week(uint32_t date_picker, int32_t day) {
    static GrRawFn_Rdate_picker_set_first_day_of_week s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_set_first_day_of_week");
    }
    if (!s_fn) { return; }
    s_fn(date_picker, (int)day);
}

void goose_raven_raw_Rdate_picker_set_format(uint32_t date_picker, GrRawBytesRo format) {
    static GrRawFn_Rdate_picker_set_format s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_set_format");
    }
    if (!s_fn) { return; }
    char format_stack[512];
    int format_heap = 0;
    char *format_c = gr_raw_cstr(format, format_stack, sizeof(format_stack), &format_heap);
    s_fn(date_picker, format_c);
    if (format_heap) { free(format_c); }
}

int64_t goose_raven_raw_Rdate_picker_get_text(uint32_t date_picker, GrRawBytesRw dst) {
    static GrRawFn_Rdate_picker_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(date_picker);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rdate_picker_set_open(uint32_t date_picker, int32_t open) {
    static GrRawFn_Rdate_picker_set_open s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_set_open");
    }
    if (!s_fn) { return; }
    s_fn(date_picker, (int)open);
}

int32_t goose_raven_raw_Rdate_picker_is_open(uint32_t date_picker) {
    static GrRawFn_Rdate_picker_is_open s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdate_picker_is_open");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(date_picker));
    return res;
}

void goose_raven_raw_Rtime_picker_set_time(uint32_t time_picker, int32_t hour, int32_t minute, int32_t second) {
    static GrRawFn_Rtime_picker_set_time s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtime_picker_set_time");
    }
    if (!s_fn) { return; }
    s_fn(time_picker, (int)hour, (int)minute, (int)second);
}

void goose_raven_raw_Rtime_picker_get_time(uint32_t time_picker, int32_t *hour, int32_t *minute, int32_t *second) {
    static GrRawFn_Rtime_picker_get_time s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtime_picker_get_time");
    }
    if (!s_fn) { return; }
    int hour_tmp = (int)(hour ? *hour : 0);
    int minute_tmp = (int)(minute ? *minute : 0);
    int second_tmp = (int)(second ? *second : 0);
    s_fn(time_picker, &hour_tmp, &minute_tmp, &second_tmp);
    if (hour) { *hour = (int32_t)hour_tmp; }
    if (minute) { *minute = (int32_t)minute_tmp; }
    if (second) { *second = (int32_t)second_tmp; }
}

void goose_raven_raw_Rtime_picker_set_seconds_visible(uint32_t time_picker, int32_t visible) {
    static GrRawFn_Rtime_picker_set_seconds_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtime_picker_set_seconds_visible");
    }
    if (!s_fn) { return; }
    s_fn(time_picker, (int)visible);
}

void goose_raven_raw_Rtime_picker_set_minute_step(uint32_t time_picker, int32_t step) {
    static GrRawFn_Rtime_picker_set_minute_step s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtime_picker_set_minute_step");
    }
    if (!s_fn) { return; }
    s_fn(time_picker, (int)step);
}

void goose_raven_raw_Rtoast_show(uint32_t toast, GrRawBytesRo text, double seconds) {
    static GrRawFn_Rtoast_show s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_show");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(toast, text_c, seconds);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtoast_show_kind(uint32_t toast, GrRawBytesRo text, int32_t kind, double seconds) {
    static GrRawFn_Rtoast_show_kind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_show_kind");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(toast, text_c, (GrRawEnum_RToastKind)kind, seconds);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtoast_hide(uint32_t toast) {
    static GrRawFn_Rtoast_hide s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_hide");
    }
    if (!s_fn) { return; }
    s_fn(toast);
}

void goose_raven_raw_Rtoast_clear(uint32_t toast) {
    static GrRawFn_Rtoast_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_clear");
    }
    if (!s_fn) { return; }
    s_fn(toast);
}

int32_t goose_raven_raw_Rtoast_is_shown(uint32_t toast) {
    static GrRawFn_Rtoast_is_shown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_is_shown");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(toast));
    return res;
}

int32_t goose_raven_raw_Rtoast_get_count(uint32_t toast) {
    static GrRawFn_Rtoast_get_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_get_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(toast));
    return res;
}

int64_t goose_raven_raw_Rtoast_get_text(uint32_t toast, GrRawBytesRw dst) {
    static GrRawFn_Rtoast_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(toast);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtoast_set_queue(uint32_t toast, int32_t queue) {
    static GrRawFn_Rtoast_set_queue s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_set_queue");
    }
    if (!s_fn) { return; }
    s_fn(toast, (GrRawEnum_RToastQueue)queue);
}

int32_t goose_raven_raw_Rtoast_get_queue(uint32_t toast) {
    static GrRawFn_Rtoast_get_queue s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_get_queue");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(toast));
    return res;
}

void goose_raven_raw_Rtoast_set_max_visible(uint32_t toast, int32_t count) {
    static GrRawFn_Rtoast_set_max_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_set_max_visible");
    }
    if (!s_fn) { return; }
    s_fn(toast, (int)count);
}

void goose_raven_raw_Rtoast_set_kind(uint32_t toast, int32_t kind) {
    static GrRawFn_Rtoast_set_kind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_set_kind");
    }
    if (!s_fn) { return; }
    s_fn(toast, (GrRawEnum_RToastKind)kind);
}

void goose_raven_raw_Rtoast_set_action_text(uint32_t toast, GrRawBytesRo text) {
    static GrRawFn_Rtoast_set_action_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtoast_set_action_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(toast, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rbreadcrumb_set_items(uint32_t breadcrumb, GrRawBytesRo items) {
    static GrRawFn_Rbreadcrumb_set_items s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbreadcrumb_set_items");
    }
    if (!s_fn) { return; }
    char items_stack[512];
    int items_heap = 0;
    char *items_c = gr_raw_cstr(items, items_stack, sizeof(items_stack), &items_heap);
    s_fn(breadcrumb, items_c);
    if (items_heap) { free(items_c); }
}

int32_t goose_raven_raw_Rbreadcrumb_add_item(uint32_t breadcrumb, GrRawBytesRo text) {
    static GrRawFn_Rbreadcrumb_add_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbreadcrumb_add_item");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(breadcrumb, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rbreadcrumb_truncate(uint32_t breadcrumb, int32_t count) {
    static GrRawFn_Rbreadcrumb_truncate s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbreadcrumb_truncate");
    }
    if (!s_fn) { return; }
    s_fn(breadcrumb, (int)count);
}

int32_t goose_raven_raw_Rbreadcrumb_get_item_count(uint32_t breadcrumb) {
    static GrRawFn_Rbreadcrumb_get_item_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbreadcrumb_get_item_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(breadcrumb));
    return res;
}

int64_t goose_raven_raw_Rbreadcrumb_get_item_text(uint32_t breadcrumb, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rbreadcrumb_get_item_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rbreadcrumb_get_item_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(breadcrumb, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rrating_set_value(uint32_t rating, float value) {
    static GrRawFn_Rrating_set_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_set_value");
    }
    if (!s_fn) { return; }
    s_fn(rating, value);
}

float goose_raven_raw_Rrating_get_value(uint32_t rating) {
    static GrRawFn_Rrating_get_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_get_value");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(rating));
    return res;
}

void goose_raven_raw_Rrating_set_max(uint32_t rating, int32_t max) {
    static GrRawFn_Rrating_set_max s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_set_max");
    }
    if (!s_fn) { return; }
    s_fn(rating, (int)max);
}

int32_t goose_raven_raw_Rrating_get_max(uint32_t rating) {
    static GrRawFn_Rrating_get_max s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_get_max");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(rating));
    return res;
}

void goose_raven_raw_Rrating_set_allow_half(uint32_t rating, int32_t allow) {
    static GrRawFn_Rrating_set_allow_half s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_set_allow_half");
    }
    if (!s_fn) { return; }
    s_fn(rating, (int)allow);
}

void goose_raven_raw_Rrating_set_read_only(uint32_t rating, int32_t read_only) {
    static GrRawFn_Rrating_set_read_only s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_set_read_only");
    }
    if (!s_fn) { return; }
    s_fn(rating, (int)read_only);
}

void goose_raven_raw_Rrating_set_star_size(uint32_t rating, float size) {
    static GrRawFn_Rrating_set_star_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rrating_set_star_size");
    }
    if (!s_fn) { return; }
    s_fn(rating, size);
}

void goose_raven_raw_Rpagination_set_page_count(uint32_t pagination, int32_t count) {
    static GrRawFn_Rpagination_set_page_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpagination_set_page_count");
    }
    if (!s_fn) { return; }
    s_fn(pagination, (int)count);
}

int32_t goose_raven_raw_Rpagination_get_page_count(uint32_t pagination) {
    static GrRawFn_Rpagination_get_page_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpagination_get_page_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(pagination));
    return res;
}

void goose_raven_raw_Rpagination_set_page(uint32_t pagination, int32_t page) {
    static GrRawFn_Rpagination_set_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpagination_set_page");
    }
    if (!s_fn) { return; }
    s_fn(pagination, (int)page);
}

int32_t goose_raven_raw_Rpagination_get_page(uint32_t pagination) {
    static GrRawFn_Rpagination_get_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpagination_get_page");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(pagination));
    return res;
}

void goose_raven_raw_Rpagination_set_siblings(uint32_t pagination, int32_t siblings) {
    static GrRawFn_Rpagination_set_siblings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpagination_set_siblings");
    }
    if (!s_fn) { return; }
    s_fn(pagination, (int)siblings);
}

void goose_raven_raw_Rplot_set_title(uint32_t plot, GrRawBytesRo title) {
    static GrRawFn_Rplot_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(plot, title_c);
    if (title_heap) { free(title_c); }
}

int64_t goose_raven_raw_Rplot_get_title(uint32_t plot, GrRawBytesRw dst) {
    static GrRawFn_Rplot_get_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_title");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(plot);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rplot_add_series(uint32_t plot, GrRawBytesRo name) {
    static GrRawFn_Rplot_add_series s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_add_series");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(plot, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

void goose_raven_raw_Rplot_remove_series(uint32_t plot, int32_t series) {
    static GrRawFn_Rplot_remove_series s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_remove_series");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series);
}

void goose_raven_raw_Rplot_clear(uint32_t plot) {
    static GrRawFn_Rplot_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_clear");
    }
    if (!s_fn) { return; }
    s_fn(plot);
}

int32_t goose_raven_raw_Rplot_get_series_count(uint32_t plot) {
    static GrRawFn_Rplot_get_series_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_series_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(plot));
    return res;
}

void goose_raven_raw_Rplot_set_series_name(uint32_t plot, int32_t series, GrRawBytesRo name) {
    static GrRawFn_Rplot_set_series_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(plot, (int)series, name_c);
    if (name_heap) { free(name_c); }
}

int64_t goose_raven_raw_Rplot_get_series_name(uint32_t plot, int32_t series, GrRawBytesRw dst) {
    static GrRawFn_Rplot_get_series_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_series_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(plot, (int)series);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rplot_set_series_data(uint32_t plot, int32_t series, GrRawF64sRo x, GrRawF64sRo y, int32_t count) {
    static GrRawFn_Rplot_set_series_data s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_data");
    }
    if (!s_fn) { return; }
    if (count < 0 || !x.data || !y.data || (int64_t)count > x.len || (int64_t)count > y.len) { return; }
    s_fn(plot, (int)series, x.data, y.data, (int)count);
}

void goose_raven_raw_Rplot_append_series_data(uint32_t plot, int32_t series, GrRawF64sRo x, GrRawF64sRo y, int32_t count) {
    static GrRawFn_Rplot_append_series_data s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_append_series_data");
    }
    if (!s_fn) { return; }
    if (count < 0 || !x.data || !y.data || (int64_t)count > x.len || (int64_t)count > y.len) { return; }
    s_fn(plot, (int)series, x.data, y.data, (int)count);
}

void goose_raven_raw_Rplot_add_point(uint32_t plot, int32_t series, double x, double y) {
    static GrRawFn_Rplot_add_point s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_add_point");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, x, y);
}

void goose_raven_raw_Rplot_clear_series_data(uint32_t plot, int32_t series) {
    static GrRawFn_Rplot_clear_series_data s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_clear_series_data");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series);
}

int32_t goose_raven_raw_Rplot_get_point_count(uint32_t plot, int32_t series) {
    static GrRawFn_Rplot_get_point_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_point_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(plot, (int)series));
    return res;
}

int32_t goose_raven_raw_Rplot_get_point(uint32_t plot, int32_t series, int32_t index, double *x, double *y) {
    static GrRawFn_Rplot_get_point s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_point");
    }
    if (!s_fn) { return 0; }
    double x_tmp = (double)(x ? *x : 0);
    double y_tmp = (double)(y ? *y : 0);
    int32_t res = (int32_t)(s_fn(plot, (int)series, (int)index, &x_tmp, &y_tmp));
    if (x) { *x = (double)x_tmp; }
    if (y) { *y = (double)y_tmp; }
    return res;
}

void goose_raven_raw_Rplot_set_series_max_points(uint32_t plot, int32_t series, int32_t max) {
    static GrRawFn_Rplot_set_series_max_points s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_max_points");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (int)max);
}

void goose_raven_raw_Rplot_set_series_color(uint32_t plot, int32_t series, float r, float g, float b, float a) {
    static GrRawFn_Rplot_set_series_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_color");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, r, g, b, a);
}

void goose_raven_raw_Rplot_set_series_line(uint32_t plot, int32_t series, int32_t line, float width) {
    static GrRawFn_Rplot_set_series_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_line");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (GrRawEnum_RPlotLine)line, width);
}

void goose_raven_raw_Rplot_set_series_marker(uint32_t plot, int32_t series, int32_t marker, float size) {
    static GrRawFn_Rplot_set_series_marker s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_marker");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (GrRawEnum_RPlotMarker)marker, size);
}

void goose_raven_raw_Rplot_set_series_marker_filled(uint32_t plot, int32_t series, int32_t filled) {
    static GrRawFn_Rplot_set_series_marker_filled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_marker_filled");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (int)filled);
}

void goose_raven_raw_Rplot_set_series_step(uint32_t plot, int32_t series, int32_t step) {
    static GrRawFn_Rplot_set_series_step s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_step");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (int)step);
}

void goose_raven_raw_Rplot_set_series_fill(uint32_t plot, int32_t series, float opacity) {
    static GrRawFn_Rplot_set_series_fill s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_fill");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, opacity);
}

void goose_raven_raw_Rplot_set_series_axes(uint32_t plot, int32_t series, int32_t x_axis, int32_t y_axis) {
    static GrRawFn_Rplot_set_series_axes s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_axes");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (GrRawEnum_RPlotAxis)x_axis, (GrRawEnum_RPlotAxis)y_axis);
}

void goose_raven_raw_Rplot_set_series_visible(uint32_t plot, int32_t series, int32_t visible) {
    static GrRawFn_Rplot_set_series_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_series_visible");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)series, (int)visible);
}

int32_t goose_raven_raw_Rplot_is_series_visible(uint32_t plot, int32_t series) {
    static GrRawFn_Rplot_is_series_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_is_series_visible");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(plot, (int)series));
    return res;
}

void goose_raven_raw_Rplot_set_axis_label(uint32_t plot, int32_t axis, GrRawBytesRo label) {
    static GrRawFn_Rplot_set_axis_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_label");
    }
    if (!s_fn) { return; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, label_c);
    if (label_heap) { free(label_c); }
}

int64_t goose_raven_raw_Rplot_get_axis_label(uint32_t plot, int32_t axis, GrRawBytesRw dst) {
    static GrRawFn_Rplot_get_axis_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_axis_label");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(plot, (GrRawEnum_RPlotAxis)axis);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rplot_set_axis_scale(uint32_t plot, int32_t axis, int32_t scale) {
    static GrRawFn_Rplot_set_axis_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_scale");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, (GrRawEnum_RPlotScale)scale);
}

int32_t goose_raven_raw_Rplot_get_axis_scale(uint32_t plot, int32_t axis) {
    static GrRawFn_Rplot_get_axis_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_axis_scale");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(plot, (GrRawEnum_RPlotAxis)axis));
    return res;
}

void goose_raven_raw_Rplot_set_axis_linear_threshold(uint32_t plot, int32_t axis, double threshold) {
    static GrRawFn_Rplot_set_axis_linear_threshold s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_linear_threshold");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, threshold);
}

void goose_raven_raw_Rplot_set_axis_range(uint32_t plot, int32_t axis, double min, double max) {
    static GrRawFn_Rplot_set_axis_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_range");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, min, max);
}

void goose_raven_raw_Rplot_get_axis_range(uint32_t plot, int32_t axis, double *min, double *max) {
    static GrRawFn_Rplot_get_axis_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_axis_range");
    }
    if (!s_fn) { return; }
    double min_tmp = (double)(min ? *min : 0);
    double max_tmp = (double)(max ? *max : 0);
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, &min_tmp, &max_tmp);
    if (min) { *min = (double)min_tmp; }
    if (max) { *max = (double)max_tmp; }
}

void goose_raven_raw_Rplot_set_axis_auto_fit(uint32_t plot, int32_t axis, int32_t auto_fit) {
    static GrRawFn_Rplot_set_axis_auto_fit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_auto_fit");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, (int)auto_fit);
}

int32_t goose_raven_raw_Rplot_is_axis_auto_fit(uint32_t plot, int32_t axis) {
    static GrRawFn_Rplot_is_axis_auto_fit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_is_axis_auto_fit");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(plot, (GrRawEnum_RPlotAxis)axis));
    return res;
}

void goose_raven_raw_Rplot_set_axis_format(uint32_t plot, int32_t axis, GrRawBytesRo format) {
    static GrRawFn_Rplot_set_axis_format s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_format");
    }
    if (!s_fn) { return; }
    char format_stack[512];
    int format_heap = 0;
    char *format_c = gr_raw_cstr(format, format_stack, sizeof(format_stack), &format_heap);
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, format_c);
    if (format_heap) { free(format_c); }
}

void goose_raven_raw_Rplot_set_axis_visible(uint32_t plot, int32_t axis, int32_t visible) {
    static GrRawFn_Rplot_set_axis_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_visible");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, (int)visible);
}

void goose_raven_raw_Rplot_set_axis_grid(uint32_t plot, int32_t axis, int32_t grid) {
    static GrRawFn_Rplot_set_axis_grid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_grid");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, (int)grid);
}

void goose_raven_raw_Rplot_set_axis_inverted(uint32_t plot, int32_t axis, int32_t inverted) {
    static GrRawFn_Rplot_set_axis_inverted s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_inverted");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, (int)inverted);
}

void goose_raven_raw_Rplot_set_axis_locked(uint32_t plot, int32_t axis, int32_t locked) {
    static GrRawFn_Rplot_set_axis_locked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_axis_locked");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotAxis)axis, (int)locked);
}

void goose_raven_raw_Rplot_fit(uint32_t plot) {
    static GrRawFn_Rplot_fit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_fit");
    }
    if (!s_fn) { return; }
    s_fn(plot);
}

void goose_raven_raw_Rplot_set_legend(uint32_t plot, int32_t legend) {
    static GrRawFn_Rplot_set_legend s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_legend");
    }
    if (!s_fn) { return; }
    s_fn(plot, (GrRawEnum_RPlotLegend)legend);
}

void goose_raven_raw_Rplot_set_crosshair(uint32_t plot, int32_t crosshair) {
    static GrRawFn_Rplot_set_crosshair s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_crosshair");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)crosshair);
}

void goose_raven_raw_Rplot_set_mouse_text(uint32_t plot, int32_t shown) {
    static GrRawFn_Rplot_set_mouse_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_mouse_text");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)shown);
}

void goose_raven_raw_Rplot_set_tooltips(uint32_t plot, int32_t shown) {
    static GrRawFn_Rplot_set_tooltips s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_tooltips");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)shown);
}

int32_t goose_raven_raw_Rplot_get_mouse_position(uint32_t plot, double *x, double *y) {
    static GrRawFn_Rplot_get_mouse_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_mouse_position");
    }
    if (!s_fn) { return 0; }
    double x_tmp = (double)(x ? *x : 0);
    double y_tmp = (double)(y ? *y : 0);
    int32_t res = (int32_t)(s_fn(plot, &x_tmp, &y_tmp));
    if (x) { *x = (double)x_tmp; }
    if (y) { *y = (double)y_tmp; }
    return res;
}

void goose_raven_raw_Rplot_data_to_point(uint32_t plot, double x, double y, float *point_x, float *point_y) {
    static GrRawFn_Rplot_data_to_point s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_data_to_point");
    }
    if (!s_fn) { return; }
    float point_x_tmp = (float)(point_x ? *point_x : 0);
    float point_y_tmp = (float)(point_y ? *point_y : 0);
    s_fn(plot, x, y, &point_x_tmp, &point_y_tmp);
    if (point_x) { *point_x = (float)point_x_tmp; }
    if (point_y) { *point_y = (float)point_y_tmp; }
}

void goose_raven_raw_Rplot_point_to_data(uint32_t plot, float point_x, float point_y, double *x, double *y) {
    static GrRawFn_Rplot_point_to_data s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_point_to_data");
    }
    if (!s_fn) { return; }
    double x_tmp = (double)(x ? *x : 0);
    double y_tmp = (double)(y ? *y : 0);
    s_fn(plot, point_x, point_y, &x_tmp, &y_tmp);
    if (x) { *x = (double)x_tmp; }
    if (y) { *y = (double)y_tmp; }
}

int32_t goose_raven_raw_Rplot_add_drag_line(uint32_t plot, int32_t axis, double value, GrRawBytesRo label) {
    static GrRawFn_Rplot_add_drag_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_add_drag_line");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(plot, (GrRawEnum_RPlotAxis)axis, value, label_c));
    if (label_heap) { free(label_c); }
    return res;
}

void goose_raven_raw_Rplot_remove_drag_line(uint32_t plot, int32_t line) {
    static GrRawFn_Rplot_remove_drag_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_remove_drag_line");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)line);
}

int32_t goose_raven_raw_Rplot_get_drag_line_count(uint32_t plot) {
    static GrRawFn_Rplot_get_drag_line_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_drag_line_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(plot));
    return res;
}

void goose_raven_raw_Rplot_set_drag_line_value(uint32_t plot, int32_t line, double value) {
    static GrRawFn_Rplot_set_drag_line_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_drag_line_value");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)line, value);
}

double goose_raven_raw_Rplot_get_drag_line_value(uint32_t plot, int32_t line) {
    static GrRawFn_Rplot_get_drag_line_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_get_drag_line_value");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(plot, (int)line));
    return res;
}

void goose_raven_raw_Rplot_set_drag_line_color(uint32_t plot, int32_t line, float r, float g, float b, float a) {
    static GrRawFn_Rplot_set_drag_line_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rplot_set_drag_line_color");
    }
    if (!s_fn) { return; }
    s_fn(plot, (int)line, r, g, b, a);
}

uint32_t goose_raven_raw_Rchart_create(int32_t kind) {
    static GrRawFn_Rchart_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn((GrRawEnum_RChartKind)kind));
    return res;
}

void goose_raven_raw_Rchart_set_kind(uint32_t chart, int32_t kind) {
    static GrRawFn_Rchart_set_kind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_kind");
    }
    if (!s_fn) { return; }
    s_fn(chart, (GrRawEnum_RChartKind)kind);
}

int32_t goose_raven_raw_Rchart_get_kind(uint32_t chart) {
    static GrRawFn_Rchart_get_kind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_kind");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

void goose_raven_raw_Rchart_set_title(uint32_t chart, GrRawBytesRo title) {
    static GrRawFn_Rchart_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(chart, title_c);
    if (title_heap) { free(title_c); }
}

int64_t goose_raven_raw_Rchart_get_title(uint32_t chart, GrRawBytesRw dst) {
    static GrRawFn_Rchart_get_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_title");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(chart);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rchart_set_format(uint32_t chart, GrRawBytesRo format) {
    static GrRawFn_Rchart_set_format s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_format");
    }
    if (!s_fn) { return; }
    char format_stack[512];
    int format_heap = 0;
    char *format_c = gr_raw_cstr(format, format_stack, sizeof(format_stack), &format_heap);
    s_fn(chart, format_c);
    if (format_heap) { free(format_c); }
}

void goose_raven_raw_Rchart_set_color(uint32_t chart, float r, float g, float b, float a) {
    static GrRawFn_Rchart_set_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_color");
    }
    if (!s_fn) { return; }
    s_fn(chart, r, g, b, a);
}

void goose_raven_raw_Rchart_set_legend(uint32_t chart, int32_t shown) {
    static GrRawFn_Rchart_set_legend s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_legend");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)shown);
}

void goose_raven_raw_Rchart_clear(uint32_t chart) {
    static GrRawFn_Rchart_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_clear");
    }
    if (!s_fn) { return; }
    s_fn(chart);
}

int32_t goose_raven_raw_Rchart_get_hovered(uint32_t chart) {
    static GrRawFn_Rchart_get_hovered s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_hovered");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

int32_t goose_raven_raw_Rchart_add_slice(uint32_t chart, GrRawBytesRo label, double value) {
    static GrRawFn_Rchart_add_slice s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_add_slice");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(chart, label_c, value));
    if (label_heap) { free(label_c); }
    return res;
}

void goose_raven_raw_Rchart_remove_slice(uint32_t chart, int32_t slice) {
    static GrRawFn_Rchart_remove_slice s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_remove_slice");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)slice);
}

int32_t goose_raven_raw_Rchart_get_slice_count(uint32_t chart) {
    static GrRawFn_Rchart_get_slice_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_slice_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

void goose_raven_raw_Rchart_set_slice_value(uint32_t chart, int32_t slice, double value) {
    static GrRawFn_Rchart_set_slice_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_slice_value");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)slice, value);
}

double goose_raven_raw_Rchart_get_slice_value(uint32_t chart, int32_t slice) {
    static GrRawFn_Rchart_get_slice_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_slice_value");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(chart, (int)slice));
    return res;
}

void goose_raven_raw_Rchart_set_slice_label(uint32_t chart, int32_t slice, GrRawBytesRo label) {
    static GrRawFn_Rchart_set_slice_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_slice_label");
    }
    if (!s_fn) { return; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    s_fn(chart, (int)slice, label_c);
    if (label_heap) { free(label_c); }
}

int64_t goose_raven_raw_Rchart_get_slice_label(uint32_t chart, int32_t slice, GrRawBytesRw dst) {
    static GrRawFn_Rchart_get_slice_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_slice_label");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(chart, (int)slice);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rchart_set_slice_color(uint32_t chart, int32_t slice, float r, float g, float b, float a) {
    static GrRawFn_Rchart_set_slice_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_slice_color");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)slice, r, g, b, a);
}

double goose_raven_raw_Rchart_get_total(uint32_t chart) {
    static GrRawFn_Rchart_get_total s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_total");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(chart));
    return res;
}

void goose_raven_raw_Rchart_set_selected(uint32_t chart, int32_t slice) {
    static GrRawFn_Rchart_set_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_selected");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)slice);
}

int32_t goose_raven_raw_Rchart_get_selected(uint32_t chart) {
    static GrRawFn_Rchart_get_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

void goose_raven_raw_Rchart_set_hole(uint32_t chart, float ratio) {
    static GrRawFn_Rchart_set_hole s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_hole");
    }
    if (!s_fn) { return; }
    s_fn(chart, ratio);
}

void goose_raven_raw_Rchart_set_center_text(uint32_t chart, GrRawBytesRo text, GrRawBytesRo caption) {
    static GrRawFn_Rchart_set_center_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_center_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    char caption_stack[512];
    int caption_heap = 0;
    char *caption_c = gr_raw_cstr(caption, caption_stack, sizeof(caption_stack), &caption_heap);
    s_fn(chart, text_c, caption_c);
    if (text_heap) { free(text_c); }
    if (caption_heap) { free(caption_c); }
}

void goose_raven_raw_Rchart_set_range(uint32_t chart, double min, double max) {
    static GrRawFn_Rchart_set_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_range");
    }
    if (!s_fn) { return; }
    s_fn(chart, min, max);
}

void goose_raven_raw_Rchart_get_range(uint32_t chart, double *min, double *max) {
    static GrRawFn_Rchart_get_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_range");
    }
    if (!s_fn) { return; }
    double min_tmp = (double)(min ? *min : 0);
    double max_tmp = (double)(max ? *max : 0);
    s_fn(chart, &min_tmp, &max_tmp);
    if (min) { *min = (double)min_tmp; }
    if (max) { *max = (double)max_tmp; }
}

void goose_raven_raw_Rchart_set_value(uint32_t chart, double value) {
    static GrRawFn_Rchart_set_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_value");
    }
    if (!s_fn) { return; }
    s_fn(chart, value);
}

double goose_raven_raw_Rchart_get_value(uint32_t chart) {
    static GrRawFn_Rchart_get_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_value");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(chart));
    return res;
}

int32_t goose_raven_raw_Rchart_add_band(uint32_t chart, double from, double to, float r, float g, float b, float a) {
    static GrRawFn_Rchart_add_band s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_add_band");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart, from, to, r, g, b, a));
    return res;
}

void goose_raven_raw_Rchart_clear_bands(uint32_t chart) {
    static GrRawFn_Rchart_clear_bands s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_clear_bands");
    }
    if (!s_fn) { return; }
    s_fn(chart);
}

int32_t goose_raven_raw_Rchart_get_band_count(uint32_t chart) {
    static GrRawFn_Rchart_get_band_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_band_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

void goose_raven_raw_Rchart_set_grid(uint32_t chart, int32_t rows, int32_t columns, GrRawF32sRo values) {
    static GrRawFn_Rchart_set_grid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_grid");
    }
    if (!s_fn) { return; }
    if (rows <= 0 || columns <= 0 || !values.data || (int64_t)rows * (int64_t)columns > values.len) { return; }
    s_fn(chart, (int)rows, (int)columns, values.data);
}

int32_t goose_raven_raw_Rchart_get_row_count(uint32_t chart) {
    static GrRawFn_Rchart_get_row_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_row_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

int32_t goose_raven_raw_Rchart_get_column_count(uint32_t chart) {
    static GrRawFn_Rchart_get_column_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_column_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

void goose_raven_raw_Rchart_set_cell(uint32_t chart, int32_t row, int32_t column, float value) {
    static GrRawFn_Rchart_set_cell s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_cell");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)row, (int)column, value);
}

float goose_raven_raw_Rchart_get_cell(uint32_t chart, int32_t row, int32_t column) {
    static GrRawFn_Rchart_get_cell s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_cell");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(chart, (int)row, (int)column));
    return res;
}

void goose_raven_raw_Rchart_set_row_labels(uint32_t chart, GrRawBytesRo labels) {
    static GrRawFn_Rchart_set_row_labels s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_row_labels");
    }
    if (!s_fn) { return; }
    char labels_stack[512];
    int labels_heap = 0;
    char *labels_c = gr_raw_cstr(labels, labels_stack, sizeof(labels_stack), &labels_heap);
    s_fn(chart, labels_c);
    if (labels_heap) { free(labels_c); }
}

void goose_raven_raw_Rchart_set_column_labels(uint32_t chart, GrRawBytesRo labels) {
    static GrRawFn_Rchart_set_column_labels s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_column_labels");
    }
    if (!s_fn) { return; }
    char labels_stack[512];
    int labels_heap = 0;
    char *labels_c = gr_raw_cstr(labels, labels_stack, sizeof(labels_stack), &labels_heap);
    s_fn(chart, labels_c);
    if (labels_heap) { free(labels_c); }
}

int64_t goose_raven_raw_Rchart_get_row_label(uint32_t chart, int32_t row, GrRawBytesRw dst) {
    static GrRawFn_Rchart_get_row_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_row_label");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(chart, (int)row);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rchart_get_column_label(uint32_t chart, int32_t column, GrRawBytesRw dst) {
    static GrRawFn_Rchart_get_column_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_column_label");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(chart, (int)column);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rchart_set_color_scale(uint32_t chart, float low_r, float low_g, float low_b, float low_a, float high_r, float high_g, float high_b, float high_a) {
    static GrRawFn_Rchart_set_color_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_color_scale");
    }
    if (!s_fn) { return; }
    s_fn(chart, low_r, low_g, low_b, low_a, high_r, high_g, high_b, high_a);
}

void goose_raven_raw_Rchart_set_values(uint32_t chart, GrRawF32sRo values, int32_t count) {
    static GrRawFn_Rchart_set_values s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_values");
    }
    if (!s_fn) { return; }
    if (count < 0 || !values.data || (int64_t)count > values.len) { return; }
    s_fn(chart, values.data, (int)count);
}

void goose_raven_raw_Rchart_push_value(uint32_t chart, float value, int32_t max_count) {
    static GrRawFn_Rchart_push_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_push_value");
    }
    if (!s_fn) { return; }
    s_fn(chart, value, (int)max_count);
}

int32_t goose_raven_raw_Rchart_get_value_count(uint32_t chart) {
    static GrRawFn_Rchart_get_value_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_value_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(chart));
    return res;
}

float goose_raven_raw_Rchart_get_value_at(uint32_t chart, int32_t index) {
    static GrRawFn_Rchart_get_value_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_get_value_at");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(chart, (int)index));
    return res;
}

void goose_raven_raw_Rchart_set_fill(uint32_t chart, int32_t fill) {
    static GrRawFn_Rchart_set_fill s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_fill");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)fill);
}

void goose_raven_raw_Rchart_set_marker(uint32_t chart, int32_t shown) {
    static GrRawFn_Rchart_set_marker s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rchart_set_marker");
    }
    if (!s_fn) { return; }
    s_fn(chart, (int)shown);
}

int32_t goose_raven_raw_Rpdf_is_available(void) {
    static GrRawFn_Rpdf_is_available s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_is_available");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rpdf_view_load_file(uint32_t view, GrRawBytesRo path, GrRawBytesRo password) {
    static GrRawFn_Rpdf_view_load_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_load_file");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    char password_stack[512];
    int password_heap = 0;
    char *password_c = gr_raw_cstr(password, password_stack, sizeof(password_stack), &password_heap);
    int32_t res = (int32_t)(s_fn(view, path_c, password_c));
    if (path_heap) { free(path_c); }
    if (password_heap) { free(password_c); }
    return res;
}

int32_t goose_raven_raw_Rpdf_view_load_memory(uint32_t view, GrRawBytesRo data, GrRawBytesRo password) {
    static GrRawFn_Rpdf_view_load_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_load_memory");
    }
    if (!s_fn) { return 0; }
    const char *data_ptr = (data.data && data.len > 0) ? (const char *)data.data : "";
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    char password_stack[512];
    int password_heap = 0;
    char *password_c = gr_raw_cstr(password, password_stack, sizeof(password_stack), &password_heap);
    int32_t res = (int32_t)(s_fn(view, data_ptr, data_len, password_c));
    if (password_heap) { free(password_c); }
    return res;
}

void goose_raven_raw_Rpdf_view_close(uint32_t view) {
    static GrRawFn_Rpdf_view_close s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_close");
    }
    if (!s_fn) { return; }
    s_fn(view);
}

int32_t goose_raven_raw_Rpdf_view_get_status(uint32_t view) {
    static GrRawFn_Rpdf_view_get_status s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_status");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(view));
    return res;
}

int32_t goose_raven_raw_Rpdf_view_get_page_count(uint32_t view) {
    static GrRawFn_Rpdf_view_get_page_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_page_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(view));
    return res;
}

void goose_raven_raw_Rpdf_view_get_page_size(uint32_t view, int32_t page, float *width, float *height) {
    static GrRawFn_Rpdf_view_get_page_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_page_size");
    }
    if (!s_fn) { return; }
    float width_tmp = (float)(width ? *width : 0);
    float height_tmp = (float)(height ? *height : 0);
    s_fn(view, (int)page, &width_tmp, &height_tmp);
    if (width) { *width = (float)width_tmp; }
    if (height) { *height = (float)height_tmp; }
}

void goose_raven_raw_Rpdf_view_set_page(uint32_t view, int32_t page) {
    static GrRawFn_Rpdf_view_set_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_set_page");
    }
    if (!s_fn) { return; }
    s_fn(view, (int)page);
}

int32_t goose_raven_raw_Rpdf_view_get_page(uint32_t view) {
    static GrRawFn_Rpdf_view_get_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_page");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(view));
    return res;
}

void goose_raven_raw_Rpdf_view_set_zoom(uint32_t view, float zoom) {
    static GrRawFn_Rpdf_view_set_zoom s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_set_zoom");
    }
    if (!s_fn) { return; }
    s_fn(view, zoom);
}

float goose_raven_raw_Rpdf_view_get_zoom(uint32_t view) {
    static GrRawFn_Rpdf_view_get_zoom s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_zoom");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(view));
    return res;
}

void goose_raven_raw_Rpdf_view_set_fit(uint32_t view, int32_t fit) {
    static GrRawFn_Rpdf_view_set_fit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_set_fit");
    }
    if (!s_fn) { return; }
    s_fn(view, (GrRawEnum_RPdfFit)fit);
}

int32_t goose_raven_raw_Rpdf_view_get_fit(uint32_t view) {
    static GrRawFn_Rpdf_view_get_fit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_fit");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(view));
    return res;
}

int64_t goose_raven_raw_Rpdf_view_get_title(uint32_t view, GrRawBytesRw dst) {
    static GrRawFn_Rpdf_view_get_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_title");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(view);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rpdf_view_get_page_text(uint32_t view, int32_t page, GrRawBytesRw dst) {
    static GrRawFn_Rpdf_view_get_page_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_view_get_page_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(view, (int)page);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

uint32_t goose_raven_raw_Rcarousel_create(void) {
    static GrRawFn_Rcarousel_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rcarousel_set_page(uint32_t carousel, int32_t page, int32_t animated) {
    static GrRawFn_Rcarousel_set_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_set_page");
    }
    if (!s_fn) { return; }
    s_fn(carousel, (int)page, (int)animated);
}

int32_t goose_raven_raw_Rcarousel_get_page(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_page");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(carousel));
    return res;
}

int32_t goose_raven_raw_Rcarousel_get_page_count(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_page_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_page_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(carousel));
    return res;
}

void goose_raven_raw_Rcarousel_next(uint32_t carousel) {
    static GrRawFn_Rcarousel_next s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_next");
    }
    if (!s_fn) { return; }
    s_fn(carousel);
}

void goose_raven_raw_Rcarousel_prev(uint32_t carousel) {
    static GrRawFn_Rcarousel_prev s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_prev");
    }
    if (!s_fn) { return; }
    s_fn(carousel);
}

void goose_raven_raw_Rcarousel_set_loop(uint32_t carousel, int32_t loop) {
    static GrRawFn_Rcarousel_set_loop s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_set_loop");
    }
    if (!s_fn) { return; }
    s_fn(carousel, (int)loop);
}

int32_t goose_raven_raw_Rcarousel_get_loop(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_loop s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_loop");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(carousel));
    return res;
}

void goose_raven_raw_Rcarousel_set_autoplay(uint32_t carousel, double seconds) {
    static GrRawFn_Rcarousel_set_autoplay s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_set_autoplay");
    }
    if (!s_fn) { return; }
    s_fn(carousel, seconds);
}

double goose_raven_raw_Rcarousel_get_autoplay(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_autoplay s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_autoplay");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(carousel));
    return res;
}

void goose_raven_raw_Rcarousel_set_indicators_visible(uint32_t carousel, int32_t visible) {
    static GrRawFn_Rcarousel_set_indicators_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_set_indicators_visible");
    }
    if (!s_fn) { return; }
    s_fn(carousel, (int)visible);
}

int32_t goose_raven_raw_Rcarousel_get_indicators_visible(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_indicators_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_indicators_visible");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(carousel));
    return res;
}

void goose_raven_raw_Rcarousel_set_arrows_visible(uint32_t carousel, int32_t visible) {
    static GrRawFn_Rcarousel_set_arrows_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_set_arrows_visible");
    }
    if (!s_fn) { return; }
    s_fn(carousel, (int)visible);
}

int32_t goose_raven_raw_Rcarousel_get_arrows_visible(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_arrows_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_arrows_visible");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(carousel));
    return res;
}

void goose_raven_raw_Rcarousel_set_orientation(uint32_t carousel, int32_t orientation) {
    static GrRawFn_Rcarousel_set_orientation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_set_orientation");
    }
    if (!s_fn) { return; }
    s_fn(carousel, (GrRawEnum_ROrientation)orientation);
}

int32_t goose_raven_raw_Rcarousel_get_orientation(uint32_t carousel) {
    static GrRawFn_Rcarousel_get_orientation s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcarousel_get_orientation");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(carousel));
    return res;
}

uint32_t goose_raven_raw_Rmap_view_create(void) {
    static GrRawFn_Rmap_view_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rmap_view_set_center(uint32_t map, double latitude, double longitude) {
    static GrRawFn_Rmap_view_set_center s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_center");
    }
    if (!s_fn) { return; }
    s_fn(map, latitude, longitude);
}

void goose_raven_raw_Rmap_view_get_center(uint32_t map, double *latitude, double *longitude) {
    static GrRawFn_Rmap_view_get_center s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_center");
    }
    if (!s_fn) { return; }
    double latitude_tmp = (double)(latitude ? *latitude : 0);
    double longitude_tmp = (double)(longitude ? *longitude : 0);
    s_fn(map, &latitude_tmp, &longitude_tmp);
    if (latitude) { *latitude = (double)latitude_tmp; }
    if (longitude) { *longitude = (double)longitude_tmp; }
}

void goose_raven_raw_Rmap_view_set_zoom(uint32_t map, double zoom) {
    static GrRawFn_Rmap_view_set_zoom s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_zoom");
    }
    if (!s_fn) { return; }
    s_fn(map, zoom);
}

double goose_raven_raw_Rmap_view_get_zoom(uint32_t map) {
    static GrRawFn_Rmap_view_get_zoom s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_zoom");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(map));
    return res;
}

void goose_raven_raw_Rmap_view_set_zoom_range(uint32_t map, double min_zoom, double max_zoom) {
    static GrRawFn_Rmap_view_set_zoom_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_zoom_range");
    }
    if (!s_fn) { return; }
    s_fn(map, min_zoom, max_zoom);
}

void goose_raven_raw_Rmap_view_get_zoom_range(uint32_t map, double *min_zoom, double *max_zoom) {
    static GrRawFn_Rmap_view_get_zoom_range s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_zoom_range");
    }
    if (!s_fn) { return; }
    double min_zoom_tmp = (double)(min_zoom ? *min_zoom : 0);
    double max_zoom_tmp = (double)(max_zoom ? *max_zoom : 0);
    s_fn(map, &min_zoom_tmp, &max_zoom_tmp);
    if (min_zoom) { *min_zoom = (double)min_zoom_tmp; }
    if (max_zoom) { *max_zoom = (double)max_zoom_tmp; }
}

void goose_raven_raw_Rmap_view_animate_to(uint32_t map, double latitude, double longitude, double zoom) {
    static GrRawFn_Rmap_view_animate_to s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_animate_to");
    }
    if (!s_fn) { return; }
    s_fn(map, latitude, longitude, zoom);
}

void goose_raven_raw_Rmap_view_screen_to_latlon(uint32_t map, float x, float y, double *latitude, double *longitude) {
    static GrRawFn_Rmap_view_screen_to_latlon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_screen_to_latlon");
    }
    if (!s_fn) { return; }
    double latitude_tmp = (double)(latitude ? *latitude : 0);
    double longitude_tmp = (double)(longitude ? *longitude : 0);
    s_fn(map, x, y, &latitude_tmp, &longitude_tmp);
    if (latitude) { *latitude = (double)latitude_tmp; }
    if (longitude) { *longitude = (double)longitude_tmp; }
}

void goose_raven_raw_Rmap_view_latlon_to_screen(uint32_t map, double latitude, double longitude, float *x, float *y) {
    static GrRawFn_Rmap_view_latlon_to_screen s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_latlon_to_screen");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(map, latitude, longitude, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

void goose_raven_raw_Rmap_view_set_tile(uint32_t map, int32_t z, int32_t x, int32_t y, GrRawBytesRo rgba, int32_t width, int32_t height) {
    static GrRawFn_Rmap_view_set_tile s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_tile");
    }
    if (!s_fn) { return; }
    if (!rgba.data || width <= 0 || height <= 0 || (int64_t)width * (int64_t)height > (rgba.len / 4)) { return; }
    s_fn(map, (int)z, (int)x, (int)y, rgba.data, (int)width, (int)height);
}

void goose_raven_raw_Rmap_view_set_tile_data(uint32_t map, int32_t z, int32_t x, int32_t y, GrRawBytesRo data) {
    static GrRawFn_Rmap_view_set_tile_data s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_tile_data");
    }
    if (!s_fn) { return; }
    const void *data_ptr = (data.data && data.len > 0) ? (const void *)data.data : NULL;
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    s_fn(map, (int)z, (int)x, (int)y, data_ptr, data_len);
}

void goose_raven_raw_Rmap_view_set_tile_failed(uint32_t map, int32_t z, int32_t x, int32_t y) {
    static GrRawFn_Rmap_view_set_tile_failed s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_tile_failed");
    }
    if (!s_fn) { return; }
    s_fn(map, (int)z, (int)x, (int)y);
}

void goose_raven_raw_Rmap_view_set_tile_path(uint32_t map, GrRawBytesRo path_template) {
    static GrRawFn_Rmap_view_set_tile_path s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_tile_path");
    }
    if (!s_fn) { return; }
    char path_template_stack[512];
    int path_template_heap = 0;
    char *path_template_c = gr_raw_cstr(path_template, path_template_stack, sizeof(path_template_stack), &path_template_heap);
    s_fn(map, path_template_c);
    if (path_template_heap) { free(path_template_c); }
}

int64_t goose_raven_raw_Rmap_view_get_tile_path(uint32_t map, GrRawBytesRw dst) {
    static GrRawFn_Rmap_view_get_tile_path s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_tile_path");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(map);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rmap_view_set_tile_size(uint32_t map, int32_t size) {
    static GrRawFn_Rmap_view_set_tile_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_tile_size");
    }
    if (!s_fn) { return; }
    s_fn(map, (int)size);
}

int32_t goose_raven_raw_Rmap_view_get_tile_size(uint32_t map) {
    static GrRawFn_Rmap_view_get_tile_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_tile_size");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(map));
    return res;
}

void goose_raven_raw_Rmap_view_set_cache_size(uint32_t map, uint64_t bytes) {
    static GrRawFn_Rmap_view_set_cache_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_cache_size");
    }
    if (!s_fn) { return; }
    s_fn(map, (size_t)bytes);
}

uint64_t goose_raven_raw_Rmap_view_get_cache_usage(uint32_t map) {
    static GrRawFn_Rmap_view_get_cache_usage s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_cache_usage");
    }
    if (!s_fn) { return 0; }
    uint64_t res = (uint64_t)(s_fn(map));
    return res;
}

void goose_raven_raw_Rmap_view_clear_tiles(uint32_t map) {
    static GrRawFn_Rmap_view_clear_tiles s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_clear_tiles");
    }
    if (!s_fn) { return; }
    s_fn(map);
}

int32_t goose_raven_raw_Rmap_view_get_tile_state(uint32_t map, int32_t z, int32_t x, int32_t y) {
    static GrRawFn_Rmap_view_get_tile_state s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_tile_state");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(map, (int)z, (int)x, (int)y));
    return res;
}

int32_t goose_raven_raw_Rmap_view_add_marker(uint32_t map, double latitude, double longitude, GrRawBytesRo label) {
    static GrRawFn_Rmap_view_add_marker s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_add_marker");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(map, latitude, longitude, label_c));
    if (label_heap) { free(label_c); }
    return res;
}

void goose_raven_raw_Rmap_view_remove_marker(uint32_t map, int32_t marker) {
    static GrRawFn_Rmap_view_remove_marker s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_remove_marker");
    }
    if (!s_fn) { return; }
    s_fn(map, (int)marker);
}

void goose_raven_raw_Rmap_view_clear_markers(uint32_t map) {
    static GrRawFn_Rmap_view_clear_markers s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_clear_markers");
    }
    if (!s_fn) { return; }
    s_fn(map);
}

int32_t goose_raven_raw_Rmap_view_get_marker_count(uint32_t map) {
    static GrRawFn_Rmap_view_get_marker_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_marker_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(map));
    return res;
}

void goose_raven_raw_Rmap_view_set_marker_position(uint32_t map, int32_t marker, double latitude, double longitude) {
    static GrRawFn_Rmap_view_set_marker_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_marker_position");
    }
    if (!s_fn) { return; }
    s_fn(map, (int)marker, latitude, longitude);
}

void goose_raven_raw_Rmap_view_set_marker_label(uint32_t map, int32_t marker, GrRawBytesRo label) {
    static GrRawFn_Rmap_view_set_marker_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_marker_label");
    }
    if (!s_fn) { return; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    s_fn(map, (int)marker, label_c);
    if (label_heap) { free(label_c); }
}

void goose_raven_raw_Rmap_view_set_marker_color(uint32_t map, int32_t marker, float r, float g, float b, float a) {
    static GrRawFn_Rmap_view_set_marker_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_marker_color");
    }
    if (!s_fn) { return; }
    s_fn(map, (int)marker, r, g, b, a);
}

void goose_raven_raw_Rmap_view_set_attribution(uint32_t map, GrRawBytesRo text) {
    static GrRawFn_Rmap_view_set_attribution s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_set_attribution");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(map, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rmap_view_get_attribution(uint32_t map, GrRawBytesRw dst) {
    static GrRawFn_Rmap_view_get_attribution s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmap_view_get_attribution");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(map);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

uint32_t goose_raven_raw_Rpdf_document_create(void) {
    static GrRawFn_Rpdf_document_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rpdf_document_delete(uint32_t document) {
    static GrRawFn_Rpdf_document_delete s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_delete");
    }
    if (!s_fn) { return; }
    s_fn(document);
}

void goose_raven_raw_Rpdf_document_set_title(uint32_t document, GrRawBytesRo title) {
    static GrRawFn_Rpdf_document_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(document, title_c);
    if (title_heap) { free(title_c); }
}

void goose_raven_raw_Rpdf_document_set_author(uint32_t document, GrRawBytesRo author) {
    static GrRawFn_Rpdf_document_set_author s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_author");
    }
    if (!s_fn) { return; }
    char author_stack[512];
    int author_heap = 0;
    char *author_c = gr_raw_cstr(author, author_stack, sizeof(author_stack), &author_heap);
    s_fn(document, author_c);
    if (author_heap) { free(author_c); }
}

void goose_raven_raw_Rpdf_document_set_subject(uint32_t document, GrRawBytesRo subject) {
    static GrRawFn_Rpdf_document_set_subject s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_subject");
    }
    if (!s_fn) { return; }
    char subject_stack[512];
    int subject_heap = 0;
    char *subject_c = gr_raw_cstr(subject, subject_stack, sizeof(subject_stack), &subject_heap);
    s_fn(document, subject_c);
    if (subject_heap) { free(subject_c); }
}

int32_t goose_raven_raw_Rpdf_document_add_page(uint32_t document, float width, float height) {
    static GrRawFn_Rpdf_document_add_page s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_add_page");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(document, width, height));
    return res;
}

int32_t goose_raven_raw_Rpdf_document_get_page_count(uint32_t document) {
    static GrRawFn_Rpdf_document_get_page_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_get_page_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(document));
    return res;
}

void goose_raven_raw_Rpdf_document_set_fill_color(uint32_t document, float r, float g, float b, float a) {
    static GrRawFn_Rpdf_document_set_fill_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_fill_color");
    }
    if (!s_fn) { return; }
    s_fn(document, r, g, b, a);
}

void goose_raven_raw_Rpdf_document_set_stroke_color(uint32_t document, float r, float g, float b, float a) {
    static GrRawFn_Rpdf_document_set_stroke_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_stroke_color");
    }
    if (!s_fn) { return; }
    s_fn(document, r, g, b, a);
}

void goose_raven_raw_Rpdf_document_set_line_width(uint32_t document, float width) {
    static GrRawFn_Rpdf_document_set_line_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_line_width");
    }
    if (!s_fn) { return; }
    s_fn(document, width);
}

void goose_raven_raw_Rpdf_document_draw_rect(uint32_t document, float x, float y, float width, float height, float radius, uint32_t paint) {
    static GrRawFn_Rpdf_document_draw_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_rect");
    }
    if (!s_fn) { return; }
    s_fn(document, x, y, width, height, radius, paint);
}

void goose_raven_raw_Rpdf_document_draw_ellipse(uint32_t document, float x, float y, float width, float height, uint32_t paint) {
    static GrRawFn_Rpdf_document_draw_ellipse s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_ellipse");
    }
    if (!s_fn) { return; }
    s_fn(document, x, y, width, height, paint);
}

void goose_raven_raw_Rpdf_document_draw_line(uint32_t document, float x1, float y1, float x2, float y2) {
    static GrRawFn_Rpdf_document_draw_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_line");
    }
    if (!s_fn) { return; }
    s_fn(document, x1, y1, x2, y2);
}

int32_t goose_raven_raw_Rpdf_document_add_font(uint32_t document, GrRawBytesRo data) {
    static GrRawFn_Rpdf_document_add_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_add_font");
    }
    if (!s_fn) { return 0; }
    const char *data_ptr = (data.data && data.len > 0) ? (const char *)data.data : "";
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    int32_t res = (int32_t)(s_fn(document, data_ptr, data_len));
    return res;
}

int32_t goose_raven_raw_Rpdf_document_add_font_from_file(uint32_t document, GrRawBytesRo path) {
    static GrRawFn_Rpdf_document_add_font_from_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_add_font_from_file");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(document, path_c));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rpdf_document_set_font(uint32_t document, int32_t font, float size, uint32_t style) {
    static GrRawFn_Rpdf_document_set_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_set_font");
    }
    if (!s_fn) { return; }
    s_fn(document, (int)font, size, style);
}

float goose_raven_raw_Rpdf_document_get_line_height(uint32_t document) {
    static GrRawFn_Rpdf_document_get_line_height s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_get_line_height");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(document));
    return res;
}

float goose_raven_raw_Rpdf_document_measure_text(uint32_t document, GrRawBytesRo text) {
    static GrRawFn_Rpdf_document_measure_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_measure_text");
    }
    if (!s_fn) { return 0.0f; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    float res = (float)(s_fn(document, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

float goose_raven_raw_Rpdf_document_draw_text(uint32_t document, float x, float y, GrRawBytesRo text) {
    static GrRawFn_Rpdf_document_draw_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_text");
    }
    if (!s_fn) { return 0.0f; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    float res = (float)(s_fn(document, x, y, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

float goose_raven_raw_Rpdf_document_draw_paragraph(uint32_t document, float x, float y, float width, GrRawBytesRo text, int32_t align) {
    static GrRawFn_Rpdf_document_draw_paragraph s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_paragraph");
    }
    if (!s_fn) { return 0.0f; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    float res = (float)(s_fn(document, x, y, width, text_c, (GrRawEnum_RHAlign)align));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rpdf_document_draw_image(uint32_t document, float x, float y, float width, float height, GrRawBytesRo rgba, int32_t pixels_width, int32_t pixels_height) {
    static GrRawFn_Rpdf_document_draw_image s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_image");
    }
    if (!s_fn) { return; }
    if (!rgba.data || pixels_width <= 0 || pixels_height <= 0 || (int64_t)pixels_width * (int64_t)pixels_height > (rgba.len / 4)) { return; }
    s_fn(document, x, y, width, height, rgba.data, (int)pixels_width, (int)pixels_height);
}

int32_t goose_raven_raw_Rpdf_document_draw_window(uint32_t document, uint32_t window, float x, float y, float width, float height) {
    static GrRawFn_Rpdf_document_draw_window s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_draw_window");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(document, window, x, y, width, height));
    return res;
}

int32_t goose_raven_raw_Rpdf_document_save(uint32_t document, GrRawBytesRo path) {
    static GrRawFn_Rpdf_document_save s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_save");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(document, path_c));
    if (path_heap) { free(path_c); }
    return res;
}

int64_t goose_raven_raw_Rpdf_document_save_memory(uint32_t document, uint64_t *size, GrRawBytesRw dst) {
    static GrRawFn_Rpdf_document_save_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpdf_document_save_memory");
    }
    if (!s_fn) { return 0; }
    size_t size_tmp = (size_t)(size ? *size : 0);
    char *res = s_fn(document, &size_tmp);
    int64_t copied = gr_raw_copy_owned(res, size_tmp, dst);
    if (size) { *size = (uint64_t)size_tmp; }
    return copied;
}

uint32_t goose_raven_raw_Rtext_editor_create(GrRawBytesRo text) {
    static GrRawFn_Rtext_editor_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rtext_editor_set_text(uint32_t editor, GrRawBytesRo text) {
    static GrRawFn_Rtext_editor_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(editor, text_c);
    if (text_heap) { free(text_c); }
}

int64_t goose_raven_raw_Rtext_editor_get_text(uint32_t editor, GrRawBytesRw dst) {
    static GrRawFn_Rtext_editor_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rtext_editor_get_length(uint32_t editor) {
    static GrRawFn_Rtext_editor_get_length s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_length");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

int32_t goose_raven_raw_Rtext_editor_get_line_count(uint32_t editor) {
    static GrRawFn_Rtext_editor_get_line_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_line_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

int64_t goose_raven_raw_Rtext_editor_get_line(uint32_t editor, int32_t line, GrRawBytesRw dst) {
    static GrRawFn_Rtext_editor_get_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_line");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor, (int)line);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtext_editor_insert_text(uint32_t editor, GrRawBytesRo text) {
    static GrRawFn_Rtext_editor_insert_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_insert_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(editor, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtext_editor_set_cursor(uint32_t editor, int32_t line, int32_t column) {
    static GrRawFn_Rtext_editor_set_cursor s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_cursor");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)line, (int)column);
}

void goose_raven_raw_Rtext_editor_get_cursor(uint32_t editor, int32_t *line, int32_t *column) {
    static GrRawFn_Rtext_editor_get_cursor s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_cursor");
    }
    if (!s_fn) { return; }
    int line_tmp = (int)(line ? *line : 0);
    int column_tmp = (int)(column ? *column : 0);
    s_fn(editor, &line_tmp, &column_tmp);
    if (line) { *line = (int32_t)line_tmp; }
    if (column) { *column = (int32_t)column_tmp; }
}

void goose_raven_raw_Rtext_editor_select(uint32_t editor, int32_t from_line, int32_t from_column, int32_t to_line, int32_t to_column) {
    static GrRawFn_Rtext_editor_select s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_select");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)from_line, (int)from_column, (int)to_line, (int)to_column);
}

void goose_raven_raw_Rtext_editor_select_all(uint32_t editor) {
    static GrRawFn_Rtext_editor_select_all s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_select_all");
    }
    if (!s_fn) { return; }
    s_fn(editor);
}

int32_t goose_raven_raw_Rtext_editor_get_selection(uint32_t editor, int32_t *from_line, int32_t *from_column, int32_t *to_line, int32_t *to_column) {
    static GrRawFn_Rtext_editor_get_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_selection");
    }
    if (!s_fn) { return 0; }
    int from_line_tmp = (int)(from_line ? *from_line : 0);
    int from_column_tmp = (int)(from_column ? *from_column : 0);
    int to_line_tmp = (int)(to_line ? *to_line : 0);
    int to_column_tmp = (int)(to_column ? *to_column : 0);
    int32_t res = (int32_t)(s_fn(editor, &from_line_tmp, &from_column_tmp, &to_line_tmp, &to_column_tmp));
    if (from_line) { *from_line = (int32_t)from_line_tmp; }
    if (from_column) { *from_column = (int32_t)from_column_tmp; }
    if (to_line) { *to_line = (int32_t)to_line_tmp; }
    if (to_column) { *to_column = (int32_t)to_column_tmp; }
    return res;
}

int64_t goose_raven_raw_Rtext_editor_get_selected_text(uint32_t editor, GrRawBytesRw dst) {
    static GrRawFn_Rtext_editor_get_selected_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_selected_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtext_editor_scroll_to_line(uint32_t editor, int32_t line) {
    static GrRawFn_Rtext_editor_scroll_to_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_scroll_to_line");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)line);
}

void goose_raven_raw_Rtext_editor_undo(uint32_t editor) {
    static GrRawFn_Rtext_editor_undo s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_undo");
    }
    if (!s_fn) { return; }
    s_fn(editor);
}

void goose_raven_raw_Rtext_editor_redo(uint32_t editor) {
    static GrRawFn_Rtext_editor_redo s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_redo");
    }
    if (!s_fn) { return; }
    s_fn(editor);
}

int32_t goose_raven_raw_Rtext_editor_can_undo(uint32_t editor) {
    static GrRawFn_Rtext_editor_can_undo s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_can_undo");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

int32_t goose_raven_raw_Rtext_editor_can_redo(uint32_t editor) {
    static GrRawFn_Rtext_editor_can_redo s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_can_redo");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

void goose_raven_raw_Rtext_editor_set_read_only(uint32_t editor, int32_t read_only) {
    static GrRawFn_Rtext_editor_set_read_only s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_read_only");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)read_only);
}

void goose_raven_raw_Rtext_editor_set_word_wrap(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_word_wrap s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_word_wrap");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

void goose_raven_raw_Rtext_editor_set_line_numbers(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_line_numbers s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_line_numbers");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

void goose_raven_raw_Rtext_editor_set_tab_size(uint32_t editor, int32_t spaces) {
    static GrRawFn_Rtext_editor_set_tab_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_tab_size");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)spaces);
}

void goose_raven_raw_Rtext_editor_set_tab_inserts_spaces(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_tab_inserts_spaces s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_tab_inserts_spaces");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

void goose_raven_raw_Rtext_editor_set_syntax(uint32_t editor, int32_t syntax) {
    static GrRawFn_Rtext_editor_set_syntax s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_syntax");
    }
    if (!s_fn) { return; }
    s_fn(editor, (GrRawEnum_RSyntax)syntax);
}

void goose_raven_raw_Rtext_editor_set_font(uint32_t editor, uint32_t font, float size) {
    static GrRawFn_Rtext_editor_set_font s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_font");
    }
    if (!s_fn) { return; }
    s_fn(editor, font, size);
}

void goose_raven_raw_Rtext_editor_set_placeholder(uint32_t editor, GrRawBytesRo text) {
    static GrRawFn_Rtext_editor_set_placeholder s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_placeholder");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(editor, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtext_editor_set_zoom(uint32_t editor, float zoom) {
    static GrRawFn_Rtext_editor_set_zoom s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_zoom");
    }
    if (!s_fn) { return; }
    s_fn(editor, zoom);
}

float goose_raven_raw_Rtext_editor_get_zoom(uint32_t editor) {
    static GrRawFn_Rtext_editor_get_zoom s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_zoom");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(editor));
    return res;
}

void goose_raven_raw_Rtext_editor_set_zoomable(uint32_t editor, int32_t zoomable) {
    static GrRawFn_Rtext_editor_set_zoomable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_zoomable");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)zoomable);
}

int32_t goose_raven_raw_Rlanguage_get_count(void) {
    static GrRawFn_Rlanguage_get_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlanguage_get_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rlanguage_get_name(int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rlanguage_get_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlanguage_get_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rlanguage_for_file(GrRawBytesRo path, GrRawBytesRw dst) {
    static GrRawFn_Rlanguage_for_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlanguage_for_file");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    const char *res = s_fn(path_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (path_heap) { free(path_c); }
    return copied;
}

void goose_raven_raw_Rtext_editor_set_language(uint32_t editor, GrRawBytesRo name) {
    static GrRawFn_Rtext_editor_set_language s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_language");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(editor, name_c);
    if (name_heap) { free(name_c); }
}

int64_t goose_raven_raw_Rtext_editor_get_language(uint32_t editor, GrRawBytesRw dst) {
    static GrRawFn_Rtext_editor_get_language s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_language");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtext_editor_set_markdown(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_markdown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_markdown");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

int32_t goose_raven_raw_Rtext_editor_get_markdown(uint32_t editor) {
    static GrRawFn_Rtext_editor_get_markdown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_markdown");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

int32_t goose_raven_raw_Rtext_editor_get_token(uint32_t editor, int32_t line, int32_t column) {
    static GrRawFn_Rtext_editor_get_token s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_token");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)line, (int)column));
    return res;
}

void goose_raven_raw_Rtext_editor_set_completion(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_completion s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_completion");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

void goose_raven_raw_Rtext_editor_show_completions(uint32_t editor) {
    static GrRawFn_Rtext_editor_show_completions s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_show_completions");
    }
    if (!s_fn) { return; }
    s_fn(editor);
}

int32_t goose_raven_raw_Rtext_editor_is_completing(uint32_t editor) {
    static GrRawFn_Rtext_editor_is_completing s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_is_completing");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

void goose_raven_raw_Rtext_editor_add_completion(uint32_t editor, GrRawBytesRo text, GrRawBytesRo detail) {
    static GrRawFn_Rtext_editor_add_completion s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_add_completion");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    char detail_stack[512];
    int detail_heap = 0;
    char *detail_c = gr_raw_cstr(detail, detail_stack, sizeof(detail_stack), &detail_heap);
    s_fn(editor, text_c, detail_c);
    if (text_heap) { free(text_c); }
    if (detail_heap) { free(detail_c); }
}

void goose_raven_raw_Rtext_editor_add_completion_insert(uint32_t editor, GrRawBytesRo text, GrRawBytesRo detail, GrRawBytesRo insert) {
    static GrRawFn_Rtext_editor_add_completion_insert s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_add_completion_insert");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    char detail_stack[512];
    int detail_heap = 0;
    char *detail_c = gr_raw_cstr(detail, detail_stack, sizeof(detail_stack), &detail_heap);
    char insert_stack[512];
    int insert_heap = 0;
    char *insert_c = gr_raw_cstr(insert, insert_stack, sizeof(insert_stack), &insert_heap);
    s_fn(editor, text_c, detail_c, insert_c);
    if (text_heap) { free(text_c); }
    if (detail_heap) { free(detail_c); }
    if (insert_heap) { free(insert_c); }
}

void goose_raven_raw_Rtext_editor_set_completion_words(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_completion_words s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_completion_words");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

void goose_raven_raw_Rtext_editor_set_auto_pairs(uint32_t editor, int32_t enabled) {
    static GrRawFn_Rtext_editor_set_auto_pairs s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_set_auto_pairs");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)enabled);
}

void goose_raven_raw_Rtext_editor_add_marker(uint32_t editor, int32_t line, int32_t from_column, int32_t to_column, int32_t kind, GrRawBytesRo message) {
    static GrRawFn_Rtext_editor_add_marker s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_add_marker");
    }
    if (!s_fn) { return; }
    char message_stack[512];
    int message_heap = 0;
    char *message_c = gr_raw_cstr(message, message_stack, sizeof(message_stack), &message_heap);
    s_fn(editor, (int)line, (int)from_column, (int)to_column, (GrRawEnum_RMarkerKind)kind, message_c);
    if (message_heap) { free(message_c); }
}

void goose_raven_raw_Rtext_editor_clear_markers(uint32_t editor) {
    static GrRawFn_Rtext_editor_clear_markers s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_clear_markers");
    }
    if (!s_fn) { return; }
    s_fn(editor);
}

int32_t goose_raven_raw_Rtext_editor_get_marker_count(uint32_t editor) {
    static GrRawFn_Rtext_editor_get_marker_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtext_editor_get_marker_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

void goose_raven_raw_Rtheme_set_token_color(int32_t token, float r, float g, float b, float a) {
    static GrRawFn_Rtheme_set_token_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_set_token_color");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RToken)token, r, g, b, a);
}

void goose_raven_raw_Rtheme_get_token_color(int32_t token, float *r, float *g, float *b, float *a) {
    static GrRawFn_Rtheme_get_token_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_get_token_color");
    }
    if (!s_fn) { return; }
    float r_tmp = (float)(r ? *r : 0);
    float g_tmp = (float)(g ? *g : 0);
    float b_tmp = (float)(b ? *b : 0);
    float a_tmp = (float)(a ? *a : 0);
    s_fn((GrRawEnum_RToken)token, &r_tmp, &g_tmp, &b_tmp, &a_tmp);
    if (r) { *r = (float)r_tmp; }
    if (g) { *g = (float)g_tmp; }
    if (b) { *b = (float)b_tmp; }
    if (a) { *a = (float)a_tmp; }
}

void goose_raven_raw_Rtheme_clear_token_colors(void) {
    static GrRawFn_Rtheme_clear_token_colors s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtheme_clear_token_colors");
    }
    if (!s_fn) { return; }
    s_fn();
}

uint32_t goose_raven_raw_Rheader_bar_create(GrRawBytesRo title) {
    static GrRawFn_Rheader_bar_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    uint32_t res = (uint32_t)(s_fn(title_c));
    if (title_heap) { free(title_c); }
    return res;
}

void goose_raven_raw_Rheader_bar_set_title(uint32_t bar, GrRawBytesRo title) {
    static GrRawFn_Rheader_bar_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_set_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(bar, title_c);
    if (title_heap) { free(title_c); }
}

void goose_raven_raw_Rheader_bar_set_buttons(uint32_t bar, uint32_t buttons) {
    static GrRawFn_Rheader_bar_set_buttons s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_set_buttons");
    }
    if (!s_fn) { return; }
    s_fn(bar, buttons);
}

void goose_raven_raw_Rheader_bar_set_button_side(uint32_t bar, int32_t side) {
    static GrRawFn_Rheader_bar_set_button_side s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_set_button_side");
    }
    if (!s_fn) { return; }
    s_fn(bar, (GrRawEnum_RHAlign)side);
}

void goose_raven_raw_Rheader_bar_set_title_align(uint32_t bar, int32_t align) {
    static GrRawFn_Rheader_bar_set_title_align s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_set_title_align");
    }
    if (!s_fn) { return; }
    s_fn(bar, (GrRawEnum_RHAlign)align);
}

void goose_raven_raw_Rheader_bar_set_title_notch(uint32_t bar, int32_t notch) {
    static GrRawFn_Rheader_bar_set_title_notch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_set_title_notch");
    }
    if (!s_fn) { return; }
    s_fn(bar, (int)notch);
}

void goose_raven_raw_Rheader_bar_set_background(uint32_t bar, int32_t enabled) {
    static GrRawFn_Rheader_bar_set_background s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rheader_bar_set_background");
    }
    if (!s_fn) { return; }
    s_fn(bar, (int)enabled);
}

uint32_t goose_raven_raw_Rdock_area_create(void) {
    static GrRawFn_Rdock_area_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rdock_area_add_panel(uint32_t area, uint32_t panel, GrRawBytesRo title, int32_t side, uint32_t relative, float size) {
    static GrRawFn_Rdock_area_add_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_add_panel");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(area, panel, title_c, (GrRawEnum_RDockSide)side, relative, size);
    if (title_heap) { free(title_c); }
}

void goose_raven_raw_Rdock_area_move_panel(uint32_t area, uint32_t panel, int32_t side, uint32_t relative, float size) {
    static GrRawFn_Rdock_area_move_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_move_panel");
    }
    if (!s_fn) { return; }
    s_fn(area, panel, (GrRawEnum_RDockSide)side, relative, size);
}

void goose_raven_raw_Rdock_area_close_panel(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_close_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_close_panel");
    }
    if (!s_fn) { return; }
    s_fn(area, panel);
}

void goose_raven_raw_Rdock_area_set_panel_title(uint32_t area, uint32_t panel, GrRawBytesRo title) {
    static GrRawFn_Rdock_area_set_panel_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_panel_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(area, panel, title_c);
    if (title_heap) { free(title_c); }
}

void goose_raven_raw_Rdock_area_set_panel_icon(uint32_t area, uint32_t panel, uint32_t texture, float u0, float v0, float u1, float v1, int32_t tint) {
    static GrRawFn_Rdock_area_set_panel_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_panel_icon");
    }
    if (!s_fn) { return; }
    s_fn(area, panel, texture, u0, v0, u1, v1, (int)tint);
}

void goose_raven_raw_Rdock_area_set_panel_closable(uint32_t area, uint32_t panel, int32_t closable) {
    static GrRawFn_Rdock_area_set_panel_closable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_panel_closable");
    }
    if (!s_fn) { return; }
    s_fn(area, panel, (int)closable);
}

void goose_raven_raw_Rdock_area_hide_panel(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_hide_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_hide_panel");
    }
    if (!s_fn) { return; }
    s_fn(area, panel);
}

void goose_raven_raw_Rdock_area_open_panel(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_open_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_open_panel");
    }
    if (!s_fn) { return; }
    s_fn(area, panel);
}

int32_t goose_raven_raw_Rdock_area_is_panel_open(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_is_panel_open s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_is_panel_open");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(area, panel));
    return res;
}

void goose_raven_raw_Rdock_area_set_close_hides(uint32_t area, int32_t hides) {
    static GrRawFn_Rdock_area_set_close_hides s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_close_hides");
    }
    if (!s_fn) { return; }
    s_fn(area, (int)hides);
}

void goose_raven_raw_Rdock_area_show_panel(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_show_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_show_panel");
    }
    if (!s_fn) { return; }
    s_fn(area, panel);
}

int32_t goose_raven_raw_Rdock_area_is_panel_shown(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_is_panel_shown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_is_panel_shown");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(area, panel));
    return res;
}

void goose_raven_raw_Rdock_area_set_movable(uint32_t area, int32_t movable) {
    static GrRawFn_Rdock_area_set_movable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_movable");
    }
    if (!s_fn) { return; }
    s_fn(area, (int)movable);
}

int64_t goose_raven_raw_Rdock_area_save_layout(uint32_t area, GrRawBytesRw dst) {
    static GrRawFn_Rdock_area_save_layout s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_save_layout");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(area);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rdock_area_load_layout(uint32_t area, GrRawBytesRo layout) {
    static GrRawFn_Rdock_area_load_layout s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_load_layout");
    }
    if (!s_fn) { return 0; }
    char layout_stack[512];
    int layout_heap = 0;
    char *layout_c = gr_raw_cstr(layout, layout_stack, sizeof(layout_stack), &layout_heap);
    int32_t res = (int32_t)(s_fn(area, layout_c));
    if (layout_heap) { free(layout_c); }
    return res;
}

void goose_raven_raw_Rdock_area_set_tearable(uint32_t area, int32_t tearable) {
    static GrRawFn_Rdock_area_set_tearable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_tearable");
    }
    if (!s_fn) { return; }
    s_fn(area, (int)tearable);
}

int32_t goose_raven_raw_Rdock_area_is_tearable(uint32_t area) {
    static GrRawFn_Rdock_area_is_tearable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_is_tearable");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(area));
    return res;
}

void goose_raven_raw_Rdock_area_set_float_mode(uint32_t area, int32_t mode) {
    static GrRawFn_Rdock_area_set_float_mode s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_set_float_mode");
    }
    if (!s_fn) { return; }
    s_fn(area, (GrRawEnum_RDockFloatMode)mode);
}

uint32_t goose_raven_raw_Rdock_area_float_panel(uint32_t area, uint32_t panel, int32_t x, int32_t y) {
    static GrRawFn_Rdock_area_float_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_float_panel");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(area, panel, (int)x, (int)y));
    return res;
}

void goose_raven_raw_Rdock_area_dock_panel(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_dock_panel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_dock_panel");
    }
    if (!s_fn) { return; }
    s_fn(area, panel);
}

uint32_t goose_raven_raw_Rdock_area_get_panel_window(uint32_t area, uint32_t panel) {
    static GrRawFn_Rdock_area_get_panel_window s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdock_area_get_panel_window");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(area, panel));
    return res;
}

uint32_t goose_raven_raw_Risland_create(void) {
    static GrRawFn_Risland_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Risland_set_expanded(uint32_t island, int32_t expanded) {
    static GrRawFn_Risland_set_expanded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_set_expanded");
    }
    if (!s_fn) { return; }
    s_fn(island, (int)expanded);
}

int32_t goose_raven_raw_Risland_is_expanded(uint32_t island) {
    static GrRawFn_Risland_is_expanded s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_is_expanded");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(island));
    return res;
}

void goose_raven_raw_Risland_expand_for(uint32_t island, double seconds) {
    static GrRawFn_Risland_expand_for s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_expand_for");
    }
    if (!s_fn) { return; }
    s_fn(island, seconds);
}

void goose_raven_raw_Risland_set_expand_on_hover(uint32_t island, int32_t enabled) {
    static GrRawFn_Risland_set_expand_on_hover s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_set_expand_on_hover");
    }
    if (!s_fn) { return; }
    s_fn(island, (int)enabled);
}

void goose_raven_raw_Risland_set_expand_on_click(uint32_t island, int32_t enabled) {
    static GrRawFn_Risland_set_expand_on_click s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_set_expand_on_click");
    }
    if (!s_fn) { return; }
    s_fn(island, (int)enabled);
}

void goose_raven_raw_Risland_set_attached(uint32_t island, int32_t attached) {
    static GrRawFn_Risland_set_attached s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_set_attached");
    }
    if (!s_fn) { return; }
    s_fn(island, (int)attached);
}

void goose_raven_raw_Risland_set_notch(uint32_t island, int32_t enabled) {
    static GrRawFn_Risland_set_notch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_set_notch");
    }
    if (!s_fn) { return; }
    s_fn(island, (int)enabled);
}

int32_t goose_raven_raw_Risland_get_notch(uint32_t island) {
    static GrRawFn_Risland_get_notch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_get_notch");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(island));
    return res;
}

int32_t goose_raven_raw_Risland_is_in_notch(uint32_t island) {
    static GrRawFn_Risland_is_in_notch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Risland_is_in_notch");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(island));
    return res;
}

void goose_raven_raw_Rwindow_set_island(uint32_t window, uint32_t widget) {
    static GrRawFn_Rwindow_set_island s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_island");
    }
    if (!s_fn) { return; }
    s_fn(window, widget);
}

uint32_t goose_raven_raw_Rwindow_get_island(uint32_t window) {
    static GrRawFn_Rwindow_get_island s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_get_island");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rwindow_set_taskbar_progress(uint32_t window, int32_t state, float value) {
    static GrRawFn_Rwindow_set_taskbar_progress s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_set_taskbar_progress");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (GrRawEnum_RTaskbarProgress)state, value));
    return res;
}

int32_t goose_raven_raw_Rwindow_request_attention(uint32_t window, int32_t critical) {
    static GrRawFn_Rwindow_request_attention s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_request_attention");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, (int)critical));
    return res;
}

int32_t goose_raven_raw_Rtaskbar_set_badge(GrRawBytesRo text) {
    static GrRawFn_Rtaskbar_set_badge s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtaskbar_set_badge");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(text_c));
    if (text_heap) { free(text_c); }
    return res;
}

int32_t goose_raven_raw_Rtaskbar_set_menu(uint32_t menu) {
    static GrRawFn_Rtaskbar_set_menu s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtaskbar_set_menu");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(menu));
    return res;
}

int32_t goose_raven_raw_Rtray_is_supported(void) {
    static GrRawFn_Rtray_is_supported s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_is_supported");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

uint32_t goose_raven_raw_Rtray_create(void) {
    static GrRawFn_Rtray_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtray_destroy(uint32_t tray) {
    static GrRawFn_Rtray_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_destroy");
    }
    if (!s_fn) { return; }
    s_fn(tray);
}

int32_t goose_raven_raw_Rtray_is_valid(uint32_t tray) {
    static GrRawFn_Rtray_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(tray));
    return res;
}

void goose_raven_raw_Rtray_set_icon(uint32_t tray, GrRawBytesRo rgba, int32_t width, int32_t height) {
    static GrRawFn_Rtray_set_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_set_icon");
    }
    if (!s_fn) { return; }
    if (!rgba.data || width <= 0 || height <= 0 || (int64_t)width * (int64_t)height > (rgba.len / 4)) { return; }
    s_fn(tray, rgba.data, (int)width, (int)height);
}

void goose_raven_raw_Rtray_set_tooltip(uint32_t tray, GrRawBytesRo text) {
    static GrRawFn_Rtray_set_tooltip s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_set_tooltip");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(tray, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rtray_set_menu(uint32_t tray, uint32_t menu) {
    static GrRawFn_Rtray_set_menu s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_set_menu");
    }
    if (!s_fn) { return; }
    s_fn(tray, menu);
}

void goose_raven_raw_Rtray_set_title(uint32_t tray, GrRawBytesRo text) {
    static GrRawFn_Rtray_set_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_set_title");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(tray, text_c);
    if (text_heap) { free(text_c); }
}

int32_t goose_raven_raw_Rtray_get_rect(uint32_t tray, int32_t *x, int32_t *y, int32_t *width, int32_t *height) {
    static GrRawFn_Rtray_get_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtray_get_rect");
    }
    if (!s_fn) { return 0; }
    int x_tmp = (int)(x ? *x : 0);
    int y_tmp = (int)(y ? *y : 0);
    int width_tmp = (int)(width ? *width : 0);
    int height_tmp = (int)(height ? *height : 0);
    int32_t res = (int32_t)(s_fn(tray, &x_tmp, &y_tmp, &width_tmp, &height_tmp));
    if (x) { *x = (int32_t)x_tmp; }
    if (y) { *y = (int32_t)y_tmp; }
    if (width) { *width = (int32_t)width_tmp; }
    if (height) { *height = (int32_t)height_tmp; }
    return res;
}

uint32_t goose_raven_raw_Rcolor_picker_create(void) {
    static GrRawFn_Rcolor_picker_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rcolor_picker_set_color(uint32_t picker, float r, float g, float b, float a) {
    static GrRawFn_Rcolor_picker_set_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_color");
    }
    if (!s_fn) { return; }
    s_fn(picker, r, g, b, a);
}

void goose_raven_raw_Rcolor_picker_get_color(uint32_t picker, float *r, float *g, float *b, float *a) {
    static GrRawFn_Rcolor_picker_get_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_get_color");
    }
    if (!s_fn) { return; }
    float r_tmp = (float)(r ? *r : 0);
    float g_tmp = (float)(g ? *g : 0);
    float b_tmp = (float)(b ? *b : 0);
    float a_tmp = (float)(a ? *a : 0);
    s_fn(picker, &r_tmp, &g_tmp, &b_tmp, &a_tmp);
    if (r) { *r = (float)r_tmp; }
    if (g) { *g = (float)g_tmp; }
    if (b) { *b = (float)b_tmp; }
    if (a) { *a = (float)a_tmp; }
}

void goose_raven_raw_Rcolor_picker_set_hsv(uint32_t picker, float hue, float saturation, float value) {
    static GrRawFn_Rcolor_picker_set_hsv s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_hsv");
    }
    if (!s_fn) { return; }
    s_fn(picker, hue, saturation, value);
}

void goose_raven_raw_Rcolor_picker_get_hsv(uint32_t picker, float *hue, float *saturation, float *value) {
    static GrRawFn_Rcolor_picker_get_hsv s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_get_hsv");
    }
    if (!s_fn) { return; }
    float hue_tmp = (float)(hue ? *hue : 0);
    float saturation_tmp = (float)(saturation ? *saturation : 0);
    float value_tmp = (float)(value ? *value : 0);
    s_fn(picker, &hue_tmp, &saturation_tmp, &value_tmp);
    if (hue) { *hue = (float)hue_tmp; }
    if (saturation) { *saturation = (float)saturation_tmp; }
    if (value) { *value = (float)value_tmp; }
}

int32_t goose_raven_raw_Rcolor_picker_set_hex(uint32_t picker, GrRawBytesRo text) {
    static GrRawFn_Rcolor_picker_set_hex s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_hex");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(picker, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

int64_t goose_raven_raw_Rcolor_picker_get_hex(uint32_t picker, GrRawBytesRw dst) {
    static GrRawFn_Rcolor_picker_get_hex s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_get_hex");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(picker);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rcolor_picker_set_alpha_enabled(uint32_t picker, int32_t enabled) {
    static GrRawFn_Rcolor_picker_set_alpha_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_alpha_enabled");
    }
    if (!s_fn) { return; }
    s_fn(picker, (int)enabled);
}

void goose_raven_raw_Rcolor_picker_set_previous_color(uint32_t picker, float r, float g, float b, float a) {
    static GrRawFn_Rcolor_picker_set_previous_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_previous_color");
    }
    if (!s_fn) { return; }
    s_fn(picker, r, g, b, a);
}

void goose_raven_raw_Rcolor_picker_add_swatch(uint32_t picker, float r, float g, float b, float a) {
    static GrRawFn_Rcolor_picker_add_swatch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_add_swatch");
    }
    if (!s_fn) { return; }
    s_fn(picker, r, g, b, a);
}

void goose_raven_raw_Rcolor_picker_clear_swatches(uint32_t picker) {
    static GrRawFn_Rcolor_picker_clear_swatches s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_clear_swatches");
    }
    if (!s_fn) { return; }
    s_fn(picker);
}

int32_t goose_raven_raw_Rcolor_picker_get_swatch_count(uint32_t picker) {
    static GrRawFn_Rcolor_picker_get_swatch_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_get_swatch_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(picker));
    return res;
}

void goose_raven_raw_Rcolor_picker_set_popup(uint32_t picker, int32_t popup) {
    static GrRawFn_Rcolor_picker_set_popup s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_popup");
    }
    if (!s_fn) { return; }
    s_fn(picker, (int)popup);
}

void goose_raven_raw_Rcolor_picker_set_compact(uint32_t picker, int32_t compact) {
    static GrRawFn_Rcolor_picker_set_compact s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_picker_set_compact");
    }
    if (!s_fn) { return; }
    s_fn(picker, (int)compact);
}

void goose_raven_raw_Rcolor_rgb_to_hsv(float r, float g, float b, float *hue, float *saturation, float *value) {
    static GrRawFn_Rcolor_rgb_to_hsv s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_rgb_to_hsv");
    }
    if (!s_fn) { return; }
    float hue_tmp = (float)(hue ? *hue : 0);
    float saturation_tmp = (float)(saturation ? *saturation : 0);
    float value_tmp = (float)(value ? *value : 0);
    s_fn(r, g, b, &hue_tmp, &saturation_tmp, &value_tmp);
    if (hue) { *hue = (float)hue_tmp; }
    if (saturation) { *saturation = (float)saturation_tmp; }
    if (value) { *value = (float)value_tmp; }
}

void goose_raven_raw_Rcolor_hsv_to_rgb(float hue, float saturation, float value, float *r, float *g, float *b) {
    static GrRawFn_Rcolor_hsv_to_rgb s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rcolor_hsv_to_rgb");
    }
    if (!s_fn) { return; }
    float r_tmp = (float)(r ? *r : 0);
    float g_tmp = (float)(g ? *g : 0);
    float b_tmp = (float)(b ? *b : 0);
    s_fn(hue, saturation, value, &r_tmp, &g_tmp, &b_tmp);
    if (r) { *r = (float)r_tmp; }
    if (g) { *g = (float)g_tmp; }
    if (b) { *b = (float)b_tmp; }
}

uint32_t goose_raven_raw_Rtimeline_create(void) {
    static GrRawFn_Rtimeline_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rtimeline_set_duration(uint32_t timeline, double seconds) {
    static GrRawFn_Rtimeline_set_duration s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_duration");
    }
    if (!s_fn) { return; }
    s_fn(timeline, seconds);
}

double goose_raven_raw_Rtimeline_get_duration(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_duration s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_duration");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(timeline));
    return res;
}

void goose_raven_raw_Rtimeline_set_time(uint32_t timeline, double seconds) {
    static GrRawFn_Rtimeline_set_time s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_time");
    }
    if (!s_fn) { return; }
    s_fn(timeline, seconds);
}

double goose_raven_raw_Rtimeline_get_time(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_time s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_time");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(timeline));
    return res;
}

void goose_raven_raw_Rtimeline_set_frame_rate(uint32_t timeline, double frames_per_second) {
    static GrRawFn_Rtimeline_set_frame_rate s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_frame_rate");
    }
    if (!s_fn) { return; }
    s_fn(timeline, frames_per_second);
}

double goose_raven_raw_Rtimeline_get_frame_rate(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_frame_rate s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_frame_rate");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(timeline));
    return res;
}

void goose_raven_raw_Rtimeline_set_snapping(uint32_t timeline, int32_t enabled) {
    static GrRawFn_Rtimeline_set_snapping s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_snapping");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)enabled);
}

void goose_raven_raw_Rtimeline_set_view(uint32_t timeline, double start, double end) {
    static GrRawFn_Rtimeline_set_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_view");
    }
    if (!s_fn) { return; }
    s_fn(timeline, start, end);
}

void goose_raven_raw_Rtimeline_get_view(uint32_t timeline, double *start, double *end) {
    static GrRawFn_Rtimeline_get_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_view");
    }
    if (!s_fn) { return; }
    double start_tmp = (double)(start ? *start : 0);
    double end_tmp = (double)(end ? *end : 0);
    s_fn(timeline, &start_tmp, &end_tmp);
    if (start) { *start = (double)start_tmp; }
    if (end) { *end = (double)end_tmp; }
}

void goose_raven_raw_Rtimeline_set_playing(uint32_t timeline, int32_t playing) {
    static GrRawFn_Rtimeline_set_playing s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_playing");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)playing);
}

int32_t goose_raven_raw_Rtimeline_is_playing(uint32_t timeline) {
    static GrRawFn_Rtimeline_is_playing s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_is_playing");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline));
    return res;
}

void goose_raven_raw_Rtimeline_set_loop(uint32_t timeline, int32_t loop) {
    static GrRawFn_Rtimeline_set_loop s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_loop");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)loop);
}

void goose_raven_raw_Rtimeline_set_header_width(uint32_t timeline, float width) {
    static GrRawFn_Rtimeline_set_header_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_header_width");
    }
    if (!s_fn) { return; }
    s_fn(timeline, width);
}

float goose_raven_raw_Rtimeline_get_header_width(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_header_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_header_width");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(timeline));
    return res;
}

void goose_raven_raw_Rtimeline_set_ruler_height(uint32_t timeline, float height) {
    static GrRawFn_Rtimeline_set_ruler_height s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_ruler_height");
    }
    if (!s_fn) { return; }
    s_fn(timeline, height);
}

float goose_raven_raw_Rtimeline_get_ruler_height(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_ruler_height s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_ruler_height");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(timeline));
    return res;
}

void goose_raven_raw_Rtimeline_set_default_track_height(uint32_t timeline, float height) {
    static GrRawFn_Rtimeline_set_default_track_height s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_default_track_height");
    }
    if (!s_fn) { return; }
    s_fn(timeline, height);
}

float goose_raven_raw_Rtimeline_get_default_track_height(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_default_track_height s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_default_track_height");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(timeline));
    return res;
}

int32_t goose_raven_raw_Rtimeline_add_track(uint32_t timeline, GrRawBytesRo name) {
    static GrRawFn_Rtimeline_add_track s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_add_track");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(timeline, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

void goose_raven_raw_Rtimeline_remove_track(uint32_t timeline, int32_t track) {
    static GrRawFn_Rtimeline_remove_track s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_remove_track");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)track);
}

int32_t goose_raven_raw_Rtimeline_get_track_count(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_track_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_track_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline));
    return res;
}

int32_t goose_raven_raw_Rtimeline_get_track(uint32_t timeline, int32_t index) {
    static GrRawFn_Rtimeline_get_track s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_track");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)index));
    return res;
}

void goose_raven_raw_Rtimeline_set_track_name(uint32_t timeline, int32_t track, GrRawBytesRo name) {
    static GrRawFn_Rtimeline_set_track_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_track_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(timeline, (int)track, name_c);
    if (name_heap) { free(name_c); }
}

int64_t goose_raven_raw_Rtimeline_get_track_name(uint32_t timeline, int32_t track, GrRawBytesRw dst) {
    static GrRawFn_Rtimeline_get_track_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_track_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(timeline, (int)track);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtimeline_set_track_color(uint32_t timeline, int32_t track, float r, float g, float b) {
    static GrRawFn_Rtimeline_set_track_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_track_color");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)track, r, g, b);
}

void goose_raven_raw_Rtimeline_set_track_height(uint32_t timeline, int32_t track, float height) {
    static GrRawFn_Rtimeline_set_track_height s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_track_height");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)track, height);
}

void goose_raven_raw_Rtimeline_set_track_locked(uint32_t timeline, int32_t track, int32_t locked) {
    static GrRawFn_Rtimeline_set_track_locked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_track_locked");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)track, (int)locked);
}

void goose_raven_raw_Rtimeline_set_track_muted(uint32_t timeline, int32_t track, int32_t muted) {
    static GrRawFn_Rtimeline_set_track_muted s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_track_muted");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)track, (int)muted);
}

int32_t goose_raven_raw_Rtimeline_set_track_style(uint32_t timeline, int32_t track, GrRawBytesRo property, GrRawBytesRo value) {
    static GrRawFn_Rtimeline_set_track_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_track_style");
    }
    if (!s_fn) { return 0; }
    char property_stack[512];
    int property_heap = 0;
    char *property_c = gr_raw_cstr(property, property_stack, sizeof(property_stack), &property_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    int32_t res = (int32_t)(s_fn(timeline, (int)track, property_c, value_c));
    if (property_heap) { free(property_c); }
    if (value_heap) { free(value_c); }
    return res;
}

int32_t goose_raven_raw_Rtimeline_is_track_muted(uint32_t timeline, int32_t track) {
    static GrRawFn_Rtimeline_is_track_muted s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_is_track_muted");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)track));
    return res;
}

int32_t goose_raven_raw_Rtimeline_add_clip(uint32_t timeline, int32_t track, double start, double length, GrRawBytesRo label) {
    static GrRawFn_Rtimeline_add_clip s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_add_clip");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(timeline, (int)track, start, length, label_c));
    if (label_heap) { free(label_c); }
    return res;
}

int32_t goose_raven_raw_Rtimeline_add_key(uint32_t timeline, int32_t track, double time) {
    static GrRawFn_Rtimeline_add_key s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_add_key");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)track, time));
    return res;
}

int32_t goose_raven_raw_Rtimeline_add_marker(uint32_t timeline, double time, GrRawBytesRo label) {
    static GrRawFn_Rtimeline_add_marker s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_add_marker");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(timeline, time, label_c));
    if (label_heap) { free(label_c); }
    return res;
}

void goose_raven_raw_Rtimeline_remove_item(uint32_t timeline, int32_t item) {
    static GrRawFn_Rtimeline_remove_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_remove_item");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)item);
}

void goose_raven_raw_Rtimeline_clear(uint32_t timeline) {
    static GrRawFn_Rtimeline_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_clear");
    }
    if (!s_fn) { return; }
    s_fn(timeline);
}

int32_t goose_raven_raw_Rtimeline_get_item_type(uint32_t timeline, int32_t item) {
    static GrRawFn_Rtimeline_get_item_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item_type");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)item));
    return res;
}

int32_t goose_raven_raw_Rtimeline_get_item_track(uint32_t timeline, int32_t item) {
    static GrRawFn_Rtimeline_get_item_track s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item_track");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)item));
    return res;
}

double goose_raven_raw_Rtimeline_get_item_start(uint32_t timeline, int32_t item) {
    static GrRawFn_Rtimeline_get_item_start s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item_start");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(timeline, (int)item));
    return res;
}

double goose_raven_raw_Rtimeline_get_item_length(uint32_t timeline, int32_t item) {
    static GrRawFn_Rtimeline_get_item_length s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item_length");
    }
    if (!s_fn) { return 0.0; }
    double res = (double)(s_fn(timeline, (int)item));
    return res;
}

void goose_raven_raw_Rtimeline_set_item(uint32_t timeline, int32_t item, int32_t track, double start, double length) {
    static GrRawFn_Rtimeline_set_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_item");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)item, (int)track, start, length);
}

void goose_raven_raw_Rtimeline_set_item_label(uint32_t timeline, int32_t item, GrRawBytesRo label) {
    static GrRawFn_Rtimeline_set_item_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_item_label");
    }
    if (!s_fn) { return; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    s_fn(timeline, (int)item, label_c);
    if (label_heap) { free(label_c); }
}

int64_t goose_raven_raw_Rtimeline_get_item_label(uint32_t timeline, int32_t item, GrRawBytesRw dst) {
    static GrRawFn_Rtimeline_get_item_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item_label");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(timeline, (int)item);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rtimeline_set_item_color(uint32_t timeline, int32_t item, float r, float g, float b) {
    static GrRawFn_Rtimeline_set_item_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_item_color");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)item, r, g, b);
}

int32_t goose_raven_raw_Rtimeline_set_item_style(uint32_t timeline, int32_t item, GrRawBytesRo property, GrRawBytesRo value) {
    static GrRawFn_Rtimeline_set_item_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_item_style");
    }
    if (!s_fn) { return 0; }
    char property_stack[512];
    int property_heap = 0;
    char *property_c = gr_raw_cstr(property, property_stack, sizeof(property_stack), &property_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    int32_t res = (int32_t)(s_fn(timeline, (int)item, property_c, value_c));
    if (property_heap) { free(property_c); }
    if (value_heap) { free(value_c); }
    return res;
}

void goose_raven_raw_Rtimeline_set_preset(uint32_t timeline, int32_t preset) {
    static GrRawFn_Rtimeline_set_preset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_set_preset");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (GrRawEnum_RVisualPreset)preset);
}

int32_t goose_raven_raw_Rtimeline_get_preset(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_preset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_preset");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline));
    return res;
}

int32_t goose_raven_raw_Rtimeline_get_item_count(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_item_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline));
    return res;
}

int32_t goose_raven_raw_Rtimeline_get_item(uint32_t timeline, int32_t index) {
    static GrRawFn_Rtimeline_get_item s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_item");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)index));
    return res;
}

void goose_raven_raw_Rtimeline_select(uint32_t timeline, int32_t item, int32_t add) {
    static GrRawFn_Rtimeline_select s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_select");
    }
    if (!s_fn) { return; }
    s_fn(timeline, (int)item, (int)add);
}

void goose_raven_raw_Rtimeline_clear_selection(uint32_t timeline) {
    static GrRawFn_Rtimeline_clear_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_clear_selection");
    }
    if (!s_fn) { return; }
    s_fn(timeline);
}

int32_t goose_raven_raw_Rtimeline_is_selected(uint32_t timeline, int32_t item) {
    static GrRawFn_Rtimeline_is_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_is_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)item));
    return res;
}

int32_t goose_raven_raw_Rtimeline_get_selection_count(uint32_t timeline) {
    static GrRawFn_Rtimeline_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline));
    return res;
}

int32_t goose_raven_raw_Rtimeline_get_selected(uint32_t timeline, int32_t index) {
    static GrRawFn_Rtimeline_get_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtimeline_get_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(timeline, (int)index));
    return res;
}

uint32_t goose_raven_raw_Rnode_graph_create(void) {
    static GrRawFn_Rnode_graph_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rnode_graph_add_node(uint32_t graph, GrRawBytesRo title, float x, float y) {
    static GrRawFn_Rnode_graph_add_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_add_node");
    }
    if (!s_fn) { return 0; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    int32_t res = (int32_t)(s_fn(graph, title_c, x, y));
    if (title_heap) { free(title_c); }
    return res;
}

void goose_raven_raw_Rnode_graph_remove_node(uint32_t graph, int32_t node) {
    static GrRawFn_Rnode_graph_remove_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_remove_node");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node);
}

void goose_raven_raw_Rnode_graph_clear(uint32_t graph) {
    static GrRawFn_Rnode_graph_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_clear");
    }
    if (!s_fn) { return; }
    s_fn(graph);
}

int32_t goose_raven_raw_Rnode_graph_get_node_count(uint32_t graph) {
    static GrRawFn_Rnode_graph_get_node_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_node(uint32_t graph, int32_t index) {
    static GrRawFn_Rnode_graph_get_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)index));
    return res;
}

void goose_raven_raw_Rnode_graph_set_node_title(uint32_t graph, int32_t node, GrRawBytesRo title) {
    static GrRawFn_Rnode_graph_set_node_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_title");
    }
    if (!s_fn) { return; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    s_fn(graph, (int)node, title_c);
    if (title_heap) { free(title_c); }
}

int64_t goose_raven_raw_Rnode_graph_get_node_title(uint32_t graph, int32_t node, GrRawBytesRw dst) {
    static GrRawFn_Rnode_graph_get_node_title s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_title");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(graph, (int)node);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rnode_graph_set_node_position(uint32_t graph, int32_t node, float x, float y) {
    static GrRawFn_Rnode_graph_set_node_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_position");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, x, y);
}

void goose_raven_raw_Rnode_graph_get_node_position(uint32_t graph, int32_t node, float *x, float *y) {
    static GrRawFn_Rnode_graph_get_node_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_position");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(graph, (int)node, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

void goose_raven_raw_Rnode_graph_get_node_size(uint32_t graph, int32_t node, float *width, float *height) {
    static GrRawFn_Rnode_graph_get_node_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_size");
    }
    if (!s_fn) { return; }
    float width_tmp = (float)(width ? *width : 0);
    float height_tmp = (float)(height ? *height : 0);
    s_fn(graph, (int)node, &width_tmp, &height_tmp);
    if (width) { *width = (float)width_tmp; }
    if (height) { *height = (float)height_tmp; }
}

void goose_raven_raw_Rnode_graph_set_node_color(uint32_t graph, int32_t node, float r, float g, float b) {
    static GrRawFn_Rnode_graph_set_node_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_color");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, r, g, b);
}

int32_t goose_raven_raw_Rnode_graph_set_node_style(uint32_t graph, int32_t node, GrRawBytesRo property, GrRawBytesRo value) {
    static GrRawFn_Rnode_graph_set_node_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_style");
    }
    if (!s_fn) { return 0; }
    char property_stack[512];
    int property_heap = 0;
    char *property_c = gr_raw_cstr(property, property_stack, sizeof(property_stack), &property_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    int32_t res = (int32_t)(s_fn(graph, (int)node, property_c, value_c));
    if (property_heap) { free(property_c); }
    if (value_heap) { free(value_c); }
    return res;
}

void goose_raven_raw_Rnode_graph_set_node_content(uint32_t graph, int32_t node, uint32_t widget) {
    static GrRawFn_Rnode_graph_set_node_content s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_content");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, widget);
}

uint32_t goose_raven_raw_Rnode_graph_get_node_content(uint32_t graph, int32_t node) {
    static GrRawFn_Rnode_graph_get_node_content s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_content");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(graph, (int)node));
    return res;
}

void goose_raven_raw_Rnode_graph_set_node_name(uint32_t graph, int32_t node, GrRawBytesRo name) {
    static GrRawFn_Rnode_graph_set_node_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(graph, (int)node, name_c);
    if (name_heap) { free(name_c); }
}

int64_t goose_raven_raw_Rnode_graph_get_node_name(uint32_t graph, int32_t node, GrRawBytesRw dst) {
    static GrRawFn_Rnode_graph_get_node_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(graph, (int)node);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rnode_graph_find_node(uint32_t graph, GrRawBytesRo name) {
    static GrRawFn_Rnode_graph_find_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_find_node");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(graph, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int32_t goose_raven_raw_Rnode_graph_add_input(uint32_t graph, int32_t node, GrRawBytesRo label, GrRawBytesRo type) {
    static GrRawFn_Rnode_graph_add_input s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_add_input");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    int32_t res = (int32_t)(s_fn(graph, (int)node, label_c, type_c));
    if (label_heap) { free(label_c); }
    if (type_heap) { free(type_c); }
    return res;
}

int32_t goose_raven_raw_Rnode_graph_add_output(uint32_t graph, int32_t node, GrRawBytesRo label, GrRawBytesRo type) {
    static GrRawFn_Rnode_graph_add_output s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_add_output");
    }
    if (!s_fn) { return 0; }
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    int32_t res = (int32_t)(s_fn(graph, (int)node, label_c, type_c));
    if (label_heap) { free(label_c); }
    if (type_heap) { free(type_c); }
    return res;
}

void goose_raven_raw_Rnode_graph_remove_pin(uint32_t graph, int32_t pin) {
    static GrRawFn_Rnode_graph_remove_pin s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_remove_pin");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)pin);
}

int32_t goose_raven_raw_Rnode_graph_get_pin_node(uint32_t graph, int32_t pin) {
    static GrRawFn_Rnode_graph_get_pin_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_pin_node");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)pin));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_is_pin_output(uint32_t graph, int32_t pin) {
    static GrRawFn_Rnode_graph_is_pin_output s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_is_pin_output");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)pin));
    return res;
}

int64_t goose_raven_raw_Rnode_graph_get_pin_label(uint32_t graph, int32_t pin, GrRawBytesRw dst) {
    static GrRawFn_Rnode_graph_get_pin_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_pin_label");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(graph, (int)pin);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rnode_graph_get_pin_type(uint32_t graph, int32_t pin, GrRawBytesRw dst) {
    static GrRawFn_Rnode_graph_get_pin_type s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_pin_type");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(graph, (int)pin);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rnode_graph_set_pin_name(uint32_t graph, int32_t pin, GrRawBytesRo name) {
    static GrRawFn_Rnode_graph_set_pin_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(graph, (int)pin, name_c);
    if (name_heap) { free(name_c); }
}

int32_t goose_raven_raw_Rnode_graph_find_pin(uint32_t graph, int32_t node, GrRawBytesRo name) {
    static GrRawFn_Rnode_graph_find_pin s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_find_pin");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(graph, (int)node, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

void goose_raven_raw_Rnode_graph_get_pin_position(uint32_t graph, int32_t pin, float *x, float *y) {
    static GrRawFn_Rnode_graph_get_pin_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_pin_position");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(graph, (int)pin, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

int32_t goose_raven_raw_Rnode_graph_get_input(uint32_t graph, int32_t node, int32_t index) {
    static GrRawFn_Rnode_graph_get_input s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_input");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)node, (int)index));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_output(uint32_t graph, int32_t node, int32_t index) {
    static GrRawFn_Rnode_graph_get_output s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_output");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)node, (int)index));
    return res;
}

void goose_raven_raw_Rnode_graph_set_type_color(uint32_t graph, GrRawBytesRo type, float r, float g, float b) {
    static GrRawFn_Rnode_graph_set_type_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_type_color");
    }
    if (!s_fn) { return; }
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    s_fn(graph, type_c, r, g, b);
    if (type_heap) { free(type_c); }
}

int32_t goose_raven_raw_Rnode_graph_set_type_style(uint32_t graph, GrRawBytesRo type, GrRawBytesRo property, GrRawBytesRo value) {
    static GrRawFn_Rnode_graph_set_type_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_type_style");
    }
    if (!s_fn) { return 0; }
    char type_stack[512];
    int type_heap = 0;
    char *type_c = gr_raw_cstr(type, type_stack, sizeof(type_stack), &type_heap);
    char property_stack[512];
    int property_heap = 0;
    char *property_c = gr_raw_cstr(property, property_stack, sizeof(property_stack), &property_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    int32_t res = (int32_t)(s_fn(graph, type_c, property_c, value_c));
    if (type_heap) { free(type_c); }
    if (property_heap) { free(property_c); }
    if (value_heap) { free(value_c); }
    return res;
}

int32_t goose_raven_raw_Rnode_graph_set_pin_style(uint32_t graph, int32_t pin, GrRawBytesRo property, GrRawBytesRo value) {
    static GrRawFn_Rnode_graph_set_pin_style s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_style");
    }
    if (!s_fn) { return 0; }
    char property_stack[512];
    int property_heap = 0;
    char *property_c = gr_raw_cstr(property, property_stack, sizeof(property_stack), &property_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    int32_t res = (int32_t)(s_fn(graph, (int)pin, property_c, value_c));
    if (property_heap) { free(property_c); }
    if (value_heap) { free(value_c); }
    return res;
}

int32_t goose_raven_raw_Rnode_graph_connect(uint32_t graph, int32_t output_pin, int32_t input_pin) {
    static GrRawFn_Rnode_graph_connect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_connect");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)output_pin, (int)input_pin));
    return res;
}

void goose_raven_raw_Rnode_graph_disconnect(uint32_t graph, int32_t link) {
    static GrRawFn_Rnode_graph_disconnect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_disconnect");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)link);
}

int32_t goose_raven_raw_Rnode_graph_get_link_count(uint32_t graph) {
    static GrRawFn_Rnode_graph_get_link_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_link_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_link(uint32_t graph, int32_t index) {
    static GrRawFn_Rnode_graph_get_link s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_link");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)index));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_link_output(uint32_t graph, int32_t link) {
    static GrRawFn_Rnode_graph_get_link_output s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_link_output");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)link));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_link_input(uint32_t graph, int32_t link) {
    static GrRawFn_Rnode_graph_get_link_input s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_link_input");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)link));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_input_link(uint32_t graph, int32_t input_pin) {
    static GrRawFn_Rnode_graph_get_input_link s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_input_link");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)input_pin));
    return res;
}

void goose_raven_raw_Rnode_graph_set_view(uint32_t graph, float center_x, float center_y, float zoom) {
    static GrRawFn_Rnode_graph_set_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_view");
    }
    if (!s_fn) { return; }
    s_fn(graph, center_x, center_y, zoom);
}

void goose_raven_raw_Rnode_graph_get_view(uint32_t graph, float *center_x, float *center_y, float *zoom) {
    static GrRawFn_Rnode_graph_get_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_view");
    }
    if (!s_fn) { return; }
    float center_x_tmp = (float)(center_x ? *center_x : 0);
    float center_y_tmp = (float)(center_y ? *center_y : 0);
    float zoom_tmp = (float)(zoom ? *zoom : 0);
    s_fn(graph, &center_x_tmp, &center_y_tmp, &zoom_tmp);
    if (center_x) { *center_x = (float)center_x_tmp; }
    if (center_y) { *center_y = (float)center_y_tmp; }
    if (zoom) { *zoom = (float)zoom_tmp; }
}

void goose_raven_raw_Rnode_graph_to_canvas(uint32_t graph, float x, float y, float *canvas_x, float *canvas_y) {
    static GrRawFn_Rnode_graph_to_canvas s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_to_canvas");
    }
    if (!s_fn) { return; }
    float canvas_x_tmp = (float)(canvas_x ? *canvas_x : 0);
    float canvas_y_tmp = (float)(canvas_y ? *canvas_y : 0);
    s_fn(graph, x, y, &canvas_x_tmp, &canvas_y_tmp);
    if (canvas_x) { *canvas_x = (float)canvas_x_tmp; }
    if (canvas_y) { *canvas_y = (float)canvas_y_tmp; }
}

void goose_raven_raw_Rnode_graph_from_canvas(uint32_t graph, float canvas_x, float canvas_y, float *x, float *y) {
    static GrRawFn_Rnode_graph_from_canvas s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_from_canvas");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(graph, canvas_x, canvas_y, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

void goose_raven_raw_Rnode_graph_frame_all(uint32_t graph) {
    static GrRawFn_Rnode_graph_frame_all s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_frame_all");
    }
    if (!s_fn) { return; }
    s_fn(graph);
}

void goose_raven_raw_Rnode_graph_set_grid_visible(uint32_t graph, int32_t visible) {
    static GrRawFn_Rnode_graph_set_grid_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_grid_visible");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)visible);
}

void goose_raven_raw_Rnode_graph_set_flow_visible(uint32_t graph, int32_t visible) {
    static GrRawFn_Rnode_graph_set_flow_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_flow_visible");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)visible);
}

void goose_raven_raw_Rnode_graph_set_read_only(uint32_t graph, int32_t read_only) {
    static GrRawFn_Rnode_graph_set_read_only s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_read_only");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)read_only);
}

void goose_raven_raw_Rnode_graph_set_preset(uint32_t graph, int32_t preset) {
    static GrRawFn_Rnode_graph_set_preset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_preset");
    }
    if (!s_fn) { return; }
    s_fn(graph, (GrRawEnum_RVisualPreset)preset);
}

int32_t goose_raven_raw_Rnode_graph_get_preset(uint32_t graph) {
    static GrRawFn_Rnode_graph_get_preset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_preset");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph));
    return res;
}

void goose_raven_raw_Rnode_graph_select_node(uint32_t graph, int32_t node, int32_t add) {
    static GrRawFn_Rnode_graph_select_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_select_node");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, (int)add);
}

void goose_raven_raw_Rnode_graph_clear_selection(uint32_t graph) {
    static GrRawFn_Rnode_graph_clear_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_clear_selection");
    }
    if (!s_fn) { return; }
    s_fn(graph);
}

int32_t goose_raven_raw_Rnode_graph_is_node_selected(uint32_t graph, int32_t node) {
    static GrRawFn_Rnode_graph_is_node_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_is_node_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)node));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_selection_count(uint32_t graph) {
    static GrRawFn_Rnode_graph_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_selected_node(uint32_t graph, int32_t index) {
    static GrRawFn_Rnode_graph_get_selected_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_selected_node");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, (int)index));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_node_at(uint32_t graph, float x, float y) {
    static GrRawFn_Rnode_graph_get_node_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_node_at");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, x, y));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_pin_at(uint32_t graph, float x, float y) {
    static GrRawFn_Rnode_graph_get_pin_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_pin_at");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, x, y));
    return res;
}

int32_t goose_raven_raw_Rnode_graph_get_link_at(uint32_t graph, float x, float y) {
    static GrRawFn_Rnode_graph_get_link_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_link_at");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, x, y));
    return res;
}

void goose_raven_raw_Rnode_graph_set_pin_multiple(uint32_t graph, int32_t pin, int32_t multiple) {
    static GrRawFn_Rnode_graph_set_pin_multiple s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_multiple");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)pin, (int)multiple);
}

void goose_raven_raw_Rnode_graph_set_node_active(uint32_t graph, int32_t node, int32_t active) {
    static GrRawFn_Rnode_graph_set_node_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_active");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, (int)active);
}

void goose_raven_raw_Rnode_graph_set_node_active_color(uint32_t graph, int32_t node, float r, float g, float b) {
    static GrRawFn_Rnode_graph_set_node_active_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_active_color");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, r, g, b);
}

void goose_raven_raw_Rnode_graph_set_node_deletable(uint32_t graph, int32_t node, int32_t deletable) {
    static GrRawFn_Rnode_graph_set_node_deletable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_deletable");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, (int)deletable);
}

void goose_raven_raw_Rnode_graph_set_node_shown(uint32_t graph, int32_t node) {
    static GrRawFn_Rnode_graph_set_node_shown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_shown");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node);
}

void goose_raven_raw_Rnode_graph_set_link_shown(uint32_t graph, int32_t link) {
    static GrRawFn_Rnode_graph_set_link_shown s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_link_shown");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)link);
}

void goose_raven_raw_Rnode_graph_set_node_icon(uint32_t graph, int32_t node, uint32_t texture) {
    static GrRawFn_Rnode_graph_set_node_icon s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_icon");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, texture);
}

void goose_raven_raw_Rnode_graph_set_node_badge(uint32_t graph, int32_t node, GrRawBytesRo text) {
    static GrRawFn_Rnode_graph_set_node_badge s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_badge");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(graph, (int)node, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rnode_graph_set_pin_tag(uint32_t graph, int32_t pin, GrRawBytesRo text) {
    static GrRawFn_Rnode_graph_set_pin_tag s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_tag");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(graph, (int)pin, text_c);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rnode_graph_set_link_hidden(uint32_t graph, int32_t link, int32_t hidden) {
    static GrRawFn_Rnode_graph_set_link_hidden s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_link_hidden");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)link, (int)hidden);
}

void goose_raven_raw_Rnode_graph_set_pin_emphasis(uint32_t graph, int32_t pin, int32_t emphasis) {
    static GrRawFn_Rnode_graph_set_pin_emphasis s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_emphasis");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)pin, (int)emphasis);
}

int32_t goose_raven_raw_Rnode_graph_get_tag_at(uint32_t graph, float x, float y) {
    static GrRawFn_Rnode_graph_get_tag_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_tag_at");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(graph, x, y));
    return res;
}

void goose_raven_raw_Rnode_graph_set_pin_tag_lit(uint32_t graph, int32_t pin, int32_t lit) {
    static GrRawFn_Rnode_graph_set_pin_tag_lit s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_tag_lit");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)pin, (int)lit);
}

void goose_raven_raw_Rnode_graph_set_pin_label_width(uint32_t graph, float width) {
    static GrRawFn_Rnode_graph_set_pin_label_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_pin_label_width");
    }
    if (!s_fn) { return; }
    s_fn(graph, width);
}

float goose_raven_raw_Rnode_graph_get_pin_label_width(uint32_t graph) {
    static GrRawFn_Rnode_graph_get_pin_label_width s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_get_pin_label_width");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn(graph));
    return res;
}

void goose_raven_raw_Rnode_graph_set_node_badge_color(uint32_t graph, int32_t node, float r, float g, float b) {
    static GrRawFn_Rnode_graph_set_node_badge_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnode_graph_set_node_badge_color");
    }
    if (!s_fn) { return; }
    s_fn(graph, (int)node, r, g, b);
}

uint32_t goose_raven_raw_Rblock_editor_create(void) {
    static GrRawFn_Rblock_editor_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rblock_editor_add_kind(uint32_t editor, GrRawBytesRo name, GrRawBytesRo label, int32_t shape, GrRawBytesRo category) {
    static GrRawFn_Rblock_editor_add_kind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_add_kind");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    char category_stack[512];
    int category_heap = 0;
    char *category_c = gr_raw_cstr(category, category_stack, sizeof(category_stack), &category_heap);
    int32_t res = (int32_t)(s_fn(editor, name_c, label_c, (GrRawEnum_RBlockShape)shape, category_c));
    if (name_heap) { free(name_c); }
    if (label_heap) { free(label_c); }
    if (category_heap) { free(category_c); }
    return res;
}

void goose_raven_raw_Rblock_editor_set_category_color(uint32_t editor, GrRawBytesRo category, float r, float g, float b) {
    static GrRawFn_Rblock_editor_set_category_color s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_category_color");
    }
    if (!s_fn) { return; }
    char category_stack[512];
    int category_heap = 0;
    char *category_c = gr_raw_cstr(category, category_stack, sizeof(category_stack), &category_heap);
    s_fn(editor, category_c, r, g, b);
    if (category_heap) { free(category_c); }
}

void goose_raven_raw_Rblock_editor_set_palette_visible(uint32_t editor, int32_t visible) {
    static GrRawFn_Rblock_editor_set_palette_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_palette_visible");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)visible);
}

int32_t goose_raven_raw_Rblock_editor_add_block(uint32_t editor, GrRawBytesRo kind, float x, float y) {
    static GrRawFn_Rblock_editor_add_block s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_add_block");
    }
    if (!s_fn) { return 0; }
    char kind_stack[512];
    int kind_heap = 0;
    char *kind_c = gr_raw_cstr(kind, kind_stack, sizeof(kind_stack), &kind_heap);
    int32_t res = (int32_t)(s_fn(editor, kind_c, x, y));
    if (kind_heap) { free(kind_c); }
    return res;
}

void goose_raven_raw_Rblock_editor_remove_block(uint32_t editor, int32_t block) {
    static GrRawFn_Rblock_editor_remove_block s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_remove_block");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)block);
}

void goose_raven_raw_Rblock_editor_clear(uint32_t editor) {
    static GrRawFn_Rblock_editor_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_clear");
    }
    if (!s_fn) { return; }
    s_fn(editor);
}

int32_t goose_raven_raw_Rblock_editor_attach(uint32_t editor, int32_t block, int32_t target, int32_t place, int32_t index) {
    static GrRawFn_Rblock_editor_attach s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_attach");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)block, (int)target, (GrRawEnum_RBlockPlace)place, (int)index));
    return res;
}

void goose_raven_raw_Rblock_editor_detach(uint32_t editor, int32_t block, float x, float y) {
    static GrRawFn_Rblock_editor_detach s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_detach");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)block, x, y);
}

int32_t goose_raven_raw_Rblock_editor_get_script_count(uint32_t editor) {
    static GrRawFn_Rblock_editor_get_script_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_script_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

int32_t goose_raven_raw_Rblock_editor_get_script(uint32_t editor, int32_t index) {
    static GrRawFn_Rblock_editor_get_script s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_script");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)index));
    return res;
}

int64_t goose_raven_raw_Rblock_editor_get_kind(uint32_t editor, int32_t block, GrRawBytesRw dst) {
    static GrRawFn_Rblock_editor_get_kind s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_kind");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor, (int)block);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rblock_editor_get_next(uint32_t editor, int32_t block) {
    static GrRawFn_Rblock_editor_get_next s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_next");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)block));
    return res;
}

int32_t goose_raven_raw_Rblock_editor_get_mouth_count(uint32_t editor, int32_t block) {
    static GrRawFn_Rblock_editor_get_mouth_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_mouth_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)block));
    return res;
}

int32_t goose_raven_raw_Rblock_editor_get_body(uint32_t editor, int32_t block, int32_t mouth) {
    static GrRawFn_Rblock_editor_get_body s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_body");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)block, (int)mouth));
    return res;
}

int32_t goose_raven_raw_Rblock_editor_get_slot_count(uint32_t editor, int32_t block) {
    static GrRawFn_Rblock_editor_get_slot_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_slot_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)block));
    return res;
}

int32_t goose_raven_raw_Rblock_editor_get_input(uint32_t editor, int32_t block, int32_t slot) {
    static GrRawFn_Rblock_editor_get_input s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_input");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)block, (int)slot));
    return res;
}

int64_t goose_raven_raw_Rblock_editor_get_value(uint32_t editor, int32_t block, int32_t slot, GrRawBytesRw dst) {
    static GrRawFn_Rblock_editor_get_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_value");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor, (int)block, (int)slot);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rblock_editor_set_value(uint32_t editor, int32_t block, int32_t slot, GrRawBytesRo value) {
    static GrRawFn_Rblock_editor_set_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_value");
    }
    if (!s_fn) { return; }
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    s_fn(editor, (int)block, (int)slot, value_c);
    if (value_heap) { free(value_c); }
}

int32_t goose_raven_raw_Rblock_editor_get_parent(uint32_t editor, int32_t block, int32_t *place, int32_t *index) {
    static GrRawFn_Rblock_editor_get_parent s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_parent");
    }
    if (!s_fn) { return 0; }
    GrRawEnum_RBlockPlace place_tmp = (GrRawEnum_RBlockPlace)(place ? *place : 0);
    int index_tmp = (int)(index ? *index : 0);
    int32_t res = (int32_t)(s_fn(editor, (int)block, &place_tmp, &index_tmp));
    if (place) { *place = (int32_t)place_tmp; }
    if (index) { *index = (int32_t)index_tmp; }
    return res;
}

void goose_raven_raw_Rblock_editor_get_position(uint32_t editor, int32_t block, float *x, float *y) {
    static GrRawFn_Rblock_editor_get_position s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_position");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    s_fn(editor, (int)block, &x_tmp, &y_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
}

void goose_raven_raw_Rblock_editor_set_block_glow(uint32_t editor, int32_t block, int32_t glow) {
    static GrRawFn_Rblock_editor_set_block_glow s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_block_glow");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)block, (int)glow);
}

int64_t goose_raven_raw_Rblock_editor_save(uint32_t editor, GrRawBytesRw dst) {
    static GrRawFn_Rblock_editor_save s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_save");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(editor);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rblock_editor_load(uint32_t editor, GrRawBytesRo text) {
    static GrRawFn_Rblock_editor_load s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_load");
    }
    if (!s_fn) { return 0; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(editor, text_c));
    if (text_heap) { free(text_c); }
    return res;
}

void goose_raven_raw_Rblock_editor_set_slot_options(uint32_t editor, GrRawBytesRo kind, int32_t slot, GrRawBytesRo options) {
    static GrRawFn_Rblock_editor_set_slot_options s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_slot_options");
    }
    if (!s_fn) { return; }
    char kind_stack[512];
    int kind_heap = 0;
    char *kind_c = gr_raw_cstr(kind, kind_stack, sizeof(kind_stack), &kind_heap);
    char options_stack[512];
    int options_heap = 0;
    char *options_c = gr_raw_cstr(options, options_stack, sizeof(options_stack), &options_heap);
    s_fn(editor, kind_c, (int)slot, options_c);
    if (kind_heap) { free(kind_c); }
    if (options_heap) { free(options_c); }
}

void goose_raven_raw_Rblock_editor_set_kind_visible(uint32_t editor, GrRawBytesRo kind, int32_t visible) {
    static GrRawFn_Rblock_editor_set_kind_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_kind_visible");
    }
    if (!s_fn) { return; }
    char kind_stack[512];
    int kind_heap = 0;
    char *kind_c = gr_raw_cstr(kind, kind_stack, sizeof(kind_stack), &kind_heap);
    s_fn(editor, kind_c, (int)visible);
    if (kind_heap) { free(kind_c); }
}

int32_t goose_raven_raw_Rblock_editor_set_kind_label(uint32_t editor, GrRawBytesRo kind, GrRawBytesRo label) {
    static GrRawFn_Rblock_editor_set_kind_label s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_kind_label");
    }
    if (!s_fn) { return 0; }
    char kind_stack[512];
    int kind_heap = 0;
    char *kind_c = gr_raw_cstr(kind, kind_stack, sizeof(kind_stack), &kind_heap);
    char label_stack[512];
    int label_heap = 0;
    char *label_c = gr_raw_cstr(label, label_stack, sizeof(label_stack), &label_heap);
    int32_t res = (int32_t)(s_fn(editor, kind_c, label_c));
    if (kind_heap) { free(kind_c); }
    if (label_heap) { free(label_c); }
    return res;
}

void goose_raven_raw_Rblock_editor_set_block_deletable(uint32_t editor, int32_t block, int32_t deletable) {
    static GrRawFn_Rblock_editor_set_block_deletable s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_block_deletable");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)block, (int)deletable);
}

int32_t goose_raven_raw_Rblock_editor_get_selection_count(uint32_t editor) {
    static GrRawFn_Rblock_editor_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor));
    return res;
}

int32_t goose_raven_raw_Rblock_editor_get_selected(uint32_t editor, int32_t index) {
    static GrRawFn_Rblock_editor_get_selected s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_selected");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(editor, (int)index));
    return res;
}

void goose_raven_raw_Rblock_editor_select(uint32_t editor, int32_t block, int32_t add) {
    static GrRawFn_Rblock_editor_select s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_select");
    }
    if (!s_fn) { return; }
    s_fn(editor, (int)block, (int)add);
}

void goose_raven_raw_Rblock_editor_get_view(uint32_t editor, float *x, float *y, float *zoom) {
    static GrRawFn_Rblock_editor_get_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_get_view");
    }
    if (!s_fn) { return; }
    float x_tmp = (float)(x ? *x : 0);
    float y_tmp = (float)(y ? *y : 0);
    float zoom_tmp = (float)(zoom ? *zoom : 0);
    s_fn(editor, &x_tmp, &y_tmp, &zoom_tmp);
    if (x) { *x = (float)x_tmp; }
    if (y) { *y = (float)y_tmp; }
    if (zoom) { *zoom = (float)zoom_tmp; }
}

void goose_raven_raw_Rblock_editor_set_view(uint32_t editor, float x, float y, float zoom) {
    static GrRawFn_Rblock_editor_set_view s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rblock_editor_set_view");
    }
    if (!s_fn) { return; }
    s_fn(editor, x, y, zoom);
}

void goose_raven_raw_Rdialog_close(uint32_t widget, int32_t result) {
    static GrRawFn_Rdialog_close s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdialog_close");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)result);
}

int32_t goose_raven_raw_Rdialog_run(uint32_t window, uint32_t content) {
    static GrRawFn_Rdialog_run s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdialog_run");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window, content));
    return res;
}

void goose_raven_raw_Rpopup_close(uint32_t widget, int32_t result) {
    static GrRawFn_Rpopup_close s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpopup_close");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)result);
}

int32_t goose_raven_raw_Rpopup_is_open(uint32_t content) {
    static GrRawFn_Rpopup_is_open s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rpopup_is_open");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(content));
    return res;
}

int32_t goose_raven_raw_Rwindow_has_dialog(uint32_t window) {
    static GrRawFn_Rwindow_has_dialog s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_has_dialog");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(window));
    return res;
}

int32_t goose_raven_raw_Rmessage_box(uint32_t window, GrRawBytesRo title, GrRawBytesRo text, int32_t buttons) {
    static GrRawFn_Rmessage_box s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rmessage_box");
    }
    if (!s_fn) { return 0; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    int32_t res = (int32_t)(s_fn(window, title_c, text_c, (GrRawEnum_RMessageButtons)buttons));
    if (title_heap) { free(title_c); }
    if (text_heap) { free(text_c); }
    return res;
}

int32_t goose_raven_raw_Rfile_dialog_get_result_count(void) {
    static GrRawFn_Rfile_dialog_get_result_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_dialog_get_result_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rfile_dialog_get_result(int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rfile_dialog_get_result s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_dialog_get_result");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rfile_register_memory(GrRawBytesRo path, GrRawBytesRo data, int32_t copy) {
    static GrRawFn_Rfile_register_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_register_memory");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    const void *data_ptr = (data.data && data.len > 0) ? (const void *)data.data : NULL;
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    int32_t res = (int32_t)(s_fn(path_c, data_ptr, data_len, (int)copy));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rfile_unregister_memory(GrRawBytesRo path) {
    static GrRawFn_Rfile_unregister_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_unregister_memory");
    }
    if (!s_fn) { return; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    s_fn(path_c);
    if (path_heap) { free(path_c); }
}

int32_t goose_raven_raw_Rfile_is_memory(GrRawBytesRo path) {
    static GrRawFn_Rfile_is_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_is_memory");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

int64_t goose_raven_raw_Rfile_read(GrRawBytesRo path, uint64_t *size, GrRawBytesRw dst) {
    static GrRawFn_Rfile_read s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_read");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    size_t size_tmp = (size_t)(size ? *size : 0);
    char *res = s_fn(path_c, &size_tmp);
    int64_t copied = gr_raw_copy_owned(res, size_tmp, dst);
    if (path_heap) { free(path_c); }
    if (size) { *size = (uint64_t)size_tmp; }
    return copied;
}

int32_t goose_raven_raw_Rfile_write(GrRawBytesRo path, GrRawBytesRo data) {
    static GrRawFn_Rfile_write s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_write");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    const void *data_ptr = (data.data && data.len > 0) ? (const void *)data.data : NULL;
    size_t data_len = data.len > 0 ? (size_t)data.len : 0u;
    int32_t res = (int32_t)(s_fn(path_c, data_ptr, data_len));
    if (path_heap) { free(path_c); }
    return res;
}

uint32_t goose_raven_raw_Rfile_browser_create(void) {
    static GrRawFn_Rfile_browser_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rfile_browser_set_mode(uint32_t browser, int32_t mode) {
    static GrRawFn_Rfile_browser_set_mode s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_mode");
    }
    if (!s_fn) { return; }
    s_fn(browser, (GrRawEnum_RFileBrowserMode)mode);
}

int32_t goose_raven_raw_Rfile_browser_set_directory(uint32_t browser, GrRawBytesRo path) {
    static GrRawFn_Rfile_browser_set_directory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_directory");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(browser, path_c));
    if (path_heap) { free(path_c); }
    return res;
}

int64_t goose_raven_raw_Rfile_browser_get_directory(uint32_t browser, GrRawBytesRw dst) {
    static GrRawFn_Rfile_browser_get_directory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_get_directory");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(browser);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rfile_browser_refresh(uint32_t browser) {
    static GrRawFn_Rfile_browser_refresh s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_refresh");
    }
    if (!s_fn) { return; }
    s_fn(browser);
}

void goose_raven_raw_Rfile_browser_set_show_hidden(uint32_t browser, int32_t show) {
    static GrRawFn_Rfile_browser_set_show_hidden s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_show_hidden");
    }
    if (!s_fn) { return; }
    s_fn(browser, (int)show);
}

void goose_raven_raw_Rfile_browser_set_multiple(uint32_t browser, int32_t multiple) {
    static GrRawFn_Rfile_browser_set_multiple s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_multiple");
    }
    if (!s_fn) { return; }
    s_fn(browser, (int)multiple);
}

void goose_raven_raw_Rfile_browser_set_controls_visible(uint32_t browser, int32_t visible) {
    static GrRawFn_Rfile_browser_set_controls_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_controls_visible");
    }
    if (!s_fn) { return; }
    s_fn(browser, (int)visible);
}

void goose_raven_raw_Rfile_browser_set_places_visible(uint32_t browser, int32_t visible) {
    static GrRawFn_Rfile_browser_set_places_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_places_visible");
    }
    if (!s_fn) { return; }
    s_fn(browser, (int)visible);
}

void goose_raven_raw_Rfile_browser_set_file_name(uint32_t browser, GrRawBytesRo name) {
    static GrRawFn_Rfile_browser_set_file_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_file_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(browser, name_c);
    if (name_heap) { free(name_c); }
}

void goose_raven_raw_Rfile_browser_set_default_extension(uint32_t browser, GrRawBytesRo extension) {
    static GrRawFn_Rfile_browser_set_default_extension s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_set_default_extension");
    }
    if (!s_fn) { return; }
    char extension_stack[512];
    int extension_heap = 0;
    char *extension_c = gr_raw_cstr(extension, extension_stack, sizeof(extension_stack), &extension_heap);
    s_fn(browser, extension_c);
    if (extension_heap) { free(extension_c); }
}

int32_t goose_raven_raw_Rfile_browser_get_selection_count(uint32_t browser) {
    static GrRawFn_Rfile_browser_get_selection_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_get_selection_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(browser));
    return res;
}

int64_t goose_raven_raw_Rfile_browser_get_selection(uint32_t browser, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rfile_browser_get_selection s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_get_selection");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(browser, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rfile_browser_select(uint32_t browser, GrRawBytesRo name) {
    static GrRawFn_Rfile_browser_select s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rfile_browser_select");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(browser, name_c);
    if (name_heap) { free(name_c); }
}

int32_t goose_raven_raw_Rnotification_show(GrRawBytesRo title, GrRawBytesRo body, int32_t urgency) {
    static GrRawFn_Rnotification_show s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnotification_show");
    }
    if (!s_fn) { return 0; }
    char title_stack[512];
    int title_heap = 0;
    char *title_c = gr_raw_cstr(title, title_stack, sizeof(title_stack), &title_heap);
    char body_stack[512];
    int body_heap = 0;
    char *body_c = gr_raw_cstr(body, body_stack, sizeof(body_stack), &body_heap);
    int32_t res = (int32_t)(s_fn(title_c, body_c, (GrRawEnum_RNotificationUrgency)urgency));
    if (title_heap) { free(title_c); }
    if (body_heap) { free(body_c); }
    return res;
}

int32_t goose_raven_raw_Rnotification_is_supported(void) {
    static GrRawFn_Rnotification_is_supported s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rnotification_is_supported");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rviewport_set_texture(uint32_t viewport, uint32_t texture) {
    static GrRawFn_Rviewport_set_texture s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rviewport_set_texture");
    }
    if (!s_fn) { return; }
    s_fn(viewport, texture);
}

void goose_raven_raw_Rviewport_set_stretch(uint32_t viewport, int32_t stretch) {
    static GrRawFn_Rviewport_set_stretch s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rviewport_set_stretch");
    }
    if (!s_fn) { return; }
    s_fn(viewport, (GrRawEnum_RStretch)stretch);
}

void goose_raven_raw_Rviewport_set_flip_y(uint32_t viewport, int32_t flip) {
    static GrRawFn_Rviewport_set_flip_y s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rviewport_set_flip_y");
    }
    if (!s_fn) { return; }
    s_fn(viewport, (int)flip);
}

int32_t goose_raven_raw_Rviewport_set_native(uint32_t viewport, int32_t enabled) {
    static GrRawFn_Rviewport_set_native s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rviewport_set_native");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(viewport, (int)enabled));
    return res;
}

void goose_raven_raw_Rviewport_get_pixel_size(uint32_t viewport, int32_t *width, int32_t *height) {
    static GrRawFn_Rviewport_get_pixel_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rviewport_get_pixel_size");
    }
    if (!s_fn) { return; }
    int width_tmp = (int)(width ? *width : 0);
    int height_tmp = (int)(height ? *height : 0);
    s_fn(viewport, &width_tmp, &height_tmp);
    if (width) { *width = (int32_t)width_tmp; }
    if (height) { *height = (int32_t)height_tmp; }
}

void goose_raven_raw_Rviewport_set_realtime(uint32_t viewport, int32_t realtime) {
    static GrRawFn_Rviewport_set_realtime s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rviewport_set_realtime");
    }
    if (!s_fn) { return; }
    s_fn(viewport, (int)realtime);
}

void goose_raven_raw_Rdraw_rect(uint64_t painter, float x, float y, float width, float height, float radius, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_rect");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x, y, width, height, radius, r, g, b, a);
}

void goose_raven_raw_Rdraw_shadow(uint64_t painter, float x, float y, float width, float height, float radius, float blur, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_shadow s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_shadow");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x, y, width, height, radius, blur, r, g, b, a);
}

void goose_raven_raw_Rdraw_rect_outline(uint64_t painter, float x, float y, float width, float height, float radius, float thickness, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_rect_outline s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_rect_outline");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x, y, width, height, radius, thickness, r, g, b, a);
}

void goose_raven_raw_Rdraw_circle(uint64_t painter, float center_x, float center_y, float radius, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_circle s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_circle");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, center_x, center_y, radius, r, g, b, a);
}

void goose_raven_raw_Rdraw_line(uint64_t painter, float x0, float y0, float x1, float y1, float thickness, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_line");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x0, y0, x1, y1, thickness, r, g, b, a);
}

void goose_raven_raw_Rdraw_curve(uint64_t painter, float x0, float y0, float cx0, float cy0, float cx1, float cy1, float x1, float y1, float thickness, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_curve s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_curve");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x0, y0, cx0, cy0, cx1, cy1, x1, y1, thickness, r, g, b, a);
}

void goose_raven_raw_Rdraw_triangle(uint64_t painter, float x0, float y0, float x1, float y1, float x2, float y2, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_triangle s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_triangle");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x0, y0, x1, y1, x2, y2, r, g, b, a);
}

void goose_raven_raw_Rdraw_image(uint64_t painter, uint32_t texture, float x, float y, float width, float height, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_image s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_image");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, texture, x, y, width, height, r, g, b, a);
}

void goose_raven_raw_Rdraw_text(uint64_t painter, uint32_t font, float size, float x, float y, GrRawBytesRo text, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, font, size, x, y, text_c, r, g, b, a);
    if (text_heap) { free(text_c); }
}

void goose_raven_raw_Rdraw_glass(uint64_t painter, float x, float y, float width, float height, float radius, float r, float g, float b, float a) {
    static GrRawFn_Rdraw_glass s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_glass");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x, y, width, height, radius, r, g, b, a);
}

float goose_raven_raw_Rdraw_spring(uint64_t painter, GrRaw_RSpring *spring, float target, int32_t motion) {
    static GrRawFn_Rdraw_spring s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_spring");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, (GrRawAbi_RSpring *)(void *)spring, target, (GrRawEnum_RMotion)motion));
    return res;
}

void goose_raven_raw_Rspring_kick(GrRaw_RSpring *spring, float velocity) {
    static GrRawFn_Rspring_kick s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspring_kick");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RSpring *)(void *)spring, velocity);
}

void goose_raven_raw_Rspring_set(GrRaw_RSpring *spring, float value) {
    static GrRawFn_Rspring_set s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rspring_set");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RSpring *)(void *)spring, value);
}

void goose_raven_raw_Rdraw_push_clip_rect(uint64_t painter, float x, float y, float width, float height) {
    static GrRawFn_Rdraw_push_clip_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_push_clip_rect");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, x, y, width, height);
}

void goose_raven_raw_Rdraw_pop_clip_rect(uint64_t painter) {
    static GrRawFn_Rdraw_pop_clip_rect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_pop_clip_rect");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter);
}

uint32_t goose_raven_raw_Rshader_create(GrRawBytesRo spirv, uint32_t flags) {
    static GrRawFn_Rshader_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const void *spirv_ptr = (spirv.data && spirv.len > 0) ? (const void *)spirv.data : NULL;
    size_t spirv_len = spirv.len > 0 ? (size_t)spirv.len : 0u;
    uint32_t res = (uint32_t)(s_fn(spirv_ptr, spirv_len, flags));
    return res;
}

uint32_t goose_raven_raw_Rshader_create_from_file(GrRawBytesRo path, uint32_t flags) {
    static GrRawFn_Rshader_create_from_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_create_from_file");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c, flags));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rshader_destroy(uint32_t shader) {
    static GrRawFn_Rshader_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_destroy");
    }
    if (!s_fn) { return; }
    s_fn(shader);
}

int32_t goose_raven_raw_Rshader_is_valid(uint32_t shader) {
    static GrRawFn_Rshader_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(shader));
    return res;
}

uint32_t goose_raven_raw_Rshader_get_flags(uint32_t shader) {
    static GrRawFn_Rshader_get_flags s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_get_flags");
    }
    if (!s_fn) { return 0; }
    uint32_t res = (uint32_t)(s_fn(shader));
    return res;
}

uint32_t goose_raven_raw_Reffect_get(int32_t effect) {
    static GrRawFn_Reffect_get s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Reffect_get");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn((GrRawEnum_REffect)effect));
    return res;
}

uint32_t goose_raven_raw_Reffect_find(GrRawBytesRo name) {
    static GrRawFn_Reffect_find s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Reffect_find");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    uint32_t res = (uint32_t)(s_fn(name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int64_t goose_raven_raw_Reffect_get_name(int32_t effect, GrRawBytesRw dst) {
    static GrRawFn_Reffect_get_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Reffect_get_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((GrRawEnum_REffect)effect);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Reffect_get_defaults(int32_t effect, GrRaw_RShaderLook *look) {
    static GrRawFn_Reffect_get_defaults s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Reffect_get_defaults");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_REffect)effect, (GrRawAbi_RShaderLook *)(void *)look);
}

void goose_raven_raw_Rshader_look_init(GrRaw_RShaderLook *look) {
    static GrRawFn_Rshader_look_init s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_look_init");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RShaderLook *)(void *)look);
}

void goose_raven_raw_Rshader_look_defaults(uint32_t shader, GrRaw_RShaderLook *look) {
    static GrRawFn_Rshader_look_defaults s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rshader_look_defaults");
    }
    if (!s_fn) { return; }
    s_fn(shader, (GrRawAbi_RShaderLook *)(void *)look);
}

void goose_raven_raw_Rdraw_shader(uint64_t painter, uint32_t shader, float x, float y, float width, float height, GrRaw_RShaderLook *look) {
    static GrRawFn_Rdraw_shader s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rdraw_shader");
    }
    if (!s_fn) { return; }
    s_fn((GrRawOpaque_RPainter *)(uintptr_t)painter, shader, x, y, width, height, (const GrRawAbi_RShaderLook *)(const void *)look);
}

void goose_raven_raw_Rborder_set_effect(uint32_t border, uint32_t shader, GrRaw_RShaderLook *look) {
    static GrRawFn_Rborder_set_effect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_set_effect");
    }
    if (!s_fn) { return; }
    s_fn(border, shader, (const GrRawAbi_RShaderLook *)(const void *)look);
}

uint32_t goose_raven_raw_Rborder_get_effect(uint32_t border) {
    static GrRawFn_Rborder_get_effect s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rborder_get_effect");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(border));
    return res;
}

uint32_t goose_raven_raw_Rwindow_create_from_xml(GrRawBytesRo xml) {
    static GrRawFn_Rwindow_create_from_xml s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_create_from_xml");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *xml_ptr = (xml.data && xml.len > 0) ? (const char *)xml.data : "";
    size_t xml_len = xml.len > 0 ? (size_t)xml.len : 0u;
    uint32_t res = (uint32_t)(s_fn(xml_ptr, xml_len));
    return res;
}

uint32_t goose_raven_raw_Rwindow_create_from_xml_file(GrRawBytesRo path) {
    static GrRawFn_Rwindow_create_from_xml_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwindow_create_from_xml_file");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

uint32_t goose_raven_raw_Rwidget_create_from_xml(GrRawBytesRo xml) {
    static GrRawFn_Rwidget_create_from_xml s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_create_from_xml");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *xml_ptr = (xml.data && xml.len > 0) ? (const char *)xml.data : "";
    size_t xml_len = xml.len > 0 ? (size_t)xml.len : 0u;
    uint32_t res = (uint32_t)(s_fn(xml_ptr, xml_len));
    return res;
}

uint32_t goose_raven_raw_Rwidget_create_from_xml_file(GrRawBytesRo path) {
    static GrRawFn_Rwidget_create_from_xml_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_create_from_xml_file");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rxml_set_base_path(GrRawBytesRo path) {
    static GrRawFn_Rxml_set_base_path s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_set_base_path");
    }
    if (!s_fn) { return; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    s_fn(path_c);
    if (path_heap) { free(path_c); }
}

void goose_raven_raw_Rxml_set_auto_load(int32_t enabled) {
    static GrRawFn_Rxml_set_auto_load s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_set_auto_load");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Rxml_get_auto_load(void) {
    static GrRawFn_Rxml_get_auto_load s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_auto_load");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rxml_set_live_reload(int32_t enabled) {
    static GrRawFn_Rxml_set_live_reload s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_set_live_reload");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Rxml_get_live_reload(void) {
    static GrRawFn_Rxml_get_live_reload s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_live_reload");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rxml_check_files(void) {
    static GrRawFn_Rxml_check_files s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_check_files");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rxml_register_widgets(GrRawBytesRo xml) {
    static GrRawFn_Rxml_register_widgets s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_register_widgets");
    }
    if (!s_fn) { return 0; }
    const char *xml_ptr = (xml.data && xml.len > 0) ? (const char *)xml.data : "";
    size_t xml_len = xml.len > 0 ? (size_t)xml.len : 0u;
    int32_t res = (int32_t)(s_fn(xml_ptr, xml_len));
    return res;
}

int32_t goose_raven_raw_Rxml_register_widgets_from_file(GrRawBytesRo path) {
    static GrRawFn_Rxml_register_widgets_from_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_register_widgets_from_file");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rxml_unregister_widget(GrRawBytesRo name) {
    static GrRawFn_Rxml_unregister_widget s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_unregister_widget");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(name_c);
    if (name_heap) { free(name_c); }
}

int32_t goose_raven_raw_Rxml_is_widget_registered(GrRawBytesRo name) {
    static GrRawFn_Rxml_is_widget_registered s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_is_widget_registered");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int32_t goose_raven_raw_Rxml_get_registered_widget_count(void) {
    static GrRawFn_Rxml_get_registered_widget_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_registered_widget_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rxml_get_registered_widget_name(int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rxml_get_registered_widget_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_registered_widget_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rxml_unregister_tag(GrRawBytesRo tag) {
    static GrRawFn_Rxml_unregister_tag s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_unregister_tag");
    }
    if (!s_fn) { return; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    s_fn(tag_c);
    if (tag_heap) { free(tag_c); }
}

int32_t goose_raven_raw_Rxml_is_tag_registered(GrRawBytesRo tag) {
    static GrRawFn_Rxml_is_tag_registered s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_is_tag_registered");
    }
    if (!s_fn) { return 0; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    int32_t res = (int32_t)(s_fn(tag_c));
    if (tag_heap) { free(tag_c); }
    return res;
}

int64_t goose_raven_raw_Rxml_resolve_path(GrRawBytesRo path, GrRawBytesRw dst) {
    static GrRawFn_Rxml_resolve_path s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_resolve_path");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    const char *res = s_fn(path_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (path_heap) { free(path_c); }
    return copied;
}

int32_t goose_raven_raw_Rwidget_set_attribute(uint32_t widget, GrRawBytesRo name, GrRawBytesRo value) {
    static GrRawFn_Rwidget_set_attribute s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_attribute");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    int32_t res = (int32_t)(s_fn(widget, name_c, value_c));
    if (name_heap) { free(name_c); }
    if (value_heap) { free(value_c); }
    return res;
}

uint32_t goose_raven_raw_Rxml_document_create(GrRawBytesRo root_tag) {
    static GrRawFn_Rxml_document_create s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_create");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char root_tag_stack[512];
    int root_tag_heap = 0;
    char *root_tag_c = gr_raw_cstr(root_tag, root_tag_stack, sizeof(root_tag_stack), &root_tag_heap);
    uint32_t res = (uint32_t)(s_fn(root_tag_c));
    if (root_tag_heap) { free(root_tag_c); }
    return res;
}

uint32_t goose_raven_raw_Rxml_document_parse(GrRawBytesRo xml, GrRaw_RXmlError *error) {
    static GrRawFn_Rxml_document_parse s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_parse");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *xml_ptr = (xml.data && xml.len > 0) ? (const char *)xml.data : "";
    size_t xml_len = xml.len > 0 ? (size_t)xml.len : 0u;
    uint32_t res = (uint32_t)(s_fn(xml_ptr, xml_len, (GrRawAbi_RXmlError *)(void *)error));
    return res;
}

uint32_t goose_raven_raw_Rxml_document_load(GrRawBytesRo path) {
    static GrRawFn_Rxml_document_load s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_load");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    uint32_t res = (uint32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

void goose_raven_raw_Rxml_document_destroy(uint32_t document) {
    static GrRawFn_Rxml_document_destroy s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_destroy");
    }
    if (!s_fn) { return; }
    s_fn(document);
}

int32_t goose_raven_raw_Rxml_document_is_valid(uint32_t document) {
    static GrRawFn_Rxml_document_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(document));
    return res;
}

uint32_t goose_raven_raw_Rxml_document_get_root(uint32_t document) {
    static GrRawFn_Rxml_document_get_root s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_get_root");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(document));
    return res;
}

int64_t goose_raven_raw_Rxml_document_to_string(uint32_t document, GrRawBytesRw dst) {
    static GrRawFn_Rxml_document_to_string s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_to_string");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(document);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rxml_document_save(uint32_t document, GrRawBytesRo path) {
    static GrRawFn_Rxml_document_save s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_save");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(document, path_c));
    if (path_heap) { free(path_c); }
    return res;
}

uint32_t goose_raven_raw_Rxml_document_create_widget(uint32_t document) {
    static GrRawFn_Rxml_document_create_widget s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_create_widget");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(document));
    return res;
}

uint32_t goose_raven_raw_Rxml_document_create_window(uint32_t document) {
    static GrRawFn_Rxml_document_create_window s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_document_create_window");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(document));
    return res;
}

int32_t goose_raven_raw_Rxml_node_is_valid(uint32_t node) {
    static GrRawFn_Rxml_node_is_valid s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_is_valid");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node));
    return res;
}

uint32_t goose_raven_raw_Rxml_node_get_document(uint32_t node) {
    static GrRawFn_Rxml_node_get_document s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_document");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(node));
    return res;
}

int64_t goose_raven_raw_Rxml_node_get_tag(uint32_t node, GrRawBytesRw dst) {
    static GrRawFn_Rxml_node_get_tag s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_tag");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(node);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rxml_node_set_tag(uint32_t node, GrRawBytesRo tag) {
    static GrRawFn_Rxml_node_set_tag s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_set_tag");
    }
    if (!s_fn) { return; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    s_fn(node, tag_c);
    if (tag_heap) { free(tag_c); }
}

int32_t goose_raven_raw_Rxml_node_is_comment(uint32_t node) {
    static GrRawFn_Rxml_node_is_comment s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_is_comment");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node));
    return res;
}

int64_t goose_raven_raw_Rxml_node_get_text(uint32_t node, GrRawBytesRw dst) {
    static GrRawFn_Rxml_node_get_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_text");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(node);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rxml_node_set_text(uint32_t node, GrRawBytesRo text) {
    static GrRawFn_Rxml_node_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_set_text");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(node, text_c);
    if (text_heap) { free(text_c); }
}

uint32_t goose_raven_raw_Rxml_node_get_parent(uint32_t node) {
    static GrRawFn_Rxml_node_get_parent s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_parent");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(node));
    return res;
}

int32_t goose_raven_raw_Rxml_node_get_child_count(uint32_t node) {
    static GrRawFn_Rxml_node_get_child_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_child_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node));
    return res;
}

uint32_t goose_raven_raw_Rxml_node_get_child(uint32_t node, int32_t index) {
    static GrRawFn_Rxml_node_get_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_child");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(node, (int)index));
    return res;
}

int32_t goose_raven_raw_Rxml_node_get_index(uint32_t node) {
    static GrRawFn_Rxml_node_get_index s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_index");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node));
    return res;
}

uint32_t goose_raven_raw_Rxml_node_add_child(uint32_t parent, GrRawBytesRo tag, int32_t index) {
    static GrRawFn_Rxml_node_add_child s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_add_child");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    uint32_t res = (uint32_t)(s_fn(parent, tag_c, (int)index));
    if (tag_heap) { free(tag_c); }
    return res;
}

uint32_t goose_raven_raw_Rxml_node_add_comment(uint32_t parent, GrRawBytesRo text, int32_t index) {
    static GrRawFn_Rxml_node_add_comment s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_add_comment");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    uint32_t res = (uint32_t)(s_fn(parent, text_c, (int)index));
    if (text_heap) { free(text_c); }
    return res;
}

uint32_t goose_raven_raw_Rxml_node_add_xml(uint32_t parent, GrRawBytesRo xml, int32_t index) {
    static GrRawFn_Rxml_node_add_xml s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_add_xml");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    const char *xml_ptr = (xml.data && xml.len > 0) ? (const char *)xml.data : "";
    size_t xml_len = xml.len > 0 ? (size_t)xml.len : 0u;
    uint32_t res = (uint32_t)(s_fn(parent, xml_ptr, xml_len, (int)index));
    return res;
}

void goose_raven_raw_Rxml_node_remove(uint32_t node) {
    static GrRawFn_Rxml_node_remove s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_remove");
    }
    if (!s_fn) { return; }
    s_fn(node);
}

int32_t goose_raven_raw_Rxml_node_move(uint32_t node, uint32_t new_parent, int32_t index) {
    static GrRawFn_Rxml_node_move s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_move");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node, new_parent, (int)index));
    return res;
}

uint32_t goose_raven_raw_Rxml_node_duplicate(uint32_t node) {
    static GrRawFn_Rxml_node_duplicate s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_duplicate");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(node));
    return res;
}

int64_t goose_raven_raw_Rxml_node_to_string(uint32_t node, GrRawBytesRw dst) {
    static GrRawFn_Rxml_node_to_string s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_to_string");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(node);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rxml_node_get_attribute_count(uint32_t node) {
    static GrRawFn_Rxml_node_get_attribute_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_attribute_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node));
    return res;
}

int64_t goose_raven_raw_Rxml_node_get_attribute_name(uint32_t node, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rxml_node_get_attribute_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_attribute_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(node, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rxml_node_get_attribute_value(uint32_t node, int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rxml_node_get_attribute_value s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_attribute_value");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(node, (int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rxml_node_get_attribute(uint32_t node, GrRawBytesRo name, GrRawBytesRw dst) {
    static GrRawFn_Rxml_node_get_attribute s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_attribute");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    const char *res = s_fn(node, name_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (name_heap) { free(name_c); }
    return copied;
}

void goose_raven_raw_Rxml_node_set_attribute(uint32_t node, GrRawBytesRo name, GrRawBytesRo value) {
    static GrRawFn_Rxml_node_set_attribute s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_set_attribute");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    char value_stack[512];
    int value_heap = 0;
    char *value_c = gr_raw_cstr(value, value_stack, sizeof(value_stack), &value_heap);
    s_fn(node, name_c, value_c);
    if (name_heap) { free(name_c); }
    if (value_heap) { free(value_c); }
}

int32_t goose_raven_raw_Rxml_node_get_line(uint32_t node) {
    static GrRawFn_Rxml_node_get_line s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_line");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(node));
    return res;
}

uint32_t goose_raven_raw_Rxml_node_get_widget(uint32_t node) {
    static GrRawFn_Rxml_node_get_widget s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_node_get_widget");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(node));
    return res;
}

uint32_t goose_raven_raw_Rwidget_get_xml_node(uint32_t widget) {
    static GrRawFn_Rwidget_get_xml_node s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_xml_node");
    }
    if (!s_fn) { return 0xFFFFFFFFu; }
    uint32_t res = (uint32_t)(s_fn(widget));
    return res;
}

int32_t goose_raven_raw_Rxml_get_tag_count(void) {
    static GrRawFn_Rxml_get_tag_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_tag_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rxml_get_tag_name(int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rxml_get_tag_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_tag_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rxml_get_tag_description(GrRawBytesRo tag, GrRawBytesRw dst) {
    static GrRawFn_Rxml_get_tag_description s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_tag_description");
    }
    if (!s_fn) { return 0; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    const char *res = s_fn(tag_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (tag_heap) { free(tag_c); }
    return copied;
}

int32_t goose_raven_raw_Rxml_get_tag_children(GrRawBytesRo tag) {
    static GrRawFn_Rxml_get_tag_children s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_tag_children");
    }
    if (!s_fn) { return 0; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    int32_t res = (int32_t)(s_fn(tag_c));
    if (tag_heap) { free(tag_c); }
    return res;
}

int32_t goose_raven_raw_Rxml_get_attribute_count(GrRawBytesRo tag) {
    static GrRawFn_Rxml_get_attribute_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rxml_get_attribute_count");
    }
    if (!s_fn) { return 0; }
    char tag_stack[512];
    int tag_heap = 0;
    char *tag_c = gr_raw_cstr(tag, tag_stack, sizeof(tag_stack), &tag_heap);
    int32_t res = (int32_t)(s_fn(tag_c));
    if (tag_heap) { free(tag_c); }
    return res;
}

int32_t goose_raven_raw_Rscript_load(GrRawBytesRo source, GrRawBytesRo name) {
    static GrRawFn_Rscript_load s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_load");
    }
    if (!s_fn) { return 0; }
    const char *source_ptr = (source.data && source.len > 0) ? (const char *)source.data : "";
    size_t source_len = source.len > 0 ? (size_t)source.len : 0u;
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(source_ptr, source_len, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int32_t goose_raven_raw_Rscript_load_file(GrRawBytesRo path) {
    static GrRawFn_Rscript_load_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_load_file");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

int32_t goose_raven_raw_Rscript_check(GrRawBytesRo source, GrRawBytesRo name) {
    static GrRawFn_Rscript_check s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_check");
    }
    if (!s_fn) { return 0; }
    const char *source_ptr = (source.data && source.len > 0) ? (const char *)source.data : "";
    size_t source_len = source.len > 0 ? (size_t)source.len : 0u;
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(source_ptr, source_len, name_c));
    if (name_heap) { free(name_c); }
    return res;
}

int32_t goose_raven_raw_Rscript_check_file(GrRawBytesRo path) {
    static GrRawFn_Rscript_check_file s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_check_file");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

int64_t goose_raven_raw_Rscript_format(GrRawBytesRo source, GrRawBytesRo indent, GrRawBytesRw dst) {
    static GrRawFn_Rscript_format s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_format");
    }
    if (!s_fn) { return 0; }
    const char *source_ptr = (source.data && source.len > 0) ? (const char *)source.data : "";
    size_t source_len = source.len > 0 ? (size_t)source.len : 0u;
    char indent_stack[512];
    int indent_heap = 0;
    char *indent_c = gr_raw_cstr(indent, indent_stack, sizeof(indent_stack), &indent_heap);
    const char *res = s_fn(source_ptr, source_len, indent_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (indent_heap) { free(indent_c); }
    return copied;
}

void goose_raven_raw_Rscript_reset(void) {
    static GrRawFn_Rscript_reset s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_reset");
    }
    if (!s_fn) { return; }
    s_fn();
}

int32_t goose_raven_raw_Rscript_has_function(GrRawBytesRo name) {
    static GrRawFn_Rscript_has_function s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_has_function");
    }
    if (!s_fn) { return 0; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    int32_t res = (int32_t)(s_fn(name_c));
    if (name_heap) { free(name_c); }
    return res;
}

void goose_raven_raw_Rscript_set_enabled(int32_t enabled) {
    static GrRawFn_Rscript_set_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_set_enabled");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Rscript_is_enabled(void) {
    static GrRawFn_Rscript_is_enabled s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_is_enabled");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rscript_set_limits(uint32_t max_instructions, int32_t max_depth, uint64_t max_memory) {
    static GrRawFn_Rscript_set_limits s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rscript_set_limits");
    }
    if (!s_fn) { return; }
    s_fn(max_instructions, (int)max_depth, (size_t)max_memory);
}

int32_t goose_raven_raw_Rlocale_load_csv(GrRawBytesRo path) {
    static GrRawFn_Rlocale_load_csv s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_load_csv");
    }
    if (!s_fn) { return 0; }
    char path_stack[512];
    int path_heap = 0;
    char *path_c = gr_raw_cstr(path, path_stack, sizeof(path_stack), &path_heap);
    int32_t res = (int32_t)(s_fn(path_c));
    if (path_heap) { free(path_c); }
    return res;
}

int32_t goose_raven_raw_Rlocale_load_csv_from_memory(GrRawBytesRo csv) {
    static GrRawFn_Rlocale_load_csv_from_memory s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_load_csv_from_memory");
    }
    if (!s_fn) { return 0; }
    const char *csv_ptr = (csv.data && csv.len > 0) ? (const char *)csv.data : "";
    size_t csv_len = csv.len > 0 ? (size_t)csv.len : 0u;
    int32_t res = (int32_t)(s_fn(csv_ptr, csv_len));
    return res;
}

void goose_raven_raw_Rlocale_clear(void) {
    static GrRawFn_Rlocale_clear s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_clear");
    }
    if (!s_fn) { return; }
    s_fn();
}

void goose_raven_raw_Rlocale_set_text(GrRawBytesRo language, GrRawBytesRo key, GrRawBytesRo text) {
    static GrRawFn_Rlocale_set_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_set_text");
    }
    if (!s_fn) { return; }
    char language_stack[512];
    int language_heap = 0;
    char *language_c = gr_raw_cstr(language, language_stack, sizeof(language_stack), &language_heap);
    char key_stack[512];
    int key_heap = 0;
    char *key_c = gr_raw_cstr(key, key_stack, sizeof(key_stack), &key_heap);
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(language_c, key_c, text_c);
    if (language_heap) { free(language_c); }
    if (key_heap) { free(key_c); }
    if (text_heap) { free(text_c); }
}

int32_t goose_raven_raw_Rlocale_get_language_count(void) {
    static GrRawFn_Rlocale_get_language_count s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_get_language_count");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rlocale_get_language_at(int32_t index, GrRawBytesRw dst) {
    static GrRawFn_Rlocale_get_language_at s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_get_language_at");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn((int)index);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int32_t goose_raven_raw_Rlocale_set_language(GrRawBytesRo code) {
    static GrRawFn_Rlocale_set_language s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_set_language");
    }
    if (!s_fn) { return 0; }
    char code_stack[512];
    int code_heap = 0;
    char *code_c = gr_raw_cstr(code, code_stack, sizeof(code_stack), &code_heap);
    int32_t res = (int32_t)(s_fn(code_c));
    if (code_heap) { free(code_c); }
    return res;
}

int64_t goose_raven_raw_Rlocale_get_language(GrRawBytesRw dst) {
    static GrRawFn_Rlocale_get_language s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_get_language");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn();
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

int64_t goose_raven_raw_Rlocale_get_system_language(GrRawBytesRw dst) {
    static GrRawFn_Rlocale_get_system_language s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_get_system_language");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn();
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rlocale_set_fallback_language(GrRawBytesRo code) {
    static GrRawFn_Rlocale_set_fallback_language s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_set_fallback_language");
    }
    if (!s_fn) { return; }
    char code_stack[512];
    int code_heap = 0;
    char *code_c = gr_raw_cstr(code, code_stack, sizeof(code_stack), &code_heap);
    s_fn(code_c);
    if (code_heap) { free(code_c); }
}

int32_t goose_raven_raw_Rlocale_is_rtl(void) {
    static GrRawFn_Rlocale_is_rtl s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_is_rtl");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int64_t goose_raven_raw_Rtr(GrRawBytesRo key, GrRawBytesRw dst) {
    static GrRawFn_Rtr s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtr");
    }
    if (!s_fn) { return 0; }
    char key_stack[512];
    int key_heap = 0;
    char *key_c = gr_raw_cstr(key, key_stack, sizeof(key_stack), &key_heap);
    const char *res = s_fn(key_c);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (key_heap) { free(key_c); }
    return copied;
}

int32_t goose_raven_raw_Rtr_exists(GrRawBytesRo key) {
    static GrRawFn_Rtr_exists s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtr_exists");
    }
    if (!s_fn) { return 0; }
    char key_stack[512];
    int key_heap = 0;
    char *key_c = gr_raw_cstr(key, key_stack, sizeof(key_stack), &key_heap);
    int32_t res = (int32_t)(s_fn(key_c));
    if (key_heap) { free(key_c); }
    return res;
}

int64_t goose_raven_raw_Rtr_plural(GrRawBytesRo key, int32_t count, GrRawBytesRw dst) {
    static GrRawFn_Rtr_plural s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rtr_plural");
    }
    if (!s_fn) { return 0; }
    char key_stack[512];
    int key_heap = 0;
    char *key_c = gr_raw_cstr(key, key_stack, sizeof(key_stack), &key_heap);
    const char *res = s_fn(key_c, (int)count);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    if (key_heap) { free(key_c); }
    return copied;
}

void goose_raven_raw_Rwidget_set_text_key(uint32_t widget, GrRawBytesRo attribute, GrRawBytesRo key) {
    static GrRawFn_Rwidget_set_text_key s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_text_key");
    }
    if (!s_fn) { return; }
    char attribute_stack[512];
    int attribute_heap = 0;
    char *attribute_c = gr_raw_cstr(attribute, attribute_stack, sizeof(attribute_stack), &attribute_heap);
    char key_stack[512];
    int key_heap = 0;
    char *key_c = gr_raw_cstr(key, key_stack, sizeof(key_stack), &key_heap);
    s_fn(widget, attribute_c, key_c);
    if (attribute_heap) { free(attribute_c); }
    if (key_heap) { free(key_c); }
}

int64_t goose_raven_raw_Rlocale_format_number(double value, int32_t decimals, GrRawBytesRw dst) {
    static GrRawFn_Rlocale_format_number s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rlocale_format_number");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(value, (int)decimals);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Raccessibility_set_text_scale(float scale) {
    static GrRawFn_Raccessibility_set_text_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_set_text_scale");
    }
    if (!s_fn) { return; }
    s_fn(scale);
}

float goose_raven_raw_Raccessibility_get_text_scale(void) {
    static GrRawFn_Raccessibility_get_text_scale s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_get_text_scale");
    }
    if (!s_fn) { return 0.0f; }
    float res = (float)(s_fn());
    return res;
}

void goose_raven_raw_Raccessibility_set_high_contrast(int32_t enabled) {
    static GrRawFn_Raccessibility_set_high_contrast s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_set_high_contrast");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Raccessibility_get_high_contrast(void) {
    static GrRawFn_Raccessibility_get_high_contrast s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_get_high_contrast");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Raccessibility_set_focus_always_visible(int32_t enabled) {
    static GrRawFn_Raccessibility_set_focus_always_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_set_focus_always_visible");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Raccessibility_get_focus_always_visible(void) {
    static GrRawFn_Raccessibility_get_focus_always_visible s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_get_focus_always_visible");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Raccessibility_set_reduce_motion(int32_t enabled) {
    static GrRawFn_Raccessibility_set_reduce_motion s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_set_reduce_motion");
    }
    if (!s_fn) { return; }
    s_fn((int)enabled);
}

int32_t goose_raven_raw_Raccessibility_get_reduce_motion(void) {
    static GrRawFn_Raccessibility_get_reduce_motion s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_get_reduce_motion");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Raccessibility_set_color_filter(int32_t filter) {
    static GrRawFn_Raccessibility_set_color_filter s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_set_color_filter");
    }
    if (!s_fn) { return; }
    s_fn((GrRawEnum_RColorFilter)filter);
}

int32_t goose_raven_raw_Raccessibility_get_color_filter(void) {
    static GrRawFn_Raccessibility_get_color_filter s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_get_color_filter");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Raccessibility_get_system_settings(GrRaw_RAccessibilitySettings *settings) {
    static GrRawFn_Raccessibility_get_system_settings s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_get_system_settings");
    }
    if (!s_fn) { return; }
    s_fn((GrRawAbi_RAccessibilitySettings *)(void *)settings);
}

void goose_raven_raw_Raccessibility_follow_system(void) {
    static GrRawFn_Raccessibility_follow_system s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_follow_system");
    }
    if (!s_fn) { return; }
    s_fn();
}

void goose_raven_raw_Rwidget_set_accessible_name(uint32_t widget, GrRawBytesRo name) {
    static GrRawFn_Rwidget_set_accessible_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_accessible_name");
    }
    if (!s_fn) { return; }
    char name_stack[512];
    int name_heap = 0;
    char *name_c = gr_raw_cstr(name, name_stack, sizeof(name_stack), &name_heap);
    s_fn(widget, name_c);
    if (name_heap) { free(name_c); }
}

int64_t goose_raven_raw_Rwidget_get_accessible_name(uint32_t widget, GrRawBytesRw dst) {
    static GrRawFn_Rwidget_get_accessible_name s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_accessible_name");
    }
    if (!s_fn) { return 0; }
    const char *res = s_fn(widget);
    int64_t copied = gr_raw_copy_cstr(res, dst);
    return copied;
}

void goose_raven_raw_Rwidget_set_accessible_description(uint32_t widget, GrRawBytesRo description) {
    static GrRawFn_Rwidget_set_accessible_description s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_accessible_description");
    }
    if (!s_fn) { return; }
    char description_stack[512];
    int description_heap = 0;
    char *description_c = gr_raw_cstr(description, description_stack, sizeof(description_stack), &description_heap);
    s_fn(widget, description_c);
    if (description_heap) { free(description_c); }
}

void goose_raven_raw_Rwidget_set_accessible_role(uint32_t widget, int32_t role) {
    static GrRawFn_Rwidget_set_accessible_role s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_accessible_role");
    }
    if (!s_fn) { return; }
    s_fn(widget, (GrRawEnum_RAccessibleRole)role);
}

int32_t goose_raven_raw_Rwidget_get_accessible_role(uint32_t widget) {
    static GrRawFn_Rwidget_get_accessible_role s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_get_accessible_role");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn(widget));
    return res;
}

void goose_raven_raw_Rwidget_set_accessible_hidden(uint32_t widget, int32_t hidden) {
    static GrRawFn_Rwidget_set_accessible_hidden s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_accessible_hidden");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)hidden);
}

void goose_raven_raw_Rwidget_set_accessible_labelled_by(uint32_t widget, uint32_t label) {
    static GrRawFn_Rwidget_set_accessible_labelled_by s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_accessible_labelled_by");
    }
    if (!s_fn) { return; }
    s_fn(widget, label);
}

void goose_raven_raw_Rwidget_set_accessible_checked(uint32_t widget, int32_t checked) {
    static GrRawFn_Rwidget_set_accessible_checked s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rwidget_set_accessible_checked");
    }
    if (!s_fn) { return; }
    s_fn(widget, (int)checked);
}

void goose_raven_raw_Raccessibility_announce(GrRawBytesRo text, int32_t assertive) {
    static GrRawFn_Raccessibility_announce s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_announce");
    }
    if (!s_fn) { return; }
    char text_stack[512];
    int text_heap = 0;
    char *text_c = gr_raw_cstr(text, text_stack, sizeof(text_stack), &text_heap);
    s_fn(text_c, (int)assertive);
    if (text_heap) { free(text_c); }
}

int32_t goose_raven_raw_Raccessibility_is_screen_reader_active(void) {
    static GrRawFn_Raccessibility_is_screen_reader_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Raccessibility_is_screen_reader_active");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

int32_t goose_raven_raw_Rhost_platform_is_active(void) {
    static GrRawFn_Rhost_platform_is_active s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_platform_is_active");
    }
    if (!s_fn) { return 0; }
    int32_t res = (int32_t)(s_fn());
    return res;
}

void goose_raven_raw_Rhost_window_set_size(uint32_t window, int32_t width, int32_t height, float scale) {
    static GrRawFn_Rhost_window_set_size s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_window_set_size");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)width, (int)height, scale);
}

void goose_raven_raw_Rhost_window_set_insets(uint32_t window, GrRaw_RInsets *safe_area, int32_t keyboard_height) {
    static GrRawFn_Rhost_window_set_insets s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_window_set_insets");
    }
    if (!s_fn) { return; }
    s_fn(window, (const GrRawAbi_RInsets *)(const void *)safe_area, (int)keyboard_height);
}

void goose_raven_raw_Rhost_set_system_dark(int32_t dark) {
    static GrRawFn_Rhost_set_system_dark s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_set_system_dark");
    }
    if (!s_fn) { return; }
    s_fn((int)dark);
}

void goose_raven_raw_Rhost_inject_mouse_move(uint32_t window, int32_t x, int32_t y, uint32_t modifiers) {
    static GrRawFn_Rhost_inject_mouse_move s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_mouse_move");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)x, (int)y, modifiers);
}

void goose_raven_raw_Rhost_inject_mouse_button(uint32_t window, int32_t x, int32_t y, int32_t button, int32_t pressed, uint32_t modifiers) {
    static GrRawFn_Rhost_inject_mouse_button s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_mouse_button");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)x, (int)y, (GrRawEnum_RMouseButton)button, (int)pressed, modifiers);
}

void goose_raven_raw_Rhost_inject_mouse_wheel(uint32_t window, float wheel_x, float wheel_y, uint32_t modifiers) {
    static GrRawFn_Rhost_inject_mouse_wheel s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_mouse_wheel");
    }
    if (!s_fn) { return; }
    s_fn(window, wheel_x, wheel_y, modifiers);
}

void goose_raven_raw_Rhost_inject_mouse_leave(uint32_t window) {
    static GrRawFn_Rhost_inject_mouse_leave s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_mouse_leave");
    }
    if (!s_fn) { return; }
    s_fn(window);
}

void goose_raven_raw_Rhost_inject_key(uint32_t window, int32_t key, int32_t pressed, uint32_t modifiers, int32_t repeat) {
    static GrRawFn_Rhost_inject_key s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_key");
    }
    if (!s_fn) { return; }
    s_fn(window, (GrRawEnum_RKey)key, (int)pressed, modifiers, (int)repeat);
}

void goose_raven_raw_Rhost_inject_text(uint32_t window, uint32_t codepoint) {
    static GrRawFn_Rhost_inject_text s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_text");
    }
    if (!s_fn) { return; }
    s_fn(window, codepoint);
}

void goose_raven_raw_Rhost_inject_focus(uint32_t window, int32_t focused) {
    static GrRawFn_Rhost_inject_focus s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_focus");
    }
    if (!s_fn) { return; }
    s_fn(window, (int)focused);
}

void goose_raven_raw_Rhost_inject_close(uint32_t window) {
    static GrRawFn_Rhost_inject_close s_fn = NULL;
    static uint64_t s_gen = 0;
    uint64_t gen = goose_raven_internal_generation();
    if (s_gen != gen) {
        s_fn  = NULL;
        s_gen = gen;
        (void)goose_raven_internal_load_sym(&s_fn, "Rhost_inject_close");
    }
    if (!s_fn) { return; }
    s_fn(window);
}
