#include "glitch/video/CImage.h"
#include "functions.h"
#include "globals.h"

void glitch::video::CImage::copyToScalingBoxFilter(const boost::intrusive_ptr<glitch::video::CImage> &intrusive_ptr2, int value)
{
    copyToScaling(intrusive_ptr2, value);
}
