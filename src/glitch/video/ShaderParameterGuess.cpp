#include "glitch/ps/PSConstants.h"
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

namespace glitch {
namespace core {
inline SScopedEnableProcessBufferHeapExcess::SScopedEnableProcessBufferHeapExcess(bool enabled)
{
    m_unk_0 = isProcessBufferHeapExcessEnabled();
    setProcessBufferHeapExcessEnabled(enabled);
}
}
}
namespace glitch {
int registerInitStep(void (*step)(bool));
}
namespace glitch {
namespace core {
namespace detail {
bool registerSharedStringHeapInit();
}
}
}
namespace glitch {
namespace video {
const char *const *getStringsInternal(E_SHADER_PARAMETER_TYPE *);
}
}
namespace glitch {
namespace video {
typedef std::map<const char *, E_SHADER_PARAMETER_TYPE, core::SStringLess, core::SAllocator<std::pair<const char *const, E_SHADER_PARAMETER_TYPE> > > ParameterTypeMap;
}
}
namespace glitch {
namespace video {
static const int ParameterTypeCount = 62;
}
}
namespace glitch {
namespace video {
static inline char *getText(const core::SScopedProcessArray<char> &buffer)
{
    return static_cast<char *>(*reinterpret_cast<void *const *>(&buffer.m_data));
}
}
}
namespace glitch {
namespace video {
static inline const char *getString(unsigned short type)
{
    if (type == 0xff)
        return "unknown";
    return getStringsInternal(static_cast<E_SHADER_PARAMETER_TYPE *>(0))[type];
}
}
}
namespace glitch {
namespace video {
static inline void copyLowerCase(const char *text, int length, char *destination)
{
    std::transform(text, text + length, destination, ::tolower);
    destination[length] = '\0';
}
}
}
namespace glitch {
namespace video {
namespace {
struct SNextType {
    SNextType() : m_type(0) {}
    std::pair<const char *, E_SHADER_PARAMETER_TYPE> operator()()
    {
        const int type = m_type++;
        return std::pair<const char *, E_SHADER_PARAMETER_TYPE>(store(type), static_cast<E_SHADER_PARAMETER_TYPE>(type));
    }
    static const char *store(int type)
    {
        const char *name = getString(type);
        const int length = strlen(name);
        core::SScopedProcessArray<char> buffer(length + 1);
        copyLowerCase(name, length, getText(buffer));
        buffer[length] = '\0';
        StringsBank[type] = core::SSharedString(buffer.get());
        return StringsBank[type].c_str();
    }

    int m_type;
    static core::SSharedString StringsBank[ParameterTypeCount];
};
}
}
}
namespace glitch {
namespace video {
namespace {
void init(bool start)
{
    if (start)
        return;
    for (int i = 0; i != ParameterTypeCount; ++i)
        SNextType::StringsBank[i] = core::SSharedString();
}
}
}
}
namespace glitch {
namespace video {
namespace {
int registerNextTypeStringsBankInit()
{
    core::detail::registerSharedStringHeapInit();
    static bool isRegistered = false;
    if (!isRegistered) {
        registerInitStep(init);
        isRegistered = true;
    }
    return 0;
}
}
}
}
namespace glitch {
namespace video {
namespace {
int registation = registerNextTypeStringsBankInit();
}
}
}
namespace glitch {
namespace video {
namespace {
core::SSharedString SNextType::StringsBank[ParameterTypeCount];
}
}
}

