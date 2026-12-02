// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Auto-generated from Raven v0.3 C headers by tools/gen_bindings.py.
// Do not edit manually; regenerate with `python tools/gen_bindings.py`.
namespace raven;

const RAVEN_VERSION_MAJOR: i32 = 0;
const RAVEN_VERSION_MINOR: i32 = 3;
const RAVEN_VERSION_PATCH: i32 = 0;
const R_FALSE:             i32 = 0;
const R_TRUE:              i32 = 1;
const R_INVALID_ID:        u32 = 0xFFFFFFFF;

// RBackend
const R_BACKEND_DEFAULT: i32 = 0;
const R_BACKEND_VULKAN:  i32 = 1;
const R_BACKEND_NULL:    i32 = 2;
const R_BACKEND_CUSTOM:  i32 = 3;
const R_BACKEND_WEBGL:   i32 = 4;
const R_BACKEND_METAL:   i32 = 5;

// RError
const R_NO_ERROR:                  i32 = 0x0070;
const R_ERROR_INVALID_ID:          i32 = 0x0071;
const R_ERROR_INVALID_ENUM:        i32 = 0x0072;
const R_ERROR_INVALID_VALUE:       i32 = 0x0073;
const R_ERROR_INVALID_OPERATION:   i32 = 0x0074;
const R_ERROR_BACKEND:             i32 = 0x0075;
const R_ERROR_PLATFORM:            i32 = 0x0076;
const R_ERROR_OUT_OF_MEMORY:       i32 = 0x0077;
const R_ERROR_INVALID_FILE_FORMAT: i32 = 0x0078;
const R_ERROR_FILE_NOT_FOUND:      i32 = 0x0079;
const R_ERROR_XML:                 i32 = 0x007A;
const R_ERROR_WRONG_THREAD:        i32 = 0x007B;
const R_ERROR_SCRIPT:              i32 = 0x007C;

// RSeverity
const R_SEVERITY_WEAK_WARNING: i32 = 0x0080;
const R_SEVERITY_WARNING:      i32 = 0x0081;
const R_SEVERITY_ERROR:        i32 = 0x0082;
const R_SEVERITY_FATAL:        i32 = 0x0083;

// RAppEvent
const R_APP_WILL_PAUSE:     i32 = 0x0B80;
const R_APP_DID_PAUSE:      i32 = 0x0B81;
const R_APP_WILL_RESUME:    i32 = 0x0B82;
const R_APP_DID_RESUME:     i32 = 0x0B83;
const R_APP_LOW_MEMORY:     i32 = 0x0B84;
const R_APP_WILL_TERMINATE: i32 = 0x0B85;

// RWindowFlags
const R_WINDOW_DEFAULT:       i32 = 0;
const R_WINDOW_NO_RESIZE:     i32 = 1;
const R_WINDOW_HIDDEN:        i32 = 2;
const R_WINDOW_BORDERLESS:    i32 = 4;
const R_WINDOW_MAXIMIZED:     i32 = 8;
const R_WINDOW_CUSTOM_HEADER: i32 = 0x0010;
const R_WINDOW_TRANSPARENT:   i32 = 0x0020;
const R_WINDOW_SPLASH_SCREEN: i32 = 0x0040;

// RPictureInPictureCorner
const R_PIP_BOTTOM_RIGHT: i32 = 0x0780;
const R_PIP_BOTTOM_LEFT:  i32 = 0x0781;
const R_PIP_TOP_RIGHT:    i32 = 0x0782;
const R_PIP_TOP_LEFT:     i32 = 0x0783;

// RBackdrop
const R_BACKDROP_NONE:        i32 = 0x0400;
const R_BACKDROP_TRANSPARENT: i32 = 0x0401;
const R_BACKDROP_BLUR:        i32 = 0x0402;
const R_BACKDROP_ACRYLIC:     i32 = 0x0403;
const R_BACKDROP_MICA:        i32 = 0x0404;

// RWindowSystem
const R_WINDOW_SYSTEM_NONE:       i32 = 0x0090;
const R_WINDOW_SYSTEM_WIN32:      i32 = 0x0091;
const R_WINDOW_SYSTEM_X11:        i32 = 0x0092;
const R_WINDOW_SYSTEM_WAYLAND:    i32 = 0x0093;
const R_WINDOW_SYSTEM_COCOA:      i32 = 0x0094;
const R_WINDOW_SYSTEM_EMSCRIPTEN: i32 = 0x0095;
const R_WINDOW_SYSTEM_ANDROID:    i32 = 0x0096;
const R_WINDOW_SYSTEM_UIKIT:      i32 = 0x0097;

// RTextInputType
const R_TEXT_INPUT_TYPE_TEXT:    i32 = 0x0B60;
const R_TEXT_INPUT_TYPE_EMAIL:   i32 = 0x0B61;
const R_TEXT_INPUT_TYPE_NUMBER:  i32 = 0x0B62;
const R_TEXT_INPUT_TYPE_DECIMAL: i32 = 0x0B63;
const R_TEXT_INPUT_TYPE_PHONE:   i32 = 0x0B64;
const R_TEXT_INPUT_TYPE_URL:     i32 = 0x0B65;
const R_TEXT_INPUT_TYPE_SEARCH:  i32 = 0x0B66;

// RReturnKey
const R_RETURN_KEY_DEFAULT: i32 = 0x0B70;
const R_RETURN_KEY_DONE:    i32 = 0x0B71;
const R_RETURN_KEY_GO:      i32 = 0x0B72;
const R_RETURN_KEY_NEXT:    i32 = 0x0B73;
const R_RETURN_KEY_SEARCH:  i32 = 0x0B74;
const R_RETURN_KEY_SEND:    i32 = 0x0B75;

// RWindowEdge
const R_EDGE_LEFT:         i32 = 0x00D0;
const R_EDGE_RIGHT:        i32 = 0x00D1;
const R_EDGE_TOP:          i32 = 0x00D2;
const R_EDGE_BOTTOM:       i32 = 0x00D3;
const R_EDGE_TOP_LEFT:     i32 = 0x00D4;
const R_EDGE_TOP_RIGHT:    i32 = 0x00D5;
const R_EDGE_BOTTOM_LEFT:  i32 = 0x00D6;
const R_EDGE_BOTTOM_RIGHT: i32 = 0x00D7;

