// IntRemap1.cpp
// Maps a whole number from one range to another and rounds to the nearest value.
int IntRemap1(int value, int fromMin, int fromMax, int toMin, int toMax)
{
    const int range = fromMax - fromMin;
    if (range == 0)
        return (toMax + toMin) / 2;
    return ((static_cast<long long>(value) - fromMin) * 2 * (toMax - toMin) + range) / (static_cast<long long>(range) * 2) + toMin;
}
