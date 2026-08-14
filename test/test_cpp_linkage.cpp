#include <p101_transition/transition.h>

int main()
{
    const auto capacity = p101_transition_table_capacity(1U);
    return capacity == 8U ? 0 : 1;
}