namespace glitch {
namespace video {
E_SHADER_PARAMETER_TYPE guessShaderParameterType(const char *name)
{
    using boost::assign::map_list_of;
    static const ParameterTypeMap ParameterTypeDictionary = map_list_of("matmodelt", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("matmodeltrans", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("matworldt", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("matworldtrans", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("modelt", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("modeltrans", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("modeltransposed", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("worldt", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("worldtrans", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("worldtransposed", ESPT_MODEL_MATRIX_TRANSPOSE)
            ("wvp", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("matwvp", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("matmodelviewprojection", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("matworldviewprojection", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("worldviewprojectionmatrix", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("modelviewprojection", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("worldviewprojection", ESPT_MODEL_VIEW_PROJECTION_MATRIX)
            ("matmodelviewprojectionit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("matworldviewprojectionit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("modelviewprojectionit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("modelviewprojectioninversetransposed", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("worldviewprojectionit", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("worldviewprojectioninversetransposed", ESPT_MODEL_VIEW_PROJECTION_INVERSE_TRANSPOSE)
            ("matmodelviewi", ESPT_MODEL_VIEW_INVERSE)
            ("matmodelviewinv", ESPT_MODEL_VIEW_INVERSE)
            ("matworldviewi", ESPT_MODEL_VIEW_INVERSE)
            ("matworldviewinv", ESPT_MODEL_VIEW_INVERSE)
            ("modelviewi", ESPT_MODEL_VIEW_INVERSE)
            ("modelviewinv", ESPT_MODEL_VIEW_INVERSE)
            ("modelviewinverse", ESPT_MODEL_VIEW_INVERSE)
            ("worldviewi", ESPT_MODEL_VIEW_INVERSE)
            ("worldviewinv", ESPT_MODEL_VIEW_INVERSE)
            ("worldviewinverse", ESPT_MODEL_VIEW_INVERSE)
            ("wvpt", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matmodelviewprojectiont", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matmodelviewprojectiontrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matworldviewprojectiont", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matworldviewprojectiontrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("modelviewprojectiont", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("modelviewprojectiontrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("modelviewprojectiontransposed", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("worldviewprojectiont", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("worldviewprojectiontrans", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("worldviewprojectiontransposed", ESPT_MODEL_VIEW_PROJECTION_MATRIX_TRANSPOSE)
            ("matviewprojectionit", ESPT_VIEW_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("viewprojectionit", ESPT_VIEW_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("viewprojectioninversetransposed ", ESPT_VIEW_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("matprojectioni", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matprojectioninv", ESPT_PROJECTION_MATRIX_INVERSE)
            ("projectioni", ESPT_PROJECTION_MATRIX_INVERSE)
            ("projectioninv", ESPT_PROJECTION_MATRIX_INVERSE)
            ("projectioninverse", ESPT_PROJECTION_MATRIX_INVERSE)
            ("matviewprojectioni", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("matviewprojectioninv", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("viewprojectioni", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("viewprojectioninv", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("viewprojectioninverse", ESPT_VIEW_PROJECTION_MATRIX_INVERSE)
            ("matviewit", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("viewit", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("viewinversetransposed ", ESPT_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("matmodelit", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("matworldit", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("worldit", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("modelinversetransposed", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("worldit", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("worldinversetransposed", ESPT_MODEL_MATRIX_INVERSE_TRANSPOSE)
            ("matmodelview", ESPT_MODEL_VIEW_MATRIX)
            ("matworldview", ESPT_MODEL_VIEW_MATRIX)
            ("worldviewmatrix", ESPT_MODEL_VIEW_MATRIX)
            ("worldview", ESPT_MODEL_VIEW_MATRIX)
            ("modelviewmatrix", ESPT_MODEL_VIEW_MATRIX)
            ("modelview", ESPT_MODEL_VIEW_MATRIX)
            ("viewmatrix", ESPT_VIEW_MATRIX)
            ("matview", ESPT_VIEW_MATRIX)
            ("view", ESPT_VIEW_MATRIX)
            ("matworldi", ESPT_MODEL_MATRIX_INVERSE)
            ("matworldinv", ESPT_MODEL_MATRIX_INVERSE)
            ("matmodeli", ESPT_MODEL_MATRIX_INVERSE)
            ("matmodelinv", ESPT_MODEL_MATRIX_INVERSE)
            ("worldi", ESPT_MODEL_MATRIX_INVERSE)
            ("worldinv", ESPT_MODEL_MATRIX_INVERSE)
            ("worldinverse", ESPT_MODEL_MATRIX_INVERSE)
            ("modeli", ESPT_MODEL_MATRIX_INVERSE)
            ("modelinv", ESPT_MODEL_MATRIX_INVERSE)
            ("modelinverse", ESPT_MODEL_MATRIX_INVERSE)
            ("matprojection", ESPT_PROJECTION_MATRIX)
            ("projectionmatrix", ESPT_PROJECTION_MATRIX)
            ("projection", ESPT_PROJECTION_MATRIX)
            ("matviewt", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("matviewtrans", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("viewt", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("viewtrans", ESPT_VIEW_MATRIX_TRANSPOSE)
            ("matmodelviewprojectioni", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matmodelviewprojectioninv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matworldviewprojectioni", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matworldviewprojectioninv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("modelviewprojectioni", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("modelviewprojectioninv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("modelviewprojectioninverse", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("worldviewprojectioni", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("worldviewprojectioninv", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("worldviewprojectioninverse", ESPT_MODEL_VIEW_PROJECTION_INVERSE)
            ("matprojectiont", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("matprojectiontrans", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("projectiont", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("projectiontrans", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("projectiontransposed", ESPT_PROJECTION_MATRIX_TRANSPOSE)
            ("matmodelviewit", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("matworldviewit", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("modelviewit", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("modelviewinversetransposed", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("worldviewit", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("worldviewinversetransposed", ESPT_MODEL_VIEW_MATRIX_INVERSE_TRANSPOSE)
            ("matmodel", ESPT_MODEL_MATRIX)
            ("matworld", ESPT_MODEL_MATRIX)
            ("worldmatrix", ESPT_MODEL_MATRIX)
            ("world", ESPT_MODEL_MATRIX)
            ("matviewi", ESPT_VIEW_MATRIX_INVERSE)
            ("matviewinv", ESPT_VIEW_MATRIX_INVERSE)
            ("viewi", ESPT_VIEW_MATRIX_INVERSE)
            ("viewinv", ESPT_VIEW_MATRIX_INVERSE)
            ("viewinverse", ESPT_VIEW_MATRIX_INVERSE)
            ("matmodelviewt", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("matmodelviewtrans", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("matworldviewt", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("matworldviewtrans", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("modelviewt", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("modelviewtrans", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("modelviewtransposed", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("worldviewt", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("worldviewtrans", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("worldviewtransposed", ESPT_MODEL_VIEW_MATRIX_TRANSPOSE)
            ("matprojectionit", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("projectionit", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("projectioninversetransposed", ESPT_PROJECTION_MATRIX_INVERSE_TRANSPOSE)
            ("texture_bias", ESPT_TEXTURE_BIAS)
            ("sampler_bias", ESPT_TEXTURE_BIAS)
            ("pointsize", ESPT_POINT_SIZE)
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
            ("colorgencolor", ESPT_COLOR_GEN_CONSTANT_COLOR)
            .repeat_fun(ParameterTypeCount, SNextType()); // the names of the parameter types themselves are accepted too

    // Indices in brackets and digits do not count.
    const int length = strlen(name);
    core::SScopedEnableProcessBufferHeapExcess enableHeapExcess(true);
    core::SScopedProcessArray<char> key(length + 1);
    char *out = getText(key);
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
}
}