// RMouseButton
const R_MOUSE_LEFT:   i32 = 0;
const R_MOUSE_RIGHT:  i32 = 1;
const R_MOUSE_MIDDLE: i32 = 2;
const R_MOUSE_X1:     i32 = 3;
const R_MOUSE_X2:     i32 = 4;

// RModifier
const R_MOD_SHIFT: i32 = 1;
const R_MOD_CTRL:  i32 = 2;
const R_MOD_ALT:   i32 = 4;
const R_MOD_SUPER: i32 = 8;

// RCursor
const R_CURSOR_ARROW:       i32 = 0x00B0;
const R_CURSOR_IBEAM:       i32 = 0x00B1;
const R_CURSOR_HAND:        i32 = 0x00B2;
const R_CURSOR_CROSSHAIR:   i32 = 0x00B3;
const R_CURSOR_RESIZE_H:    i32 = 0x00B4;
const R_CURSOR_RESIZE_V:    i32 = 0x00B5;
const R_CURSOR_RESIZE_NWSE: i32 = 0x00B6;
const R_CURSOR_RESIZE_NESW: i32 = 0x00B7;
const R_CURSOR_MOVE:        i32 = 0x00B8;
const R_CURSOR_NOT_ALLOWED: i32 = 0x00B9;
const R_CURSOR_NONE:        i32 = 0x00BA;

// RKey
const R_KEY_UNKNOWN:       i32 = 0;
const R_KEY_SPACE:         i32 = 0x0020;
const R_KEY_APOSTROPHE:    i32 = 0x0027;
const R_KEY_COMMA:         i32 = 0x002C;
const R_KEY_MINUS:         i32 = 0x002D;
const R_KEY_PERIOD:        i32 = 0x002E;
const R_KEY_SLASH:         i32 = 0x002F;
const R_KEY_0:             i32 = 0x0030;
const R_KEY_1:             i32 = 0x0031;
const R_KEY_2:             i32 = 0x0032;
const R_KEY_3:             i32 = 0x0033;
const R_KEY_4:             i32 = 0x0034;
const R_KEY_5:             i32 = 0x0035;
const R_KEY_6:             i32 = 0x0036;
const R_KEY_7:             i32 = 0x0037;
const R_KEY_8:             i32 = 0x0038;
const R_KEY_9:             i32 = 0x0039;
const R_KEY_SEMICOLON:     i32 = 0x003B;
const R_KEY_EQUAL:         i32 = 0x003D;
const R_KEY_A:             i32 = 0x0041;
const R_KEY_B:             i32 = 0x0042;
const R_KEY_C:             i32 = 0x0043;
const R_KEY_D:             i32 = 0x0044;
const R_KEY_E:             i32 = 0x0045;
const R_KEY_F:             i32 = 0x0046;
const R_KEY_G:             i32 = 0x0047;
const R_KEY_H:             i32 = 0x0048;
const R_KEY_I:             i32 = 0x0049;
const R_KEY_J:             i32 = 0x004A;
const R_KEY_K:             i32 = 0x004B;
const R_KEY_L:             i32 = 0x004C;
const R_KEY_M:             i32 = 0x004D;
const R_KEY_N:             i32 = 0x004E;
const R_KEY_O:             i32 = 0x004F;
const R_KEY_P:             i32 = 0x0050;
const R_KEY_Q:             i32 = 0x0051;
const R_KEY_R:             i32 = 0x0052;
const R_KEY_S:             i32 = 0x0053;
const R_KEY_T:             i32 = 0x0054;
const R_KEY_U:             i32 = 0x0055;
const R_KEY_V:             i32 = 0x0056;
const R_KEY_W:             i32 = 0x0057;
const R_KEY_X:             i32 = 0x0058;
const R_KEY_Y:             i32 = 0x0059;
const R_KEY_Z:             i32 = 0x005A;
const R_KEY_LEFT_BRACKET:  i32 = 0x005B;
const R_KEY_BACKSLASH:     i32 = 0x005C;
const R_KEY_RIGHT_BRACKET: i32 = 0x005D;
const R_KEY_GRAVE:         i32 = 0x0060;
const R_KEY_ESCAPE:        i32 = 0x0100;
const R_KEY_ENTER:         i32 = 0x0101;
const R_KEY_TAB:           i32 = 0x0102;
const R_KEY_BACKSPACE:     i32 = 0x0103;
const R_KEY_INSERT:        i32 = 0x0104;
const R_KEY_DELETE:        i32 = 0x0105;
const R_KEY_RIGHT:         i32 = 0x0106;
const R_KEY_LEFT:          i32 = 0x0107;
const R_KEY_DOWN:          i32 = 0x0108;
const R_KEY_UP:            i32 = 0x0109;
const R_KEY_PAGE_UP:       i32 = 0x010A;
const R_KEY_PAGE_DOWN:     i32 = 0x010B;
const R_KEY_HOME:          i32 = 0x010C;
const R_KEY_END:           i32 = 0x010D;
const R_KEY_CAPS_LOCK:     i32 = 0x010E;
const R_KEY_PRINT_SCREEN:  i32 = 0x010F;
const R_KEY_PAUSE:         i32 = 0x0110;
const R_KEY_F1:            i32 = 0x0111;
const R_KEY_F2:            i32 = 0x0112;
const R_KEY_F3:            i32 = 0x0113;
const R_KEY_F4:            i32 = 0x0114;
const R_KEY_F5:            i32 = 0x0115;
const R_KEY_F6:            i32 = 0x0116;
const R_KEY_F7:            i32 = 0x0117;
const R_KEY_F8:            i32 = 0x0118;
const R_KEY_F9:            i32 = 0x0119;
const R_KEY_F10:           i32 = 0x011A;
const R_KEY_F11:           i32 = 0x011B;
const R_KEY_F12:           i32 = 0x011C;
const R_KEY_KP_0:          i32 = 0x011D;
const R_KEY_KP_1:          i32 = 0x011E;
const R_KEY_KP_2:          i32 = 0x011F;
const R_KEY_KP_3:          i32 = 0x0120;
const R_KEY_KP_4:          i32 = 0x0121;
const R_KEY_KP_5:          i32 = 0x0122;
const R_KEY_KP_6:          i32 = 0x0123;
const R_KEY_KP_7:          i32 = 0x0124;
const R_KEY_KP_8:          i32 = 0x0125;
const R_KEY_KP_9:          i32 = 0x0126;
const R_KEY_KP_DECIMAL:    i32 = 0x0127;
const R_KEY_KP_DIVIDE:     i32 = 0x0128;
const R_KEY_KP_MULTIPLY:   i32 = 0x0129;
const R_KEY_KP_SUBTRACT:   i32 = 0x012A;
const R_KEY_KP_ADD:        i32 = 0x012B;
const R_KEY_KP_ENTER:      i32 = 0x012C;
const R_KEY_LEFT_SHIFT:    i32 = 0x012D;
const R_KEY_LEFT_CTRL:     i32 = 0x012E;
const R_KEY_LEFT_ALT:      i32 = 0x012F;
const R_KEY_LEFT_SUPER:    i32 = 0x0130;
const R_KEY_RIGHT_SHIFT:   i32 = 0x0131;
const R_KEY_RIGHT_CTRL:    i32 = 0x0132;
const R_KEY_RIGHT_ALT:     i32 = 0x0133;
const R_KEY_RIGHT_SUPER:   i32 = 0x0134;
const R_KEY_MENU:          i32 = 0x0135;
const R_KEY_COUNT:         i32 = 0x0136;

