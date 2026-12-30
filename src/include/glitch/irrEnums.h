#pragma once
// enumerations of Irrlicht 1.5 that do not appear in any symbol of the program
namespace glitch { namespace video {
enum ECOLOR_FORMAT {
    ECF_A1R5G5B5 = 0,
    ECF_R5G6B5 = 1,
    ECF_R8G8B8 = 2,
    ECF_A8R8G8B8 = 3,
};
}}
namespace glitch {
enum EEVENT_TYPE {
    EET_GUI_EVENT = 0,
    EET_MOUSE_INPUT_EVENT = 1,
    EET_KEY_INPUT_EVENT = 2,
    EET_JOYSTICK_INPUT_EVENT = 3,
    EET_LOG_TEXT_EVENT = 4,
    EET_USER_EVENT = 5,
    EGUIET_FORCE_32_BIT = 2147483647,
};
}
namespace glitch { namespace gui {
enum EGUI_EVENT_TYPE {
    EGET_ELEMENT_FOCUS_LOST = 0,
    EGET_ELEMENT_FOCUSED = 1,
    EGET_ELEMENT_HOVERED = 2,
    EGET_ELEMENT_LEFT = 3,
    EGET_ELEMENT_CLOSED = 4,
    EGET_BUTTON_CLICKED = 5,
    EGET_SCROLL_BAR_CHANGED = 6,
    EGET_CHECKBOX_CHANGED = 7,
    EGET_LISTBOX_CHANGED = 8,
    EGET_LISTBOX_SELECTED_AGAIN = 9,
    EGET_FILE_SELECTED = 10,
    EGET_FILE_CHOOSE_DIALOG_CANCELLED = 11,
    EGET_MESSAGEBOX_YES = 12,
    EGET_MESSAGEBOX_NO = 13,
    EGET_MESSAGEBOX_OK = 14,
    EGET_MESSAGEBOX_CANCEL = 15,
    EGET_EDITBOX_ENTER = 16,
    EGET_TAB_CHANGED = 17,
    EGET_MENU_ITEM_SELECTED = 18,
    EGET_COMBO_BOX_CHANGED = 19,
    EGET_SPINBOX_CHANGED = 20,
    EGET_TABLE_CHANGED = 21,
    EGET_TABLE_HEADER_CHANGED = 22,
    EGET_TABLE_SELECTED_AGAIN = 23,
};
}}
namespace glitch { namespace gui {
enum EGUI_FONT_TYPE {
    EGFT_BITMAP = 0,
    EGFT_VECTOR = 1,
    EGFT_OS = 2,
    EGFT_CUSTOM = 3,
};
}}
namespace glitch { namespace gui {
enum EGUI_TABLE_DRAW_FLAGS {
    EGTDF_ROWS = 1,
    EGTDF_COLUMNS = 2,
    EGTDF_ACTIVE_ROW = 4,
    EGTDF_COUNT = 5,
};
}}
namespace glitch {
enum EKEY_ACTION {
    EKA_MOVE_FORWARD = 0,
    EKA_MOVE_BACKWARD = 1,
    EKA_STRAFE_LEFT = 2,
    EKA_STRAFE_RIGHT = 3,
    EKA_JUMP_UP = 4,
    EKA_COUNT = 5,
    EKA_FORCE_32BIT = 2147483647,
};
}
namespace glitch {
enum EKEY_CODE {
    KEY_LBUTTON = 1,
    KEY_RBUTTON = 2,
    KEY_CANCEL = 3,
    KEY_MBUTTON = 4,
    KEY_XBUTTON1 = 5,
    KEY_XBUTTON2 = 6,
    KEY_BACK = 8,
    KEY_TAB = 9,
    KEY_CLEAR = 12,
    KEY_RETURN = 13,
    KEY_SHIFT = 16,
    KEY_CONTROL = 17,
    KEY_MENU = 18,
    KEY_PAUSE = 19,
    KEY_CAPITAL = 20,
    KEY_KANA = 21,
    KEY_HANGUEL = 21,
    KEY_HANGUL = 21,
    KEY_JUNJA = 23,
    KEY_FINAL = 24,
    KEY_HANJA = 25,
    KEY_KANJI = 25,
    KEY_ESCAPE = 27,
    KEY_CONVERT = 28,
    KEY_NONCONVERT = 29,
    KEY_ACCEPT = 30,
    KEY_MODECHANGE = 31,
    KEY_SPACE = 32,
    KEY_PRIOR = 33,
    KEY_NEXT = 34,
    KEY_END = 35,
    KEY_HOME = 36,
    KEY_LEFT = 37,
    KEY_UP = 38,
    KEY_RIGHT = 39,
    KEY_DOWN = 40,
    KEY_SELECT = 41,
    KEY_PRINT = 42,
    KEY_EXECUT = 43,
    KEY_SNAPSHOT = 44,
    KEY_INSERT = 45,
    KEY_DELETE = 46,
    KEY_HELP = 47,
    KEY_KEY_0 = 48,
    KEY_KEY_1 = 49,
    KEY_KEY_2 = 50,
    KEY_KEY_3 = 51,
    KEY_KEY_4 = 52,
    KEY_KEY_5 = 53,
    KEY_KEY_6 = 54,
    KEY_KEY_7 = 55,
    KEY_KEY_8 = 56,
    KEY_KEY_9 = 57,
    KEY_KEY_A = 65,
    KEY_KEY_B = 66,
    KEY_KEY_C = 67,
    KEY_KEY_D = 68,
    KEY_KEY_E = 69,
    KEY_KEY_F = 70,
    KEY_KEY_G = 71,
    KEY_KEY_H = 72,
    KEY_KEY_I = 73,
    KEY_KEY_J = 74,
    KEY_KEY_K = 75,
    KEY_KEY_L = 76,
    KEY_KEY_M = 77,
    KEY_KEY_N = 78,
    KEY_KEY_O = 79,
    KEY_KEY_P = 80,
    KEY_KEY_Q = 81,
    KEY_KEY_R = 82,
    KEY_KEY_S = 83,
    KEY_KEY_T = 84,
    KEY_KEY_U = 85,
    KEY_KEY_V = 86,
    KEY_KEY_W = 87,
    KEY_KEY_X = 88,
    KEY_KEY_Y = 89,
    KEY_KEY_Z = 90,
    KEY_LWIN = 91,
    KEY_RWIN = 92,
    KEY_APPS = 93,
    KEY_SLEEP = 95,
    KEY_NUMPAD0 = 96,
    KEY_NUMPAD1 = 97,
    KEY_NUMPAD2 = 98,
    KEY_NUMPAD3 = 99,
    KEY_NUMPAD4 = 100,
    KEY_NUMPAD5 = 101,
    KEY_NUMPAD6 = 102,
    KEY_NUMPAD7 = 103,
    KEY_NUMPAD8 = 104,
    KEY_NUMPAD9 = 105,
    KEY_MULTIPLY = 106,
    KEY_ADD = 107,
    KEY_SEPARATOR = 108,
    KEY_SUBTRACT = 109,
    KEY_DECIMAL = 110,
    KEY_DIVIDE = 111,
    KEY_F1 = 112,
    KEY_F2 = 113,
    KEY_F3 = 114,
    KEY_F4 = 115,
    KEY_F5 = 116,
    KEY_F6 = 117,
    KEY_F7 = 118,
    KEY_F8 = 119,
    KEY_F9 = 120,
    KEY_F10 = 121,
    KEY_F11 = 122,
    KEY_F12 = 123,
    KEY_F13 = 124,
    KEY_F14 = 125,
    KEY_F15 = 126,
    KEY_F16 = 127,
    KEY_F17 = 128,
    KEY_F18 = 129,
    KEY_F19 = 130,
    KEY_F20 = 131,
    KEY_F21 = 132,
    KEY_F22 = 133,
    KEY_F23 = 134,
    KEY_F24 = 135,
    KEY_NUMLOCK = 144,
    KEY_SCROLL = 145,
    KEY_LSHIFT = 160,
    KEY_RSHIFT = 161,
    KEY_LCONTROL = 162,
    KEY_RCONTROL = 163,
    KEY_LMENU = 164,
    KEY_RMENU = 165,
    KEY_PLUS = 187,
    KEY_COMMA = 188,
    KEY_MINUS = 189,
    KEY_PERIOD = 190,
    KEY_ATTN = 246,
    KEY_CRSEL = 247,
    KEY_EXSEL = 248,
    KEY_EREOF = 249,
    KEY_PLAY = 250,
    KEY_ZOOM = 251,
    KEY_PA1 = 253,
    KEY_OEM_CLEAR = 254,
    KEY_KEY_CODES_COUNT = 255,
};
}
namespace glitch { namespace scene {
enum EMD2_ANIMATION_TYPE {
    EMAT_STAND = 0,
    EMAT_RUN = 1,
    EMAT_ATTACK = 2,
    EMAT_PAIN_A = 3,
    EMAT_PAIN_B = 4,
    EMAT_PAIN_C = 5,
    EMAT_JUMP = 6,
    EMAT_FLIP = 7,
    EMAT_SALUTE = 8,
    EMAT_FALLBACK = 9,
    EMAT_WAVE = 10,
    EMAT_POINT = 11,
    EMAT_CROUCH_STAND = 12,
    EMAT_CROUCH_WALK = 13,
    EMAT_CROUCH_ATTACK = 14,
    EMAT_CROUCH_PAIN = 15,
    EMAT_CROUCH_DEATH = 16,
    EMAT_DEATH_FALLBACK = 17,
    EMAT_DEATH_FALLFORWARD = 18,
    EMAT_DEATH_FALLBACKSLOW = 19,
    EMAT_BOOM = 20,
    EMAT_COUNT = 21,
};
}}
namespace glitch { namespace scene {
enum EMD3_ANIMATION_TYPE {
    EMD3_BOTH_DEATH_1 = 0,
    EMD3_BOTH_DEAD_1 = 1,
    EMD3_BOTH_DEATH_2 = 2,
    EMD3_BOTH_DEAD_2 = 3,
    EMD3_BOTH_DEATH_3 = 4,
    EMD3_BOTH_DEAD_3 = 5,
    EMD3_TORSO_GESTURE = 6,
    EMD3_TORSO_ATTACK_1 = 7,
    EMD3_TORSO_ATTACK_2 = 8,
    EMD3_TORSO_DROP = 9,
    EMD3_TORSO_RAISE = 10,
    EMD3_TORSO_STAND_1 = 11,
    EMD3_TORSO_STAND_2 = 12,
    EMD3_LEGS_WALK_CROUCH = 13,
    EMD3_LEGS_WALK = 14,
    EMD3_LEGS_RUN = 15,
    EMD3_LEGS_BACK = 16,
    EMD3_LEGS_SWIM = 17,
    EMD3_LEGS_JUMP_1 = 18,
    EMD3_LEGS_LAND_1 = 19,
    EMD3_LEGS_JUMP_2 = 20,
    EMD3_LEGS_LAND_2 = 21,
    EMD3_LEGS_IDLE = 22,
    EMD3_LEGS_IDLE_CROUCH = 23,
    EMD3_LEGS_TURN = 24,
    EMD3_ANIMATION_COUNT = 25,
};
}}
namespace glitch { namespace gui {
enum EMESSAGE_BOX_FLAG {
    EMBF_OK = 1,
    EMBF_CANCEL = 2,
    EMBF_YES = 4,
    EMBF_NO = 8,
    EMBF_FORCE_32BIT = 2147483647,
};
}}
namespace glitch {
enum EMOUSE_INPUT_EVENT {
    EMIE_LMOUSE_PRESSED_DOWN = 0,
    EMIE_RMOUSE_PRESSED_DOWN = 1,
    EMIE_MMOUSE_PRESSED_DOWN = 2,
    EMIE_LMOUSE_LEFT_UP = 3,
    EMIE_RMOUSE_LEFT_UP = 4,
    EMIE_MMOUSE_LEFT_UP = 5,
    EMIE_MOUSE_MOVED = 6,
    EMIE_MOUSE_WHEEL = 7,
    EMIE_COUNT = 8,
};
}
namespace glitch { namespace io {
enum ETEXT_FORMAT {
    ETF_ASCII = 0,
    ETF_UTF8 = 1,
    ETF_UTF16_BE = 2,
    ETF_UTF16_LE = 3,
    ETF_UTF32_BE = 4,
    ETF_UTF32_LE = 5,
};
}}
namespace glitch { namespace io {
enum EXML_NODE {
    EXN_NONE = 0,
    EXN_ELEMENT = 1,
    EXN_ELEMENT_END = 2,
    EXN_TEXT = 3,
    EXN_COMMENT = 4,
    EXN_CDATA = 5,
    EXN_UNKNOWN = 6,
};
}}
namespace glitch { namespace io {
enum E_ATTRIBUTE_READ_WRITE_FLAGS {
    EARWF_FOR_FILE = 1,
    EARWF_FOR_EDITOR = 2,
    EARWF_USE_RELATIVE_PATHS = 4,
};
}}
namespace glitch { namespace scene {
enum E_BONE_ANIMATION_MODE {
    EBAM_AUTOMATIC = 0,
    EBAM_ANIMATED = 1,
    EBAM_UNANIMATED = 2,
    EBAM_COUNT = 3,
};
}}
namespace glitch { namespace scene {
enum E_BONE_SKINNING_SPACE {
    EBSS_LOCAL = 0,
    EBSS_GLOBAL = 1,
    EBSS_COUNT = 2,
};
}}
namespace glitch { namespace scene {
enum E_DEBUG_SCENE_TYPE {
    EDS_OFF = 0,
    EDS_BBOX = 1,
    EDS_NORMALS = 2,
    EDS_SKELETON = 4,
    EDS_MESH_WIRE_OVERLAY = 8,
    EDS_HALF_TRANSPARENCY = 16,
    EDS_BBOX_BUFFERS = 32,
    EDS_BBOX_ALL = 33,
    EDS_FULL = 4294967295,
};
}}
namespace glitch { namespace scene {
enum E_HARDWARE_MAPPING {
    EHM_NEVER = 0,
    EHM_STATIC = 1,
    EHM_DYNAMIC = 2,
    EHM_STREAM = 3,
};
}}
namespace glitch { namespace video {
enum E_INDEX_TYPE {
    EIT_16BIT = 0,
    EIT_32BIT = 1,
};
}}
namespace glitch { namespace scene {
enum E_JOINT_UPDATE_ON_RENDER {
    EJUOR_NONE = 0,
    EJUOR_READ = 1,
    EJUOR_CONTROL = 2,
    EJUOR_COUNT = 3,
};
}}
namespace glitch { namespace video {
enum E_LOST_RESSOURCE {
    ELR_DEVICE = 1,
    ELR_TEXTURES = 2,
    ELR_RTTS = 4,
    ELR_HW_BUFFERS = 8,
};
}}
namespace glitch { namespace video {
enum E_MATERIAL_FLAG {
    EMF_WIREFRAME = 0,
    EMF_POINTCLOUD = 1,
    EMF_GOURAUD_SHADING = 2,
    EMF_LIGHTING = 3,
    EMF_ZBUFFER = 4,
    EMF_ZWRITE_ENABLE = 5,
    EMF_BACK_FACE_CULLING = 6,
    EMF_FRONT_FACE_CULLING = 7,
    EMF_BILINEAR_FILTER = 8,
    EMF_TRILINEAR_FILTER = 9,
    EMF_ANISOTROPIC_FILTER = 10,
    EMF_FOG_ENABLE = 11,
    EMF_NORMALIZE_NORMALS = 12,
    EMF_TEXTURE_WRAP = 13,
    EMF_MATERIAL_FLAG_COUNT = 14,
};
}}
namespace glitch { namespace scene {
enum E_MESH_WRITER_FLAGS {
    EMWF_NONE = 0,
    EMWF_WRITE_LIGHTMAPS = 1,
    EMWF_WRITE_COMPRESSED = 2,
};
}}
namespace glitch { namespace video {
enum E_MODULATE_FUNC {
    EMFN_MODULATE_1X = 1,
    EMFN_MODULATE_2X = 2,
    EMFN_MODULATE_4X = 4,
};
}}
namespace glitch { namespace scene {
enum E_PARTICLE_AFFECTOR_TYPE {
    EPAT_NONE = 0,
    EPAT_ATTRACT = 1,
    EPAT_FADE_OUT = 2,
    EPAT_GRAVITY = 3,
    EPAT_ROTATE = 4,
    EPAT_SCALE = 5,
    EPAT_COUNT = 6,
};
}}
namespace glitch { namespace scene {
enum E_PARTICLE_EMITTER_TYPE {
    EPET_POINT = 0,
    EPET_ANIMATED_MESH = 1,
    EPET_BOX = 2,
    EPET_CYLINDER = 3,
    EPET_MESH = 4,
    EPET_RING = 5,
    EPET_SPHERE = 6,
    EPET_COUNT = 7,
};
}}
namespace glitch { namespace video {
enum E_PIXEL_SHADER_TYPE {
    EPST_PS_1_1 = 0,
    EPST_PS_1_2 = 1,
    EPST_PS_1_3 = 2,
    EPST_PS_1_4 = 3,
    EPST_PS_2_0 = 4,
    EPST_PS_2_a = 5,
    EPST_PS_2_b = 6,
    EPST_PS_3_0 = 7,
    EPST_COUNT = 8,
};
}}
namespace glitch { namespace video {
enum E_TEXTURE_CREATION_FLAG {
    ETCF_ALWAYS_16_BIT = 1,
    ETCF_ALWAYS_32_BIT = 2,
    ETCF_OPTIMIZED_FOR_QUALITY = 4,
    ETCF_OPTIMIZED_FOR_SPEED = 8,
    ETCF_CREATE_MIP_MAPS = 16,
    ETCF_NO_ALPHA_CHANNEL = 32,
    ETCF_FORCE_32_BIT_DO_NOT_USE = 2147483647,
};
}}
namespace glitch { namespace video {
enum E_VERTEX_SHADER_TYPE {
    EVST_VS_1_1 = 0,
    EVST_VS_2_0 = 1,
    EVST_VS_2_a = 2,
    EVST_VS_3_0 = 3,
    EVST_COUNT = 4,
};
}}
namespace glitch { namespace video {
enum E_VERTEX_TYPE {
    EVT_STANDARD = 0,
    EVT_2TCOORDS = 1,
    EVT_TANGENTS = 2,
};
}}
namespace glitch { namespace video {
enum E_VIDEO_DRIVER_FEATURE {
    EVDF_RENDER_TO_TARGET = 0,
    EVDF_HARDWARE_TL = 1,
    EVDF_MULTITEXTURE = 2,
    EVDF_BILINEAR_FILTER = 3,
    EVDF_MIP_MAP = 4,
    EVDF_MIP_MAP_AUTO_UPDATE = 5,
    EVDF_STENCIL_BUFFER = 6,
    EVDF_VERTEX_SHADER_1_1 = 7,
    EVDF_VERTEX_SHADER_2_0 = 8,
    EVDF_VERTEX_SHADER_3_0 = 9,
    EVDF_PIXEL_SHADER_1_1 = 10,
    EVDF_PIXEL_SHADER_1_2 = 11,
    EVDF_PIXEL_SHADER_1_3 = 12,
    EVDF_PIXEL_SHADER_1_4 = 13,
    EVDF_PIXEL_SHADER_2_0 = 14,
    EVDF_PIXEL_SHADER_3_0 = 15,
    EVDF_ARB_VERTEX_PROGRAM_1 = 16,
    EVDF_ARB_FRAGMENT_PROGRAM_1 = 17,
    EVDF_ARB_GLSL = 18,
    EVDF_HLSL = 19,
    EVDF_TEXTURE_NSQUARE = 20,
    EVDF_TEXTURE_NPOT = 21,
    EVDF_FRAMEBUFFER_OBJECT = 22,
    EVDF_VERTEX_BUFFER_OBJECT = 23,
    EVDF_COUNT = 24,
};
}}
namespace glitch { namespace scene {
enum eMD3Models {
    EMD3_HEAD = 0,
    EMD3_UPPER = 1,
    EMD3_LOWER = 2,
    EMD3_WEAPON = 3,
    EMD3_NUMMODELS = 4,
};
}}
