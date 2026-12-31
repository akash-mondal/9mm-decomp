#include "glitch/ps/PSConstants.h"
#include "glitch/ps/PSHalf.h"
#include "glitch/core/SAllocator.h"
#include <vector>

namespace glitch {
typedef void (*InitStep)(bool isStart);
}
namespace glitch {
typedef std::vector<InitStep, core::SAllocator<InitStep> > InitSteps;
}
namespace glitch {
int InitializationCount = 0;
}

namespace glitch {
InitSteps &getInitializationSteps();
}
namespace glitch {
int registerInitStep(InitStep step)
{
    getInitializationSteps().push_back(step);
    return getInitializationSteps().size();
}
}

namespace glitch {
bool init()
{
    if (InitializationCount == 0) {
        for (int i = 0, count = getInitializationSteps().size(); i < count; ++i)
            getInitializationSteps()[i](true);
    }
    return ++InitializationCount == 1;
}
}

namespace glitch {
bool exit()
{
    if (--InitializationCount == 0) {
        for (int i = getInitializationSteps().size() - 1; i >= 0; --i)
            getInitializationSteps()[i](false);
    }
    return InitializationCount == 0;
}
}

namespace glitch {
InitSteps &getInitializationSteps()
{
    static InitSteps InitializationSteps;
    return InitializationSteps;
}
}