// REventType
const R_EVENT_NONE:         i32 = 0x00C0;
const R_EVENT_MOUSE_MOVE:   i32 = 0x00C1;
const R_EVENT_MOUSE_DOWN:   i32 = 0x00C2;
const R_EVENT_MOUSE_UP:     i32 = 0x00C3;
const R_EVENT_MOUSE_WHEEL:  i32 = 0x00C4;
const R_EVENT_MOUSE_ENTER:  i32 = 0x00C5;
const R_EVENT_MOUSE_LEAVE:  i32 = 0x00C6;
const R_EVENT_KEY_DOWN:     i32 = 0x00C7;
const R_EVENT_KEY_UP:       i32 = 0x00C8;
const R_EVENT_TEXT:         i32 = 0x00C9;
const R_EVENT_FOCUS_GAINED: i32 = 0x00CA;
const R_EVENT_FOCUS_LOST:   i32 = 0x00CB;

// RDropPhase
const R_DROP_ENTER:   i32 = 0x00E0;
const R_DROP_MOVE:    i32 = 0x00E1;
const R_DROP_LEAVE:   i32 = 0x00E2;
const R_DROP_DROPPED: i32 = 0x00E3;

// RTouchMode
const R_TOUCH_MODE_AUTO:   i32 = 0x0480;
const R_TOUCH_MODE_SCROLL: i32 = 0x0481;
const R_TOUCH_MODE_MOUSE:  i32 = 0x0482;
const R_TOUCH_MODE_NONE:   i32 = 0x0483;

// RTouchPhase
const R_TOUCH_DOWN:   i32 = 0x0490;
const R_TOUCH_MOVE:   i32 = 0x0491;
const R_TOUCH_UP:     i32 = 0x0492;
const R_TOUCH_CANCEL: i32 = 0x0493;

// RPenPhase
const R_PEN_DOWN:  i32 = 0x04A0;
const R_PEN_MOVE:  i32 = 0x04A1;
const R_PEN_UP:    i32 = 0x04A2;
const R_PEN_HOVER: i32 = 0x04A3;
const R_PEN_LEAVE: i32 = 0x04A4;

// RPenButton
const R_PEN_BUTTON_BARREL:  i32 = 1;
const R_PEN_BUTTON_BARREL2: i32 = 2;

// RGesturePhase
const R_GESTURE_BEGIN:  i32 = 0x04B0;
const R_GESTURE_UPDATE: i32 = 0x04B1;
const R_GESTURE_END:    i32 = 0x04B2;

// RGestureKind
const R_GESTURE_PINCH: i32 = 0x04C0;
const R_GESTURE_SWIPE: i32 = 0x04C1;

// RGestureDevice
const R_GESTURE_DEVICE_TOUCHSCREEN: i32 = 0x04D0;
const R_GESTURE_DEVICE_TRACKPAD:    i32 = 0x04D1;

// RLook
const R_LOOK_RAVEN_DARK:                i32 = 0x00E0;
const R_LOOK_RAVEN_LIGHT:               i32 = 0x00E1;
const R_LOOK_RAVEN_GLASS_DARK:          i32 = 0x00E2;
const R_LOOK_RAVEN_GLASS_LIGHT:         i32 = 0x00E3;
const R_LOOK_RAVEN_HIGH_CONTRAST_DARK:  i32 = 0x00E4;
const R_LOOK_RAVEN_HIGH_CONTRAST_LIGHT: i32 = 0x00E5;
const R_LOOK_WINDOWS_DARK:              i32 = 0x00E6;
const R_LOOK_WINDOWS_LIGHT:             i32 = 0x00E7;
const R_LOOK_MACOS_DARK:                i32 = 0x00E8;
const R_LOOK_MACOS_LIGHT:               i32 = 0x00E9;
const R_LOOK_GNOME_DARK:                i32 = 0x00EA;
const R_LOOK_GNOME_LIGHT:               i32 = 0x00EB;
const R_LOOK_NATIVE_DARK:               i32 = 0x00EC;
const R_LOOK_NATIVE_LIGHT:              i32 = 0x00ED;
const R_LOOK_MACOS_GLASS_DARK:          i32 = 0x00EE;
const R_LOOK_MACOS_GLASS_LIGHT:         i32 = 0x00EF;

// RTheme
const R_THEME_DARK:                i32 = 0x00E0;
const R_THEME_LIGHT:               i32 = 0x00E1;
const R_THEME_GLASS_DARK:          i32 = 0x00E2;
const R_THEME_GLASS_LIGHT:         i32 = 0x00E3;
const R_THEME_HIGH_CONTRAST_DARK:  i32 = 0x00E4;
const R_THEME_HIGH_CONTRAST_LIGHT: i32 = 0x00E5;

// RMaterial
const R_MATERIAL_SOLID:         i32 = 0x02E0;
const R_MATERIAL_GLASS:         i32 = 0x02E1;
const R_MATERIAL_FROSTED_GLASS: i32 = 0x02E2;
const R_MATERIAL_TINTED_GLASS:  i32 = 0x02E3;
const R_MATERIAL_DEFAULT:       i32 = 0x02E4;

