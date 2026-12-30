#include "game/StateAutomat.h"

int StateAutomat::CheckConditions(StateAutomat::State &state, int *&expr, bool evaluate)
{
    int op = *expr;
    ++expr;

    if (op == 0) {
        return CheckConditions(state, expr, evaluate) == 0;
    }

    if (static_cast<unsigned int>(op - 1) <= 8) {
        int left = CheckConditions(state, expr, evaluate);
        if ((op == 1 && left == 0) || (op == 2 && left != 0)) {
            evaluate = false;
        }
        int right = CheckConditions(state, expr, evaluate);

        switch (op) {
        case 1:
            return left && right;
        case 2:
            return left || right;
        case 3:
            return (left && !right) || (!left && right);
        case 4:
            return left < right;
        case 5:
            return left <= right;
        case 6:
            return left > right;
        case 7:
            return left >= right;
        case 8:
            return left == right;
        case 9:
            return left != right;
        default:
            break;
        }
    }

    if (!evaluate) {
        return true;
    }
    return CheckCondition(state, op);
}
