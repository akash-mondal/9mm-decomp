#include "game/FingerSlideTrace.h"

void FingerSlideTrace::DrawLine(int x0, int y0, int radius, int x1, int y1, int)
{
    int diffX = x1 - x0;
    int absX = (diffX < 0) ? -diffX : diffX;
    int diffY = y1 - y0;
    int absY = (diffY < 0) ? -diffY : diffY;

    if (absX > absY) {
        int incStraight = absY * 2;
        int err = absY * 2 - absX;
        int incDiag = (absY - absX) * 2;
        int startX;
        int endX;
        int curY;
        int stepY;
        int incStraight = absY * 2;
        if (x1 > x0) {
            if (y1 < y0) stepY = -1;
            else stepY = (y1 > y0) ? 1 : 0;
            endX = x1;
            startX = x0;
            curY = y0;
        } else {
            if (y0 < y1) stepY = -1;
            else stepY = (y0 > y1) ? 1 : 0;
            endX = x0;
            startX = x1;
            curY = y1;
        }

        for (int curX = startX; curX <= endX; ++curX) {
            DrawCircle(fradius, curX, curY);
            if (err >= 0) {
                curY += stepY;
                err += incDiag;
            } else {
                err += incStraight;
            }
        }
    } else {
        int startY;
        int endY;
        int curX;
        int stepX;
        int incStraight = absX * 2;
        if (y1 > y0) {
            if (x1 < x0) stepX = -1;
            else stepX = (x1 > x0) ? 1 : 0;
            endY = y1;
            startY = y0;
            curX = x0;
        } else {
            if (x1 > x0) stepX = -1;
            else stepX = (x0 > x1) ? 1 : 0;
            endY = y0;
            startY = y1;
            curX = x1;
        }

        int err = incStraight - absY;
        int incDiag = (absX - absY) * 2;
        const float fradius = static_cast<float>(radius);
        for (int curY = startY; curY <= endY; ++curY) {
            DrawCircle(fradius, curX, curY);
            if (err >= 0) {
                curX += stepX;
                err += incDiag;
            } else {
                err += incStraight;
            }
        }
    }
}