// RColorRole
const R_COLOR_WINDOW:           i32 = 0x0100;
const R_COLOR_PANEL:            i32 = 0x0101;
const R_COLOR_BORDER:           i32 = 0x0102;
const R_COLOR_TEXT:             i32 = 0x0103;
const R_COLOR_TEXT_DISABLED:    i32 = 0x0104;
const R_COLOR_TEXT_PLACEHOLDER: i32 = 0x0105;
const R_COLOR_ACCENT:           i32 = 0x0106;
const R_COLOR_ACCENT_HOVERED:   i32 = 0x0107;
const R_COLOR_ACCENT_PRESSED:   i32 = 0x0108;
const R_COLOR_ACCENT_TEXT:      i32 = 0x0109;
const R_COLOR_CONTROL:          i32 = 0x010A;
const R_COLOR_CONTROL_HOVERED:  i32 = 0x010B;
const R_COLOR_CONTROL_PRESSED:  i32 = 0x010C;
const R_COLOR_CONTROL_BORDER:   i32 = 0x010D;
const R_COLOR_INPUT:            i32 = 0x010E;
const R_COLOR_FOCUS:            i32 = 0x010F;
const R_COLOR_SELECTION:        i32 = 0x0110;
const R_COLOR_ROW_HOVERED:      i32 = 0x0111;
const R_COLOR_TRACK:            i32 = 0x0112;
const R_COLOR_HANDLE:           i32 = 0x0113;
const R_COLOR_HANDLE_HOVERED:   i32 = 0x0114;
const R_COLOR_SEPARATOR:        i32 = 0x0115;
const R_COLOR_HEADER:           i32 = 0x0116;
const R_COLOR_HEADER_HOVERED:   i32 = 0x0117;
const R_COLOR_TAB_ACTIVE:       i32 = 0x0118;
const R_COLOR_POPUP:            i32 = 0x0119;
const R_COLOR_POPUP_BORDER:     i32 = 0x011A;
const R_COLOR_SHADOW:           i32 = 0x011B;
const R_COLOR_TOOLTIP:          i32 = 0x011C;
const R_COLOR_TOOLTIP_TEXT:     i32 = 0x011D;
const R_COLOR_SWITCH:           i32 = 0x011E;
const R_COLOR_SUCCESS:          i32 = 0x011F;
const R_COLOR_WARNING:          i32 = 0x0120;
const R_COLOR_DANGER:           i32 = 0x0121;
const R_COLOR_LINK:             i32 = 0x0122;
const R_COLOR_CODE:             i32 = 0x0123;

// RMetric
const R_METRIC_FONT_SIZE:          i32 = 0x0140;
const R_METRIC_CORNER_RADIUS:      i32 = 0x0141;
const R_METRIC_BORDER_WIDTH:       i32 = 0x0142;
const R_METRIC_CONTROL_HEIGHT:     i32 = 0x0143;
const R_METRIC_PADDING_X:          i32 = 0x0144;
const R_METRIC_PADDING_Y:          i32 = 0x0145;
const R_METRIC_SPACING:            i32 = 0x0146;
const R_METRIC_SCROLLBAR_SIZE:     i32 = 0x0147;
const R_METRIC_ROW_HEIGHT:         i32 = 0x0148;
const R_METRIC_INDENT:             i32 = 0x0149;
const R_METRIC_SPLITTER_SIZE:      i32 = 0x014A;
const R_METRIC_CHECK_SIZE:         i32 = 0x014B;
const R_METRIC_SLIDER_HANDLE_SIZE: i32 = 0x014C;
const R_METRIC_POPUP_RADIUS:       i32 = 0x014D;
const R_METRIC_GLASS_FROST:        i32 = 0x014E;
const R_METRIC_GLASS_REFRACTION:   i32 = 0x014F;
const R_METRIC_GLASS_SATURATION:   i32 = 0x0150;
const R_METRIC_GLASS_RIM:          i32 = 0x0151;
const R_METRIC_GLASS_SHADOW:       i32 = 0x0152;
const R_METRIC_BLUR_RADIUS:        i32 = 0x0153;

// RFontStyle
const R_FONT_REGULAR:     i32 = 0x0420;
const R_FONT_BOLD:        i32 = 0x0421;
const R_FONT_ITALIC:      i32 = 0x0422;
const R_FONT_BOLD_ITALIC: i32 = 0x0423;

// RFilterType
const R_FILTER_LINEAR:  i32 = 0x02C0;
const R_FILTER_NEAREST: i32 = 0x02C1;
const R_FILTER_MIPMAP:  i32 = 0x02C2;

// RWidgetType
const R_WIDGET_VBOX:            i32 = 0x0200;
const R_WIDGET_HBOX:            i32 = 0x0201;
const R_WIDGET_GRID:            i32 = 0x0202;
const R_WIDGET_UNIFORM_GRID:    i32 = 0x0203;
const R_WIDGET_OVERLAY:         i32 = 0x0204;
const R_WIDGET_BORDER:          i32 = 0x0205;
const R_WIDGET_SIZE_BOX:        i32 = 0x0206;
const R_WIDGET_SPACER:          i32 = 0x0207;
const R_WIDGET_SCROLL_BOX:      i32 = 0x0208;
const R_WIDGET_SPLITTER:        i32 = 0x0209;
const R_WIDGET_WRAP_BOX:        i32 = 0x020A;
const R_WIDGET_CANVAS:          i32 = 0x020B;
const R_WIDGET_SWITCHER:        i32 = 0x020C;
const R_WIDGET_TAB_VIEW:        i32 = 0x020D;
const R_WIDGET_EXPANDER:        i32 = 0x020E;
const R_WIDGET_LABEL:           i32 = 0x020F;
const R_WIDGET_BUTTON:          i32 = 0x0210;
const R_WIDGET_CHECKBOX:        i32 = 0x0211;
const R_WIDGET_SLIDER:          i32 = 0x0212;
const R_WIDGET_PROGRESSBAR:     i32 = 0x0213;
const R_WIDGET_IMAGE:           i32 = 0x0214;
const R_WIDGET_TEXT_INPUT:      i32 = 0x0215;
const R_WIDGET_SPIN_BOX:        i32 = 0x0216;
const R_WIDGET_COMBO_BOX:       i32 = 0x0217;
const R_WIDGET_SEPARATOR:       i32 = 0x0218;
const R_WIDGET_LIST_VIEW:       i32 = 0x0219;
const R_WIDGET_TREE_VIEW:       i32 = 0x021A;
const R_WIDGET_MENU_BAR:        i32 = 0x021B;
const R_WIDGET_MENU:            i32 = 0x021C;
const R_WIDGET_MENU_ITEM:       i32 = 0x021D;
const R_WIDGET_VIEWPORT:        i32 = 0x021E;
const R_WIDGET_CUSTOM:          i32 = 0x021F;
const R_WIDGET_TEXT_EDITOR:     i32 = 0x0220;
const R_WIDGET_HEADER_BAR:      i32 = 0x0221;
const R_WIDGET_DOCK_AREA:       i32 = 0x0222;
const R_WIDGET_ISLAND:          i32 = 0x0223;
const R_WIDGET_FILE_BROWSER:    i32 = 0x0224;
const R_WIDGET_BACKGROUND_BLUR: i32 = 0x0225;
const R_WIDGET_COLOR_PICKER:    i32 = 0x0226;
const R_WIDGET_TIMELINE:        i32 = 0x0227;
const R_WIDGET_NODE_GRAPH:      i32 = 0x0228;
const R_WIDGET_TILE_VIEW:       i32 = 0x0229;
const R_WIDGET_BLOCK_EDITOR:    i32 = 0x022A;
const R_WIDGET_TABLE:           i32 = 0x022B;
const R_WIDGET_DATE_PICKER:     i32 = 0x022C;
const R_WIDGET_TIME_PICKER:     i32 = 0x022D;
const R_WIDGET_TOAST:           i32 = 0x022E;
const R_WIDGET_BREADCRUMB:      i32 = 0x022F;
const R_WIDGET_RATING:          i32 = 0x0230;
const R_WIDGET_PAGINATION:      i32 = 0x0231;
const R_WIDGET_PLOT:            i32 = 0x0232;
const R_WIDGET_PDF_VIEW:        i32 = 0x0233;
const R_WIDGET_CHART:           i32 = 0x0234;
const R_WIDGET_MAP_VIEW:        i32 = 0x0235;
const R_WIDGET_CAROUSEL:        i32 = 0x0236;

