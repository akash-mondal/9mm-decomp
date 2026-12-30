#pragma once
// name tables of the enumerations; every source file that uses one has its own copy, as with the headers of Irrlicht 1.5
namespace glitch { namespace gui {
static const char *const GUISkinIconNames[] = {
    "windowMaximize",
    "windowRestore",
    "windowClose",
    "windowMinimize",
    "windowResize",
    "cursorUp",
    "cursorDown",
    "cursorLeft",
    "cursorRight",
    "menuMore",
    "checkBoxChecked",
    "dropDown",
    "smallCursorUp",
    "smallCursorDown",
    "radioButtonChecked",
    "moreLeft",
    "moreRight",
    "moreUp",
    "moreDown",
    "expand",
    "collapse",
    "file",
    "directory",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUISkinSizeNames[] = {
    "ScrollBarSize",
    "MenuHeight",
    "WindowButtonWidth",
    "CheckBoxWidth",
    "MessageBoxWidth",
    "MessageBoxHeight",
    "ButtonWidth",
    "ButtonHeight",
    "TextDistanceX",
    "TextDistanceY",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUISkinTextNames[] = {
    "MessageBoxOkay",
    "MessageBoxCancel",
    "MessageBoxYes",
    "MessageBoxNo",
    "WindowButtonClose",
    "WindowButtonMaximize",
    "WindowButtonMinimize",
    "WindowButtonRestore",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUISkinTypeNames[] = {
    "windowsClassic",
    "windowsMetallic",
    "burning",
    "unknown",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUIAlignmentNames[] = {
    "upperLeft",
    "lowerRight",
    "center",
    "scale",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUISkinColorNames[] = {
    "3DDarkShadow",
    "3DShadow",
    "3DFace",
    "3DHighlight",
    "3DLight",
    "ActiveBorder",
    "ActiveCaption",
    "AppWorkspace",
    "ButtonText",
    "GrayText",
    "Highlight",
    "HighlightText",
    "InactiveBorder",
    "InactiveCaption",
    "ToolTip",
    "ToolTipBackground",
    "ScrollBar",
    "Window",
    "WindowSymbol",
    "Icon",
    "IconHighlight",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUIElementTypeNames[] = {
    "button",
    "checkBox",
    "comboBox",
    "contextMenu",
    "menu",
    "editBox",
    "fileOpenDialog",
    "colorSelectDialog",
    "inOutFader",
    "image",
    "listBox",
    "meshViewer",
    "messageBox",
    "modalScreen",
    "scrollBar",
    "spinBox",
    "staticText",
    "tab",
    "tabControl",
    "table",
    "toolBar",
    "window",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUIOrderingModeNames[] = {
    "ascending",
    "descending",
    0
};
}}
namespace glitch { namespace gui {
static const char *const GUIColumnOrderingNames[] = {
    "none",
    "custom",
    "ascend",
    "descend",
    "ascend_descend",
    0
};
}}
namespace glitch { namespace scene {
static const char *const AutomaticCullingNames[] = {
    "false",
    "box",
    "frustum_box",
    "frustum_sphere",
    "frustum_box_3",
    0
};
}}
namespace glitch { namespace scene {
static const char *const ParticleEmitterTypeNames[] = {
    "Point",
    "AnimatedMesh",
    "Box",
    "Cylinder",
    "Mesh",
    "Ring",
    "Sphere",
    0
};
}}
namespace glitch { namespace scene {
static const char *const ParticleAffectorTypeNames[] = {
    "None",
    "Attract",
    "FadeOut",
    "Gravity",
    "Rotate",
    "Size",
    "Spin",
    0
};
}}
namespace glitch { namespace scene {
static const char *const SceneNodeAnimatorTypeNames[] = {
    "flyCircle",
    "flyStraight",
    "followSpline",
    "rotation",
    "texture",
    "deletion",
    "collisionResponse",
    "cameraFPS",
    "cameraMaya",
    0
};
}}
