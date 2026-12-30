#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/SSharedString.h"
#include "glitch/core/SStringLess.h"
#include <boost/assign/list_of.hpp>
#include <algorithm>
#include <ctype.h>
#include <map>

namespace glitch { namespace core {

inline SScopedEnableProcessBufferHeapExcess::SScopedEnableProcessBufferHeapExcess(bool enabled)
{
    m_unk_0 = isProcessBufferHeapExcessEnabled();
    setProcessBufferHeapExcessEnabled(enabled);
}

}}

namespace glitch {

int registerInitStep(void (*step)(bool));

namespace core { namespace detail {
bool registerSharedStringHeapInit();
}}

namespace video {

const char *const *getStringsInternal(E_SHADER_PARAMETER_TYPE *);

typedef std::map<const char *, E_SHADER_PARAMETER_TYPE, core::SStringLess, core::SAllocator<std::pair<const char *const, E_SHADER_PARAMETER_TYPE> > > ParameterTypeMap;

static const int ParameterTypeCount = 62;

namespace {

core::SSharedString LowerParameterTypeNames[ParameterTypeCount];

void init(bool start)
{
    if (start)
        return;
    for (int i = 0; i != ParameterTypeCount; ++i)
        LowerParameterTypeNames[i] = core::SSharedString();
}

int registerNextTypeStringsBankInit()
{
    core::detail::registerSharedStringHeapInit();
    static bool registered = false;
    if (!registered) {
        registerInitStep(init);
        registered = true;
    }
    return 0;
}

int registation = registerNextTypeStringsBankInit();

}

static inline const char *getString(unsigned short type)
{
    if (type == 0xff)
        return "unknown";
    return getStringsInternal(static_cast<E_SHADER_PARAMETER_TYPE *>(0))[type];
}

static inline void copyLowerCase(const char *text, int length, char *destination)
{
    std::transform(text, text + length, destination, ::tolower);
    destination[length] = '\0';
}

static inline const char *storeLowerCaseName(int type)
{
    const char *name = getString(type);
    const int length = strlen(name);
    core::SScopedProcessArray<char> buffer(length + 1);
    copyLowerCase(name, length, buffer.get());
    buffer[length] = '\0';
    LowerParameterTypeNames[type] = core::SSharedString(buffer.get());
    return LowerParameterTypeNames[type].c_str();
}

// The names of the parameter types themselves are accepted too.
template<typename List> static inline List &addParameterTypeNames(List &list)
{
    for (int i = 0; i != ParameterTypeCount; ++i)
        list(storeLowerCaseName(i), static_cast<E_SHADER_PARAMETER_TYPE>(i));
    return list;
}

E_SHADER_PARAMETER_TYPE guessShaderParameterType(const char *name)
{
    using boost::assign::map_list_of;
    static const ParameterTypeMap ParameterTypeDictionary = addParameterTypeNames(
        map_list_of("matmodelt", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("matmodeltrans", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("matworldt", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("matworldtrans", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("modelt", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("modeltrans", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("modeltransposed", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("worldt", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("worldtrans", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("worldtransposed", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("wvp", ESPT_MODEL_MATRIX_INVERSE)
            ("matwvp", ESPT_MODEL_MATRIX_INVERSE)
            ("matmodelviewprojection", ESPT_MODEL_MATRIX_INVERSE)
            ("matworldviewprojection", ESPT_MODEL_MATRIX_INVERSE)
            ("worldviewprojectionmatrix", ESPT_MODEL_MATRIX_INVERSE)
            ("modelviewprojection", ESPT_MODEL_MATRIX_INVERSE)
            ("worldviewprojection", ESPT_MODEL_MATRIX_INVERSE)
            ("matmodelviewprojectionit", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("matworldviewprojectionit", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("modelviewprojectionit", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("modelviewprojectioninversetransposed", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("worldviewprojectionit", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("worldviewprojectioninversetransposed", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("matmodelviewi", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matmodelviewinv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matworldviewi", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matworldviewinv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("modelviewi", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("modelviewinv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("modelviewinverse", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("worldviewi", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("worldviewinv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("worldviewinverse", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("wvpt", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matmodelviewprojectiont", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matmodelviewprojectiontrans", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matworldviewprojectiont", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matworldviewprojectiontrans", ESPT_PROJECTION_MATRIX_INVERSE)
            ("modelviewprojectiont", ESPT_PROJECTION_MATRIX_INVERSE)
            ("modelviewprojectiontrans", ESPT_PROJECTION_MATRIX_INVERSE)
            ("modelviewprojectiontransposed", ESPT_PROJECTION_MATRIX_INVERSE)
            ("worldviewprojectiont", ESPT_PROJECTION_MATRIX_INVERSE)
            ("worldviewprojectiontrans", ESPT_PROJECTION_MATRIX_INVERSE)
            ("worldviewprojectiontransposed", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matviewprojectionit", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("viewprojectionit", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("viewprojectioninversetransposed ", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("matprojectioni", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("matprojectioninv", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("projectioni", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("projectioninv", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("projectioninverse", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("matviewprojectioni", ESPT_MODEL_VIEW_INVERSE)
            ("matviewprojectioninv", ESPT_MODEL_VIEW_INVERSE)
            ("viewprojectioni", ESPT_MODEL_VIEW_INVERSE)
            ("viewprojectioninv", ESPT_MODEL_VIEW_INVERSE)
            ("viewprojectioninverse", ESPT_MODEL_VIEW_INVERSE)
            ("matviewit", ESPT_VIEW_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("viewit", ESPT_VIEW_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("viewinversetransposed ", ESPT_VIEW_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("matmodelit", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("matworldit", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("worldit", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("modelinversetransposed", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("worldit", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("worldinversetransposed", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("matmodelview", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("matworldview", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("worldviewmatrix", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("worldview", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("modelviewmatrix", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("modelview", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("viewmatrix", ESPT_PROJECTION_MATRIX)
            ("matview", ESPT_PROJECTION_MATRIX)
            ("view", ESPT_PROJECTION_MATRIX)
            ("matworldi", ESPT_VIEW_MATRIX_INVERSE)
            ("matworldinv", ESPT_VIEW_MATRIX_INVERSE)
            ("matmodeli", ESPT_VIEW_MATRIX_INVERSE)
            ("matmodelinv", ESPT_VIEW_MATRIX_INVERSE)
            ("worldi", ESPT_VIEW_MATRIX_INVERSE)
            ("worldinv", ESPT_VIEW_MATRIX_INVERSE)
            ("worldinverse", ESPT_VIEW_MATRIX_INVERSE)
            ("modeli", ESPT_VIEW_MATRIX_INVERSE)
            ("modelinv", ESPT_VIEW_MATRIX_INVERSE)
            ("modelinverse", ESPT_VIEW_MATRIX_INVERSE)
            ("matprojection", ESPT_MODEL_VIEW_MATRIX)
            ("projectionmatrix", ESPT_MODEL_VIEW_MATRIX)
            ("projection", ESPT_MODEL_VIEW_MATRIX)
            ("matviewt", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("matviewtrans", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("viewt", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("viewtrans", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("matmodelviewprojectioni", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("matmodelviewprojectioninv", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("matworldviewprojectioni", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("matworldviewprojectioninv", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("modelviewprojectioni", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("modelviewprojectioninv", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("modelviewprojectioninverse", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("worldviewprojectioni", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("worldviewprojectioninv", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("worldviewprojectioninverse", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("matprojectiont", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("matprojectiontrans", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("projectiont", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("projectiontrans", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("projectiontransposed", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("matmodelviewit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("matworldviewit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("modelviewit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("modelviewinversetransposed", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("worldviewit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("worldviewinversetransposed", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("matmodel", ESPT_VIEW_MATRIX)
            ("matworld", ESPT_VIEW_MATRIX)
            ("worldmatrix", ESPT_VIEW_MATRIX)
            ("world", ESPT_VIEW_MATRIX)
            ("matviewi", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("matviewinv", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("viewi", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("viewinv", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("viewinverse", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("matmodelviewt", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matmodelviewtrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matworldviewt", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matworldviewtrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("modelviewt", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("modelviewtrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("modelviewtransposed", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("worldviewt", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("worldviewtrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("worldviewtransposed", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matprojectionit", ESPT_TEXTURE_BIAS)
            ("projectionit", ESPT_TEXTURE_BIAS)
            ("projectioninversetransposed", ESPT_TEXTURE_BIAS)
            ("texture_bias", ESPT_POINT_SIZE)
            ("sampler_bias", ESPT_POINT_SIZE)
            ("pointsize", ESPT_MODEL_MATRIX)
            ("viewportdimension", ESPT_VIEWPORT_DIMENSIONS)
            ("viewportsize", ESPT_VIEWPORT_DIMENSIONS)
            ("eyepos", ESPT_EYE_POSITION)
            ("eye_pos", ESPT_EYE_POSITION)
            ("eyeposition", ESPT_EYE_POSITION)
            ("eye_position", ESPT_EYE_POSITION)
            ("cameraposition", ESPT_EYE_POSITION)
            ("camerapos", ESPT_EYE_POSITION)
            ("camera_position", ESPT_EYE_POSITION)
            ("camera_pos", ESPT_EYE_POSITION)
            ("camnearandfar", ESPT_CAMERA_NEAR_AND_FAR)
            ("time", ESPT_TIME)
            ("systemtime", ESPT_TIME)
            ("constant", ESPT_CONSTANT)
            ("viewportdimensioni", ESPT_VIEWPORT_DIMENSIONS_INVERSE)
            ("viewportdimensioninv", ESPT_VIEWPORT_DIMENSIONS_INVERSE)
            ("viewport", ESPT_VIEWPORT)
            ("light.specularcolor", ESPT_LIGHT_SPECULAR_COLOR)
            ("light.specular_color", ESPT_LIGHT_SPECULAR_COLOR)
            ("lightspecularcolor", ESPT_LIGHT_SPECULAR_COLOR)
            ("light_specular_color", ESPT_LIGHT_SPECULAR_COLOR)
            ("lightdir", ESPT_LIGHT_DIRECTION)
            ("light.direction", ESPT_LIGHT_DIRECTION)
            ("light_direction", ESPT_LIGHT_DIRECTION)
            ("lightdirection", ESPT_LIGHT_DIRECTION)
            ("lightdir", ESPT_LIGHT_DIRECTION)
            ("light.spotcutoff", ESPT_LIGHT_SPOT_CUTOFF)
            ("light.spot_cutoff", ESPT_LIGHT_SPOT_CUTOFF)
            ("lightspotcutoff", ESPT_LIGHT_SPOT_CUTOFF)
            ("light_spot_cutoff", ESPT_LIGHT_SPOT_CUTOFF)
            ("light.ambientcolor", ESPT_LIGHT_AMBIENT_COLOR)
            ("light.ambient_color", ESPT_LIGHT_AMBIENT_COLOR)
            ("lightambientcolor", ESPT_LIGHT_AMBIENT_COLOR)
            ("light_ambient_color", ESPT_LIGHT_AMBIENT_COLOR)
            ("lightcolor", ESPT_LIGHT_DIFFUSE_COLOR)
            ("light.diffusecolor", ESPT_LIGHT_DIFFUSE_COLOR)
            ("light.diffuse_color", ESPT_LIGHT_DIFFUSE_COLOR)
            ("lightdiffusecolor", ESPT_LIGHT_DIFFUSE_COLOR)
            ("light_diffuse_color", ESPT_LIGHT_DIFFUSE_COLOR)
            ("light.attenuation", ESPT_LIGHT_ATTENUATION)
            ("lightattenuation", ESPT_LIGHT_ATTENUATION)
            ("light_attenuation", ESPT_LIGHT_ATTENUATION)
            ("lightpos", ESPT_LIGHT_POSITION)
            ("light.position", ESPT_LIGHT_POSITION)
            ("light_position", ESPT_LIGHT_POSITION)
            ("lightposition", ESPT_LIGHT_POSITION)
            ("lightpos", ESPT_LIGHT_POSITION)
            ("light.spotexponent", ESPT_LIGHT_SPOT_EXPONENT)
            ("light.spot_exponent", ESPT_LIGHT_SPOT_EXPONENT)
            ("lightspotexponent", ESPT_LIGHT_SPOT_EXPONENT)
            ("light_spot_exponent", ESPT_LIGHT_SPOT_EXPONENT)
            ("fogcolor", ESPT_FOG_COLOR)
            ("fog_color", ESPT_FOG_COLOR)
            ("fog.color", ESPT_FOG_COLOR)
            ("fogstartend", ESPT_FOG_START_END)
            ("fog_startend", ESPT_FOG_START_END)
            ("fog_start_end", ESPT_FOG_START_END)
            ("fog.startend", ESPT_FOG_START_END)
            ("fog.start_end", ESPT_FOG_START_END)
            ("fogdensity", ESPT_FOG_DENSITY)
            ("fog_density", ESPT_FOG_DENSITY)
            ("fog.density", ESPT_FOG_DENSITY)
            ("mattexcoord", ESPT_TEXTURE_MATRIX)
            ("texture_matrix", ESPT_TEXTURE_MATRIX)
            ("texturematrix", ESPT_TEXTURE_MATRIX)
            ("textureenvcolor", ESPT_TEXTURE_ENV_COLOR)
            ("texture", ESPT_TEXTURE)
            ("sampler", ESPT_TEXTURE)
            ("emissioncolormaterial", ESPT_EMSISSION_COLOR)
            ("emissioncolor", ESPT_EMSISSION_COLOR)
            ("specularcolormaterial", ESPT_SPECULAR_COLOR)
            ("specularcolor", ESPT_SPECULAR_COLOR)
            ("diffusecolormaterial", ESPT_DIFFUSE_COLOR)
            ("diffusecolor", ESPT_DIFFUSE_COLOR)
            ("ambientcolormaterial", ESPT_AMBIENT_COLOR)
            ("ambientcolor", ESPT_AMBIENT_COLOR)
            ("shininesscolormaterial", ESPT_SHININESS)
            ("shininess", ESPT_SHININESS)
            ("specularpower", ESPT_SHININESS)
            ("weightmask", ESPT_WEIGHT_MASK)
            ("weight_mask", ESPT_WEIGHT_MASK)
            ("bone_texture_params", ESPT_BONE_TEXTURE_PARAMS)
            ("bonetextureparams", ESPT_BONE_TEXTURE_PARAMS)
            ("bone_quat", ESPT_BONE_QUATERNIONS)
            ("bonequat", ESPT_BONE_QUATERNIONS)
            ("bone_matrices", ESPT_BONE_MATRICES)
            ("bonematrices", ESPT_BONE_MATRICES)
            ("bone_texture", ESPT_BONE_TEXTURE)
            ("bonetexture", ESPT_BONE_TEXTURE)
            ("clipplane", ESPT_CLIP_PLANE)
            ("clip_plane", ESPT_CLIP_PLANE)
            ("sceneambientlight", ESPT_SCENE_AMBIENT_LIGHT)
            ("scene_ambient_light", ESPT_SCENE_AMBIENT_LIGHT)
            ("sceneambient", ESPT_SCENE_AMBIENT_LIGHT)
            ("scene_ambient", ESPT_SCENE_AMBIENT_LIGHT)
            ("ambientlightmodel", ESPT_SCENE_AMBIENT_LIGHT)
            ("ambient_light_model", ESPT_SCENE_AMBIENT_LIGHT)
            ("ambientlight", ESPT_SCENE_AMBIENT_LIGHT)
            ("ambient_light", ESPT_SCENE_AMBIENT_LIGHT)
            ("alpharef", ESPT_ALPHA_REF)
            ("alpha_ref", ESPT_ALPHA_REF)
            ("colorgencolor", ESPT_COLOR_GEN_CONSTANT_COLOR));

    // Indices in brackets and digits do not count.
    const int length = strlen(name);
    core::SScopedEnableProcessBufferHeapExcess enableHeapExcess(true);
    core::SScopedProcessArray<char> key(length + 1);
    char *out = key.get();
    int depth = 0;
    const char *const end = name + length;
    for (const char *in = name; in != end; ++in) {
        const char c = *in;
        if (c == '[')
            ++depth;
        else if (c == ']')
            --depth;
        else if (depth == 0 && !isdigit(c))
            *out++ = tolower(c);
    }
    *out = '\0';

    ParameterTypeMap::const_iterator found = ParameterTypeDictionary.find(key.get());
    return found == ParameterTypeDictionary.end() ? ESPT_255 : found->second;
}

}}