// RHAlign
const R_HALIGN_FILL:   i32 = 0x0240;
const R_HALIGN_LEFT:   i32 = 0x0241;
const R_HALIGN_CENTER: i32 = 0x0242;
const R_HALIGN_RIGHT:  i32 = 0x0243;

// RVAlign
const R_VALIGN_FILL:   i32 = 0x0250;
const R_VALIGN_TOP:    i32 = 0x0251;
const R_VALIGN_CENTER: i32 = 0x0252;
const R_VALIGN_BOTTOM: i32 = 0x0253;

// RVisibility
const R_VISIBLE:   i32 = 0x0260;
const R_HIDDEN:    i32 = 0x0261;
const R_COLLAPSED: i32 = 0x0262;

// RTransition
const R_TRANSITION_NONE:        i32 = 0x0300;
const R_TRANSITION_FADE:        i32 = 0x0301;
const R_TRANSITION_POP:         i32 = 0x0302;
const R_TRANSITION_ZOOM:        i32 = 0x0303;
const R_TRANSITION_FLY_UP:      i32 = 0x0304;
const R_TRANSITION_FLY_DOWN:    i32 = 0x0305;
const R_TRANSITION_FLY_LEFT:    i32 = 0x0306;
const R_TRANSITION_FLY_RIGHT:   i32 = 0x0307;
const R_TRANSITION_DROP:        i32 = 0x0308;
const R_TRANSITION_SLIDE_LEFT:  i32 = 0x0309;
const R_TRANSITION_SLIDE_RIGHT: i32 = 0x030A;

// ROrientation
const R_HORIZONTAL: i32 = 0x0270;
const R_VERTICAL:   i32 = 0x0271;

// RBlurStyle
const R_BLUR_PLAIN:   i32 = 0x0440;
const R_BLUR_FROSTED: i32 = 0x0441;
const R_BLUR_GLASS:   i32 = 0x0442;
const R_BLUR_NATIVE:  i32 = 0x0443;

// RDirection
const R_DIRECTION_INHERIT: i32 = 0;
const R_DIRECTION_LTR:     i32 = 0x0720;
const R_DIRECTION_RTL:     i32 = 0x0721;
const R_DIRECTION_AUTO:    i32 = 0x0722;

// RTextAlign
const R_TEXT_ALIGN_LEFT:   i32 = 0x0280;
const R_TEXT_ALIGN_CENTER: i32 = 0x0281;
const R_TEXT_ALIGN_RIGHT:  i32 = 0x0282;

// RToastKind
const R_TOAST_INFO:    i32 = 0x04E0;
const R_TOAST_SUCCESS: i32 = 0x04E1;
const R_TOAST_WARNING: i32 = 0x04E2;
const R_TOAST_ERROR:   i32 = 0x04E3;

// RToastQueue
const R_TOAST_REPLACE:  i32 = 0x0500;
const R_TOAST_SEQUENCE: i32 = 0x0501;
const R_TOAST_STACK:    i32 = 0x0502;

// RButtonStyle
const R_BUTTON_DEFAULT: i32 = 0x0290;
const R_BUTTON_PRIMARY: i32 = 0x0291;
const R_BUTTON_FLAT:    i32 = 0x0292;

// RCheckboxStyle
const R_CHECKBOX_CHECK:  i32 = 0x02A0;
const R_CHECKBOX_RADIO:  i32 = 0x02A1;
const R_CHECKBOX_SWITCH: i32 = 0x02A2;

// RStretch
const R_STRETCH_FILL:  i32 = 0x02B0;
const R_STRETCH_FIT:   i32 = 0x02B1;
const R_STRETCH_COVER: i32 = 0x02B2;
const R_STRETCH_NONE:  i32 = 0x02B3;

// RPlotAxis
const R_PLOT_X:  i32 = 0x0520;
const R_PLOT_Y:  i32 = 0x0521;
const R_PLOT_X2: i32 = 0x0522;
const R_PLOT_Y2: i32 = 0x0523;

// RPdfFit
const R_PDF_FIT_WIDTH: i32 = 0x05C0;
const R_PDF_FIT_PAGE:  i32 = 0x05C1;
const R_PDF_FIT_NONE:  i32 = 0x05C2;

// RPdfStatus
const R_PDF_EMPTY:          i32 = 0x05D0;
const R_PDF_LOADED:         i32 = 0x05D1;
const R_PDF_NEEDS_PASSWORD: i32 = 0x05D2;
const R_PDF_ERROR:          i32 = 0x05D3;
const R_PDF_UNAVAILABLE:    i32 = 0x05D4;

// RPdfFont
const R_PDF_FONT_SANS: i32 = 0;
const R_PDF_FONT_MONO: i32 = 1;

