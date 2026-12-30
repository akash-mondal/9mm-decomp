#include "game/FingerSlideTrace.h"

void FingerSlideTrace::DrawLine(int x0, int y0, int radius, int x1, int y1, int)
{
    int diffX = x1 - x0;
    int absX = (diffX < 0) ? -diffX : diffX;
    int diffY = y1 - y0;
    int absY = (diffY < 0) ? -diffY : diffY;

    if (absX > absY) {
        int startX;
        int endX;
        int curY;
        int stepY;
        if (x1 > x0) {
            startX = x0;
            endX = x1;
            curY = y0;
            stepY = (y1 > y0) ? 1 : (y1 < y0) ? -1 : 0;
        } else {
            startX = x1;
            endX = x0;
            curY = y1;
            stepY = (y0 > y1) ? 1 : (y0 < y1) ? -1 : 0;
        }

        int err = absY * 2 - absX;
        int incStraight = absY * 2;
        int incDiag = (absY - absX) * 2;
        for (int curX = startX; curX <= endX; ++curX) {
            DrawCircle(static_cast<float>(radius), curX, curY);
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
        if (y1 > y0) {
            startY = y0;
            endY = y1;
            curX = x0;
            stepX = (x1 > x0) ? 1 : (x1 < x0) ? -1 : 0;
        } else {
            startY = y1;
            endY = y0;
            curX = x1;
            stepX = (x0 > x1) ? 1 : (x0 < x1) ? -1 : 0;
        }

        int err = absX * 2 - absY;
        int incStraight = absX * 2;
        int incDiag = (absX - absY) * 2;
        for (int curY = startY; curY <= endY; ++curY) {
            DrawCircle(static_cast<float>(radius), curX, curY);
            if (err >= 0) {
                curX += stepX;
                err += incDiag;
            } else {
                err += incStraight;
            }
        }
    }
}
