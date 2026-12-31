// glitch/InitSteps.cpp
// Parts of the engine that have to be set up at the start and cleaned at the end register a function here.
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#include "glitch/ps/PSHalf.h"
#include "glitch/core/SAllocator.h"
#include <vector>

namespace glitch {

typedef void (*InitStep)(bool isStart);
typedef std::vector<InitStep, core::SAllocator<InitStep> > InitSteps;

int InitializationCount = 0;

InitSteps &getInitializationSteps()
{
    static InitSteps InitializationSteps;
    return InitializationSteps;
}

int registerInitStep(InitStep step)
{
    getInitializationSteps().push_back(step);
    return getInitializationSteps().size();
}

bool init()
{
    if (InitializationCount == 0) {
        for (int i = 0, count = getInitializationSteps().size(); i < count; ++i)
            getInitializationSteps()[i](true);
    }
    return ++InitializationCount == 1;
}

bool exit()
{
    if (--InitializationCount == 0) {
        for (int i = getInitializationSteps().size() - 1; i >= 0; --i)
            getInitializationSteps()[i](false);
    }
    return InitializationCount == 0;
}

}