// RPdfPaint
const R_PDF_FILL:   i32 = 1;
const R_PDF_STROKE: i32 = 2;

// RPdfTextStyle
const R_PDF_TEXT_BOLD:      i32 = 1;
const R_PDF_TEXT_ITALIC:    i32 = 2;
const R_PDF_TEXT_UNDERLINE: i32 = 4;

// RPdfPrintFlags
const R_PDF_PRINT_NO_DIALOG: i32 = 1;

// RMapTileState
const R_MAP_TILE_NONE:    i32 = 0x0600;
const R_MAP_TILE_PENDING: i32 = 0x0601;
const R_MAP_TILE_LOADED:  i32 = 0x0602;
const R_MAP_TILE_FAILED:  i32 = 0x0603;

// RPlotScale
const R_PLOT_SCALE_LINEAR: i32 = 0x0530;
const R_PLOT_SCALE_LOG:    i32 = 0x0531;
const R_PLOT_SCALE_SYMLOG: i32 = 0x0532;

// RPlotLine
const R_PLOT_LINE_SOLID:    i32 = 0x0540;
const R_PLOT_LINE_DASHED:   i32 = 0x0541;
const R_PLOT_LINE_DOTTED:   i32 = 0x0542;
const R_PLOT_LINE_DASH_DOT: i32 = 0x0543;
const R_PLOT_LINE_NONE:     i32 = 0x0544;

// RPlotMarker
const R_PLOT_MARKER_NONE:          i32 = 0x0550;
const R_PLOT_MARKER_CIRCLE:        i32 = 0x0551;
const R_PLOT_MARKER_SQUARE:        i32 = 0x0552;
const R_PLOT_MARKER_DIAMOND:       i32 = 0x0553;
const R_PLOT_MARKER_TRIANGLE_UP:   i32 = 0x0554;
const R_PLOT_MARKER_TRIANGLE_DOWN: i32 = 0x0555;
const R_PLOT_MARKER_CROSS:         i32 = 0x0556;
const R_PLOT_MARKER_PLUS:          i32 = 0x0557;
const R_PLOT_MARKER_ASTERISK:      i32 = 0x0558;

// RPlotLegend
const R_PLOT_LEGEND_HIDDEN:       i32 = 0x0560;
const R_PLOT_LEGEND_TOP_LEFT:     i32 = 0x0561;
const R_PLOT_LEGEND_TOP:          i32 = 0x0562;
const R_PLOT_LEGEND_TOP_RIGHT:    i32 = 0x0563;
const R_PLOT_LEGEND_RIGHT:        i32 = 0x0564;
const R_PLOT_LEGEND_BOTTOM_RIGHT: i32 = 0x0565;
const R_PLOT_LEGEND_BOTTOM:       i32 = 0x0566;
const R_PLOT_LEGEND_BOTTOM_LEFT:  i32 = 0x0567;
const R_PLOT_LEGEND_LEFT:         i32 = 0x0568;
const R_PLOT_LEGEND_OUTSIDE:      i32 = 0x0569;

// RChartKind
const R_CHART_PIE:       i32 = 0x0590;
const R_CHART_DONUT:     i32 = 0x0591;
const R_CHART_GAUGE:     i32 = 0x0592;
const R_CHART_HEATMAP:   i32 = 0x0593;
const R_CHART_SPARKLINE: i32 = 0x0594;

// RSyntax
const R_SYNTAX_NONE: i32 = 0x0340;
const R_SYNTAX_XML:  i32 = 0x0341;
const R_SYNTAX_C:    i32 = 0x0342;

// RLanguageFlags
const R_LANGUAGE_MARKUP:          i32 = 1;
const R_LANGUAGE_STYLE_SHEET:     i32 = 2;
const R_LANGUAGE_NESTED_COMMENTS: i32 = 4;
const R_LANGUAGE_CHAR_LITERALS:   i32 = 8;
const R_LANGUAGE_INDENT_ON_COLON: i32 = 0x0010;
const R_LANGUAGE_IGNORE_CASE:     i32 = 0x0020;
const R_LANGUAGE_EMBEDS:          i32 = 0x0040;
const R_LANGUAGE_FORMATTED_TEXT:  i32 = 0x0080;

// RToken
const R_TOKEN_TEXT:        i32 = 0x03A0;
const R_TOKEN_COMMENT:     i32 = 0x03A1;
const R_TOKEN_STRING:      i32 = 0x03A2;
const R_TOKEN_NUMBER:      i32 = 0x03A3;
const R_TOKEN_KEYWORD:     i32 = 0x03A4;
const R_TOKEN_TYPE:        i32 = 0x03A5;
const R_TOKEN_FUNCTION:    i32 = 0x03A6;
const R_TOKEN_TAG:         i32 = 0x03A7;
const R_TOKEN_ATTRIBUTE:   i32 = 0x03A8;
const R_TOKEN_PUNCTUATION: i32 = 0x03A9;
const R_TOKEN_DIRECTIVE:   i32 = 0x03AA;
const R_TOKEN_HEADING:     i32 = 0x03AB;
const R_TOKEN_STRONG:      i32 = 0x03AC;
const R_TOKEN_EMPHASIS:    i32 = 0x03AD;
const R_TOKEN_LINK:        i32 = 0x03AE;

// RMarkerKind
const R_MARKER_ERROR:   i32 = 0x0350;
const R_MARKER_WARNING: i32 = 0x0351;
const R_MARKER_INFO:    i32 = 0x0352;

// RHeaderButtons
const R_HEADER_NO_BUTTONS:  i32 = 0;
const R_HEADER_CLOSE:       i32 = 1;
const R_HEADER_MINIMIZE:    i32 = 2;
const R_HEADER_MAXIMIZE:    i32 = 4;
const R_HEADER_ALL_BUTTONS: i32 = 7;

// RTaskbarProgress
const R_TASKBAR_PROGRESS_NONE:          i32 = 0x07A0;
const R_TASKBAR_PROGRESS_NORMAL:        i32 = 0x07A1;
const R_TASKBAR_PROGRESS_PAUSED:        i32 = 0x07A2;
const R_TASKBAR_PROGRESS_ERROR:         i32 = 0x07A3;
const R_TASKBAR_PROGRESS_INDETERMINATE: i32 = 0x07A4;

// RDockSide
const R_DOCK_LEFT:   i32 = 0x0360;
const R_DOCK_RIGHT:  i32 = 0x0361;
const R_DOCK_TOP:    i32 = 0x0362;
const R_DOCK_BOTTOM: i32 = 0x0363;
const R_DOCK_TAB:    i32 = 0x0364;

