#define SIDED_COLLECTION_BODIES
#include "glitch/video/ICodeShaderManager.h"
#include "glitch/collada/SMesh.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SEmptyProperties.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/IShaderCode.h"

glitch::collada::SMesh *glitch::video::ICodeShaderManager::makeShaderCodeName(const char *text, const char *text2, const char *text3, unsigned int *values)
{
    if (!text2) {
        text2 = "";
    }
    if (!text3) {
        text3 = "";
    }
    unsigned int len = strlen(text3);
    unsigned int len_2 = strlen(text2);
    unsigned int len_3 = strlen(text);
    return makeShaderCodeName(text, len_3, text2, len_2, text3, len, values);
}

namespace glitch { namespace core { namespace detail {

template struct SIDedCollection<boost::intrusive_ptr<video::IShaderCode>, unsigned short, false, sidedcollection::SEmptyProperties, sidedcollection::SValueTraits>;

}}}