// RDockFloatMode
const R_DOCK_FLOAT_WINDOW:    i32 = 0;
const R_DOCK_FLOAT_IN_WINDOW: i32 = 1;

// RVisualPreset
const R_PRESET_AUTO:      i32 = 0x0510;
const R_PRESET_MODERN:    i32 = 0x0511;
const R_PRESET_BLUEPRINT: i32 = 0x0512;
const R_PRESET_BLENDER:   i32 = 0x0513;
const R_PRESET_NEON:      i32 = 0x0514;

// RTimelineItem
const R_TIMELINE_NONE:   i32 = 0x0460;
const R_TIMELINE_CLIP:   i32 = 0x0461;
const R_TIMELINE_KEY:    i32 = 0x0462;
const R_TIMELINE_MARKER: i32 = 0x0463;

// RBlockShape
const R_BLOCK_STATEMENT: i32 = 0x0700;
const R_BLOCK_HAT:       i32 = 0x0701;
const R_BLOCK_CAP:       i32 = 0x0702;
const R_BLOCK_C:         i32 = 0x0703;
const R_BLOCK_REPORTER:  i32 = 0x0704;
const R_BLOCK_BOOLEAN:   i32 = 0x0705;

// RBlockPlace
const R_BLOCK_NEXT:  i32 = 0x0710;
const R_BLOCK_BODY:  i32 = 0x0711;
const R_BLOCK_INPUT: i32 = 0x0712;

// RNotificationUrgency
const R_NOTIFICATION_LOW:      i32 = 0x04F0;
const R_NOTIFICATION_NORMAL:   i32 = 0x04F1;
const R_NOTIFICATION_CRITICAL: i32 = 0x04F2;

// RFileDialogFlags
const R_FILE_DIALOG_MULTIPLE:    i32 = 1;
const R_FILE_DIALOG_RAVEN:       i32 = 2;
const R_FILE_DIALOG_SHOW_HIDDEN: i32 = 4;

// RFileBrowserMode
const R_FILE_BROWSER_OPEN:   i32 = 0x0380;
const R_FILE_BROWSER_SAVE:   i32 = 0x0381;
const R_FILE_BROWSER_FOLDER: i32 = 0x0382;

// RMessageButtons
const R_MESSAGE_OK:            i32 = 0x0390;
const R_MESSAGE_OK_CANCEL:     i32 = 0x0391;
const R_MESSAGE_YES_NO:        i32 = 0x0392;
const R_MESSAGE_YES_NO_CANCEL: i32 = 0x0393;

// RMessageResult
const R_MESSAGE_RESULT_CANCEL: i32 = 0;
const R_MESSAGE_RESULT_OK:     i32 = 1;
const R_MESSAGE_RESULT_YES:    i32 = 2;
const R_MESSAGE_RESULT_NO:     i32 = 3;

// RMotion
const R_MOTION_SNAPPY: i32 = 0x0320;
const R_MOTION_SMOOTH: i32 = 0x0321;
const R_MOTION_BOUNCY: i32 = 0x0322;
const R_MOTION_WOBBLY: i32 = 0x0323;

// REffect
const R_EFFECT_AURORA:    i32 = 0x0B40;
const R_EFFECT_SHIMMER:   i32 = 0x0B41;
const R_EFFECT_NEON:      i32 = 0x0B42;
const R_EFFECT_RIPPLE:    i32 = 0x0B43;
const R_EFFECT_PLASMA:    i32 = 0x0B44;
const R_EFFECT_GRAIN:     i32 = 0x0B45;
const R_EFFECT_SPOTLIGHT: i32 = 0x0B46;
const R_EFFECT_MESH:      i32 = 0x0B47;

// RShaderFlags
const R_SHADER_BACKDROP: i32 = 1;
const R_SHADER_ANIMATED: i32 = 2;

// RXmlValueType
const R_XML_TEXT:    i32 = 0x03C0;
const R_XML_BOOL:    i32 = 0x03C1;
const R_XML_NUMBER:  i32 = 0x03C2;
const R_XML_CHOICE:  i32 = 0x03C3;
const R_XML_COLOR:   i32 = 0x03C4;
const R_XML_ACTION:  i32 = 0x03C5;
const R_XML_FILE:    i32 = 0x03C6;
const R_XML_NUMBERS: i32 = 0x03C7;
const R_XML_LIST:    i32 = 0x03C8;

// RColorFilter
const R_COLOR_FILTER_NONE:                   i32 = 0x0740;
const R_COLOR_FILTER_PROTANOPIA:             i32 = 0x0741;
const R_COLOR_FILTER_DEUTERANOPIA:           i32 = 0x0742;
const R_COLOR_FILTER_TRITANOPIA:             i32 = 0x0743;
const R_COLOR_FILTER_GRAYSCALE:              i32 = 0x0744;
const R_COLOR_FILTER_INVERT:                 i32 = 0x0745;
const R_COLOR_FILTER_SIMULATE_PROTANOPIA:    i32 = 0x0746;
const R_COLOR_FILTER_SIMULATE_DEUTERANOPIA:  i32 = 0x0747;
const R_COLOR_FILTER_SIMULATE_TRITANOPIA:    i32 = 0x0748;
const R_COLOR_FILTER_SIMULATE_ACHROMATOPSIA: i32 = 0x0749;

// RAccessibleRole
const R_ROLE_AUTO:          i32 = 0;
const R_ROLE_NONE:          i32 = 0x0760;
const R_ROLE_WINDOW:        i32 = 0x0761;
const R_ROLE_GROUP:         i32 = 0x0762;
const R_ROLE_TEXT:          i32 = 0x0763;
const R_ROLE_HEADING:       i32 = 0x0764;
const R_ROLE_LINK:          i32 = 0x0765;
const R_ROLE_BUTTON:        i32 = 0x0766;
const R_ROLE_TOGGLE_BUTTON: i32 = 0x0767;
const R_ROLE_CHECKBOX:      i32 = 0x0768;
const R_ROLE_RADIO_BUTTON:  i32 = 0x0769;
const R_ROLE_SLIDER:        i32 = 0x076A;
const R_ROLE_PROGRESS_BAR:  i32 = 0x076B;
const R_ROLE_SPIN_BUTTON:   i32 = 0x076C;
const R_ROLE_TEXT_FIELD:    i32 = 0x076D;
const R_ROLE_DOCUMENT:      i32 = 0x076E;
const R_ROLE_COMBO_BOX:     i32 = 0x076F;
const R_ROLE_LIST:          i32 = 0x0770;
const R_ROLE_LIST_ITEM:     i32 = 0x0771;
const R_ROLE_TREE:          i32 = 0x0772;
const R_ROLE_TREE_ITEM:     i32 = 0x0773;
const R_ROLE_TABLE:         i32 = 0x0774;
const R_ROLE_MENU_BAR:      i32 = 0x0775;
const R_ROLE_MENU:          i32 = 0x0776;
const R_ROLE_MENU_ITEM:     i32 = 0x0777;
const R_ROLE_TAB_LIST:      i32 = 0x0778;
const R_ROLE_TAB:           i32 = 0x0779;
const R_ROLE_TAB_PANEL:     i32 = 0x077A;
const R_ROLE_TOOLBAR:       i32 = 0x077B;
const R_ROLE_STATUS_BAR:    i32 = 0x077C;
const R_ROLE_DIALOG:        i32 = 0x077D;
const R_ROLE_ALERT:         i32 = 0x077E;
const R_ROLE_IMAGE:         i32 = 0x077F;
const R_ROLE_CANVAS:        i32 = 0x0780;
const R_ROLE_SEPARATOR:     i32 = 0x0781;
const R_ROLE_SCROLL_BAR:    i32 = 0x0782;
const R_ROLE_PANE:          i32 = 0x0783;

struct RMemoryStats {
    used_bytes:        u64 = 0,
    peak_bytes:        u64 = 0,
    reserved_bytes:    u64 = 0,
    allocation_count:  u64 = 0,
    total_allocations: u64 = 0,
}

struct RFrameStats {
    layout_ms:       f64 = 0.0,
    paint_ms:        f64 = 0.0,
    render_ms:       f64 = 0.0,
    widget_count:    u32 = 0,
    instance_count:  u32 = 0,
    draw_call_count: u32 = 0,
    backdrop_count:  u32 = 0,
    paint_job_count: u32 = 0,
    frame_index:     u64 = 0,
}

struct RInsets {
    top:    f32 = 0.0,
    right:  f32 = 0.0,
    bottom: f32 = 0.0,
    left:   f32 = 0.0,
}

struct RTextInputInfo {
    type_:      i32 = 0,
    return_key: i32 = 0,
    password:   i32 = 0,
    read_only:  i32 = 0,
    max_length: i32 = 0,
}

struct REvent {
    type_:         i32 = 0,
    window:        u32 = 0,
    target:        u32 = 0,
    x:             f32 = 0.0,
    y:             f32 = 0.0,
    local_x:       f32 = 0.0,
    local_y:       f32 = 0.0,
    delta_x:       f32 = 0.0,
    delta_y:       f32 = 0.0,
    wheel_x:       f32 = 0.0,
    wheel_y:       f32 = 0.0,
    button:        i32 = 0,
    clicks:        i32 = 0,
    key:           i32 = 0,
    modifiers:     u32 = 0,
    repeat:        i32 = 0,
    codepoint:     u32 = 0,
    wheel_precise: i32 = 0,
}

struct RTouchSettings {
    mouse_emulation:     i32 = 0,
    slop:                f32 = 0.0,
    long_press:          f32 = 0.0,
    inertia:             i32 = 0,
    deceleration:        f32 = 0.0,
    gestures:            i32 = 0,
    pen_mouse_emulation: i32 = 0,
    pressure_curve:      f32 = 0.0,
    pressure_threshold:  f32 = 0.0,
    palm_rejection:      i32 = 0,
    trackpad_gestures:   i32 = 0,
    swipe_navigation:    i32 = 0,
    swipe_distance:      f32 = 0.0,
    min_touch_size:      f32 = 0.0,
}

struct RTouchEvent {
    phase:     i32 = 0,
    window:    u32 = 0,
    target:    u32 = 0,
    id:        i32 = 0,
    x:         f32 = 0.0,
    y:         f32 = 0.0,
    local_x:   f32 = 0.0,
    local_y:   f32 = 0.0,
    pressure:  f32 = 0.0,
    width:     f32 = 0.0,
    height:    f32 = 0.0,
    count:     i32 = 0,
    modifiers: u32 = 0,
}

struct RPenEvent {
    phase:        i32 = 0,
    window:       u32 = 0,
    target:       u32 = 0,
    x:            f32 = 0.0,
    y:            f32 = 0.0,
    local_x:      f32 = 0.0,
    local_y:      f32 = 0.0,
    pressure:     f32 = 0.0,
    raw_pressure: f32 = 0.0,
    tilt_x:       f32 = 0.0,
    tilt_y:       f32 = 0.0,
    rotation:     f32 = 0.0,
    eraser:       i32 = 0,
    buttons:      u32 = 0,
    modifiers:    u32 = 0,
}

struct RGestureEvent {
    phase:          i32 = 0,
    window:         u32 = 0,
    target:         u32 = 0,
    x:              f32 = 0.0,
    y:              f32 = 0.0,
    local_x:        f32 = 0.0,
    local_y:        f32 = 0.0,
    scale:          f32 = 0.0,
    scale_delta:    f32 = 0.0,
    pan_x:          f32 = 0.0,
    pan_y:          f32 = 0.0,
    rotation:       f32 = 0.0,
    kind:           i32 = 0,
    device:         i32 = 0,
    fingers:        i32 = 0,
    total_x:        f32 = 0.0,
    total_y:        f32 = 0.0,
    rotation_delta: f32 = 0.0,
    cancelled:      i32 = 0,
}

struct RSpring {
    value:    f32 = 0.0,
    velocity: f32 = 0.0,
    started:  i32 = 0,
}

struct RShaderLook {
    color:   f32[4] = [0.0; 4],
    color2:  f32[4] = [0.0; 4],
    params:  f32[4] = [0.0; 4],
    radius:  f32    = 0.0,
    texture: u32    = 0,
    animate: i32    = 0,
    pointer: i32    = 0,
    hover:   f32    = 0.0,
    press:   f32    = 0.0,
}

struct RXmlError {
    line:    i32     = 0,
    column:  i32     = 0,
    message: u8[160] = [0; 160],
}

struct RAccessibilitySettings {
    text_scale:    f32 = 0.0,
    high_contrast: i32 = 0,
    reduce_motion: i32 = 0,
    screen_reader: i32 = 0,
}
